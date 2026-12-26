/* Red XIII's limit break Beast Flare: four balls fly from him to places around the targets, dance there and burst. */
#include "beast_flare.h"

#define BALLS 16
#define FLIGHT_FRAMES 6
#define BURST_FRAME 20                  /* of a ball */
#define FLASH_SPREAD_MOST 1266

/* The stage's light: it goes to black over 8 frames and comes back over 8. */
#define STAGE_DARK 0xC00
#define STAGE_STEP 384

extern s16 stage_fade_level[];
extern u8 beast_flare_textures[];
extern s32 beast_flare_ball_model[];
extern s32 beast_flare_flash_model[];
extern VECTOR beast_flare_forward;
extern s32 beast_flare_flash_sizes[];
extern MovingEffectTask *beast_flare_packet_task;
extern s32 beast_flare_targets;
extern s32 beast_flare_attacker;
extern SVECTOR beast_flare_attacker_place;
extern s32 beast_flare_ball_count;
extern SVECTOR beast_flare_tilts[BALLS];
extern s32 beast_flare_burst_heard;

extern void BeastFlarePacketBufferTask(void);

void StartBeastFlareTasks(s32 targets, s32 attacker);

/*
 * @routine m_beast 801B0054 StartBeastFlare
 * WHAT IT DOES: The way into the program: starts Beast Flare.
 * HOW: Hands everything on.
 * Entry: the targets as bits, the attacker. Exit: 0, as the effect gives no data back.
 */
s32 StartBeastFlare(s32 targets, s32 attacker)
{
    StartBeastFlareTasks(targets, attacker);
    return 0;
}

/*
 * @routine m_beast 801B0408 DrawBeastFlareFlash
 * WHAT IT DOES: Draws one flash.
 * HOW: It waits its own number of frames first. The model faces the camera, and a table gives its size in each of its five frames. While the battle
 *      is paused it is drawn but does not go on. Only the burst of flashes starts it, and nothing is known to reach that one.
 * Entry: nothing; the running task is the flash. Exit: the packet pointer moves on.
 */
void DrawBeastFlareFlash(void)
{
    FlareTask *flash;
    ModelDrawRequest *request;
    s32 size;

    flash = FLARE_TASK(current_effect_task);
    if (flash->waited < flash->wait) {
        if (!battle_paused) {
            flash->waited++;
        }
    } else {
        size = flash->size * beast_flare_flash_sizes[flash->frame] >> 12;
        PlaceScaledBillboard(&flash->place, size, -(size >> 2));
        request = (ModelDrawRequest *)0x1F800000;
        request->model = beast_flare_flash_model;
        request->flags = DRAW_HALF_CLEAR | DRAW_OWN_SHADE;
        request->textureScroll = 0;
        request->fade = 0;
        request->texturePage = 0;
        request->palette = 0;
        beast_flare_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, beast_flare_packet_pointer);
        if (flash->frame >= 4) {
            flash->state = -1;
        }
        if (!battle_paused) {
            flash->frame++;
        }
    }
}

/*
 * @routine m_beast 801B0550 UpdateBeastFlareBall
 * WHAT IT DOES: Draws one ball and moves it.
 * HOW: It waits its own number of frames first. It is drawn twice, the second time at two thirds of its size and turned the other way at half the
 *      speed; both share the ball's own tilt. In 6 frames it flies from the attacker to its place, slower in every frame. Then it goes up and down
 *      on a wave. From frame 20 on it bursts: it grows, less in every frame, and its colour goes to a pale red and then to black. The first ball that
 *      bursts plays the sound. It ends after frame 42. While the battle is paused it is drawn but does not move.
 * Entry: nothing; the running task is the ball. Exit: the packet pointer moves on.
 */
void UpdateBeastFlareBall(void)
{
    SVECTOR turn;
    MATRIX outer;
    MATRIX tilt;
    MATRIX inner;
    VECTOR scale;
    FlareTask *ball;
    FlareWork *work;
    s32 height;

    ball = FLARE_TASK(current_effect_task);
    if (ball->waited < ball->wait) {
        if (!battle_paused) {
            ball->waited++;
        }
    } else {
        turn.vx = 0;
        turn.vy = ball->spin;
        turn.vz = 0;
        RotMatrix(&turn, &outer);
        outer.t[0] = ball->place.vx;
        outer.t[1] = ball->place.vy;
        outer.t[2] = ball->place.vz;
        turn.vx = 0;
        turn.vy = -(ball->spin >> 1) - 0x400;
        turn.vz = 0;
        RotMatrix(&turn, &inner);
        inner.t[0] = ball->place.vx;
        inner.t[1] = ball->place.vy;
        inner.t[2] = ball->place.vz;
        turn.vx = beast_flare_tilts[ball->number].vx;
        turn.vy = 0;
        turn.vz = beast_flare_tilts[ball->number].vz;
        RotMatrix(&turn, &tilt);
        MulMatrix2(&tilt, &outer);
        MulMatrix2(&tilt, &inner);
        scale.vx = scale.vy = scale.vz = ball->size;
        ScaleMatrix(&outer, &scale);
        scale.vx = scale.vy = scale.vz = ball->size / 3 * 2;
        ScaleMatrix(&inner, &scale);
        CompMatrix(&battle_camera_matrix, &outer, &outer);
        SetRotMatrix(&outer);
        SetTransMatrix(&outer);
        work = (FlareWork *)0x1F800000;
        work->model = beast_flare_ball_model;
        work->order = battle_frame->depths;
        work->shift = 12;
        work->packet = beast_flare_packet_pointer;
        if (ball->frame >= BURST_FRAME) {
            work->colour.r = work->colour.g = work->colour.b = 128;
            work->secondColour.r = 192;
            work->secondColour.g = work->secondColour.b = 64;
            work->firstBlend = (ball->frame - BURST_FRAME) * 186;
            if (ball->frame >= 26) {
                work->secondBlend = (ball->frame - 26) * 256;
            } else {
                work->secondBlend = 0;
            }
        } else {
            work->colour.r = work->colour.g = work->colour.b = 128;
            work->firstBlend = work->secondBlend = 0;
        }
        beast_flare_packet_pointer = DrawBeastFlareModel(work);
        CompMatrix(&battle_camera_matrix, &inner, &inner);
        SetRotMatrix(&inner);
        SetTransMatrix(&inner);
        if (ball->frame >= BURST_FRAME) {
            work->colour.r = work->colour.g = work->colour.b = 96;
            work->secondColour.r = 80;
            work->secondColour.g = work->secondColour.b = 40;
        }
        beast_flare_packet_pointer = DrawBeastFlareModel(work);
        if (ball->frame >= 42) {
            ball->state = -1;
        }
        if (!battle_paused) {
            ball->spin += ball->spinStep;
            if (ball->frame < FLIGHT_FRAMES) {
                ball->place.vx += ball->stepX;
                ball->place.vy += ball->stepY;
                ball->place.vz += ball->stepZ;
                ball->stepX -= ball->stepX >> 2;
                ball->stepZ -= ball->stepZ >> 2;
            } else if (ball->frame < BURST_FRAME) {
                height = rsin(ball->place.pad);
                ball->place.pad += rand() % 44 + 150;
                ball->place.vy += height * 80 >> 12;
            } else {
                ball->spinStep -= ball->spinStep >> 3;
                ball->size += ball->growth;
                ball->growth -= ball->growth / 5;
                if (ball->growth < 0) {
                    ball->growth = 0;
                }
            }
            if (ball->frame == BURST_FRAME && !beast_flare_burst_heard) {
                PlayEffectSound(32, GetTargetsSoundPan(beast_flare_targets), 373);
                beast_flare_burst_heard = 1;
            }
            ball->frame++;
        }
    }
}

/*
 * @routine m_beast 801B0AC8 RunBeastFlareFlashes
 * WHAT IT DOES: Starts five or six flashes at random places around its own. Nothing is known to reach it.
 * HOW: Frame 0 starts them all; each waits a little longer than the one before. They spread further and are larger when the task is larger. The task
 *      ends after frame 16. Nothing happens while the battle is paused.
 * Entry: nothing; the running task holds the place and the size. Exit: nothing.
 */
void RunBeastFlareFlashes(void)
{
    FlareTask *task;
    FlareTask *flash;
    s32 count;
    s32 spread;
    s32 width;
    s32 scale;
    s32 i;

    if (!battle_paused) {
        task = FLARE_TASK(current_effect_task);
        if (task->frame == 0) {
            count = rand() % 2 + 5;
            spread = task->size + 224;
            if (spread > FLASH_SPREAD_MOST) {
                spread = FLASH_SPREAD_MOST;
            }
            width = spread * 2;
            scale = (task->size << 12) / 1300;
            for (i = 0; i < count; i++) {
                flash = FLARE_TASK(StartEffectTask(DrawBeastFlareFlash));
                flash->place = task->place;
                flash->place.vx += rand() % width - spread;
                flash->place.vy += rand() % width - spread;
                flash->place.vz += rand() % width - spread;
                flash->wait = rand() % 4 + i * 2;
                flash->size = scale * (rand() % 0xC00 + 0xE00) >> 12;
                flash->waited = 0;
            }
        }
        if (task->frame >= 16) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_beast 801B0D5C RunBeastFlare
 * WHAT IT DOES: Runs Beast Flare frame by frame.
 * HOW: Frame 25 lets four balls fly off from the attacker, each to a random place of its own part of the circle around the targets, and plays the
 *      sound. The stage goes to black from frame 8 to 16 and comes back from frame 66 on. Frame 62 tells the battle of the hits, frame 74 ends the
 *      task. Nothing happens while the battle is paused.
 * Entry: nothing; the running task holds the middle of the circle, how wide it is and how far the heights differ. Exit: nothing.
 */
void RunBeastFlare(void)
{
    SVECTOR turn;
    SVECTOR goal;
    MATRIX matrix;
    VECTOR way;
    FlareTask *task;
    FlareTask *ball;
    s32 angle;
    s32 amount;                 /* how far from the middle the ball stops, and then its size against the others' */
    s32 i;
    s32 level;

    if (!battle_paused) {
        task = FLARE_TASK(current_effect_task);
        if (task->frame == 25) {
            GetActorBonePosition(beast_flare_attacker, battleModels[beast_flare_attacker].attachPart10, &beast_flare_attacker_place);
            angle = rand() % 0x1000;
            turn.vx = turn.vz = 0;
            for (i = 0; i < 4; i++) {
                angle += rand() % 512 + 512;
                turn.vy = angle;
                RotMatrix(&turn, &matrix);
                ApplyMatrixLV(&matrix, &beast_flare_forward, &way);
                amount = task->size + rand() % (task->size >> 1);
                goal.vx = task->place.vx + (amount * way.vx >> 12);
                goal.vy = task->place.vy + rand() % task->growth - (task->growth >> 1);
                goal.vz = task->place.vz + (amount * way.vz >> 12);
                ball = FLARE_TASK(StartEffectTask(UpdateBeastFlareBall));
                ball->place = beast_flare_attacker_place;
                ball->place.pad = rand() % 2 * 0x800;
                ball->stepX = (goal.vx - beast_flare_attacker_place.vx) / FLIGHT_FRAMES * 2;
                ball->stepY = (goal.vy - beast_flare_attacker_place.vy) / FLIGHT_FRAMES;
                ball->stepZ = (goal.vz - beast_flare_attacker_place.vz) / FLIGHT_FRAMES * 2;
                ball->wait = rand() % 7 + i;
                ball->spin = rand() % 0x1000;
                ball->spinStep = rand() % 320 + 256;
                ball->size = 0x1A00;
                amount = rand() % 0x500 + 0xD00;
                ball->size = (ball->size * amount >> 12) / 20;
                ball->growth = ball->size * 6;
                ball->waited = 0;
                ball->number = beast_flare_ball_count;
                beast_flare_tilts[beast_flare_ball_count].vx = rand() % 0x1000;
                beast_flare_tilts[beast_flare_ball_count].vz = rand() % 0x1000;
                beast_flare_ball_count++;
            }
            PlayEffectSound(32, GetSoundPan(&beast_flare_attacker_place), 333);
        }
        if (task->frame < 8) {
            stage_colour_red = stage_colour_green = stage_colour_blue = 0;
            level = 0;
        } else if (task->frame < 16) {
            level = (task->frame - 8) * STAGE_STEP;
        } else if (task->frame < 66) {
            level = STAGE_DARK;
        } else {
            level = STAGE_DARK - (task->frame - 66) * STAGE_STEP;
        }
        if (task->frame == 62) {
            for (i = 0; i < ACTORS; i++) {
                if (1 << i & beast_flare_targets) {
                    ShowTargetHit(i);
                }
            }
        }
        if (task->frame >= 74) {
            level = 0;
            task->state = -1;
        }
        stage_fade_level[0] = level;
        task->frame++;
    }
}

/*
 * @routine m_beast 801B1320 SetUpBeastFlare
 * WHAT IT DOES: Prepares Beast Flare.
 * HOW: A task that lives for one frame. It takes the attacker's middle and starts the timetable in the middle of the targets, 896 above the ground.
 * Entry: nothing. Exit: the attacker's place in the effect's global.
 */
void SetUpBeastFlare(void)
{
    FlareTask *tasks;
    FlareTask *task;
    s32 number;

    effect_tasks[current_effect_task].state = -1;
    GetActorBonePosition(beast_flare_attacker, battleModels[beast_flare_attacker].centerPart, &beast_flare_attacker_place);
    number = StartEffectTask(RunBeastFlare);
    tasks = (FlareTask *)effect_tasks;
    task = &tasks[number];
    GetTargetsCentre(beast_flare_targets, &task->place);
    task->place.vy = -896;
    task->size = 0x700;
    task->growth = 448;
}

/*
 * @routine m_beast 801B13EC StartBeastFlareTasks
 * WHAT IT DOES: Starts the tasks of Beast Flare.
 * HOW: Starts the task for the drawing memory, loads the textures and starts the task that prepares the effect.
 * Entry: the targets as bits, the attacker. Exit: both in the effect's globals; no ball has been started and no burst heard.
 */
void StartBeastFlareTasks(s32 targets, s32 attacker)
{
    beast_flare_packet_task = &effect_tasks[StartEffectTask(BeastFlarePacketBufferTask)];
    EffectTexturesLoad(beast_flare_textures, 0, 0, 0);
    StartEffectTask(SetUpBeastFlare);
    beast_flare_targets = targets;
    beast_flare_attacker = attacker;
    beast_flare_ball_count = 0;
    beast_flare_burst_heard = 0;
}
