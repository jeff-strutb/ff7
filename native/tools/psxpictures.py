#!/usr/bin/env python3
"""psxpictures.py: takes pictures the PC release left out off the owner's PlayStation discs, dot for dot.

    psxpictures.py --pc DATA [--discs FOLDER] [--out FOLDER]

FOLDER of the discs (reference/psx) is searched for .bin images. Written to the out folder (build/native/data/psx):

    faces/PP_eN.tex   the looks of the field models' eyes, from FIELD/FIELD.TDB of the USA release: PP is the
    faces/PP_mN.tex   model's palette there (0 Cloud, 1 Aerith, 2 Barret, 3 Tifa, 4 Red XIII, 5 Cid, 6 Yuffie,
                      7 Cait Sith, 8 Vincent), N the look as the scripts name it; m is the mouth.
                      Eyes: 0 none, 1 open, 2 shut, 3 shut in a smile, 4 angry, 5 calm. Mouth: 0 none, 1 shut, 2 open.
                      A look that is empty on the disc is not written
    faces/none.tex    the empty picture
    faces/faces.tab   a line for each PC model with a face: the name of its skeleton in DATA/field/char.lgp, its
                      palette (33 for one the disc has no eyes for), and which of the head's parts with a texture are
                      the first eye, the second eye and the mouth, -1 for one it does not have
    snow/all.tex      the stamp for all 100 points on course 3 of the Gold Saucer's snowboard game, which only the
                      Japanese International release has. Without its disc the file is not written

The faces are known by their own open eyes: the PC's pictures of those have the same dots as the disc's."""
import argparse, os, re, struct, sys, zlib
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from psxsound import Disc, ROOT, unpack

FIELD = 0x800A0000                                 # where FIELD.BIN is loaded
EYES, MOUTHS, KINDS = 0x800DFCA4, 0x800DFD94, 33   # its tables: seven and three pictures for each palette
EMPTY = 126
SIDE = 32
# the TIM file with the snowboard game's results in Japan's MINI/TIM2.LZS: where, its size, and the stamp's place
RESULTS, RESULTS_SIZE, STAMP = 81584, (109 * 4, 192), (256, 80, 80, 80)


def lgp(path):
    b = open(path, 'rb').read()
    files = {}
    for i in range(struct.unpack_from('<I', b, 12)[0]):
        name, at = struct.unpack_from('<20sI', b, 16 + 27 * i)
        size = struct.unpack_from('<I', b, at + 20)[0]
        files[name.split(b'\0')[0].decode('latin1').lower()] = b[at + 24:at + 24 + size]
    return files


def there(folder, *names):
    """names below folder, whatever their capitals"""
    for name in names:
        folder = next((os.path.join(folder, n) for n in os.listdir(folder) if n.lower() == name), None)
        if not folder:
            sys.exit('psxpictures: %s is not in the PC data' % '/'.join(names))
    return folder


def tex(width, height, dots, colours):
    """A texture file of the PC release with 16 colours; the first is clear, and what is 0 on the disc becomes the first."""
    head = [0] * 59
    head[0], head[2:17], head[19:24] = 1, (1, 1, 28, 4, 8, 4, 8, 8, 32, 0, 1, 16, 4, width, height), (1, 8, 0, 16, 16)
    head[25:27], head[49:51] = (8, 1), (255, 4)
    out = [struct.pack('<59I', *head), bytes(4)]
    for c in colours[1:]:
        r, g, b = ((c >> s & 31) * 255 // 31 for s in (0, 5, 10))
        out.append(bytes((b, g, r, 255) if c & 0x7FFF else (1, 1, 1, 255)))    # black that is not clear, as the PC has it
    clear = [i for i, c in enumerate(colours) if not c]
    return b''.join(out) + bytes(dots).translate(bytes(0 if i in clear else i for i in range(256)))


def four_bits(d):
    return bytes(x for b in d for x in (b & 15, b >> 4))


def faces(disc, pc):
    """The files of the faces."""
    d = disc.read('FIELD/FIELD.BIN')
    code = zlib.decompressobj(31).decompress(d[d.find(b'\x1f\x8b\x08'):])
    table = lambda at, n: [code[at - FIELD + n * i:at - FIELD + n * (i + 1)] for i in range(KINDS)]
    looks = {'e': table(EYES, 7), 'm': table(MOUTHS, 3)}
    d = disc.read('FIELD/FIELD.TDB')
    d = unpack(d[4:4 + struct.unpack_from('<I', d)[0]])
    _, pictures, palettes, dots_at, colours_at = struct.unpack_from('<IHHii', d)
    if pictures <= EMPTY or palettes < KINDS or max(map(max, looks['e'])) > EMPTY or looks['e'][0][0] != EMPTY:
        sys.exit('psxpictures: the pictures of the faces are not where they are expected')
    dots = [four_bits(d[dots_at + 512 * i:dots_at + 512 * (i + 1)]) for i in range(pictures)]
    out, open_eyes = {}, {}
    for kind in range(KINDS):
        colours = struct.unpack_from('<16H', d, colours_at + 32 * kind)
        for part in 'em':
            for look, picture in enumerate(looks[part][kind][:6]):
                if picture != EMPTY:
                    out['%02d_%s%d.tex' % (kind, part, look)] = tex(SIDE, SIDE, dots[picture], colours)
        open_eyes.setdefault(dots[looks['e'][kind][1]], []).append((kind, colours))
    out['none.tex'] = tex(SIDE, SIDE, dots[EMPTY], (0,) * 16)

    lines = []
    for name in sorted(pc):
        if not name.endswith('.hrc'):
            continue
        words = [w.strip() for w in pc[name].decode('latin1').splitlines() if w.strip()]
        at = [w.lower() for w in words].index('head') if 'head' in [w.lower() for w in words] else -1
        parts = words[at + 3].split()[1:] if at >= 0 else []
        shape = pc.get(parts[0].lower() + '.rsd', b'').decode('latin1') if parts else ''
        heads = []
        for t in re.findall(r'TEX\[\d+\]=(\w+)', shape):
            t = pc.get(t.lower() + '.tex', b'')
            if len(t) < 236 + 64 + SIDE * SIDE or struct.unpack_from('<II', t, 60) != (SIDE, SIDE):
                heads.append(None)
                continue
            n = struct.unpack_from('<I', t, 88)[0]
            heads.append((t[236 + 4 * n:][:SIDE * SIDE], t[236:236 + 64]))
        if not heads or None in heads:
            continue
        # the two eyes have the same picture, the third is the mouth; one picture alone is an eye if the disc has it so
        eyes = next(([i, k] for i in range(len(heads)) for k in range(i + 1, len(heads)) if heads[i] == heads[k]), None)
        if not eyes:
            eyes = [i for i in range(len(heads)) if heads[i][0] in open_eyes][:1]
        mouth = next((i for i in range(len(heads)) if i not in eyes), -1)
        kind = KINDS
        if eyes:
            own, shown = heads[eyes[0]]
            far = lambda colours: sum(abs(a - b) for a, b in zip(shown, tex(0, 0, b'', colours)[236:]))
            kind = min((far(c), k) for k, c in open_eyes[own])[1] if own in open_eyes else KINDS
        first, second = (eyes + [-1, -1])[:2]
        lines.append('%s %d %d %d %d\n' % (name[:-4], kind, first, second, mouth))
    out['faces.tab'] = ''.join(lines).encode()
    return out


def stamp(disc):
    d = disc.read('MINI/TIM2.LZS')
    d = unpack(d[4:4 + struct.unpack_from('<I', d)[0]])[RESULTS:]
    if len(d) < 64 or struct.unpack_from('<II', d) != (16, 8):
        return None
    colours = struct.unpack_from('<16H', d, 20)
    at = 8 + struct.unpack_from('<I', d, 8)[0]
    w, h = struct.unpack_from('<HH', d, at + 8)
    if (w * 4, h) != RESULTS_SIZE:                 # the other releases' pictures are English
        return None
    dots = four_bits(d[at + 12:at + 12 + w * 2 * h])
    x, y, width, height = STAMP
    out = bytearray(128 * 128)
    for i in range(height):
        out[128 * i:128 * i + width] = dots[(y + i) * w * 4 + x:][:width]
    return tex(128, 128, out, colours)


def main():
    p = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    p.add_argument('--pc', required=True)
    p.add_argument('--discs', default=os.path.join(ROOT, 'reference', 'psx'))
    p.add_argument('--out', default=os.path.join(ROOT, 'build', 'native', 'data', 'psx'))
    a = p.parse_args()
    out = {}
    for folder, _, names in sorted(os.walk(a.discs)):
        for n in sorted(names):
            if not n.lower().endswith('.bin'):
                continue
            try:
                disc = Disc(os.path.join(folder, n))
            except (struct.error, IndexError):
                continue
            if 'SCUS_941.63' in disc.files and 'faces/faces.tab' not in out:
                for k, d in faces(disc, lgp(there(a.pc, 'field', 'char.lgp'))).items():
                    out['faces/' + k] = d
            elif 'MINI/TIM2.LZS' in disc.files and 'snow/all.tex' not in out:
                d = stamp(disc)
                if d:
                    out['snow/all.tex'] = d
    if 'faces/faces.tab' not in out:
        sys.exit('psxpictures: disc 1 of the USA PlayStation release is not under ' + a.discs)
    for n, d in out.items():
        os.makedirs(os.path.dirname(os.path.join(a.out, n)), exist_ok=True)
        with open(os.path.join(a.out, n), 'wb') as f:
            f.write(d)
    print('psxpictures: %d files in %s%s' % (len(out), a.out, '' if 'snow/all.tex' in out else
          '; no disc of the Japanese International release, so no stamp for the snowboard game'))


if __name__ == '__main__':
    main()
