"""Dump raw bytes around an RVA in a PE file (offline, read-only).

Used to inspect the neighbourhood of a .rdata string when no direct pointer or
RVA reference exists, which is the signal that the reference scheme is indirect
(pool index, hash, or length-prefixed blob).

Usage: python tools/live_probe/pe_dump.py <dll> <rva-hex> [--before N] [--after N]
"""
import argparse
import struct


def load_sections(path):
    with open(path, "rb") as handle:
        data = handle.read()
    e_lfanew = struct.unpack_from("<I", data, 0x3C)[0]
    coff = e_lfanew + 4
    section_count = struct.unpack_from("<H", data, coff + 2)[0]
    opt_size = struct.unpack_from("<H", data, coff + 16)[0]
    opt = coff + 20
    sections = []
    table = opt + opt_size
    for index in range(section_count):
        base = table + index * 40
        name = data[base:base + 8].rstrip(b"\0").decode("ascii", "replace")
        virt_size, virt_addr, raw_size, raw_ptr = struct.unpack_from(
            "<IIII", data, base + 8)
        sections.append((name, virt_addr, raw_size, raw_ptr, virt_size))
    return data, sections


def rva_to_offset(rva, sections):
    for name, va, raw_size, raw_ptr, virt_size in sections:
        span = max(virt_size, raw_size)
        if va <= rva < va + span:
            delta = rva - va
            if delta >= raw_size:
                return None
            return raw_ptr + delta
    return None


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("dll")
    parser.add_argument("rva", help="hex, e.g. 0x3D3B8F0")
    parser.add_argument("--before", type=int, default=64)
    parser.add_argument("--after", type=int, default=192)
    args = parser.parse_args()

    data, sections = load_sections(args.dll)
    rva = int(args.rva, 16) if args.rva.lower().startswith("0x") else int(args.rva, 16)
    offset = rva_to_offset(rva, sections)
    if offset is None:
        print("rva 0x{0:X} is not backed by file data".format(rva))
        return 1

    start = max(0, offset - args.before)
    end = min(len(data), offset + args.after)
    chunk = data[start:end]
    start_rva = rva - (offset - start)

    print("file={0} rva=0x{1:X} file_off=0x{2:X}".format(args.dll, rva, offset))
    for row in range(0, len(chunk), 16):
        piece = chunk[row:row + 16]
        hexes = " ".join("{0:02X}".format(b) for b in piece)
        text = "".join(chr(b) if 32 <= b < 127 else "." for b in piece)
        print("  0x{0:08X}  {1:<48}  {2}".format(start_rva + row, hexes, text))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
