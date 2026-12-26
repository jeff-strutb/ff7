#!/usr/bin/env python3
"""icon.py EXE OUT: the icon in the player's own ff7.exe, as OUT/game.ico (Windows), OUT/icon.png
(Linux), OUT/game.iconset (macOS, for iconutil) and OUT/phone.png (iOS: a whole square with room at
its edges, for the system rounds its corners).

The icon is one 32 x 32 picture, so the bigger sizes are its own pixels made larger, not smoothed."""
import os
import struct
import sys
import zlib


class Pe:
    def __init__(self, path):
        self.b = b = open(path, 'rb').read()
        pe = struct.unpack_from('<I', b, 0x3C)[0]
        if b[:2] != b'MZ' or b[pe:pe + 4] != b'PE\0\0':
            sys.exit('icon.py: %s is not a Windows program' % path)
        n, opt = struct.unpack_from('<H', b, pe + 6)[0], struct.unpack_from('<H', b, pe + 20)[0]
        self.secs = [struct.unpack_from('<IIII', b, pe + 24 + opt + 40 * i + 8) for i in range(n)]
        self.rsrc = self.off(struct.unpack_from('<I', b, pe + 24 + 96 + 16)[0])

    def off(self, rva):
        for size, va, raw, at in self.secs:
            if va <= rva < va + max(size, raw):
                return rva - va + at
        sys.exit('icon.py: a resource lies outside the file')

    def entries(self, at):
        named, ids = struct.unpack_from('<HH', self.b, self.rsrc + at + 12)
        return [struct.unpack_from('<II', self.b, self.rsrc + at + 16 + 8 * i) for i in range(named + ids)]

    def resources(self, kind):
        """{id: bytes} of one type, its first language"""
        out = {}
        for k, d in self.entries(0):
            if k == kind:
                for name, e in self.entries(d & 0x7FFFFFFF):
                    while e >> 31:
                        e = self.entries(e & 0x7FFFFFFF)[0][1]
                    rva, size = struct.unpack_from('<II', self.b, self.rsrc + e)
                    at = self.off(rva)
                    out[name] = self.b[at:at + size]
        return out


def ico(group, icons):
    """a group resource and its pictures as an .ico file"""
    n = struct.unpack_from('<H', group, 4)[0]
    head, body = struct.pack('<HHH', 0, 1, n), b''
    for i in range(n):
        rec = group[6 + 14 * i:6 + 14 * i + 12]
        pic = icons[struct.unpack_from('<H', group, 6 + 14 * i + 12)[0]]
        head += rec[:8] + struct.pack('<II', len(pic), 6 + 16 * n + len(body))
        body += pic
    return head + body


def largest(data):
    """the largest picture of an .ico as (size, rows of RGBA bytes), top row first"""
    best = None
    for i in range(struct.unpack_from('<H', data, 4)[0]):
        w, _, _, _, _, _, size, at = struct.unpack_from('<BBBBHHII', data, 6 + 16 * i)
        bpp = struct.unpack_from('<H', data, at + 14)[0]
        if best is None or (w or 256, bpp) > best[:2]:
            best = (w or 256, bpp, at)
    w, bpp, at = best
    head, = struct.unpack_from('<I', data, at)
    ncol = (struct.unpack_from('<I', data, at + 32)[0] or 1 << bpp) if bpp <= 8 else 0
    pal = [data[at + head + 4 * i:at + head + 4 * i + 3][::-1] for i in range(ncol)]
    px = at + head + 4 * ncol
    stride, mstride = (w * bpp + 31) // 32 * 4, (w + 31) // 32 * 4
    mask, rows = px + stride * w, []
    for y in range(w - 1, -1, -1):                 # the file has the bottom row first
        row = []
        for x in range(w):
            if bpp <= 8:
                b = data[px + y * stride + x * bpp // 8]
                rgb = pal[b >> (8 - bpp - x * bpp % 8) & ((1 << bpp) - 1)]
            else:
                p = px + y * stride + x * bpp // 8
                rgb = data[p:p + 3][::-1]
            clear = data[mask + y * mstride + x // 8] >> (7 - x % 8) & 1
            row.append(rgb + (b'\0' if clear else b'\xff'))
        rows.append(row)
    return w, rows


def png(path, w, rows, size, kind=6):
    """kind: 6 with what is clear, 2 without"""
    n = 4 if kind == 6 else 3
    raw = b''.join(b'\0' + b''.join(rows[y * w // size][x * w // size][:n] for x in range(size)) for y in range(size))

    def chunk(t, d):
        return struct.pack('>I', len(d)) + t + d + struct.pack('>I', zlib.crc32(t + d) & 0xFFFFFFFF)
    with open(path, 'wb') as f:
        f.write(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', size, size, 8, kind, 0, 0, 0)) +
                chunk(b'IDAT', zlib.compress(raw, 9)) + chunk(b'IEND', b''))


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    pe, out = Pe(sys.argv[1]), sys.argv[2]
    groups = pe.resources(14)
    if not groups:
        sys.exit('icon.py: no icon in %s' % sys.argv[1])
    data = ico(groups[min(groups)], pe.resources(3))
    iconset = os.path.join(out, 'game.iconset')
    os.makedirs(iconset, exist_ok=True)
    w, rows = largest(data)
    png(os.path.join(out, 'icon.png'), w, rows, 256)
    for pt in (16, 32, 128, 256, 512):
        png(os.path.join(iconset, 'icon_%dx%d.png' % (pt, pt)), w, rows, pt)
        png(os.path.join(iconset, 'icon_%dx%d@2x.png' % (pt, pt)), w, rows, pt * 2)
    k = 1024 * 13 // 16 // w                       # each pixel's size: the picture is 13/16 of the square
    edge, white = (1024 - k * w) // 2, b'\xff' * 4
    png(os.path.join(out, 'phone.png'), 1024, [
        [rows[y][x] if 0 <= y < w and 0 <= x < w and rows[y][x][3] else white
         for x in ((i - edge) // k for i in range(1024))]
        for y in ((i - edge) // k for i in range(1024))], 1024, 2)
    with open(os.path.join(out, 'game.ico'), 'wb') as f:      # last: the build looks for it
        f.write(data)


if __name__ == '__main__':
    main()
