"""Check the Expansion plugin's address map against the local v0.2 ExeFS and v1.0 RomFS."""

import argparse
from hashlib import sha256
from pathlib import Path
import re
import struct

from croload import load_cro
from crsexp import exports
from staticimp import fieldro_stubs


ROOT = Path(__file__).resolve().parents[1] / "plugin" / "Includes"
CODE_BASE = 0x100000
EXPECTED = {
    "v0.2 code.bin": "b84c9c0c4b0f1f07e364c0789c3149eb6ce5f98ed3447bcf808f259773db5825",
    "FieldRo.cro": "e233400addb11d8b7607854184dff404a1d10fa03ff885a2d01b2ac6123b7664",
    "static.crs": "8a5e2632152bc9ce10c60252488a4fcf135f98cada23a58d58fd5b209c86ae9d",
}


def fingerprint(data, offset, count):
    value = 2166136261
    for word in struct.unpack_from(f"<{count}I", data, offset):
        value = ((value ^ word) * 16777619) & 0xFFFFFFFF
    return value


def verify(executable, romfs):
    raw = executable.read_bytes()
    field = romfs / "FieldRo.cro"
    crs = romfs / "static.crs"
    for label, data in [("v0.2 code.bin", raw), (field.name, field.read_bytes()), (crs.name, crs.read_bytes())]:
        digest = sha256(data).hexdigest()
        if digest != EXPECTED[label]:
            raise ValueError(f"{label} has an unexpected SHA-256: {digest}")

    symbols = exports(crs)
    relocated, segments, _, _, missing, _, original = load_cro(field, 0x08000000, symbols)
    if missing:
        raise ValueError(f"{len(missing)} unresolved FieldRo imports")
    header = (ROOT / "GameOffsets.hpp").read_text()
    profile = header.split("kUSUM_Expansion_1_0 = {", 1)[1].split("};", 1)[0]
    offsets = {name: int(address, 16) for address, name in
               re.findall(r"(0x[0-9A-Fa-f]+),\s*// (\w+)", profile)}
    guard = (ROOT / "ExpansionGuard.hpp").read_text()
    named_addresses = set(symbols.values())
    for group, image, base in [("Static", raw, CODE_BASE), ("Field", relocated, 0)]:
        table = guard.split(f"kExpansion{group}[] = {{", 1)[1].split("};", 1)[0]
        checks = re.findall(r"OWE_SIGNATURE\((\w+), (0x[0-9A-F]+)u\)", table)
        if not checks:
            raise ValueError(f"{group} signature table empty")
        for name, expected in checks:
            offset = offsets[name] - base
            if fingerprint(image, offset, 3) != int(expected, 16):
                raise ValueError(f"{name}: instruction fingerprint differs")
            if group == "Field" and original[offset:offset + 12] != image[offset:offset + 12]:
                raise ValueError(f"{name}: signature overlaps a CRO relocation")
        print(f"{group}: {len(checks)} entry fingerprints matched.")
        if group == "Static":
            print(f"  {sum(offsets[n] in named_addresses for n, _ in checks)} also coincide with named CRS exports.")

    module, segment, position, relocation = fieldro_stubs(crs)[offsets["Static_FieldRoStubWord"]]
    if (module, relocation, segments[segment][0] + position) != ("FieldRo", 2, offsets["FR_StubTarget"]):
        raise ValueError("FieldRo stub import target differs")
    patch_checks = re.findall(r'MatchWords\((0x[0-9A-F]+), (\d+), (0x[0-9A-F]+)u, "v0\.2', guard)
    if len(patch_checks) != 2:
        raise ValueError("missing v0.2 checks")
    for address, count, expected in patch_checks:
        if fingerprint(raw, int(address, 16) - CODE_BASE, int(count)) != int(expected, 16):
            raise ValueError("v0.2 patch fingerprint differs")
    battle = guard.split("static bool MatchBattleLayout()", 1)[1].split("}", 1)[0]
    checks = re.findall(r'MatchWords\((0x[0-9A-F]+), (\d+), (0x[0-9A-F]+)u', battle)
    if len(checks) != 3:
        raise ValueError("missing encounter identity checks")
    for address, count, expected in checks:
        if fingerprint(raw, int(address, 16) - CODE_BASE, int(count)) != int(expected, 16):
            raise ValueError("native encounter identity or shiny instruction fingerprint differs")
    print("FieldRo stub, v0.2 patch, three battle hand-off checks and all three file hashes matched.")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("code", type=Path, help="Dynamic Randomizer v0.2 exefs/code.bin")
    parser.add_argument("romfs", type=Path, help="extracted v1.0 romfs containing static.crs and FieldRo.cro")
    args = parser.parse_args()
    try:
        verify(args.code, args.romfs)
    except (KeyError, OSError, ValueError, struct.error) as error:
        parser.exit(1, f"Verification failed: {error}\n")
