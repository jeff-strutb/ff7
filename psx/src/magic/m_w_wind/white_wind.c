/* White Wind, an enemy skill: a wind of pictures blows out of one of the targets and winds its way to the side. */
#include "../effect_more.h"

#define ACTORS 10
#define EFFECT_SOUND 32

/* A part of a texture that is drawn at a place in the battle. */
typedef struct {
    s16 left, top;              /* 00: from the place */
    u8 u, v;                    /* 04 */
    u8 width, height;           /* 06 */
    CVECTOR colour;             /* 08: and the kind of the packet */
    u16 texturePage;            /* 0C */
    u16 palette;                /* 0E */
} SpriteRectRequest;

/* The wind, and one of its pictures. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    s16 centreActor;            /* 04: the actor the wind comes from */
    s16 unk06;                  /* 06 */
    SVECTOR place;              /* 08 */
    SVECTOR angles;             /* 10: the way the picture flies */
    s16 speed;                  /* 18: in sixteenths */
    s16 size;                   /* 1A: 0x1000 is 1 */
    s16 sideTurn;               /* 1C: added to the first angle in each frame */
    s16 unk1E;                  /* 1E */
} WindTask;

/* Working memory for one picture, in the fast RAM. */
typedef struct {
    SVECTOR move;               /* 00 */
    MATRIX matrix;              /* 08 */
} WindWork;

extern u8 white_wind_textures[];
extern SVECTOR white_wind_angles;
extern s32 white_wind_pictures_per_frame;
extern s32 white_wind_targets;
extern void *white_wind_packet_pointer;

extern s32 CountTargets(s32 targets);
extern s32 GetTargetsSoundPan(s32 targets);
extern void *DrawEffectSprite(SpriteRectRequest *request, u32 *order, s32 shift, void *packet);

extern void GiveWhiteWindPacketBuffer(void);

/*
 * @routine m_w_wind 801B0010 DrawWhiteWindPicture
 * WHAT IT DOES: Draws one picture of White Wind and moves it along its curve.
 * HOW: The picture has its full brightness for 13 frames and fades in the next four. Its speed is turned by its angles and a sixteenth of it added
 *      to its place. It loses an eighth of the speed in each frame, turns sideways, and leans over to a quarter turn. While the battle is paused it
 *      is drawn but does not move.
 * Entry: nothing; the running task is the picture. Exit: the packet pointer moves on.
 */
void DrawWhiteWindPicture(void)
{
    SpriteRectRequest request = {-64, -64, 0, 0, 127, 127, {128, 128, 128, 0x2E}, 0xAC, 0x3FF0};
    WindTask *picture;
    WindWork *work;
    MATRIX *matrix;
    s32 age;

    work = (WindWork *)0x1F800000;
    matrix = &work->matrix;
    picture = (WindTask *)&effect_tasks[current_effect_task];
    age = picture->frame;
    if (age < 13) {
        request.colour.r = request.colour.g = request.colour.b = 128;
    } else {
        age -= 13;
        if (age < 4) {
            request.colour.r = request.colour.g = request.colour.b = age * -128 / 4 + 128;
        } else {
            picture->state = -1;
            return;
        }
    }
    PlaceScaledBillboard(&picture->place, picture->size, 0);
    white_wind_packet_pointer = DrawEffectSprite(&request, battle_frame->depths, 12, white_wind_packet_pointer);
    if (!battle_paused) {
        picture->frame++;
        work->move.vx = picture->speed;
        work->move.vy = 0;
        work->move.vz = 0;
        RotMatrixYXZ(&picture->angles, matrix);
        ApplyMatrixSV(matrix, &work->move, &work->move);
        picture->place.vx += work->move.vx >> 4;
        picture->place.vy += work->move.vy >> 4;
        picture->place.vz += work->move.vz >> 4;
        picture->speed -= picture->speed * 512 >> 12;
        picture->angles.vz += (-0x400 - picture->angles.vz) * 512 >> 12;
        picture->angles.vx += picture->sideTurn;
    }
}

/*
 * @routine m_w_wind 801B0208 RunWhiteWind
 * WHAT IT DOES: Runs White Wind: sends out the pictures for ten frames and then shows the hits.
 * HOW: The pictures of a frame leave the middle at equal angles, beginning at a random one, with a random size, speed and turn to the side. Frame 10
 *      shows the hits and ends the task. It halts while the battle is paused.
 * Entry: nothing; the running task has the place the wind comes from. Exit: nothing.
 */
void RunWhiteWind(void)
{
    WindTask *wind;
    WindTask *picture;
    s32 i;

    wind = (WindTask *)&effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (wind->frame < 10) {
            white_wind_angles.vy = rand() & 0xFFF;
            for (i = 0; i < white_wind_pictures_per_frame; i++) {
                picture = (WindTask *)&effect_tasks[StartEffectTask(DrawWhiteWindPicture)];
                picture->place = wind->place;
                picture->size = rand() % 0xC00 + 0x400;
                picture->angles = white_wind_angles;
                picture->speed = (rand() % 600 + 200) * 16;
                picture->sideTurn = rand() % 100 - 50;
                white_wind_angles.vy += 0x1000 / white_wind_pictures_per_frame;
            }
        } else {
            for (i = 0; i < ACTORS; i++) {
                if (white_wind_targets >> i & 1) {
                    ShowTargetHit(i);
                }
            }
            wind->state = -1;
        }
        wind->frame++;
    }
}

/*
 * @routine m_w_wind 801B04C0 StartWhiteWindEffect
 * WHAT IT DOES: Starts the effect of the enemy skill White Wind.
 * HOW: Loads the textures and starts the task that gives out the packet buffers. Six pictures a frame are to start with one target, three with
 *      several. The wind comes from the actor that uses the skill when it is a target, or else from the middle one of the targets, at height 0.
 * Entry: the mask of the targets, the actor that uses the skill. Exit: the targets and the number of pictures are kept.
 */
void StartWhiteWindEffect(s32 targets, s32 attacker)
{
    WindTask *wind;
    s32 centreActor;
    s32 remaining;
    s32 i;

    EffectTexturesLoad(white_wind_textures, 0, 0, 0);
    StartEffectTask(GiveWhiteWindPacketBuffer);
    remaining = CountTargets(targets);
    white_wind_pictures_per_frame = remaining == 1 ? 6 : 3;
    white_wind_targets = targets;
    if (targets >> attacker & 1) {
        centreActor = attacker;
    } else {
        remaining = (remaining - 1) / 2;
        for (i = 0; i < ACTORS; i++) {
            if (targets >> i & 1) {
                if (remaining == 0) {
                    centreActor = i;
                    break;
                }
                remaining--;
            }
        }
    }
    wind = (WindTask *)&effect_tasks[StartEffectTask(RunWhiteWind)];
    wind->centreActor = centreActor;
    GetActorBonePosition(centreActor, battleModels[centreActor].centerPart, &wind->place);
    wind->place.vy = 0;
    PlayEffectSound(EFFECT_SOUND, GetTargetsSoundPan(targets), 129);
}
