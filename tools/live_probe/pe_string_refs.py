"""Offline PE reference scanner (no process contact, read-only file).

Resolves two UNRESOLVED items from docs/dota_internals/actuation_paths.md
without IDA and without touching the running game:

  1. Where the literal "DotaMapUtils001" lives in server.dll, and which qword(s)
     in the image point at it. Interface registries store
     {global_ptr, flags, name_ptr} triplets, so a pointer to the name string
     identifies the true registry slot (the earlier claim that slot 0 of
     0x184CDAC08 was DotaMapUtils001 is CONTESTED; slot 0 reads HostUtils001).

  2. The same for "ApplyDamage": the string VA was already verified, but the
     bound function was not. A {name_ptr, func_ptr} binding row lets us read
     the real executor VA and check whether it lands in .text.

Everything here is file-based. RVAs are printed for evidence only; nothing is
written into sdk/include or plugins/, and no address becomes an SDK constant.

Usage:
  python tools/live_probe/pe_string_refs.py <dll> --string DotaMapUtils001
  python tools/live_probe/pe_string_refs.py <dll> --string ApplyDamage --width 16
"""

import argparse
import struct
import sys

DEFAULT_IMAGE_BASE = 0x180000000


class PeImage:
    def __init__(self, path):
        with open(path, "rb") as handle:
            self.data = handle.read()
        if self.data[:2] != b"MZ":
            raise SystemExit("not a PE file: {0}".format(path))
        e_lfanew = struct.unpack_from("<I", self.data, 0x3C)[0]
        if self.data[e_lfanew:e_lfanew + 4] != b"PE\0\0":
            raise SystemExit("missing PE signature: {0}".format(path))
        coff = e_lfanew + 4
        self.machine, self.section_count = struct.unpack_from("<HH", self.data, coff)
        opt_size = struct.unpack_from("<H", self.data, coff + 16)[0]
        opt = coff + 20
        magic = struct.unpack_from("<H", self.data, opt)[0]
        if magic == 0x20B:  # PE32+
            self.image_base = struct.unpack_from("<Q", self.data, opt + 24)[0]
        elif magic == 0x10B:  # PE32
            self.image_base = struct.unpack_from("<I", self.data, opt + 28)[0]
        else:
            raise SystemExit("unknown optional header magic 0x{0:X}".format(magic))
        self.sections = []
        table = opt + opt_size
        for index in range(self.section_count):
            base = table + index * 40
            name = self.data[base:base + 8].rstrip(b"\0").decode("ascii", "replace")
            virt_size, virt_addr, raw_size, raw_ptr = struct.unpack_from(
                "<IIII", self.data, base + 8)
            self.sections.append({
                "name": name,
                "va": virt_addr,
                "raw": raw_ptr,
                "raw_size": raw_size,
                "virt_size": virt_size,
            })

    def rva_to_offset(self, rva):
        for section in self.sections:
            span = max(section["virt_size"], section["raw_size"])
            if section["va"] <= rva < section["va"] + span:
                delta = rva - section["va"]
                if delta >= section["raw_size"]:
                    return None
                return section["raw"] + delta
        return None

    def section_of(self, rva):
        for section in self.sections:
            span = max(section["virt_size"], section["raw_size"])
            if section["va"] <= rva < section["va"] + span:
                return section["name"]
        return "?"

    def find_bytes(self, needle):
        hits = []
        start = 0
        while True:
            index = self.data.find(needle, start)
            if index < 0:
                return hits
            hits.append(index)
            start = index + 1

    def offset_to_rva(self, offset):
        for section in self.sections:
            if section["raw"] <= offset < section["raw"] + section["raw_size"]:
                return section["va"] + (offset - section["raw"])
        return None


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("dll")
    parser.add_argument("--string", required=True)
    parser.add_argument("--width", type=int, default=0x30,
                        help="bytes of context to dump around each pointer hit")
    args = parser.parse_args()

    image = PeImage(args.dll)
    print("file={0}".format(args.dll))
    print("image_base=0x{0:X} sections={1}".format(image.image_base, image.section_count))
    for section in image.sections:
        print("  {0:<8} va=0x{1:08X} raw=0x{2:08X} raw_size=0x{3:X}".format(
            section["name"], section["va"], section["raw"], section["raw_size"]))

    needle = args.string.encode("ascii") + b"\0"
    string_hits = image.find_bytes(needle)
    if not string_hits:
        print("string not found: {0}".format(args.string))
        return 1
    print("string_hits={0}".format(len(string_hits)))

    name_rvas = []
    for offset in string_hits:
        rva = image.offset_to_rva(offset)
        if rva is None:
            continue
        name_rvas.append(rva)
        print("  \"{0}\" file_off=0x{1:X} rva=0x{2:X} va=0x{3:X} section={4}".format(
            args.string, offset, rva, image.image_base + rva, image.section_of(rva)))

    # Find references to any of those VAs. Two encodings matter:
    #   * absolute 64-bit VA (interface triplet tables) -> image_base + rva
    #   * 32-bit RVA (script-binding pools)             -> rva directly
    targets = {image.image_base + rva for rva in name_rvas}
    rva_targets = set(name_rvas)
    refs = []
    for section in image.sections:
        raw = section["raw"]
        end = raw + section["raw_size"]
        # Align to 8 bytes relative to the section start.
        offset = raw + ((8 - (raw % 8)) % 8)
        while offset + 8 <= end:
            value = struct.unpack_from("<Q", image.data, offset)[0]
            if value in targets:
                refs.append((offset, value, 8))
            low = value & 0xFFFFFFFF
            if low in rva_targets:
                refs.append((offset, low, 4))
            offset += 8

    print("refs={0} (u64 absolute + u32 rva)".format(len(refs)))
    for offset, value, width in refs:
        rva = image.offset_to_rva(offset)
        print("  ref file_off=0x{0:X} rva=0x{1:X} -> 0x{2:X} ({3}-byte) section={4}".format(
            offset, rva if rva is not None else -1, value, width,
            image.section_of(rva) if rva is not None else "?"))

        # Dump the surrounding row so {global, flags, name} / {name, func}
        # layouts are visible without guessing.
        start = offset - args.width
        if start < 0:
            start = 0
        chunk = image.data[start:offset + args.width + 8]
        words = []
        for base in range(0, len(chunk) - 7, 8):
            words.append(struct.unpack_from("<Q", chunk, base)[0])
        print("    context rva=0x{0:X}:".format(
            (image.offset_to_rva(start) or 0)))
        for index, word in enumerate(words):
            marker = "  <== ref" if start + index * 8 == offset else ""
            land = ""
            if image.image_base <= word < image.image_base + 0x8000000:
                rva_word = word - image.image_base
                section_name = image.section_of(rva_word)
                land = " -> {0}".format(section_name)
                probe = image.rva_to_offset(rva_word)
                if probe is not None:
                    text = image.data[probe:probe + 40].split(b"\0")[0]
                    if len(text) >= 4 and all(32 <= c < 127 for c in text):
                        land += " \"{0}\"".format(text.decode("ascii", "replace"))
            print("      +0x{0:02X} 0x{1:016X}{2}{3}".format(
                index * 8, word, land, marker))
    return 0


if __name__ == "__main__":
    sys.exit(main())
