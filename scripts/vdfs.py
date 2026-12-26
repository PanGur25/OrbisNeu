"""Reads and writes VDFS archives (*.vdf, *.mod). A folder is a dict: name -> bytes or another dict."""
import struct

HEADER, ENTRY = 296, 80  # the header: comment 256, signature 16, six u32
SIGNATURE = b"PSVDSC_V2.00\n\r\n\r"
DIRECTORY, LAST, ARCHIVE = 0x80000000, 0x40000000, 0x20
COMMENT = b"OrbisNeu, world editor for Gothic"


def load(data):
    """The time stamp of the archive and its root folder."""
    count, files, stamp, size, root, entry = struct.unpack_from("<6I", data, 272)
    if data[256:268] != SIGNATURE[:12] or entry != ENTRY:
        raise ValueError("not a VDFS archive")

    def folder(i):
        content = {}
        while True:
            at = root + i * ENTRY
            name = data[at:at + 64].decode("latin1").rstrip()
            offset, size, kind, _ = struct.unpack_from("<4I", data, at + 64)
            content[name] = folder(offset) if kind & DIRECTORY else data[offset:offset + size]
            if kind & LAST:
                return content
            i += 1

    return stamp, folder(0)


def save(stamp, root):
    def count(folder):
        return sum(1 + (count(c) if isinstance(c, dict) else 0) for c in folder.values())

    total = count(root)
    table, data = [None] * total, bytearray()
    base = HEADER + total * ENTRY
    free = files = 0

    def put(folder):
        nonlocal free, files
        first, free = free, free + len(folder)
        for k, (name, content) in enumerate(folder.items()):
            last = LAST if k == len(folder) - 1 else 0
            if isinstance(content, dict):
                numbers = (put(content), 0, DIRECTORY | last, 0)
            else:
                numbers = (base + len(data), len(content), last, ARCHIVE)
                data.extend(content)
                files += 1
            table[first + k] = name.encode("latin1").ljust(64) + struct.pack("<4I", *numbers)
        return first

    put(root)
    head = COMMENT.ljust(256, b"\x1a") + SIGNATURE + struct.pack("<6I", total, files, stamp, len(data), HEADER, ENTRY)
    return bytes(head + b"".join(table) + data)
