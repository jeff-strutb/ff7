#!/usr/bin/env python3
"""Map every function of ff7.exe to a source file -> config/tus.csv.

    <python with capstone> tools/tumap.py            # rebuild config/tus.csv
    <python with capstone> tools/tumap.py --check    # rebuild, compare, print the summary
    <python with capstone> tools/tumap.py -v         # also print every object

Needs config/library.csv (tools/crtfence.py).

How the objects are found.  The linker lays the .text of each object file out
whole, 16-byte aligned, and fills up with 0xCC.  /Od code has no alignment inside
an object, so every 0xCC-filled gap before a 16-aligned function start is an
object boundary.  One object in sixteen happens to end on a 16-byte boundary and
leaves no gap; those are found by data, because .data and .bss are laid out in
the same object order: a 16-aligned function start splits a block when, among the
globals only that block uses, everything the first part uses lies below
everything the second part uses, in initialised data and in .bss alike.
--check prints how often that test fires on starts that cannot be boundaries.

How an object gets its file name, strongest first:
  1. a function in it passes a surviving __FILE__ string: that is its name;
  2. a battle effect loads its resource directory by name ('MAGIC/FIRE'): the
     file is battle/<that name>.cpp;
  3. NAMES below: named by hand for what is evidently in the object;
  4. <area>/<area>_NN.cpp, the area coming from the objects around it (AREAS).

The evidence column starts with the rule for that one function:
  path-ref           it pushes the address of a __FILE__ string
  between-path-refs  it lies between two such functions of the same file
  attribution        config/attribution.csv has an exact 1.02 twin with a name or
                     module that agrees with the area (data-ownership tiers are
                     not used: they are wrong on shared code)
  layout             it lies in the object block; the text says what named it
"""
import bisect
import collections
import csv
import io
import os
import re
import struct
import sys

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import crtfence  # noqa: E402

ROOT = crtfence.ROOT
OUT = os.path.join(ROOT, 'config', 'tus.csv')
LIMIT = 120 * 1024

# Area by link order.  Each start is the first object of a run bounded by path-ref objects.
AREAS = [(0x401000, 'main'), (0x41b270, 'battle'), (0x41ce80, 'main'), (0x41f9e0, 'battle'),
         (0x5e89e0, 'coaster'), (0x5f2b60, 'condor'), (0x60b1d0, 'field'), (0x64fde0, 'highway'),
         (0x65e6f0, 'snobo'), (0x65f590, 'lib/graphics'), (0x6a2cb0, 'lib/graphics/sw'),
         (0x6b56a0, 'menu'), (0x718dd0, 'snobo'), (0x736f40, 'lib/sound'), (0x741c40, 'wm'),
         (0x761a00, 'chocobo'), (0x7731e0, 'submarine'), (0x79b210, 'credits')]

# Attribution modules that count as agreeing with an area.
AGREE = {'main': {'menu', 'movie', 'battle'}, 'wm': {'world'}, 'submarine': set(), 'credits': set()}

# Object start -> file, what in the object says so.
NAMES = {
    0x401500: ('main/swirl.cpp', "strings 'Entering FRAME_INITIALIZE SWIRL'"),
    0x402ef0: ('main/disc_change.cpp', "strings 'Please insert Disc %i', FF7DISC1..3, cdcheck.exe"),
    0x404d80: ('main/viewport_type.cpp', 'one registry read; named engine_get_viewport_type in the 1.02 list'),
    0x404e00: ('main/disc_screen.cpp', "loads 'cd/disc_us.lgp', second copy of the disc_change screen code"),
    0x40a420: ('main/registry.cpp', 'registry open/query/delete and the critical-section wrappers'),
    0x414fe0: ('main/debug_stub.cpp', 'three empty functions called from movie and main code'),
    0x4187a0: ('lib/movie/ddstream.cpp', "strings 'Surface (%s: 0x%8.8X) format'; CoCreateInstance; called only by movie.cpp"),
    0x4192d0: ('main/kernel_text.cpp', 'kernel text sections; engine_load_bin_file_sub, kernel_get_text_sub in the 1.02 list'),
    0x419dc0: ('main/bin_archive.cpp', 'walks the headers of the gzip section files that init.cpp loads'),
    0x41a000: ('main/swirl_pool.cpp', 'four-slot object pool used only by swirl.cpp'),
    0x41a120: ('main/pad.cpp', 'timeGetTime over lib/input; every module polls it for buttons'),
    0x41b270: ('battle/battle_loop.cpp', r'enter/loop/quit of the battle module; its __FILE__ is C:\FF7\src\Battle\Battle.cpp'),
    0x41ce80: ('main/lzss.cpp', 'LZSS unpacker (12-bit offset, 4-bit length+3); called by smcdfile and wmfile'),
    0x41d000: ('main/text_unpack.cpp', 'expands 0xF9 back references in kernel text'),
    0x41d270: ('main/inflate.cpp', 'gzip header check 0x1f and inflate; called by bin_archive'),
    0x41f9e0: ('battle/battle.cpp', 'actor script interpreter 0x41FB14 and its helpers; repo name'),
    0x429a30: ('battle/battle_draw.cpp', 'battle model and effect drawing over b3ddata.cpp and psx.cpp'),
    0x433480: ('battle/enemy_killed.cpp', 'battle_enemy_killed_sub in the 1.02 list'),
    0x5b9aa0: ('battle/battle_status_effect.cpp', 'battle_handle_status_effect_anim, display_battle_damage, battle_handle_player_mark in the 1.02 list'),
    0x5be400: ('battle/effect_smoke.cpp', 'battle_smoke_move_handler in the 1.02 list'),
    0x5be960: ('battle/effect_common.cpp', 'helpers called by nearly every effect file'),
    0x5bfa10: ('battle/effect_aura.cpp', "limit, enemy-skill and summon aura effects; resource 'MAGIC/LIMIT'"),
    0x5c0c10: ('battle/battle_camera.cpp', 'update_battle_camera_sub, run_summon_animations in the 1.02 list'),
    0x5c8af0: ('battle/battle_rand.cpp', 'table-driven random number generator of the battle engine'),
    0x5cace0: ('battle/party.cpp', '78 party and item helpers called by the menus'),
    0x5d5690: ('battle/escape_magic.cpp', 'battle_escape_magic_init_data, battle_escape_magic_loop in the 1.02 list'),
    0x5e89e0: ('coaster/coaster.cpp', 'module entry, loop and exit called by main.cpp'),
    0x5e90c0: ('coaster/coaster_data.cpp', "loads coaster.lgp, xbin.bin, xbinadr.bin"),
    0x5ef440: ('coaster/coaster_draw.cpp', "loads score.tim, sight.tim, beam1.tim; submits sprites"),
    0x60b1d0: ('field/encounter.cpp', 'field_evaluate_encounter_rate in the 1.02 list'),
    0x60b940: ('field/event_init.cpp', "string 'Init Event!'; field_init_event in the 1.02 list"),
    0x60f6c0: ('field/opcode.cpp', 'the field script opcodes (field_opcode_* in the 1.02 list)'),
    0x6308b0: ('field/message.cpp', 'field_text_box_window_* and the message opcode loop in the 1.02 list'),
    0x638420: ('field/model_draw.cpp', 'field_animate_3d_models, field_draw_everything_sub in the 1.02 list'),
    0x63aa10: ('field/fade.cpp', 'field_fade_screen_sub in the 1.02 list'),
    0x63ba80: ('field/field_loop.cpp', "strings 'Event completes -- ...'; field_loop_sub in the 1.02 list"),
    0x644730: ('field/quad.cpp', 'field_draw_gray_quads in the 1.02 list'),
    0x649240: ('field/key.cpp', 'GetAsyncKeyState and GetKeyState'),
    0x649620: ('field/blink.cpp', 'field_blink_3d_model in the 1.02 list'),
    0x6498b0: ('field/vector.cpp', 'fixed and float vector helpers; sqrt'),
    0x649b40: ('field/kawai.cpp', 'field_apply_kawai_op in the 1.02 list'),
    0x64ab60: ('field/kawai_model.cpp', 'model lighting and part lookup called by the kawai ops'),
    0x64fde0: ('highway/highway.cpp', 'module entry and exit called by main.cpp'),
    0x64ff90: ('highway/highway_loop.cpp', "highway_loop_sub in the 1.02 list; loads high-us.lgp"),
    0x65e730: ('snobo/debug_print.cpp', 'vsprintf wrappers shared by highway and snobo'),
    0x65e820: ('snobo/trig.cpp', 'fixed-point sine and cosine shared by highway and snobo'),
    0x65fe40: ('lib/clock/clock.cpp', 'rdtsc and timeGetTime counters'),
    0x666570: ('lib/graphics/dll_driver.cpp', "LoadLibrary and GetProcAddress of 'new_dll_graphics_driver'"),
    0x66be40: ('lib/graphics/matrix.cpp', 'float matrix and vector arithmetic'),
    0x67e2f0: ('lib/graphics/dx_caps.cpp', "prints DirectDraw surface caps ('OFFSCREENPLAIN', 'PRIMARYSURFACE')"),
    0x699d60: ('lib/config/config.cpp', 'token.cpp parser that cd_app, ad_app and ch_app run on APP.CFG'),
    0x69a290: ('lib/mem/fill.cpp', 'inline-assembler memory fills (rep stos)'),
    0x6a2cb0: ('lib/graphics/sw/sw_driver.cpp', 'fills the driver table with sw functions; called once by directx.cpp'),
    0x6a2f40: ('lib/graphics/dx_driver.cpp', 'fills the driver table with Direct3D functions; called once by directx.cpp'),
    0x6a3200: ('lib/graphics/line_clip.cpp', 'line clipping with imul/idiv; called by dx_caps and sw'),
    0x6a8020: ('lib/graphics/sw/sw_offset.cpp', "writes 'c:/lib/h/graphics/sw/offset.hpp'"),
    0x6b56a0: ('menu/menu_driver.cpp', "main_menu_draw_everything_maybe in the 1.02 list; text 'Do you want to quit'"),
    0x6b7120: ('menu/menu_graphics.cpp', 'loads the usfont_* and btl_win_* textures'),
    0x6b8120: ('menu/configmenu.cpp', "text 'Window color', 'Magic order', 'Set Sound & Music Volume'"),
    0x6bab30: ('menu/menu.cpp', "strings 'START OF MENU SYSTEM!!!'; ff7input.cfg"),
    0x6c3de0: ('menu/menu_text.cpp', 'ASCII to game text conversion (each byte minus 0x20)'),
    0x6c5780: ('menu/btlmenu/btlmenu.cpp', 'battle_menu_* in the 1.02 list'),
    0x6d2ad0: ('menu/btlmenu/btlslot.cpp', "battle_display_base_menu, display_tifa_slots_handler; text 'Slot start!'"),
    0x6dbb40: ('menu/btlmenu/target.cpp', 'battle_update_targeting_info in the 1.02 list'),
    0x6dcdf0: ('menu/font.cpp', 'text and text-box drawing used by every menu and the field'),
    0x6eaef0: ('menu/menu_input.cpp', 'menu_input_check in the 1.02 list'),
    0x6eb650: ('menu/menu_draw.cpp', 'window, sprite and number drawing used by every menu'),
    0x6f4ce0: ('menu/savemenu.cpp', "text 'Save', 'Select a save data file.'"),
    0x6f6250: ('menu/phsmenu.cpp', "text 'Split your allies into two'"),
    0x6f8260: ('menu/limitmenu.cpp', "text 'Set BREAK LEVEL.'"),
    0x6f9920: ('menu/statusmenu.cpp', "text 'Halve', 'Invalid', 'Absorb', 'Limit level:'"),
    0x6fbe40: ('menu/equipmenu.cpp', "text 'Wpn.', 'Slot', 'Growth'"),
    0x6fe830: ('menu/materiamenu.cpp', "text 'Ability list', 'Equip effect', 'Arrange'"),
    0x706e10: ('menu/magicmenu.cpp', "text 'Summon', 'Enemy-Skill', 'Not enough MP.'"),
    0x70a800: ('menu/itemmenu.cpp', "text 'OK! Got it!', 'nothing to do with me': using an item; by text only"),
    0x70e8d0: ('menu/namemenu.cpp', "text 'Cloud', 'Space': the name entry screen"),
    0x70fee0: ('menu/shopmenu.cpp', "text 'Owned', 'Equipped', 'How many'"),
    0x718dd0: ('snobo/snobo.cpp', 'module entry and exit called by main.cpp'),
    0x719020: ('snobo/snobo_loop.cpp', 'snowboard_loop_sub in the 1.02 list; loads snowboard-us.lgp'),
    0x722c50: ('snobo/snobo_draw.cpp', 'snowboard_draw_sky_and_mountains in the 1.02 list; loads the .tim files'),
    0x73fb00: ('lib/sound/sound_thread.cpp', "strings 'SOUND THREAD START'"),
    0x7400a0: ('lib/sound/mm_error.cpp', 'multimedia error code to text'),
    0x740d50: ('lib/sound/ds_error.cpp', 'DirectSound error code to text'),
    0x741a80: ('lib/sound/creative/sf_error.cpp', "SoundFont error text ('Unknown Contention Error')"),
    0x741c40: ('wm/world.cpp', "strings 'START OF WORLD MAP!!!'; world_loop in the 1.02 list"),
    0x742b60: ('wm/wm_main.cpp', "loads wm.ta, field.tbl, enc_w.bin; the module's shared state"),
    0x746180: ('wm/wm_block.cpp', 'world_init_load_wm_bot_block in the 1.02 list'),
    0x749a20: ('wm/wm_sky.cpp', 'world_compute_skybox_data, world_draw_fade_quad in the 1.02 list'),
    0x750e30: ('wm/wm_model.cpp', 'world_draw_snake_texture and model drawing in the 1.02 list'),
    0x755000: ('wm/message_op.cpp', 'world_opcode_message_sub, world_opcode_ask_sub in the 1.02 list'),
    0x755240: ('wm/bg_mesh.cpp', 'world_culling_bg_meshes, world_submit_draw_bg_meshes in the 1.02 list'),
    0x757160: ('wm/entity.cpp', 'the current-entity functions in the 1.02 list'),
    0x763fa0: ('chocobo/ch_input.cpp', 'polls pad.cpp; called by ch_app and ch_init'),
    0x7643a0: ('chocobo/ch_sound.cpp', 'picks a table by mode and walks it through sound.cpp'),
    0x7684f0: ('chocobo/ch_race.cpp', 'chocobo_populate_race_data in the 1.02 list'),
    0x76c520: ('chocobo/ch_text.cpp', 'chocobo_draw_text in the 1.02 list'),
    0x76fe40: ('chocobo/ch_draw.cpp', 'chocobo_submit_draw_water_quad in the 1.02 list'),
    0x7731e0: ('submarine/submarine.cpp', 'the minigame main called by main.cpp; no path string survives'),
    0x785650: ('submarine/sub_draw.cpp', 'sprite set-up and submission for the submarine game'),
    0x7992c0: ('submarine/sub_sprite.cpp', 'one sprite routine, called 78 times by sub_draw'),
    0x79b210: ('credits/credits.cpp', "strings 'START OF CREDITS!!!'"),
    0x79e300: ('credits/credits_quad.cpp', 'the quads that credfile.cpp sets up'),
    0x7a0900: ('credits/credits_font.cpp', 'text drawing called by credits.cpp'),
}

RESOURCE = re.compile(rb'(?i)(?:weapon|special|magic|limit[23]?|item|summon|blue|effect)/[a-z0-9_]+')


def path_to_file(p):
    q = p.replace('\\', '/').lower()
    for a, b in (('c:/ff7/field/src/', 'field/'), ('c:/ff7/src/', ''), ('c:/ff7/', ''), ('c:/lib/src/', 'lib/')):
        if q.startswith(a):
            return b + q[len(a):]
    return None


def data_refs(exe, funcs):
    """{function: [absolute address operands]} from a disassembly of the function bodies."""
    md, rx, out = Cs(CS_ARCH_X86, CS_MODE_32), re.compile(r'0x([0-9a-f]{6,8})\b'), {}
    lo, hi = exe.tva, exe.secs[-1][1]
    for a, s, _ in funcs:
        r = []
        for _, _, _, op in md.disasm_lite(exe.at(a, s), a):
            if '0x' in op:
                r += [v for v in (int(h, 16) for h in rx.findall(op)) if lo <= v < hi]
        out[a] = r
    return out


def chain(points):
    """Longest increasing subsequence of [(index, value)]."""
    tails, keys, prev = [], [], {}
    for i, v in points:
        k = bisect.bisect_left(keys, v)
        prev[i] = tails[k - 1] if k else None
        if k == len(keys):
            keys.append(v)
            tails.append(i)
        else:
            keys[k], tails[k] = v, i
    out, i = [], tails[-1] if tails else None
    while i is not None:
        out.append(i)
        i = prev[i]
    return out[::-1]


# functions whose end config/ghidra_functions.csv puts too early, and the bytes it leaves out
CUT_SHORT = {0x52C215: 98, 0x52CF80: 98, 0x59DAD1: 491, 0x6B1DE4: 4}
# functions it does not list: each lies behind the jump table of the one before it
MISSED = [(0x52C92C, 378, 'func_0052C92C'), (0x52D697, 378, 'func_0052D697')]


class Map:
    def __init__(self):
        self.exe = exe = crtfence.Exe()
        self.funcs = sorted(crtfence.load_functions() + MISSED)
        self.vas = [f[0] for f in self.funcs]
        self.size = {f[0]: f[1] for f in self.funcs}
        for va, more in CUT_SHORT.items():
            self.size[va] += more
        with open(crtfence.OUT) as f:
            self.lib = {int(r['va'], 16): r for r in csv.DictReader(f)}
        with open(os.path.join(ROOT, 'config', 'attribution.csv')) as f:
            self.att = {int(r['va'], 16): r for r in csv.DictReader(f) if r['confidence'].startswith('twin')}
        self.refs = data_refs(exe, self.funcs)
        self.paths = {a: path_to_file(p) for a, p in crtfence.path_addresses(exe).items()}
        self.text_end = exe.tva + exe.tsize
        self.dlo, self.dhi = exe.secs[2][1], exe.secs[2][1] + exe.secs[2][4]
        self.pathfn = {}
        for f in self.vas:
            p = {self.paths[v] for v in self.refs[f] if self.paths.get(v)}
            assert len(p) <= 1, (hex(f), p)
            if p:
                self.pathfn[f] = p.pop()
        self.resfn = {f: [r for r in dict.fromkeys(self.resource(v) for v in self.refs[f]) if r] for f in self.vas}
        self.funclets = self.find_funclets()
        self.blocks()

    def resource(self, v):
        if self.dlo < v < self.dhi:
            o = self.exe.off(v)
            z = self.exe.d[o:o + 40].split(b'\0')[0]
            if self.exe.d[o - 1] == 0 and RESOURCE.fullmatch(z):
                return z.decode().lower()

    def find_funclets(self):
        """EH cleanup funclets sit in .text$x at the end; the function that pushes their handler owns them."""
        first = max(a for a in self.lib) + 1
        tail = [f for f in self.vas if f >= first]
        if not tail:
            return {}
        owner = {}
        for f in self.vas:
            if f < first:
                for v in self.refs[f]:
                    if v >= tail[0]:
                        owner[v] = f
        hs = sorted(owner)
        return {f: owner[hs[bisect.bisect_right(hs, f)]] for f in tail}

    def span(self, lo, hi):
        return self.vas[bisect.bisect_left(self.vas, lo):bisect.bisect_left(self.vas, hi)]

    # --- objects -------------------------------------------------------------------

    def blocks(self):
        starts = set(crtfence.object_blocks(self.exe, self.funcs))
        # a library run and game code are never one object
        for a, b in zip(self.vas, self.vas[1:]):
            if (a in self.lib) != (b in self.lib):
                starts.add(b)
        self.padded = len(starts)
        starts = sorted(s for s in starts if s not in self.lib and s not in self.funclets)
        ends = sorted(starts + [a for a, b in zip(self.vas[1:], self.vas) if a in self.lib and b not in self.lib]
                      + [min(self.funclets, default=self.text_end)])
        objs = [(s, ends[bisect.bisect_right(ends, s)]) for s in starts]
        which = {f: i for i, (lo, hi) in enumerate(objs) for f in self.span(lo, hi)}
        users = collections.defaultdict(set)
        for f in self.vas:
            for v in self.refs[f]:
                if v >= self.dlo:
                    users[v].add(which.get(f, -1))
        private = {}
        for init in (True, False):
            per = collections.defaultdict(list)
            for v, u in users.items():
                if len(u) == 1 and (v < self.dhi) == init:
                    per[next(iter(u))].append(v)
            med = [(i, sorted(per[i])[len(per[i]) // 2]) for i in sorted(per) if i >= 0]
            keep = chain(med)
            med = dict(med)
            for n, i in enumerate(keep):
                lo = med[keep[n - 1]] if n else 0
                hi = med[keep[n + 1]] if n + 1 < len(keep) else 1 << 32
                private[init, i] = {v for v in per[i] if lo < v < hi}

        def test(fs, k, i):
            """Both data sections separate cleanly at fs[k], with two or more globals on each
            side (one is enough when the two sides load different resources)."""
            r1 = {r for f in fs[:k] for r in self.resfn[f]}
            r2 = {r for f in fs[k:] for r in self.resfn[f]}
            need = 1 if r1 and r2 and not r1 & r2 else 2
            for init in (True, False):
                mine = private.get((init, i), set())
                a = {v for f in fs[:k] for v in self.refs[f] if v in mine}
                b = {v for f in fs[k:] for v in self.refs[f] if v in mine}
                if len(a) < need or len(b) < need or max(a) >= min(b):
                    return False
            return True

        self.cal = [0, 0, 0, 0]
        out = []
        for i, (lo, hi) in enumerate(objs):
            fs = self.span(lo, hi)
            cuts = {}
            for k in range(1, len(fs)):
                hit = test(fs, k, i)
                same = {self.pathfn.get(f) for f in fs[:k]} & {self.pathfn.get(f) for f in fs[k:]} - {None}
                hit = hit and not same
                al = fs[k] % 16 == 0
                self.cal[2 * al] += 1
                self.cal[2 * al + 1] += hit
                if al and hit:
                    cuts[fs[k]] = 'data split'
            named = [(f, self.pathfn[f]) for f in fs if f in self.pathfn]
            for (a, p), (b, q) in zip(named, named[1:]):
                if p != q and not any(a < c <= b for c in cuts):
                    cuts[max(f for f in fs if a < f <= b and f % 16 == 0)] = 'path change'
            edge = [lo] + sorted(cuts) + [hi]
            for s, e in zip(edge, edge[1:]):
                out.append((s, e, cuts.get(s, '0xCC fill')))
        self.objs = out

    # --- names ---------------------------------------------------------------------

    def name(self):
        self.info, used, number = [], collections.Counter(), collections.Counter()
        for lo, hi, how in self.objs:
            fs = self.span(lo, hi)
            area = AREAS[bisect.bisect_right([a for a, _ in AREAS], lo) - 1][1]
            paths = {self.pathfn[f] for f in fs if f in self.pathfn}
            assert len(paths) <= 1, (hex(lo), paths)
            res = [r for f in fs for r in self.resfn[f]]
            if lo in NAMES:
                file, why = NAMES[lo]
                kind = 'hand'
            elif paths:
                file, why, kind = paths.pop(), '', 'path'
            elif res:
                file, kind = 'battle/%s.cpp' % res[0], 'resource'
                why = "loads resource '%s'" % "', '".join(dict.fromkeys(res))
            else:
                number[area] += 1
                file, kind = '%s/%s_%02d.cpp' % (area, area.split('/')[-1], number[area]), 'numbered'
                why = 'area only, from the objects on both sides'
            used[file] += 1
            if used[file] > 1:
                file = '%s_%d.cpp' % (file[:-4], used[file])
            if how == 'data split':
                why += '; start found by the .data/.bss order'
            self.info.append((lo, hi, area, kind, file, why))
        return self.info

    def rows(self):
        out = {}
        for lo, hi, area, kind, file, why in self.name():
            fs = self.span(lo, hi)
            named = [f for f in fs if f in self.pathfn]
            top = area.split('/')[0]
            ok = AGREE.get(top, {top})
            for f in fs:
                a = self.att.get(f)
                if f in self.pathfn:
                    ev = 'path-ref; %s' % self.pathfn[f] + ('' if kind == 'path' else '; ' + why)
                elif kind == 'path' and named[0] < f < named[-1]:
                    ev = 'between-path-refs; 0x%x and 0x%x' % (
                        max(n for n in named if n < f), min(n for n in named if n > f))
                elif a and a['module'] in ok:
                    ev = 'attribution; 1.02 twin %s, module %s; object 0x%x-0x%x' % (
                        a['ffnx_name'] or 'unnamed', a['module'], lo, hi)
                    if kind != 'path':
                        ev += '; ' + why
                elif kind == 'path':
                    ev = 'layout; object 0x%x-0x%x of path-ref 0x%x' % (lo, hi, min(named, key=lambda n: abs(n - f)))
                else:
                    ev = 'layout; object 0x%x-0x%x; %s' % (lo, hi, why)
                out[f] = ('game', file, ev)
        for f, r in self.lib.items():
            m = re.search(r'\b(\w+\.obj)\b', r['evidence'])
            out[f] = ('library', r['library'] + ('/' + m.group(1) if m else ''), 'library; ' + r['evidence'].split(';')[0])
        for f, o in self.funclets.items():
            out[f] = ('game', out[o][1], 'layout; exception cleanup funclet of 0x%x, placed by the linker at the end of .text' % o)
        return out

    def verify(self, rows):
        assert sorted(rows) == self.vas, 'every function exactly once'
        order, last = [], None
        size = collections.Counter()
        for f in self.vas:
            cls, file, _ = rows[f]
            if cls == 'game' and f not in self.funclets:
                size[file] += self.size[f]
                if file != last:
                    order.append(file)
                last = file
            elif cls != 'game':
                last = None
        dup = [f for f, n in collections.Counter(order).items() if n > 1]
        assert not dup, 'files not contiguous: %s' % dup
        assert max(size.values()) <= LIMIT, size.most_common(1)
        assert set(NAMES) <= {lo for lo, *_ in self.objs}, [hex(n) for n in set(NAMES) - {o[0] for o in self.objs}]
        for va, want in ((0x41FB14, 'battle/battle.cpp'), (0x623C98, 'field/ad_data.cpp')):
            assert rows[va][1] == want, (hex(va), rows[va])
        for f, p in self.pathfn.items():
            assert rows[f][1] == p or self.object_of(f) == 0x41b270, (hex(f), p, rows[f])
        return size

    def object_of(self, f):
        return self.objs[bisect.bisect_right([o[0] for o in self.objs], f) - 1][0]


def main():
    m = Map()
    rows = m.rows()
    m.verify(rows)
    s = io.StringIO()
    w = csv.writer(s, lineterminator='\n')
    w.writerow(['va', 'size', 'class', 'file', 'evidence'])
    for f in m.vas:
        w.writerow(['0x%08x' % f, m.size[f]] + list(rows[f]))
    if '--check' in sys.argv:
        with open(OUT) as f:
            same = f.read() == s.getvalue()
        print('config/tus.csv is %s' % ('current' if same else 'STALE'))
        if not same:
            sys.exit(1)
    else:
        with open(OUT, 'w') as f:
            f.write(s.getvalue())
    if '-v' in sys.argv:
        for lo, hi, area, kind, file, why in m.info:
            print('0x%x-0x%x %4d %6d %-9s %s  [%s]' % (lo, hi, len(m.span(lo, hi)), hi - lo, kind, file, why))
    summary = collections.OrderedDict()
    for title, key in (('class', lambda f: rows[f][0]),
                       ('rule', lambda f: rows[f][2].split(';')[0]),
                       ('area', lambda f: re.sub(r'/[^/]*$', '', rows[f][1]) if rows[f][0] == 'game' else '(library)')):
        n, b, fl = collections.Counter(), collections.Counter(), collections.defaultdict(set)
        for f in m.vas:
            k = key(f)
            n[k] += 1
            b[k] += m.size[f]
            fl[k].add(rows[f][1])
        print('\n%-22s %9s %9s %5s' % (title, 'functions', 'bytes', 'files'))
        for k in sorted(n):
            print('%-22s %9d %9d %5d' % (k, n[k], b[k], len(fl[k])))
    kinds, kb, kf = collections.Counter(), collections.Counter(), collections.Counter()
    for lo, hi, area, kind, file, why in m.info:
        kinds[kind] += 1
        kf[kind] += len(m.span(lo, hi))
        kb[kind] += sum(m.size[f] for f in m.span(lo, hi))
    print('\n%-22s %9s %9s %5s' % ('file named by', 'functions', 'bytes', 'files'))
    for k in ('path', 'resource', 'hand', 'numbered'):
        print('%-22s %9d %9d %5d' % (k, kf[k], kb[k], kinds[k]))
    print('\n%d objects end in fill or at a library run; the data test added %d and path changes %d' % (
        len(m.objs) - sum(o[2] != '0xCC fill' for o in m.objs), sum(o[2] == 'data split' for o in m.objs),
        sum(o[2] == 'path change' for o in m.objs)))
    print('data test: fires on %d of %d unaligned starts (all false), %d of %d aligned ones' % (
        m.cal[1], m.cal[0], m.cal[3], m.cal[2]))


if __name__ == '__main__':
    main()
