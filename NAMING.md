# M8 — Function naming

`config/function_names.json` records the reviewed native names for the first
touch-input and save-slot batch. Functions without approved mappings retain
their anonymous native identifiers. Synthetic test names are not game proposals.

M8 is optional, post-parity cleanup (`ROADMAP.md`, `ARCHITECTURE.md` section 4).
Treat function naming and struct-layout recovery as separate changes. Do not
combine a rename with logic, ABI, pointer-width, field-layout, or timing changes.

## 1. Identity and naming contract

- A DS virtual address and its original symbol remain the permanent identity.
  Do not change `symbols.txt` in sibling repositories, DS arena pointers, literal
  addresses, serialized data, vtable slots, or `DS_ADDR(original_symbol)` uses.
- Preserve address-based filenames and single-function ownership. A renamed
  native definition stays in its existing `src/game/func_XXXXXXXX.c` file.
- Version 1 covers anonymous, externally visible native game functions only.
  Keep established SDK/MSL names and existing libc-collision `ds_` mappings.
  HLE entry-point naming and data/struct renames need separate designs.
- Descriptive names use `game_<subsystem>_<verb_or_role>` in lower_snake_case.
  These are explanations of verified behavior, not claims of original names.
- `basis: recovered` is reserved for names substantiated by original symbols or
  another identified authoritative reference. Case may match that reference.
  A name guessed from a function body is **descriptive**, not recovered.
- Avoid reserved identifiers, runtime prefixes, keywords, and collisions with
  functions, types, globals, macros, and host libraries. The validator catches
  symbol-table/common keyword collisions; review and full builds must cover the
  remaining C/C++ namespaces, local helpers, and platform dependencies.
- Leave ambiguous functions anonymous. Do not invent intended behavior.

## 2. Registry and review

The top-level document has `schema_version: 1` and a `functions` array. Every
entry must contain exactly these fields:

| Field | Meaning |
|---|---|
| `symbol` | Existing lowercase `func_XXXXXXXX` reference symbol |
| `address` | Its unchanged lowercase `0xXXXXXXXX` DS address |
| `native_name` | Proposed native C identifier |
| `subsystem` | Reviewed lower_snake_case subsystem key |
| `basis` | `descriptive` or `recovered` |
| `evidence` | Nonempty array of exact source/caller/ARM windows and rationale |
| `status` | `proposed` or `approved` |
| `reviewer` | Reviewer identity; nonempty for approved entries |

Evidence must identify source revision, function boundaries and relevant callers.
Include indirect-call/vtable role and return behavior when they affect the name.
Reference existing exact evidence windows rather than copying histories, ROM
bytes, private dumps, or logs into the registry. A validator accepting an entry
does not constitute semantic review.

An Architect/coordinator reviews and locks the map before mechanical workers
change callers. Proposed entries do not alter generated output. An approved entry
activates only the native binding: there are no compatibility `#define` aliases
that could hide missed callers. A missing registry, invalid row, collision or
address disagreement fails closed.

## 3. Generator support

`tools/function_names.py` is shared by both generators:

- `gen_headers.py` retains original `ds_sym_addr_*` definitions and changes only
  approved function declarator identifiers in generated prototypes.
- `gen_fn_table.py` binds the original DS symbol/address to the approved native
  function pointer. Missing renamed definitions, old/new definitions coexisting,
  duplicate definitions, duplicate virtual addresses and address disagreement
  fail generation.
- `--check` compares exact bytes without writing. `--output-dir` (headers) and
  `--output` (dispatch table) permit isolated generation. Neither tool rewrites
  game source or selects names.

Run from the repository root:

```sh
python3 -B tests/test_function_names.py
python3 -B tools/gen_headers.py --check
python3 -B tools/gen_fn_table.py --check
```

The tests use a synthetic reference checkout only. CTest also runs them when a
Python 3.9+ interpreter is available; the explicit Python gate above is mandatory
for naming work regardless of CMake discovery.

## 4. Naming round checklist

1. Recheck Git, live workers/builds, and the current request. Preserve existing
   work. Run fresh baseline unit/build/test/parity gates; old milestone reports
   are historical evidence, not a fresh pass.
2. Select and persist bounded, well-understood subsystems and disjoint target
   lists. Keep work local until the round is authorized for publication.
3. Recheck reference identity, function boundaries, source language, ownership,
   callers, literals, relocations and indirect-call roles. Propose names with
   evidence, then obtain independent semantic review. Lock the approved map.
4. Freeze disjoint mechanical jobs with exact caller ownership and unchanged ABI.
   Parallel scratch work is allowed; all workers must finish before the single
   coordinator edits the shared checkout or runs shared builds.
5. Apply reviewed definitions and callers, tests/mocks, and native host-pointer
   references. Keep address-based filenames and canonical `DS_ADDR` uses. Do not
   run the M3 converter/harvester over renamed source as a regeneration shortcut.
6. Generate headers and dispatch into an isolated directory first. Review every
   difference: only approved declarators/native bindings may change; original
   addresses, dispatch cardinality and unaffected outputs must remain identical.
   Then integrate generated outputs as exact paths and rerun `--check`.
7. Run the full checks below. Stop on failure; preserve attempts and evidence.
   Do not relax policy, change parity exclusions, or silently roll back.
8. Update progress with C/C++-origin counts kept separate and zero logic-change
   claims supported by review/parity. Stage, commit, or push only when authorized.

## 5. Verification for an actual rename batch

```sh
python3 -B tests/test_function_names.py
python3 -B tools/gen_headers.py --check
python3 -B tools/gen_fn_table.py --check
python3 -B tools/check_unit.py --all --quiet
cmake --build build --clean-first --parallel 10
ctest --test-dir build --output-on-failure
git diff --check

# Requires the owner's local USA ROM; do not add ROMs or parity dumps to Git.
LSW2_ROM="/path/to/owner/USA-ROM.nds" \
  python3 -B tools/parity.py boot-menu --native build/lsw2-native-headless
LSW2_ROM="/path/to/owner/USA-ROM.nds" \
  python3 -B tools/parity.py first-level --native build/lsw2-native-headless
LSW2_ROM="/path/to/owner/USA-ROM.nds" \
  python3 -B tools/levels.py 0-73 --jobs 4 --output work/runs/NEW-ROUND/levels
```

Record skipped tests separately. Never present absent ROM-dependent checks as
passes; see [`STATUS.md`](STATUS.md) for the latest reported verification.
