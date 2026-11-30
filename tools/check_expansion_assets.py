"""Read an extracted Ultra Moon Expansion 1.42 romfs and check the base-form pool.

Usage: python tools/check_expansion_assets.py PATH_TO_ROMFS
The model index is in member zero of a/0/9/4. One 4-byte row per species
(starting at species 1) gives its first model slot, slot count and flags.
Slots each own nine members. The last indexed row belongs to the Egg.
"""

import argparse
from hashlib import sha256
from pathlib import Path
import struct

import lz11


def require(condition, message):
    if not condition:
        raise ValueError(message)


class SingleFileGarc:
    """Expansion's GARC v6 layout, with one file per member. Read payloads on demand."""

    def __init__(self, stream):
        self.stream = stream
        header = stream.read(36)
        require(len(header) == 36 and header[:4] == b"CRAG", "invalid GARC header")
        header_size = struct.unpack_from("<I", header, 4)[0]
        data, size = struct.unpack_from("<II", header, 16)
        require(size == stream.seek(0, 2), "incorrect archive size")
        stream.seek(header_size)
        magic, length, count, _ = struct.unpack("<4sIHH", stream.read(12))
        require(magic == b"OTAF" and length == 12 + 4 * count, "invalid GARC index")
        offsets = struct.unpack(f"<{count}I", stream.read(4 * count))
        magic, length, members = struct.unpack("<4sII", stream.read(12))
        require(magic == b"BTAF" and length == 12 + 16 * count and members == count,
                "expected one file per GARC member")
        directory = stream.read(16 * count)
        magic, length, payload = struct.unpack("<4sII", stream.read(12))
        require(magic == b"BMIF" and length == 12 and stream.tell() == data
                and data + payload == size, "inconsistent GARC payload")
        self.entries = []
        for offset in offsets:
            mask, start, end, used = struct.unpack_from("<4I", directory, offset)
            require(mask == 1 and start <= end <= payload and used <= end - start,
                    "invalid file bounds within a GARC member")
            self.entries.append((data + start, used))

    def read(self, member, limit=None):
        offset, size = self.entries[member]
        self.stream.seek(offset)
        return self.stream.read(size if limit is None else min(size, limit))


def check_personal(archive):
    record_size = 0x54  # USUM PersonalInfoSM.SIZE
    require(len(archive.entries) == 1331, "expected 1.42 personal records")
    combined = archive.read(1330)
    require(len(combined) == 1330 * record_size, "invalid combined personal table")
    for species in range(1, 1026):
        record = archive.read(species)
        copy = combined[species * record_size:(species + 1) * record_size]
        require(len(record) == record_size and all(record[:6]) and record[0x20] > 0,
                f"missing base stats or form count for {species}")
        require(record[:6] == copy[:6] and record[0x20] == copy[0x20],
                f"per-species and combined personal records disagree for {species}")


def check_models(archive):
    index = archive.read(0)
    require(sha256(index).hexdigest() ==
            "a5d3108c6408e24f4530f07e59512565f41c9512632317a01d07543544b7608f",
            "model directory differs from the audited Ultra Moon 1.42 layout")
    slots, remainder = divmod(len(archive.entries) - 1, 9)
    require(remainder == 0 and slots == 1527, "unexpected model slot count")
    occupied = set()
    for species in range(1, 1027):
        first, count, flags = struct.unpack_from("<HBB", index, 4 * (species - 1))
        group = set(range(first, first + count))
        require(count > 0 and first + count <= slots and group.isdisjoint(occupied)
                and flags & 1, f"invalid model slot range for {species}")
        occupied.update(group)
        if species == 1026:  # Egg
            continue
        for member in range(1 + 9 * first, 1 + 9 * (first + 1)):
            header = archive.read(member, 7)
            require(len(header) == 7 and header[0] == 0x11 and any(header[1:4])
                    and header[4] & 0xC0 == 0 and header[5:7] == b"PC",
                    f"invalid compressed model component {member} for species {species}")
    require(len(occupied) == slots, "model directory leaves unassigned slots")


def check_icons(archive):
    require(len(archive.entries) == 1508, "unexpected 1.42 icon count")
    for member in range(len(archive.entries)):
        compressed = archive.read(member)
        require(compressed[:4] == b"\x11\x28\x10\x00", f"invalid icon size at {member}")
        image = lz11.decompress(compressed)
        require(len(image) == 4136 and image[-40:-36] == b"FLIM"
                and image[-20:-16] == b"imag" and image[-12:-8] == b"\x40\x00\x20\x00",
                f"invalid 64x32 icon at {member}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("romfs", type=Path)
    args = parser.parse_args()
    for path, check in [("a/0/1/7", check_personal), ("a/0/9/4", check_models),
                        ("a/0/6/2", check_icons)]:
        with (args.romfs / path).open("rb") as stream:
            check(SingleFileGarc(stream))
    print("1025 base personal/model records, 9225 model component headers, 1508 decoded box icons.")
    print("v0.2 pool: 1024 base species (1..1023 and 1025). Icon lookup and rendering require runtime.")


if __name__ == "__main__":
    main()
