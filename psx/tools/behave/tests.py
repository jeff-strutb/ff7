"""The cases for psx/tools/behave.py: for each routine that was assembly, a function that makes up the state it starts from.

The states are of the kind the game makes: a view with a turn, a place and a screen, models with corners in front of the
camera and some behind it, lists of drawing orders that are large enough for every depth. Within that everything is made
up, and values that a branch asks for come often. TESTS has the functions by the routines' names. THROUGH names the routines
that only another one's test reaches, and SLOW the tests to begin with."""
import ctypes
import math
import struct

RAM = 0x80000000
FAST = 0x1F800000
BACK = 0x90000000
TESTS, SLOW = {}, {'UnpackPart': 9, 'ModelDraw': 5, 'ModelPartDraw': 5, 'DrawEffectModel': 5, 'DrawScatteredModel': 5, 'DrawWorldTriangles': 4}
THROUGH = {'UnpackBreak': 'UnpackPart', 'UnpackRun': 'UnpackPart'}
ALL = 0xFFFFFFFF


def test(*names):
    def put(f):
        for n in names:
            TESTS[n] = f
        return f
    return put


# ---------------------------------------------------------------- pieces of a state

def u32(*v):
    return struct.pack('<%dI' % len(v), *[x & 0xFFFFFFFF for x in v])


def s16(*v):
    return struct.pack('<%dH' % len(v), *[int(x) & 0xFFFF for x in v])


def pair(a, b):
    return int(a) & 0xFFFF | (int(b) & 0xFFFF) << 16


def turn(r, size=None):
    """a rotation as nine numbers of 4.12, by the size given"""
    size = size or r.choice((1, 1, 1, r.uniform(.2, 2)))
    a, b, c = (r.uniform(0, 2 * math.pi) if r.random() < .9 else r.randrange(4) * math.pi / 2 for _ in 'abc')
    x, y, z, X, Y, Z = math.sin(a), math.sin(b), math.sin(c), math.cos(a), math.cos(b), math.cos(c)
    m = (Y * Z, -Y * z, y, x * y * Z + X * z, X * Z - x * y * z, -x * Y, x * z - X * y * Z, X * y * z + x * Z, X * Y)
    return [max(-32768, min(32767, round(4096 * size * v))) for v in m]


def packed(m):
    return [pair(m[0], m[1]), pair(m[2], m[3]), pair(m[4], m[5]), pair(m[6], m[7]), int(m[8]) & 0xFFFFFFFF]


def matrix(r, place):
    """a MATRIX: nine turns and a place"""
    return s16(*turn(r), 0) + u32(*place)


def view(c, deep=6000, middle=(160, 120)):
    """the settings of the geometry processor"""
    r, g = c.rng, c.cop
    z = r.randrange(200, deep) if r.random() < .85 else r.choice((0, 1, -r.randrange(4000), r.randrange(60000), r.randrange(300)))
    side = max(200, abs(z) // 2)
    g[32:37] = packed(turn(r))
    g[37:40] = [r.randrange(-side, side) & ALL, r.randrange(-side, side) & ALL, z & ALL]
    g[40:45], g[45:48] = packed(turn(r)), [r.randrange(4096) for _ in 'rgb']
    g[48:53], g[53:56] = packed([r.randrange(-1000, 4096) for _ in range(9)]), [r.randrange(4096) for _ in 'rgb']
    g[56:59] = [middle[0] << 16, middle[1] << 16, r.randrange(150, 1000)]
    g[59:61] = [r.randrange(-20000, 1) & ALL, r.randrange(0, 0x2000000)]
    g[61:63] = r.choice(((0x155, 0x100), (0x555, 0x400), (r.randrange(1, 0x555), r.randrange(1, 0x400))))


def corner(r, size=400, last=None):
    return s16(*(r.randrange(-size, size + 1) for _ in 'xyz'), r.getrandbits(16) if last is None else last)


def corners(r, n, size=400, last=None):
    """points of a model; now and then two are the same, so that a face has no width"""
    l = []
    for _ in range(n):
        l.append(r.choice(l[-3:]) if l and r.random() < .06 else corner(r, size, last))
    return b''.join(l)


def drawn(c, words=0x10000):
    """a list of drawing orders for every depth. What it holds is the noise that lies there."""
    return c.room(4 * words)


# ---------------------------------------------------------------- the kernel

@test('FileFindEntry')
def file_find_entry(c, r):
    n = r.randrange(1, 40)
    c.args, c.result = [c.put(u32(*(r.randrange(0x100000) for _ in range(n)))), r.randrange(n)], ALL


@test('CelFind')
def cel_find(c, r):
    parts, cels = r.randrange(1, 30), r.randrange(1, 30)
    f = s16(r.getrandbits(16), parts) + u32(*(4 * r.randrange(200) for _ in range(parts)))
    f += b''.join(s16(r.getrandbits(16), r.randrange(parts), r.getrandbits(16), r.getrandbits(16)) for _ in range(cels)) + r.randbytes(900)
    c.args, c.result = [c.put(f), r.randrange(cels)], ALL


@test('MemoryCopyFast')
def memory_copy_fast(c, r):
    a = c.room(4096)
    size = r.choice((0, 1, 15, 16, 17, 31, 32, 33, r.randrange(100), r.randrange(1500)))
    b = a + 4 * r.randrange(12) if r.random() < .2 else c.room(4096)
    c.args = r.sample([a, b], 2) + [size]


@test('ProgramStart')
def program_start(c, r):
    c.noted, c.halts = {c.prog.address('InitHeap'): 2, c.prog.address('RunMainMode'): 0}, True
    c.var('stack_size', r.choice((0x8000, 4 * r.randrange(0x4000))))
    c.regs = {31: r.getrandbits(32)}


@test('UnpackPart')
def unpack_part(c, r):
    """A whole file, part by part, as the disc's reader calls it. What the record keeps for the next part between the
    calls is each side's own affair, from the bits on; the places and the count of bytes are compared."""
    size = 18432
    want = r.choice((r.randrange(1, 60), size + r.randrange(-24, 24), r.randrange(size), 2 * size + r.randrange(-24, 24)))
    out, made, share = bytearray(), 0, r.choice((.1, .3, .6)) if want < 20000 else .1
    while len(out) < want:
        bits, piece = 0, bytearray()
        for k in range(8):
            if len(out) + 1 + len(piece) >= want:
                break
            if r.random() > share:
                bits |= 1 << k
                piece.append(r.getrandbits(8))
            else:
                piece += r.randbytes(2)
        bits |= r.getrandbits(8) << k & 255 if len(piece) < 8 and k < 7 else 0
        out += bytes([bits]) + piece
    file = u32(len(out)) + out
    part, to = c.room(size + 8), c.room(0x60000)
    a = c.prog.address('unpack_state')
    c.poke(part, file[:size])
    c.poke(a, u32(part, to, r.getrandbits(32), to, *(r.getrandbits(32) for _ in range(5)), c.prog.theirs['UnpackRun']))
    c.skip, c.result, c.more = [(a + 0x10, a + 0x28)], ALL, len(file) // size + 1

    def again(base, turn, result):
        if not result:
            return False
        ctypes.memset(base + part - RAM, 0, size)
        d = bytes(file[size * turn:size * turn + size])
        ctypes.memmove(base + part - RAM, d, len(d))
        ctypes.memmove(base + a - RAM, u32(part), 4)
        return True
    c.again = again


# ---------------------------------------------------------------- the battle

def off_screen(n):
    def make(c, r):
        def one(edges):
            return r.choice(edges + [e - 1 for e in edges]) if r.random() < .6 else r.randrange(-1024, 1024)
        side = r.random() < .5
        v = [pair(one([0, 320]) if not side else r.choice((-5, 330)) if r.random() < .9 else 100, one([0, 166])) for _ in range(n)]
        away, back = (c.put(u32(0x3C199000, 0x03200008, 0x24020000 + k)) for k in (1, 0))      # lui t9,0x9000; jr t9; li v0,k
        c.regs_a = {**{8 + k: x for k, x in enumerate(v)}, 1: away, 31: back}
        c.args, c.result = v, ALL
    return make


# The original's callers hand the corners over in t0 to t3 and another place to go to in $at; ours are ordinary routines.
TESTS['TriangleIsOffScreen'] = TESTS['ScatteredTriangleIsOffScreen'] = off_screen(3)
TESTS['QuadIsOffScreen'] = TESTS['ScatteredQuadIsOffScreen'] = off_screen(4)


@test('MirrorModelX', 'MirrorModelY', 'MirrorModelZ')
def mirror_model(c, r):
    view(c)
    for k in range(32, 36):
        c.cop[k] = pair(*(r.choice((0, 1, -1, 4096, -4096, r.randrange(-32767, 32768))) for _ in 'ab'))
    c.cop[36] = r.choice((0, 1, -1, 4096, r.randrange(-32768, 32768))) & ALL


@test('ModelMovePage')
def model_move_page(c, r):
    n = 8 * r.randrange(20)
    c.args = [c.put(u32(n) + r.randbytes(n + 8)), r.randrange(-300, 300)]


def battle_model(r, scattered):
    """points and the four lists of faces"""
    n = r.randrange(3, 40)
    size = r.choice((100, 400, 1500))
    b = corners(r, n, size, 0 if scattered else None)       # two halves are added at once, and the last one is empty
    b = u32(len(b)) + b
    at = lambda: 8 * r.randrange(n)
    count = [r.choice((0, r.randrange(8), r.randrange(8))) for _ in range(4)]
    b += s16(count[0], r.getrandbits(16))
    for _ in range(count[0]):
        b += s16(at(), at(), at(), r.getrandbits(16)) + r.randbytes(8)
    b += u32(count[1])
    for _ in range(count[1]):
        b += s16(at(), at(), at(), at()) + r.randbytes(12)
    b += s16(count[2], r.getrandbits(16))
    for _ in range(count[2]):
        b += s16(at(), at(), at(), r.getrandbits(16)) + r.randbytes(12)
    b += u32(count[3])
    for _ in range(count[3]):
        b += s16(at(), at(), at(), at()) + r.randbytes(16)
    return b, sum(count)


def battle_request(c, r, scattered):
    view(c, middle=(160, 83))
    model, faces = battle_model(r, scattered)
    flags = r.getrandbits(11) & r.choice((ALL, ALL, ~7, ~0x20, ~0x27))
    fade = r.choice((0, 128, r.randrange(256), r.randrange(4097)))
    page = r.randrange(0x200)
    b = u32(c.put(model), flags) + s16(r.getrandbits(16), fade, page, r.getrandbits(16))
    if scattered:
        b += u32(c.put(b''.join(corner(r, r.choice((10, 300)), 0) for _ in range(faces + 1))))
    c.args, c.result = [c.put(b), drawn(c), r.choice((12, 12, r.randrange(15))), c.room(4096)], ALL


@test('DrawEffectModel')
def draw_effect_model(c, r):
    battle_request(c, r, False)


@test('DrawScatteredModel')
def draw_scattered_model(c, r):
    battle_request(c, r, True)


@test('DrawEffectSpriteFrame')
def draw_effect_sprite_frame(c, r):
    view(c, middle=(160, 83))
    frames, b = r.randrange(1, 6), b''
    for _ in range(frames):
        n = r.choice((0, 1, 2, r.randrange(6)))
        b += s16(r.getrandbits(16), n)
        for _ in range(n):
            size = r.getrandbits(32) if r.random() < .8 else pair(r.randrange(256), r.randrange(256))
            b += u32(r.getrandbits(10) if r.random() < .9 else r.getrandbits(32), r.getrandbits(32), pair(r.randrange(256), r.randrange(256)), r.getrandbits(32), size)
    a = c.put(u32(r.getrandbits(32), frames) + b)
    k = r.randrange(frames) | (0x8000 if r.random() < .5 else 0)
    c.args, c.result = [c.put(u32(a, r.getrandbits(32)) + s16(k, r.getrandbits(16))), drawn(c), r.choice((12, 12, r.randrange(15))), c.room(1024)], ALL


@test('DrawEffectSprite')
def draw_effect_sprite(c, r):
    view(c, middle=(160, 83))
    picture = r.getrandbits(32) if r.random() < .7 else pair(r.getrandbits(16), pair(0, 0) | r.randrange(3) | r.randrange(3) << 8)
    c.args = [c.put(u32(r.getrandbits(32), picture, r.getrandbits(32), r.getrandbits(32))), drawn(c), r.choice((12, 12, r.randrange(15))), c.room(256)]
    c.result = ALL


# ---------------------------------------------------------------- the models of the field

def part(c, r, few=False):
    """a ModelPart with its points, faces and two sets of packets"""
    n = r.choice((1, 2, 3, 4, 126, 127, r.randrange(3, 60), r.randrange(3, 60)))
    kinds = [r.choice((0, 0, 1, r.randrange(6))) for _ in range(8)]
    sizes = (24, 20, 12, 12, 8, 8, 16, 20)               # of a face of each kind, in the order they lie in
    data = r.randbytes(4) + corners(r, n)
    for k, s in zip(kinds, sizes):
        for _ in range(k):
            data += bytes(r.randrange(n) for _ in range(4)) + r.randbytes(s - 4)
    size = r.choice((2048, 4 * r.randrange(400, 600)))
    return bytes([r.random() < .85, 0, n, 0] + kinds) + s16(*(r.getrandbits(16) for _ in range(5)), size) + u32(c.put(data + bytes(8)), c.room(2 * size + 64))


def model_globals(c, r):
    buffer, orders = {'field': ('model_buffer', 'model_ot'), 'world': ('world_model_ordering', 'model_ot'),
                      'chocobo': ('picture_number', 'model_frame'), 'highway': ('chase_frame_parity', 'model_ot')}[c.prog.seg]
    c.var(buffer, bytes([r.choice((0, 1, 1, 255))]))
    c.var(orders, drawn(c))


@test('ModelPartDraw')
def model_part_draw(c, r):
    view(c)
    model_globals(c, r)
    c.args = [c.put(part(c, r))]


@test('ModelPartLimitTint')
def model_part_limit_tint(c, r):
    """Polygons in the picture and out of it, and a limit that lies among the points."""
    view(c)
    model_globals(c, r)
    p = part(c, r)
    p = p[:14] + s16(4 + 8 * p[2]) + p[16:]                  # where the faces begin
    kinds, size, packets = p[4:12], struct.unpack_from('<H', p, 22)[0], struct.unpack_from('<I', p, 28)[0]
    for a in (packets, packets + size):
        for n, s in zip(kinds, (52, 40, 40, 32, 20, 24, 28, 36)):
            for _ in range(n):
                c.word(a, r.getrandbits(32) if r.random() < .8 else r.getrandbits(8) << 24)
                a += s
    how = r.getrandbits(3)
    middle = c.cop[38 if how & 4 else 39]
    middle -= (middle >> 31) << 32
    c.poke(FAST + 0x200, u32(how) + s16(max(-32768, min(32767, middle + r.randrange(-300, 300))) if r.random() < .9 else r.getrandbits(16)))
    c.args = [c.put(p)] + [r.choice((0, r.randrange(256), r.randrange(-256, 256), r.randrange(-32768, 32768))) for _ in 'rgb']


def model(c, r, bones, parts, effect, data, matrices, parts_at, animations_at, animations=1):
    on = r.random() < .95
    return bytes([on, effect & 255, bones, parts, animations] + [r.getrandbits(8) for _ in 'xyz']) + u32(*(r.randrange(-3000, 3000) for _ in 'xyz')) + bytes(
        [r.getrandbits(8), r.getrandbits(8)]) + s16(r.getrandbits(16), parts_at, animations_at) + u32(data, matrices)


@test('ModelDraw')
def model_draw(c, r):
    view(c)
    model_globals(c, r)
    n, bones = r.choice((0, 1, 2, 3)), r.randrange(1, 12)
    parts = b''
    for _ in range(n):
        p = bytearray(part(c, r))
        p[1] = r.randrange(bones)
        parts += p
    lead = 4 * r.randrange(10)
    m = c.put(b''.join(matrix(r, (r.randrange(-500, 500), r.randrange(-500, 500), r.randrange(100, 5000))) for _ in range(bones)))
    c.args = [c.put(model(c, r, bones, n, r.choice((-1, -1, 0, 1, 5)), c.put(r.randbytes(lead) + parts + bytes(32)), m, lead, 0))]


@test('ModelPose')
def model_pose(c, r):
    view(c)
    bones, frames, rows = r.choice((0, 1, r.randrange(1, 27))), r.randrange(1, 12), r.randrange(1, 12)
    skeleton = b''.join(s16(r.randrange(-300, 300)) + bytes([r.randrange(-1, k) & 255, r.choice((0, 1, 255))]) for k in range(bones))
    tracks = b''
    for _ in range(bones):
        f = r.getrandbits(8)
        angle = [r.randrange(rows) if f >> k & 1 else r.getrandbits(8) for k in range(3)]
        move = [r.randrange(rows) if f >> k & 1 or r.random() < .6 else 255 for k in (4, 5, 6)]
        tracks += bytes([f] + angle + move + [r.getrandbits(8)])
    head = r.randbytes(4) + tracks
    size = rows * frames
    moves_at, places_at = len(head), len(head) + 2 * size
    data = head + s16(*(r.randrange(-500, 500) for _ in range(size + rows)))
    turns_at = len(data)
    data += r.randbytes(size)
    number = r.randrange(3)
    a = s16(frames, r.getrandbits(16), r.getrandbits(16), moves_at, places_at, turns_at) + u32(c.put(data))
    lead = len(skeleton) + 4 * r.randrange(4)
    file = c.put(skeleton.ljust(lead, b'\0') + b''.join(a if k == number else r.randbytes(16) for k in range(3)))
    m = c.put(model(c, r, bones, 1, -1, file, c.room(32 * bones + 32), 0, lead))
    c.word(FAST, r.randrange(4) | (r.getrandbits(30) << 2 if r.random() < .2 else 0))
    wave = [round(4096 * math.sin(k * math.pi / 128)) for k in range(320)]
    c.var('sine_table', s16(*(v for k in range(256) for v in (wave[k], wave[k + 64]))))
    c.args = [m, c.put(matrix(r, (r.randrange(-3000, 3000), r.randrange(-3000, 3000), r.randrange(-100, 9000)))), number, r.randrange(frames)]


# ---------------------------------------------------------------- the triangles of the minigames

@test('CoasterProjectCorners')
def project_corners(c, r):
    view(c)
    c.args = [c.put(corners(r, 9)), c.room(64)]


def request(r, c, entry):
    """a DrawRequest: a model that is a count, its triangles, the packets and the list"""
    view(c, r.choice((3000, 20000)))
    n = r.randrange(1, 9)
    t = b''.join(corners(r, 3) + r.randbytes(12) for _ in range(n))
    return n, u32(c.put(t), c.room(n * 40), entry)


@test('CoasterDrawModelTriangles', 'CoasterDrawShotTriangles', 'DrawChasePlainMeshes', 'DrawChaseFarPlainMeshes')
def drawn_model(c, r):
    n, q = request(r, c, drawn(c))
    c.args, c.result = [c.put(q + u32(c.put(s16(r.getrandbits(16), r.getrandbits(16), n) + r.randbytes(26))))], ALL


@test('CoasterDrawTriangle')
def coaster_draw_triangle(c, r):
    view(c, r.choice((3000, 20000)))
    a = c.put(corners(r, 3) + r.randbytes(12))
    c.args, c.result = [a, c.room(64), drawn(c), a], ALL


@test('CoasterDrawTrackPiece')
def coaster_draw_track_piece(c, r):
    view(c, r.choice((3000, 20000)))
    c.args, c.result = [c.put(corners(r, 10)), c.room(64), drawn(c), c.put(corners(r, 10))], ALL


@test('DrawChaseShadedMeshAtOrder', 'DrawChaseFarTexturedMesh', 'DrawChaseShadedMesh', 'DrawChaseTexturedMesh')
def textured_mesh(c, r):
    view(c, r.choice((3000, 20000)))
    c.args, c.result = [c.put(corners(r, 3) + r.randbytes(16)), c.room(64), drawn(c)], ALL


@test('GiveRoadPacketPicture')
def give_road_packet_picture(c, r):
    z = lambda: r.choice((0x1000, 0x1001, 0xFFF, r.randrange(-100, 0x1400), r.randrange(-100, 0x1400)))
    edges = b''.join(r.randbytes(16) + u32(*(z() for _ in range(4))) for _ in range(3))
    c.args = [c.poke(FAST + 4 * r.randrange(32), edges), c.put(r.randbytes(16)), r.getrandbits(32), c.room(64)]


# ---------------------------------------------------------------- the ground of the world map

@test('BendWorldBlock')
def bend_world_block(c, r):
    view(c, 14000)
    size = r.choice((1000, 4096, 8192))
    c.args = [c.put(b''.join(corner(r, size) for _ in range(122))), r.choice((r.randrange(4000), r.randrange(12000)))]


@test('ProjectWorldBlock')
def project_world_block(c, r):
    view(c, 14000)
    size = r.choice((300, 1000, 8192))
    c.poke(FAST, b''.join(corner(r, size) for _ in range(126)))


@test('DrawWorldTriangles')
def draw_world_triangles(c, r):
    view(c)
    n = r.randrange(1, 12)
    mid = r.random() < .5
    pts = b''
    for _ in range(128):
        x, y = (r.choice((r.randrange(-1024, 1024), r.randrange(-40, 360), 159, 160, 161)), r.choice((r.randrange(-1024, 1024), r.randrange(-40, 280), 159, 160, 161)))
        if mid:
            x, y = r.randrange(100, 220), r.randrange(100, 220)
        pts += s16(x, y, r.choice((r.randrange(0x10000), r.randrange(3000), r.randrange(3000)))) + bytes([0 <= x < 320, 0 <= y < 240])
    c.poke(FAST, pts)
    t = b''.join(bytes(r.randrange(126) for _ in 'abc') + r.randbytes(9) for _ in range(n))
    first = c.put(t + bytes(12))
    normals = c.put(b''.join(corner(r, 4096) for _ in range(128)))
    c.var('world_near_depth', r.choice((0, 1000, r.randrange(3000))))
    c.var('world_fog_start', r.choice((0, 1, r.randrange(3000), r.randrange(0x10000))))
    c.var('worldViewBlocked', r.randrange(2))
    c.var('world_path_triangle', r.choice((0, first + 12 * r.randrange(n), first + 12 * n)))
    c.var('world_ordering_table', drawn(c, 0x1000))
    c.var('world_ground_textures', r.randbytes(4 * 512))
    c.args = [first, first + 12 * n, normals, c.room(40 * n + 40)]


@test('GetTriangleHeight')
def get_triangle_height(c, r):
    """A block is 8192 wide, and so far at most a point and two corners lie from each other."""
    size = r.choice((300, 1000, 4000))
    x, z = r.randrange(8192), r.randrange(8192)
    p = [[max(0, min(8192, x + r.randrange(-size, size))), r.choice((r.randrange(-2000, 6000), 0)), max(0, min(8192, z + r.randrange(-size, size)))] for _ in range(3)]
    if r.random() < .1:
        p[2] = [p[1][0], r.randrange(-2000, 6000), p[1][2]]       # it stands upright
    k = r.sample(range(127), 3)
    c.fast[:] = b''.join(corner(r, 8192) for _ in range(128))
    for q, v in zip(k, p):
        c.poke(FAST + 8 * q, s16(*v, r.getrandbits(16)))
    s = [r.random() for _ in 'abc']
    where = [sum(a * v[q] for a, v in zip(s, p)) / sum(s) for q in (0, 1, 2)] if r.random() < .6 else p[0] if r.random() < .2 else (x, 0, z)
    mark = lambda v: v | r.getrandbits(1) << 7
    c.args = [c.put(bytes([mark(v) for v in k]) + r.randbytes(9)), c.put(s16(where[0], r.getrandbits(16), where[2], r.getrandbits(16))), c.room(4)]
    c.result = ALL
