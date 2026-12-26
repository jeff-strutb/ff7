/* The limit break Howling Moon: the moon rises behind the attacker, shown as 255 strips that waver as it comes and goes. Dust flies up at
 * the attacker's feet near the end, and the stage is red all the while. */
#include "../m_heatbu/special_effects.h"

#define WIDEST 1900
#define MOON_SIZE 0xC80
#define STRIPS 255
#define STRIP_HEIGHT 8
#define START_SOUND 296
#define HOWL_SOUND 426
#define FULL_TURN 0x1000

/* Working memory for the strips, in the fast RAM. */
typedef struct {
    s32 unk00;                  /* 00 */
    s32 cue;                    /* 04 */
    s32 depth;                  /* 08 */
    s32 flag;                   /* 0C */
    SVECTOR corners[4];         /* 10: of one strip, the upper two first */
    s32 bend;                   /* 30: how far the strips move sideways, 0x1000 is the length of a sine */
    s32 angleStep;              /* 34: from one strip to the next */
    s32 angle;                  /* 38 */
    s32 brightness;             /* 3C */
    s32 halfClear;              /* 40 */
} StripWork;

/* The colour the stage goes to and how far. */
typedef struct {
    u8 r, g, b;                 /* 00 */
    u8 unk03;                   /* 03 */
    s16 level;                  /* 04: 0 the stage as it is, 0x1000 only the colour */
} StageColour;

#define STAGE ((StageColour *)&stage_colour_red)

extern TintedSpriteRequest howling_moon_dust_request;
extern VECTOR howling_moon_front;
extern void *howling_moon_packet_pointer;
extern s32 howling_moon_targets;
extern s32 howling_moon_attacker;
extern VECTOR howling_moon_level_way;
extern MATRIX howling_moon_matrix;

extern s32 RotAverage4(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, u32 *sa, u32 *sb, u32 *sc, u32 *sd, s32 *cue, s32 *flag);
extern s32 AngleBetweenVectors(VECTOR *from, VECTOR *to, VECTOR *axis);
extern void BuildAxisAngleMatrix(s32 angle, MATRIX *matrix, VECTOR *axis);

/*
 * @routine m_hmoon 801B0494 DrawHowlingMoonDustTask
 * WHAT IT DOES: Moves and draws one puff of the dust.
 * HOW: The puff plays its sprite for 16 frames, gets darker from frame 9 on, and loses an eighth of its speed each frame.
 * Entry: nothing; the running task has the place, the step and the size in valueC. Exit: nothing.
 */
void DrawHowlingMoonDustTask(void)
{
    ShownEffectTask *task;
    u8 shade;

    task = RUNNING_TASK;
    howling_moon_dust_request.frame = task->frame;
    if (task->frame >= 9) {
        shade = 96 - (task->frame - 9) * 16;
    } else {
        shade = 96;
    }
    howling_moon_dust_request.colour.r = howling_moon_dust_request.colour.g = howling_moon_dust_request.colour.b = shade;
    PlaceScaledBillboard(&task->place, task->valueC, -(task->valueC >> 3));
    howling_moon_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&howling_moon_dust_request, battle_frame->depths, 12, howling_moon_packet_pointer);
    if (task->frame >= 15) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->place.vx += task->stepX;
        task->place.vz += task->stepZ;
        task->stepX -= task->stepX >> 3;
        task->stepZ -= task->stepZ >> 3;
        task->frame++;
    }
}

/*
 * @routine m_hmoon 801B05E8 DrawHowlingMoonStrips
 * WHAT IT DOES: Draws the moon as 255 strips.
 * HOW: Each strip is a quad of two lines of the texture. While the moon wavers, a sine moves the strips sideways, and the lower edge of one
 *      strip is the upper edge of the next.
 * Entry: work: the record in the fast RAM, with the bend, the angles, the brightness and the kind of the packets. The geometry
 *        processor's matrix is set. Exit: nothing.
 */
void DrawHowlingMoonStrips(StripWork *work)
{
    POLY_FT4 *packet;
    s32 angle;
    s32 left, right;
    u32 colour;
    s32 value;
    s32 shift;
    s32 leftTexture;
    s32 rightTexture;
    s32 i;

    colour = work->brightness << 16 | work->brightness << 8 | work->brightness;
    packet = howling_moon_packet_pointer;
    work->corners[0].vx = -0x400;
    work->corners[0].vy = -0x400;
    work->corners[0].vz = 0;
    work->corners[1].vx = 0x400;
    work->corners[1].vy = -0x400;
    work->corners[1].vz = 0;
    work->corners[2].vx = -0x400;
    work->corners[2].vy = -0x400 + STRIP_HEIGHT;
    work->corners[2].vz = 0;
    work->corners[3].vx = 0x400;
    work->corners[3].vy = -0x400 + STRIP_HEIGHT;
    work->corners[3].vz = 0;
    angle = work->angle;
    left = work->corners[0].vx;
    right = work->corners[1].vx;
    shift = 0;
    if (work->bend) {
        value = rsin(angle);
        angle += work->angleStep;
        shift = value * work->bend >> 12;
    }
    work->corners[0].vx += shift;
    work->corners[1].vx += shift;
    leftTexture = 0x78080000;           /* the palette, and u of 0 */
    rightTexture = 0x2C00FF;            /* the texture page, and u of 255 */
    for (i = 0; i < STRIPS; i++, packet++) {
        shift = 0;
        if (work->bend) {
            value = rsin(angle);
            angle += work->angleStep;
            shift = value * work->bend >> 12;
        }
        work->corners[2].vx = left + shift;
        work->corners[3].vx = right + shift;
        work->depth = RotAverage4(&work->corners[0], &work->corners[1], &work->corners[2], &work->corners[3], (u32 *)&packet->x0,
                                  (u32 *)&packet->x1, (u32 *)&packet->x2, (u32 *)&packet->x3, &work->cue, &work->flag);
        work->corners[0].vx = work->corners[2].vx;
        work->corners[1].vx = work->corners[3].vx;
        work->corners[0].vy = work->corners[2].vy;
        work->corners[1].vy = work->corners[3].vy;
        work->corners[2].vy += STRIP_HEIGHT;
        work->corners[3].vy += STRIP_HEIGHT;
        value = i << 8;                 /* v, the row of the texture */
        *(u32 *)&packet->u0 = leftTexture + value;
        *(u32 *)&packet->u1 = rightTexture + value;
        *(u32 *)&packet->u2 = leftTexture + value + 0x100;
        *(u32 *)&packet->u3 = rightTexture + value + 0x100;
        setColour0(packet, colour);
        setlen(packet, 9);
        if (work->halfClear) {
            packet->code = 46;
        } else {
            packet->code = 44;
        }
        addPrim(&battle_frame->depths[work->depth >> 2], packet);
    }
    howling_moon_packet_pointer = packet;
}

/*
 * @routine m_hmoon 801B08B4 DrawHowlingMoonTask
 * WHAT IT DOES: Draws the moon.
 * HOW: The moon faces the camera from behind the attacker. It wavers and is half clear in frames 0 to 12 and from 49 on. It gets bright over
 *      8 frames, dark from frame 57 on, and ends at 65.
 * Entry: nothing; the running task has the attacker's place, how far behind him the moon is in valueC and its size in stepC. The turn and
 *        the way to the camera are in the globals. Exit: nothing.
 */
void DrawHowlingMoonTask(void)
{
    ShownEffectTask *task;
    StripWork *work;
    SVECTOR turn;
    s32 unused[2];
    MATRIX matrix;
    VECTOR scale;

    task = RUNNING_TASK;
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    MulMatrix2(&howling_moon_matrix, &matrix);
    matrix.t[0] = task->place.vx - (task->valueC * howling_moon_level_way.vx >> 12);
    matrix.t[1] = task->place.vy - (task->valueC * howling_moon_level_way.vy >> 12);
    matrix.t[2] = task->place.vz - (task->valueC * howling_moon_level_way.vz >> 12);
    scale.vx = scale.vy = scale.vz = task->stepC;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    work = (StripWork *)0x1F800000;
    work->angleStep = 32;
    work->angle = task->frame * 128;
    if (task->frame <= 12) {
        work->bend = rcos(task->frame * 85) * 0x800 >> 12;
        work->halfClear = 1;
    } else if (task->frame >= 49) {
        work->bend = rsin((task->frame - 49) * 64) * 0x800 >> 12;
        work->halfClear = 1;
    } else {
        work->bend = 0;
        work->halfClear = 0;
    }
    if (task->frame < 8) {
        work->brightness = task->frame * 12;
    } else if (task->frame >= 57) {
        work->brightness = 96 - (task->frame - 57) * 12;
    } else {
        work->brightness = 96;
    }
    DrawHowlingMoonStrips(work);
    if (task->frame >= 65) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_hmoon 801B0B00 DirectHowlingMoonTask
 * WHAT IT DOES: Runs the limit break frame by frame.
 * HOW: Each frame works out the turn that lets the moon face the camera, first round the upright axis and then up or down. Frame 2 starts the
 *      moon 2400 above the attacker's place. Frames 58 to 60 throw up 16 puffs of dust each. The stage is red from frame 0 to 70. Frame 65
 *      tells the battle of the hits, frame 70 ends the task and the sound.
 * Entry: nothing; the running task has the attacker's middle, and how far behind him the moon is in valueC. Exit: nothing.
 */
void DirectHowlingMoonTask(void)
{
    ShownEffectTask *task;
    ShownEffectTask *piece;
    VECTOR level;
    VECTOR sight;
    VECTOR axis;
    MATRIX tilt;
    s32 size;
    s32 angle;
    s32 way;
    s32 amount;
    s32 i;
    s16 fade;

    task = RUNNING_TASK;
    level.vx = camera_eye.vx - task->place.vx;
    level.vy = 0;
    level.vz = camera_eye.vz - task->place.vz;
    VectorNormal(&level, &howling_moon_level_way);
    angle = AngleBetweenVectors(&howling_moon_front, &howling_moon_level_way, &axis);
    BuildAxisAngleMatrix(angle, &howling_moon_matrix, &axis);
    sight.vx = camera_eye.vx - task->place.vx;
    sight.vy = camera_eye.vy - task->place.vy;
    sight.vz = camera_eye.vz - task->place.vz;
    VectorNormal(&sight, &sight);
    angle = AngleBetweenVectors(&howling_moon_level_way, &sight, &axis);
    BuildAxisAngleMatrix(angle, &tilt, &axis);
    MulMatrix2(&tilt, &howling_moon_matrix);
    if (!battle_paused) {
        if (task->frame == 2) {
            task->valueE = 1;
            piece = START_TASK(DrawHowlingMoonTask);
            piece->place = battleModels[howling_moon_attacker].place;
            piece->place.vy -= 2400;
            piece->valueC = task->valueC;
            piece->stepC = MOON_SIZE;
        }
        if (task->frame >= 58 && task->frame <= 60) {
            size = 0xC80;
            for (i = 0; i < 16; i++) {
                piece = START_TASK(DrawHowlingMoonDustTask);
                piece->place = battleModels[howling_moon_attacker].place;
                way = rand() % FULL_TURN;
                amount = rand() % 80 + 200;
                piece->place.vx += rsin(way) * amount >> 12;
                piece->place.vz += rcos(way) * amount >> 12;
                amount = rand() % 50 + 80;
                piece->stepX = rsin(way) * amount >> 12;
                piece->stepZ = rcos(way) * amount >> 12;
                amount = rand() % 0x600 + 0xA00;
                piece->valueC = size * amount >> 12;
            }
        }
        if (task->frame < 8) {
            STAGE->r = 64;
            STAGE->g = STAGE->b = 0;
            fade = task->frame * 256;
        } else if (task->frame >= 62) {
            fade = 0x800 - (task->frame - 62) * 256;
        } else {
            fade = 0x800;
        }
        if (task->frame == 65) {
            for (i = 0; i < ACTORS; i++) {
                if (1 << i & howling_moon_targets) {
                    ShowTargetHit(i);
                }
            }
        }
        if (task->frame >= 70) {
            fade = 0;
            STAGE->r = 0;
            task->state = -1;
            PlayEffectSound(40, GetSoundPan(&task->place), 0);
        }
        STAGE->level = fade;
        task->frame++;
    }
}

/*
 * @routine m_hmoon 801B1014 SetUpHowlingMoonTask
 * WHAT IT DOES: Finds the attacker's middle and starts the limit break with its two sounds.
 * HOW: The moon stands behind the attacker by the size of his body and 384 more, but not further than 1900.
 * Entry: nothing; the attacker is in the global. Exit: nothing; the task ends at once.
 */
void SetUpHowlingMoonTask(void)
{
    ShownEffectTask *task;
    s32 distance;

    task = RUNNING_TASK;
    task->state = -1;
    task = START_TASK(DirectHowlingMoonTask);
    GetActorBonePosition(howling_moon_attacker, battleModels[howling_moon_attacker].centerPart, &task->place);
    distance = battleModels[howling_moon_attacker].bodyRadius + 384;
    if (distance > WIDEST) {
        distance = WIDEST;
    }
    task->valueC = distance;
    task->valueE = 0;
    PlayEffectSound(40, GetSoundPan(&task->place), START_SOUND);
    PlayEffectSound(41, GetSoundPan(&task->place), HOWL_SOUND);
}
