file(READ "${SOURCE}" shader HEX)
string(REGEX REPLACE "(..)" "0x\\1," shader "${shader}")
file(WRITE "${OUTPUT}" "static const unsigned char gx_metal_source[] = {${shader}0};\n")
