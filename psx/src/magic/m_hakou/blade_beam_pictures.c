/* Everything Blade Beam draws: the flying beam with its waves and shreds, and the burst on the first target. */
#include "blade_beam.h"

#define ABS(x) ((x) < 0 ? -(x) : (x))
#define setRGB0(p, red, green, blue) (p)->r0 = (red), (p)->g0 = (green), (p)->b0 = (blue)
#define setRGB1(p, red, green, blue) (p)->r1 = (red), (p)->g1 = (green), (p)->b1 = (blue)

extern void SetLineG2(LINE_G2 *line);

/* The macros of this library version bring each address into $12, $13 or $14 on its own, and each word of assembly is a statement of its
 * own. They keep $15 for themselves too. */
#define GTE(word) __asm__ volatile(word : : : "$12", "$13", "$14", "$15", "memory")
#define gte_Address12(r) __asm__ volatile("move $12,%0" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_Address13(r) __asm__ volatile("move $13,%0" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_Address14(r) __asm__ volatile("move $14,%0" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_RotAverage3(a, b, c, sa, sb, sc, cue, flag, depth) \
    gte_Address12(a); gte_Address13(b); gte_Address14(c); \
    GTE("lwc2 $0,0($12)"); GTE("lwc2 $1,4($12)"); GTE("lwc2 $2,0($13)"); \
    GTE("lwc2 $3,4($13)"); GTE("lwc2 $4,0($14)"); GTE("lwc2 $5,4($14)"); \
    GTE("nop"); GTE("nop"); GTE("cop2 0x0280030"); \
    gte_Address12(sa); gte_Address13(sb); gte_Address14(sc); \
    GTE("swc2 $12,0($12)"); GTE("swc2 $13,0($13)"); GTE("swc2 $14,0($14)"); \
    gte_Address12(cue); GTE("swc2 $8,0($12)"); \
    gte_Address12(flag); GTE("cfc2 $13,$31"); GTE("nop"); GTE("sw $13,0($12)"); \
    GTE("nop"); GTE("nop"); GTE("cop2 0x158002D"); \
    gte_Address12(depth); GTE("swc2 $7,0($12)")

/*
 * @routine m_hakou 801B0060 DrawBladeBeamWave
 * WHAT IT DOES: Draws the wave a beam leaves on the ground, twice, once on each side of its path.
 * HOW: The way to the side comes from the direction of the flight, scaled down. The sprite is turned by an eighth of a circle one way, moved
 *      to one side and drawn, then the same the other way. The frame number goes up by 2, each picture shows once, and the task ends at 10.
 *      The matrices stand in the fast RAM.
 * Entry: nothing; the running effect task holds place, flight and size. Exit: the packet pointer moves on.
 */
void DrawBladeBeamWave(void)
{
    SVECTOR turnLeft = { 0, 0, 512 };
    SVECTOR turnRight = { 0, 0, -512 };
    BeamTask *task;
    MATRIX *direction;
    MATRIX *wave;
    VECTOR *scale;
    SVECTOR *side;

    task = (BeamTask *)&effect_tasks[current_effect_task];
    direction = (MATRIX *)0x1F800000;
    wave = (MATRIX *)0x1F800020;
    scale = (VECTOR *)0x1F800070;
    side = (SVECTOR *)0x1F800080;
    scale->vx = scale->vy = scale->vz = task->size;
    BuildDirectionMatrix(&task->step, direction);
    side->vx = direction->m[2][0] >> 6;
    side->vy = 0;
    side->vz = direction->m[2][2] >> 6;
    RotMatrixYXZ(&turnLeft, wave);
    MulMatrix2(direction, wave);
    wave->t[0] = task->place.vx + side->vz;
    wave->t[1] = task->place.vy;
    wave->t[2] = task->place.vz + side->vx;
    CompMatrix(&battle_camera_matrix, wave, wave);
    OrthonormalizeFromSecondColumn(wave);
    ScaleMatrix(wave, scale);
    SetRotMatrix(wave);
    SetTransMatrix(wave);
    blade_beam_wave_request.frame = task->frame / 2;
    blade_beam_packet_pointer = DrawEffectSpriteFrame(&blade_beam_wave_request, battle_frame->depths, 12, blade_beam_packet_pointer);
    RotMatrixYXZ(&turnRight, wave);
    MulMatrix2(direction, wave);
    wave->t[0] = task->place.vx - side->vz;
    wave->t[1] = task->place.vy;
    wave->t[2] = task->place.vz - side->vx;
    CompMatrix(&battle_camera_matrix, wave, wave);
    OrthonormalizeFromSecondColumn(wave);
    ScaleMatrix(wave, scale);
    SetRotMatrix(wave);
    SetTransMatrix(wave);
    blade_beam_packet_pointer = DrawEffectSpriteFrame(&blade_beam_wave_request, battle_frame->depths, 12, blade_beam_packet_pointer);
    if (!battle_paused) {
        task->frame += 2;
        if (task->frame >= 10) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hakou 801B0378 DrawBladeBeamShred
 * WHAT IT DOES: Draws a shred of light that stays behind the first beam.
 * HOW: It lies like the beam, turned by a fixed angle, and shows one of three pictures for 5 frames at most.
 * Entry: nothing; the running draw task holds place, direction and picture. Exit: the packet pointer moves on.
 */
void DrawBladeBeamShred(void)
{
    BeamTask *task;
    MATRIX *shred;

    task = RUNNING_BEAM_TASK;
    shred = (MATRIX *)0x1F800000;
    RotMatrixYXZ(&blade_beam_shred_turn, shred);
    MulMatrix2(task->direction, shred);
    shred->t[0] = task->place.vx;
    shred->t[1] = task->place.vy;
    shred->t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, shred, shred);
    SetRotMatrix(shred);
    SetTransMatrix(shred);
    blade_beam_shred_request.frame = task->state;
    blade_beam_packet_pointer = DrawEffectSpriteFrame(&blade_beam_shred_request, battle_frame->depths, 12, blade_beam_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 5) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hakou 801B0488 DrawBladeBeam
 * WHAT IT DOES: Draws a flying beam, moves it on and leaves waves and shreds of light behind it.
 * HOW: The beam flies for 8 frames, half faded. The first beam ends there; a smaller one fades further for 4 frames. Each frame starts two
 *      waves on the ground, the second one half a step further back, and from frame 1 on, for the first beam, six shreds at random places
 *      of the last step. The further a shred is from the middle, the further its time has run already.
 * Entry: nothing; the running draw task holds place, step and direction. Exit: the packet pointer moves on.
 */
void DrawBladeBeam(void)
{
    SVECTOR unused;
    BeamTask *task;
    BeamTask *piece;
    MATRIX *screen;
    s32 frame;
    s32 fade;
    s32 part;
    s32 height;
    s32 i;

    task = RUNNING_BEAM_TASK;
    screen = (MATRIX *)0x1F800000;
    frame = task->frame;
    if (frame < 8) {
        fade = 0;
    } else {
        frame -= 8;
        if (frame < 4) {
            if (blade_beam_is_first >= 1) {
                task->state = -1;
                return;
            }
            fade = frame * 0x400;
        } else {
            task->state = -1;
            return;
        }
    }
    task->direction->t[0] = task->place.vx;
    task->direction->t[1] = task->place.vy;
    task->direction->t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, task->direction, screen);
    SetRotMatrix(screen);
    SetTransMatrix(screen);
    SetFarColor(0, 0, 0);
    blade_beam_request.fade = fade / 2 + 0x800;
    blade_beam_packet_pointer = DrawEffectModel(&blade_beam_request, battle_frame->depths, 12, blade_beam_packet_pointer);
    if (!battle_paused) {
        for (i = 0; i < 2; i++) {
            piece = (BeamTask *)&effect_tasks[StartEffectTask(DrawBladeBeamWave)];
            piece->frame = i;
            piece->place.vx = task->place.vx - task->step.vx * i / 2;
            piece->place.vy = 0;
            piece->place.vz = task->place.vz - task->step.vz * i / 2;
            piece->step.vx = -task->step.vx;
            piece->step.vy = 0;
            piece->step.vz = -task->step.vz;
            piece->size = rand() % 0x800 + 0x1000;
        }
        if (task->frame > 0 && blade_beam_is_first >= 1) {
            for (i = 0; i < 6; i++) {
                piece = START_BEAM_TASK(DrawBladeBeamShred);
                piece->state = rand() % 3;
                part = rand() & 0xFFF;
                piece->place.vx = task->place.vx - (task->step.vx * part >> 12);
                piece->place.vz = task->place.vz - (task->step.vz * part >> 12);
                height = rand() % 600 - 300;
                piece->place.vy = task->place.vy + height;
                piece->frame = ABS(height) / 60;
                piece->direction = task->direction;
            }
        }
        task->frame++;
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
    }
}

/*
 * @routine m_hakou 801B0820 DrawBladeBeamSpark
 * WHAT IT DOES: Draws one of the short lines of the burst and moves it on.
 * HOW: The line goes from the present place back along its flight, by as many steps as it is old but no more than 3, and gets black towards
 *      its end. A line with an end too far out is left out. At an age of 10 it is marked as done.
 * Entry: the line, its colour; the camera is set. Exit: the packet pointer moves on.
 */
void DrawBladeBeamSpark(BurstPiece *line, CVECTOR *colour)
{
    LINE_G2 *packet;
    SVECTOR *tail;
    s32 cue;
    s32 flag;
    s32 depth;
    s32 steps;
    s32 i;

    packet = blade_beam_packet_pointer;
    tail = (SVECTOR *)0x1F800000;
    tail->vx = line->place.vx;
    tail->vy = line->place.vy;
    tail->vz = line->place.vz;
    steps = line->size;
    if (steps > 3) {
        steps = 3;
    }
    for (i = 0; i < steps; i++) {
        tail->vx -= line->step.vx;
        tail->vy -= line->step.vy;
        tail->vz -= line->step.vz;
    }
    gte_RotAverage3(&line->place, tail, tail, &packet->x0, &packet->x1, &packet->x1, &cue, &flag, &depth);
    if (!(flag & TOO_FAR_OUT)) {
        SetLineG2(packet);
        setSemiTrans(packet, 1);
        setRGB0(packet, colour->r, colour->g, colour->b);
        setRGB1(packet, 0, 0, 0);
        AddPrim(&battle_frame->depths[depth >> 2], packet);
        blade_beam_packet_pointer = packet + 1;
    }
    if (!battle_paused) {
        line->size++;
        if (line->size >= 10) {
            line->state = -1;
        } else {
            line->place.vx += line->step.vx;
            line->place.vy += line->step.vy;
            line->place.vz += line->step.vz;
        }
    }
}

/*
 * @routine m_hakou 801B0A70 DrawBladeBeamSparks
 * WHAT IT DOES: Draws the 100 short lines that burst from the first target when the beam splits.
 * HOW: Their light falls from 255 to 0 in 10 frames, then the task ends.
 * Entry: nothing; the running draw task counts the frames. Exit: the packet pointer moves on.
 */
void DrawBladeBeamSparks(void)
{
    CVECTOR colour;
    MovingEffectTask *task;
    s32 i;

    task = &drawTasks[currentDrawTask];
    colour.r = colour.g = colour.b = task->frame * -255 / 10 + 255;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    for (i = 0; i < SPARKS; i++) {
        DrawBladeBeamSpark(&blade_beam_pieces[i], &colour);
    }
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 10) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hakou 801B0B74 DrawBladeBeamFlash
 * WHAT IT DOES: Draws one flash of light that spreads from a target.
 * HOW: It faces the camera, grows evenly to nearly four times its size and gets dark in 8 frames.
 * Entry: nothing; the running draw task holds the place. Exit: the packet pointer moves on.
 */
void DrawBladeBeamFlash(void)
{
    BeamTask *task;
    s32 frame;
    s16 size;

    task = RUNNING_BEAM_TASK;
    frame = task->frame;
    size = frame << 11;
    if (frame < 0) {
        blade_beam_flash_request.colour.r = blade_beam_flash_request.colour.g = blade_beam_flash_request.colour.b = 128;
    } else {
        if (frame < 8) {
            blade_beam_flash_request.colour.r = blade_beam_flash_request.colour.g = blade_beam_flash_request.colour.b = -(frame * 128) / 8 + 128;
        } else {
            task->state = -1;
            return;
        }
    }
    PlaceScaledBillboard(&task->place, size, 0);
    blade_beam_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&blade_beam_flash_request, battle_frame->depths, 12, blade_beam_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_hakou 801B0C70 StartBladeBeamFlashes
 * WHAT IT DOES: Starts three flashes of light at a target, one every second frame.
 * HOW: The task ends after 6 frames.
 * Entry: nothing; the running draw task holds the place. Exit: nothing.
 */
void StartBladeBeamFlashes(void)
{
    BeamTask *task;
    BeamTask *flash;

    task = RUNNING_BEAM_TASK;
    if (!battle_paused) {
        if (!(task->frame % 2)) {
            flash = START_BEAM_TASK(DrawBladeBeamFlash);
            flash->place = task->place;
        }
        task->frame++;
        if (task->frame >= 6) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hakou 801B0D30 DrawBladeBeamPuff
 * WHAT IT DOES: Draws one of the puffs of the burst and moves it on.
 * HOW: It faces the camera and loses a quarter of its speed each frame.
 * Entry: the puff, its colour. Exit: the packet pointer moves on.
 */
void DrawBladeBeamPuff(BurstPiece *puff, CVECTOR *colour)
{
    blade_beam_puff_request.frame = puff->state;
    blade_beam_puff_request.colour.r = colour->r;
    blade_beam_puff_request.colour.g = colour->g;
    blade_beam_puff_request.colour.b = colour->b;
    PlaceScaledBillboard(&puff->place, puff->size, 0);
    blade_beam_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&blade_beam_puff_request, battle_frame->depths, 12, blade_beam_packet_pointer);
    if (!battle_paused) {
        puff->place.vx += puff->step.vx;
        puff->place.vy += puff->step.vy;
        puff->place.vz += puff->step.vz;
        puff->step.vx -= puff->step.vx >> 2;
        puff->step.vy -= puff->step.vy >> 2;
        puff->step.vz -= puff->step.vz >> 2;
    }
}

/*
 * @routine m_hakou 801B0E4C DrawBladeBeamPuffs
 * WHAT IT DOES: Draws the 50 puffs that burst from the first target when the beam does not split.
 * HOW: Their light falls from 128 to 0 in 15 frames, then the task ends.
 * Entry: nothing; the running draw task counts the frames. Exit: the packet pointer moves on.
 */
void DrawBladeBeamPuffs(void)
{
    CVECTOR colour;
    MovingEffectTask *task;
    s32 i;

    task = &drawTasks[currentDrawTask];
    colour.r = colour.g = colour.b = task->frame * -128 / 15 + 128;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    for (i = 0; i < PUFFS; i++) {
        DrawBladeBeamPuff(&blade_beam_pieces[i], &colour);
    }
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 15) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hakou 801B0F54 DrawBladeBeamRingSprite
 * WHAT IT DOES: Draws one sprite of a ring of four, at a place and turn of its own. Only the task that starts the ring uses it, and nothing is
 *      known to start that one.
 * HOW: Twice as large as the picture. Ends after the last picture of the sprite. Its packets go to the battle, not to the effect.
 * Entry: nothing; the running draw task holds place and turn. Exit: the battle's packet pointer moves on.
 */
void DrawBladeBeamRingSprite(void)
{
    BeamTask *task;

    task = RUNNING_BEAM_TASK;
    RotMatrixYXZ(&task->step, blade_beam_ring_matrix);
    blade_beam_ring_matrix->t[0] = task->place.vx;
    blade_beam_ring_matrix->t[1] = task->place.vy;
    blade_beam_ring_matrix->t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, blade_beam_ring_matrix, blade_beam_ring_matrix);
    OrthonormalizeFromSecondColumn(blade_beam_ring_matrix);
    ScaleMatrix(blade_beam_ring_matrix, &blade_beam_ring_scale);
    SetRotMatrix(blade_beam_ring_matrix);
    SetTransMatrix(blade_beam_ring_matrix);
    blade_beam_ring_request.frame = task->frame;
    battle_packet_pointer = DrawEffectSpriteFrame(&blade_beam_ring_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= blade_beam_wave_animation.frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hakou 801B1090 StartBladeBeamRing
 * WHAT IT DOES: Lets sprites come up in a ring round a place, four in each of 25 frames. Nothing is known to start it.
 * HOW: The four stand a quarter of a circle apart, 200 from the middle, on the ground. The ring turns by 327 a frame.
 * Entry: nothing; the running draw task holds the place and in step.vy the angle. Exit: nothing.
 */
void StartBladeBeamRing(void)
{
    BeamTask *task;
    BeamTask *piece;
    s32 angle;
    s32 i;

    task = RUNNING_BEAM_TASK;
    if (!battle_paused) {
        for (i = 0; i < 4; i++) {
            piece = START_BEAM_TASK(DrawBladeBeamRingSprite);
            angle = task->step.vy + i * 1024;
            piece->place.vx = task->place.vx + (rcos(angle) * 200 >> 12);
            piece->place.vy = 0;
            piece->place.vz = task->place.vz - (rsin(angle) * 200 >> 12);
            piece->step.vx = 0;
            piece->step.vy = angle;
            piece->step.vz = 512;
        }
        task->frame++;
        if (task->frame >= 25) {
            task->state = -1;
        } else {
            task->step.vy += 327;
        }
    }
}
