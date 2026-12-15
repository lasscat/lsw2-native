"""Synthetic naming fixtures only: these do not propose names for game code."""

import contextlib
import io
import json
from pathlib import Path
import sys
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import function_names
import gen_fn_table
import gen_headers


SYMBOL = "func_02000100"
OTHER_SYMBOL = "func_02000200"
SYMBOLS = {SYMBOL: 0x02000100, OTHER_SYMBOL: 0x02000200}


def fixture_row(**changes):
    row = {
        "symbol": SYMBOL,
        "address": "0x02000100",
        "native_name": "game_fixture_step",
        "subsystem": "fixture",
        "basis": "descriptive",
        "evidence": ["synthetic fixture; not game evidence"],
        "status": "approved",
        "reviewer": "synthetic test reviewer",
    }
    row.update(changes)
    return row


class NamingFixture(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory(prefix="lsw2-naming-test-")
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.path = self.root / "names.json"

    def registry(self, rows, **kwargs):
        self.path.write_text(json.dumps({"schema_version": 1, "functions": rows}))
        return function_names.load_registry(self.path, SYMBOLS, **kwargs)


class RegistryTests(NamingFixture):
    def test_empty_registry_is_identity(self):
        registry = self.registry([])
        self.assertEqual(registry.native_name(SYMBOL), SYMBOL)
        self.assertEqual(registry.original_symbol(SYMBOL), SYMBOL)
        self.assertEqual(registry.approved, {})

    def test_proposed_entry_has_no_effect(self):
        registry = self.registry([fixture_row(status="proposed", reviewer="")])
        declaration = f"ds_ptr {SYMBOL}(ds_ptr self, u32 n, ...)"
        self.assertEqual(registry.native_name(SYMBOL), SYMBOL)
        self.assertEqual(registry.original_symbol("game_fixture_step"), "game_fixture_step")
        self.assertEqual(registry.rename_prototype(SYMBOL, declaration), declaration)

    def test_approved_mapping_preserves_identity_and_abi(self):
        registry = self.registry([fixture_row()])
        declaration = f"ds_ptr {SYMBOL}(ds_ptr self, u32 n, ...) /* fixture */"
        self.assertEqual(registry.native_name(SYMBOL), "game_fixture_step")
        self.assertEqual(registry.original_symbol("game_fixture_step"), SYMBOL)
        self.assertEqual(
            registry.rename_prototype(SYMBOL, declaration),
            "ds_ptr game_fixture_step(ds_ptr self, u32 n, ...) /* fixture */",
        )
        self.assertEqual(registry.approved[SYMBOL].address, SYMBOLS[SYMBOL])

    def test_bad_declarator_does_not_replace_parameter_or_comment(self):
        registry = self.registry([fixture_row()])
        with self.assertRaisesRegex(ValueError, "declarator"):
            registry.rename_prototype(SYMBOL, f"void other(u32 {SYMBOL})")
        with self.assertRaisesRegex(ValueError, "declarator"):
            registry.rename_prototype(SYMBOL, f"void other(void) /* {SYMBOL}() */")

    def test_recovered_name_is_allowed_but_still_requires_evidence(self):
        registry = self.registry([fixture_row(
            native_name="Fixture_Step", basis="recovered",
        )])
        self.assertEqual(registry.native_name(SYMBOL), "Fixture_Step")

    def test_rejects_invalid_rows(self):
        cases = [
            {"symbol": "NamedAlready"},
            {"symbol": "func_02000300", "address": "0x02000300"},
            {"address": "0x02000200"},
            {"address": 0x02000100},
            {"address": "0X02000100"},
            {"native_name": "while"},
            {"native_name": "u32"},
            {"native_name": OTHER_SYMBOL},
            {"native_name": "ds_fixture_step"},
            {"native_name": "_fixture"},
            {"native_name": "game_fixture__step"},
            {"native_name": "game_fixture_Step"},
            {"native_name": "fixture_step"},
            {"native_name": "game_fixture_"},
            {"subsystem": "Fixture"},
            {"basis": "guessed"},
            {"evidence": []},
            {"evidence": [""]},
            {"evidence": [" untrimmed"]},
            {"evidence": "not an array"},
            {"status": "active"},
            {"reviewer": ""},
            {"reviewer": None},
        ]
        for changes in cases:
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                self.registry([fixture_row(**changes)])

    def test_rejects_collisions_with_other_project_identifiers(self):
        with self.assertRaisesRegex(ValueError, "colliding"):
            self.registry([fixture_row()], reserved_names={"game_fixture_step"})

    def test_rejects_duplicate_entries_or_names_even_when_proposed(self):
        for second in [
            fixture_row(status="proposed"),
            fixture_row(
                symbol=OTHER_SYMBOL, address="0x02000200", status="proposed",
            ),
        ]:
            with self.subTest(second=second), self.assertRaisesRegex(ValueError, "duplicate"):
                self.registry([fixture_row(), second])

    def test_rejects_malformed_documents_and_unknown_fields(self):
        for document in [
            [],
            {"schema_version": True, "functions": []},
            {"schema_version": 2, "functions": []},
            {"schema_version": 1, "functions": {}},
            {"schema_version": 1, "functions": [], "extra": 1},
            {"schema_version": 1, "functions": [dict(fixture_row(), extra=1)]},
            {"schema_version": 1, "functions": [{}]},
        ]:
            self.path.write_text(json.dumps(document))
            with self.subTest(document=document), self.assertRaises(ValueError):
                function_names.load_registry(self.path, SYMBOLS)

    def test_duplicate_json_keys_are_not_silently_accepted(self):
        self.path.write_text('{"schema_version": 1, "schema_version": 1, "functions": []}')
        with self.assertRaisesRegex(ValueError, "duplicate JSON key"):
            function_names.load_registry(self.path, SYMBOLS)

    def test_missing_registry_does_not_silently_disable_naming(self):
        with self.assertRaises(OSError):
            function_names.load_registry(self.path, SYMBOLS)

    def test_check_mode_is_byte_exact_and_never_writes(self):
        outputs = {self.root / "new" / "out.txt": "fixture\n"}
        with contextlib.redirect_stdout(io.StringIO()):
            self.assertFalse(function_names.write_or_check_outputs(outputs, check=True))
        self.assertFalse((self.root / "new").exists())
        self.assertTrue(function_names.write_or_check_outputs(outputs, check=False))
        self.assertTrue(function_names.write_or_check_outputs(outputs, check=True))
        path = next(iter(outputs))
        path.write_bytes(b"fixture\r\n")
        with contextlib.redirect_stdout(io.StringIO()):
            self.assertFalse(function_names.write_or_check_outputs(outputs, check=True))
        self.assertEqual(path.read_bytes(), b"fixture\r\n")


class GeneratorTests(NamingFixture):
    """Exercise both real generators against a tiny, wholly synthetic checkout."""

    def setUp(self):
        super().setUp()
        self.reference = self.root / "reference"
        (self.reference / "src/auto").mkdir(parents=True)
        self.game = self.root / "game"
        self.game.mkdir()
        self.manifest = self.root / "manifest.json"
        self.manifest.write_text('{"functions": []}')
        self.reference_symbols = self.reference / "symbols.txt"
        self.reference_symbols.write_text("".join(
            f"{name} kind:function addr:0x{va:08x}\n"
            for name, va in SYMBOLS.items()
        ))
        self.ds_symbols = self.root / "ds_symbols.h"
        self.ds_symbols.write_text("".join(
            f"#define ds_sym_addr_{name} 0x{va:08x}u\n"
            for name, va in SYMBOLS.items()
        ))
        prototypes = {
            SYMBOL: f"ds_ptr {SYMBOL}(ds_ptr self, u32 count, ...)",
            OTHER_SYMBOL: f"void {OTHER_SYMBOL}(void)",
        }
        patches = [
            mock.patch.multiple(
                gen_headers, CPP_ROOT=self.reference, MANIFEST_PATH=self.manifest,
                KNOWN_HLE_PROTOS=prototypes,
            ),
            mock.patch.object(
                gen_headers, "load_all_symbols", return_value=(SYMBOLS, SYMBOLS),
            ),
            mock.patch.object(gen_headers, "load_m2c_protos", return_value={}),
            mock.patch.object(gen_headers, "load_callsite_protos", return_value={}),
            mock.patch.multiple(
                gen_fn_table, GAME_DIR=self.game, DS_SYMBOLS_H=self.ds_symbols,
                SYM_FILES=[self.reference_symbols],
            ),
        ]
        for patcher in patches:
            patcher.start()
            self.addCleanup(patcher.stop)
        self.registry([])
        self.define(SYMBOL, SYMBOL)
        self.define(OTHER_SYMBOL, OTHER_SYMBOL)

    def define(self, original, native):
        (self.game / f"{original}.c").write_text(f"void {native}(void) {{}}\n")

    def test_empty_and_proposed_registries_generate_identically(self):
        before_headers = gen_headers.render_headers(self.path)
        before_table = gen_fn_table.render_table(self.path)
        self.registry([fixture_row(status="proposed", reviewer="")])
        self.assertEqual(gen_headers.render_headers(self.path), before_headers)
        self.assertEqual(gen_fn_table.render_table(self.path), before_table)

    def test_approved_name_changes_only_native_binding(self):
        self.reference_symbols.write_text(
            f"{SYMBOL} kind:function(arm,size=0x84) addr:0x02000100\n"
            f"{OTHER_SYMBOL} kind:function(thumb,size=0x4) addr:0x02000200\n"
            "data_02000300 kind:data(size=0x4) addr:0x02000300\n"
        )
        self.assertEqual(
            gen_fn_table.parse_lsw2cpp_symbols([self.reference_symbols]), SYMBOLS,
        )
        before_symbols, _, _, _ = gen_headers.render_headers(self.path)
        self.registry([fixture_row()])
        self.define(SYMBOL, "game_fixture_step")
        symbols, protos, _, _ = gen_headers.render_headers(self.path)
        table, entries = gen_fn_table.render_table(self.path)
        self.assertEqual(symbols, before_symbols)
        self.assertIn("ds_ptr game_fixture_step(ds_ptr self, u32 count, ...);", protos)
        self.assertNotIn(f"ds_ptr {SYMBOL}(", protos)
        self.assertIn(f"DS_ADDR({SYMBOL}), (void *)game_fixture_step", table)
        self.assertEqual(entries[0], (0x02000100, SYMBOL, "game_fixture_step"))
        self.assertEqual(len(entries), 2)

    def test_approved_entry_requires_native_definition(self):
        self.registry([fixture_row()])
        with self.assertRaisesRegex(ValueError, "rename not applied"):
            gen_fn_table.render_table(self.path)
        (self.game / f"{SYMBOL}.c").unlink()
        with self.assertRaisesRegex(ValueError, "definition missing"):
            gen_fn_table.render_table(self.path)

    def test_premature_unapproved_rename_is_rejected(self):
        self.registry([fixture_row(status="proposed")])
        self.define(SYMBOL, "game_fixture_step")
        with self.assertRaisesRegex(ValueError, "missing ds_sym_addr"):
            gen_fn_table.render_table(self.path)

    def test_duplicate_definitions_are_rejected(self):
        (self.game / "duplicate.cpp").write_text(f"void {SYMBOL}(void) {{}}\n")
        with self.assertRaisesRegex(ValueError, "duplicate definition"):
            gen_fn_table.render_table(self.path)

    def test_old_and_new_definitions_cannot_coexist(self):
        self.registry([fixture_row()])
        (self.game / "duplicate.c").write_text("void game_fixture_step(void) {}\n")
        with self.assertRaisesRegex(ValueError, "rename not applied"):
            gen_fn_table.render_table(self.path)

    def test_reference_address_mismatch_is_rejected(self):
        self.ds_symbols.write_text(
            f"#define ds_sym_addr_{SYMBOL} 0x02000300u\n"
            f"#define ds_sym_addr_{OTHER_SYMBOL} 0x02000200u\n"
        )
        with self.assertRaisesRegex(ValueError, "address mismatch"):
            gen_fn_table.render_table(self.path)

    def test_conflicting_reference_addresses_are_rejected(self):
        with self.reference_symbols.open("a") as symbols:
            symbols.write(f"{SYMBOL} kind:function(arm,size=0x84) addr:0x02000300\n")
        with self.assertRaisesRegex(ValueError, "conflicting reference addresses"):
            gen_fn_table.render_table(self.path)

    def test_duplicate_virtual_addresses_are_rejected(self):
        self.ds_symbols.write_text(
            f"#define ds_sym_addr_{SYMBOL} 0x02000100u\n"
            f"#define ds_sym_addr_{OTHER_SYMBOL} 0x02000100u\n"
        )
        self.reference_symbols.write_text("".join(
            f"{name} kind:function addr:0x02000100\n" for name in SYMBOLS
        ))
        with self.assertRaisesRegex(ValueError, "duplicate VA"):
            gen_fn_table.render_table(self.path)

    def test_existing_main_collision_mapping_is_preserved(self):
        (self.game / "main.c").write_text("void ds_main(void) {}\n")
        with self.ds_symbols.open("a") as symbols:
            symbols.write("#define ds_sym_addr_main 0x02000300u\n")
        with self.reference_symbols.open("a") as symbols:
            symbols.write("main kind:function addr:0x02000300\n")
        table, entries = gen_fn_table.render_table(self.path)
        self.assertIn("DS_ADDR(main), (void *)ds_main", table)
        self.assertEqual(entries[-1], (0x02000300, "main", "ds_main"))

    def test_cli_check_and_invalid_registry_never_modify_outputs(self):
        include = self.root / "include"
        table = self.root / "table.c"
        header_args = ["--registry", str(self.path), "--output-dir", str(include)]
        table_args = ["--registry", str(self.path), "--output", str(table)]
        with contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(gen_headers.main(header_args), 0)
            self.assertEqual(gen_fn_table.main(table_args), 0)
        paths = [include / "ds_symbols.h", include / "game_protos.h", table]
        before = {path: path.read_bytes() for path in paths}
        with contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(gen_headers.main(header_args + ["--check"]), 0)
            self.assertEqual(gen_fn_table.main(table_args + ["--check"]), 0)
        self.path.write_text('{"schema_version": 99, "functions": []}')
        with contextlib.redirect_stderr(io.StringIO()):
            self.assertEqual(gen_headers.main(header_args), 1)
            self.assertEqual(gen_fn_table.main(table_args), 1)
        self.assertEqual({path: path.read_bytes() for path in paths}, before)


if __name__ == "__main__":
    unittest.main()
