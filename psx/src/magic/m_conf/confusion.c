/* The spell Confusion: a creature sinks down at the targets, and pictures turn round one target or fly out between several. */
#include "creature.h"

#define PICTURES_BEGIN 17
#define FULL_LIGHT 104
#define PICTURE_SIZE 0xAAA

/* One of the pictures that go round a target. */
typedef struct {
    s16 state;                  /* 00 */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04: the middle of the ring */
    s16 angle;                  /* 0C */
    s16 angleStep;              /* 0E */
    s16 size;                   /* 10 */
    s16 unk12;                  /* 12 */
    s16 radius;                 /* 14 */
    s16 unk16[5];               /* 16 */
} RingPictureTask;

/* The creature. */
typedef struct {
    s16 state;                  /* 00 */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 turn;                   /* 0C */
    s16 unk0E[4];               /* 0E */
    s16 sink;                   /* 16: how far it goes down in each frame */
    s16 unk18[4];               /* 18 */
} CreatureTask;

/*
 * @routine m_conf 801B0498 ConfusionStart
 * WHAT IT DOES: Starts the spell Confusion.
 * HOW: The common start with 0 for the kind.
 * Entry: targets as bits, attacker. Exit: the creature's data for the battle.
 */
s32 *ConfusionStart(s32 targets, s32 attacker)
{
    ConfusionOrChocobuckleStart(targets, attacker, 0);
    return confusion_creature_data;
}

/*
 * @routine m_conf 801B0D24 RunConfusionCreature
 * WHAT IT DOES: Lets the creature come, sink, rise again and go.
 * HOW: Frame 1 sends its place and turn to the battle with a sound. It moves down in frames 1 to 16 and up again in frames 42 to 57. The targets are
 *      hit in frame 54. The task ends after frame 60. It goes on while the battle is paused.
 * Entry: nothing; the running task is the creature. Exit: the creature's height.
 */
void RunConfusionCreature(void)
{
    CreatureTask *creature;
    EffectMessage *message;
    s32 i;

    creature = (CreatureTask *)RUNNING;
    if (creature->frame == 1) {
        message = NewEffectMessage(CREATURE_COMES);
        *(SVECTOR *)&message->x = creature->place;
        message->angle = creature->turn;
        PlayEffectSound(EFFECT_SOUND, GetSoundPan(&creature->place), 415);
    } else if (creature->frame == 42) {
        NewEffectMessage(CREATURE_GOES);
    }
    if (creature->frame >= 1 && creature->frame < 17) {
        battle_creature_place.vy += creature->sink;
    }
    if (creature->frame >= 42 && creature->frame < 58) {
        battle_creature_place.vy -= creature->sink;
    }
    if (creature->frame == 54) {
        for (i = 0; i < ACTORS; i++) {
            if (1 << i & confusion_targets) {
                ShowTargetHit(i);
            }
        }
    }
    if (creature->frame >= 60) {
        creature->state = -1;
    }
    creature->frame++;
}

/*
 * @routine m_conf 801B18D8 DrawConfusionRingPicture
 * WHAT IT DOES: Draws one of the pictures that go round a target and moves it on.
 * HOW: It lies out from the middle by its radius and faces outward. It gets bright in 8 frames and dark again from frame 21 on. It ends after
 *      frame 29.
 * Entry: nothing; the running task is the picture. Exit: the packet pointer moves on.
 */
void DrawConfusionRingPicture(void)
{
    SVECTOR turn;
    SVECTOR out;
    MATRIX matrix;
    VECTOR scale;
    RingPictureTask *picture;
    u8 light;

    picture = (RingPictureTask *)RUNNING;
    turn.vx = 0;
    turn.vy = picture->angle;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    out.vx = 0;
    out.vy = 0;
    out.vz = picture->radius;
    ApplyMatrix(&matrix, &out, (VECTOR *)matrix.t);
    matrix.t[0] += picture->place.vx;
    matrix.t[1] += picture->place.vy;
    matrix.t[2] += picture->place.vz;
    scale.vx = scale.vy = scale.vz = picture->size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    if (picture->frame < 8) {
        light = picture->frame * 13;
    } else if (picture->frame >= 21) {
        light = FULL_LIGHT - (picture->frame - 21) * 13;
    } else {
        light = FULL_LIGHT;
    }
    confusion_ring_request.colour.r = confusion_ring_request.colour.g = confusion_ring_request.colour.b = light;
    DRAW_SPRITE(&confusion_ring_request, confusion_packet_pointer);
    if (picture->frame >= 29) {
        picture->state = -1;
    }
    if (!battle_paused) {
        picture->angle += picture->angleStep;
        picture->frame++;
    }
}

/*
 * @routine m_conf 801B1AA8 DrawConfusionScatterPicture
 * WHAT IT DOES: Draws one of the pictures that fly out between several targets and moves it on.
 * HOW: It lies turned the way it flies. It falls faster and faster, and at the ground it bounces up again and begins to spin. It gets bright in 6
 *      frames and dark again from frame 21 on, and ends after frame 29.
 * Entry: nothing; the running task is the picture. Exit: the packet pointer moves on.
 */
void DrawConfusionScatterPicture(void)
{
    SVECTOR turn;
    SVECTOR spare;              /* never used; the original keeps room for it */
    MATRIX matrix;
    VECTOR scale;
    PictureTask *picture;
    u8 light;

    picture = (PictureTask *)RUNNING;
    turn.vx = 0;
    turn.vy = picture->turn;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = picture->place.vx;
    matrix.t[1] = picture->place.vy;
    matrix.t[2] = picture->place.vz;
    scale.vx = scale.vy = scale.vz = picture->size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    if (picture->frame < 6) {
        light = picture->frame * 17;
    } else if (picture->frame >= 21) {
        light = FULL_LIGHT - (picture->frame - 21) * 13;
    } else {
        light = FULL_LIGHT;
    }
    confusion_scatter_request.colour.r = confusion_scatter_request.colour.g = confusion_scatter_request.colour.b = light;
    DRAW_SPRITE(&confusion_scatter_request, confusion_packet_pointer);
    if (picture->frame >= 29) {
        picture->state = -1;
    }
    if (!battle_paused) {
        picture->place.vx += picture->stepX;
        picture->place.vy += picture->stepY;
        picture->place.vz += picture->stepZ;
        picture->stepY += picture->fall;
        picture->fall -= picture->fall >> 4;
        picture->turn += picture->turnStep;
        if (picture->place.vy >= 0) {
            picture->stepY = -(rand() % 80 + 250);
            picture->fall += rand() % 50;
            picture->turnStep = rand() % 48 + 16;
            if (picture->turn < 0) {
                picture->turnStep = -picture->turnStep;
            }
        }
        picture->frame++;
    }
}

/*
 * @routine m_conf 801B1D64 StartConfusionRing
 * WHAT IT DOES: Starts the ring of eight pictures round a single target.
 * HOW: In frame 17, an eighth of a turn apart, with a sound. The task ends after frame 60.
 * Entry: nothing; the running task holds the middle and the radius. Exit: the pictures run as tasks.
 */
void StartConfusionRing(void)
{
    ScatterTask *ring;
    RingPictureTask *picture;
    s32 size;
    s32 i;

    ring = (ScatterTask *)RUNNING;
    if (ring->frame == PICTURES_BEGIN) {
        size = PICTURE_SIZE;
        for (i = 0; i < 8; i++) {
            picture = (RingPictureTask *)START(DrawConfusionRingPicture);
            picture->place = ring->place;
            picture->angle = i * 512;
            picture->angleStep = 85;
            picture->size = size;
            picture->radius = ring->reach;
        }
        PlayEffectSound(EFFECT_SOUND, GetSoundPan(&ring->place), 414);
    }
    if (ring->frame >= 60) {
        ring->state = -1;
    }
    ring->frame++;
}

/*
 * @routine m_conf 801B1E7C ScatterConfusionPictures
 * WHAT IT DOES: Throws pictures out from the middle of several targets.
 * HOW: 18 in each of the frames 17 to 20. Each flies along the ground in a direction by chance and is turned that way. It gets there in 16 frames and
 *      falls so that it reaches the ground in time. The task ends after frame 60.
 * Entry: nothing; the running task holds the middle and the shortest way. Exit: the pictures run as tasks.
 */
void ScatterConfusionPictures(void)
{
    VECTOR way;
    VECTOR forward = { 0, 0, 0x1000 };
    VECTOR axis;
    ScatterTask *middle;
    PictureTask *picture;
    s32 reach;
    s32 size;
    s32 i;

    middle = (ScatterTask *)RUNNING;
    if (middle->frame >= PICTURES_BEGIN && middle->frame <= PICTURES_BEGIN + 3) {
        size = PICTURE_SIZE;
        for (i = 0; i < 18; i++) {
            picture = (PictureTask *)START(DrawConfusionScatterPicture);
            picture->place = middle->place;
            way.vx = rand() % 0x1000 - 0x800;
            way.vy = 0;
            way.vz = rand() % 0x1000 - 0x800;
            VectorNormal(&way, &way);
            picture->turn = AngleBetweenVectors(&forward, &way, &axis);
            if (axis.vy < 0) {
                picture->turn = -picture->turn;
            }
            picture->turnStep = 0;
            reach = middle->reach + rand() % 448;
            picture->stepX = picture->place.vx + (reach * way.vx >> 12);
            picture->stepY = 0;
            picture->stepZ = picture->place.vz + (reach * way.vz >> 12);
            picture->stepX = (picture->stepX - picture->place.vx) / 16;
            picture->stepY = -(rand() % 60 + 250);
            picture->stepZ = (picture->stepZ - picture->place.vz) / 16;
            picture->size = size;
            picture->fall = -picture->place.vy / 24;
        }
    }
    if (middle->frame == PICTURES_BEGIN) {
        PlayEffectSound(EFFECT_SOUND, GetSoundPan(&middle->place), 414);
    }
    if (middle->frame >= 60) {
        middle->state = -1;
    }
    middle->frame++;
}

/*
 * @routine m_conf 801B2170 SetUpConfusion
 * WHAT IT DOES: Sets Confusion up: where the creature comes, and which way the pictures appear.
 * HOW: A single target gets the ring round its head, several get pictures from their middle. The creature starts above that place, turned against
 *      the attacker's own turn. The task ends itself.
 * Entry: nothing; targets and attacker in the effect's globals. Exit: the creature and the pictures run as tasks.
 */
void SetUpConfusion(void)
{
    SVECTOR head;
    CreatureTask *creature;
    ScatterTask *pictures;
    s32 target;
    s32 count;
    s32 i;
    s32 reach;

    i = 0;
    for (count = 0; i < ACTORS; i++) {
        if (1 << i & confusion_targets) {
            count++;
            if (count == 1) {
                target = i;
            }
        }
    }
    creature = (CreatureTask *)RUNNING;
    creature->state = -1;
    creature = (CreatureTask *)START(RunConfusionCreature);
    if (count == 1) {
        GetActorBonePosition(target, battleModels[target].centerPart, &creature->place);
        GetActorBonePosition(target, battleModels[target].attachPart10, &head);
        creature->place.vy = head.vy - 448;
        reach = 0x460;
        pictures = (ScatterTask *)START(StartConfusionRing);
        pictures->place = creature->place;
        pictures->reach = reach;
    } else {
        GetTargetsCentre(confusion_targets, &creature->place);
        creature->place.vy = -1568;
        reach = 0xA80;
        pictures = (ScatterTask *)START(ScatterConfusionPictures);
        pictures->place = creature->place;
        pictures->reach = reach;
    }
    creature->place.vy -= 672;
    creature->turn = (battleModels[confusion_attacker].turnY + 0x800) & 0xFFF;
    creature->sink = 42;
}
