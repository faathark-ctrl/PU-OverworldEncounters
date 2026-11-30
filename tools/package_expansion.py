"""Validate a v2 3GX and make the install ZIP for the Expansion development branch."""

import argparse
from hashlib import sha256
from pathlib import Path
import struct
from zipfile import ZIP_DEFLATED, ZipFile


ROOT = Path(__file__).resolve().parents[1]
PLUGIN = "luma/plugins/00040000001B5100/OverworldEncounters.3gx"


def check_plugin(data):
    if len(data) < 148 or data[:8] != b"3GX$0002":
        raise ValueError("invalid v2 3GX header")
    version, = struct.unpack_from("<I", data, 8)
    if version != 0x00070000:
        raise ValueError("expected Expansion 0.7.0 metadata")
    code, ro, rw, code_size, ro_size, rw_size, bss, *callbacks = struct.unpack_from("<10I", data, 88)
    if (code < 148 or code % 16 or not code_size or ro != code + code_size
            or rw != ro + ro_size or rw + rw_size != len(data) or (len(data) - code) % 4):
        raise ValueError("invalid 3GX segment sizes or offsets")
    if not all(148 <= offset <= code - 36 for offset in callbacks):
        raise ValueError("invalid embedded callback offsets")
    count, target = struct.unpack_from("<II", data, 128)
    if count != 1 or target < 148 or target + 4 > code or struct.unpack_from("<I", data, target)[0] != 0x001B5100:
        raise ValueError("expected the Ultra Moon title ID")
    checksum, = struct.unpack_from("<I", data, 52)
    actual = sum(word for word, in struct.iter_unpack("<I", memoryview(data)[code:])) & 0xFFFFFFFF
    if actual != checksum:
        raise ValueError("3GX image checksum differs")
    return code_size, ro_size, rw_size, bss


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--plugin", type=Path, default=ROOT / "plugin/build/OverworldEncounters.3gx")
    parser.add_argument("--out", type=Path, default=ROOT / "dist/OverworldEncounters-UM10-Expansion142.zip")
    args = parser.parse_args()
    data = args.plugin.read_bytes()
    print("3GX segment sizes (code, rodata, data, bss):", check_plugin(data))
    args.out.parent.mkdir(parents=True, exist_ok=True)
    files = {
        PLUGIN: data,
        "README.md": (ROOT / "README.md").read_bytes(),
        "LICENSE.txt": (ROOT / "LICENSE").read_bytes(),
        "CTRPluginFramework-LICENSE.txt": (ROOT / "plugin/libctrpf/LICENSE.txt").read_bytes(),
        "FieldFollower-LICENSE.txt": (ROOT / "licenses/FieldFollower.txt").read_bytes(),
    }
    files["SHA256SUMS.txt"] = "".join(f"{sha256(content).hexdigest()}  {name}\n"
                                      for name, content in files.items()).encode("utf-8")
    with ZipFile(args.out, "w", ZIP_DEFLATED) as archive:
        for name, content in files.items():
            archive.writestr(name, content)
    with ZipFile(args.out) as archive:
        if archive.testzip() or archive.namelist() != list(files) or archive.read(PLUGIN) != data:
            raise ValueError("packaged files differ from the build")
    print(f"{args.out.name}  SHA256 {sha256(args.out.read_bytes()).hexdigest()}")


if __name__ == "__main__":
    main()
