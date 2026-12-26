/* What shows when a blow of the limit break Earth Rave hits: lava, smoke, a whirl and rocks. */
#include "earth_rave.h"

extern VECTOR earth_rave_smoke_up;
extern s32 *earth_rave_rock_models[];
extern TintedSpriteRequest earth_rave_lava_request;
extern SpriteFrameRequest earth_rave_smoke_request;
extern s32 earth_rave_whirl_model[];
extern LavaDrop earth_rave_lava_drops[BLOWS][LAVA_DROPS];
extern s16 cameraShakeY;

extern s32 AngleBetweenVectors(VECTOR *from, VECTOR *to, VECTOR *axis);
extern void BuildAxisAngleMatrix(s32 angle, MATRIX *m, VECTOR *axis);

/*
 * @routine m_erave 801B0494 EarthRaveLavaTask
 * WHAT IT DOES: Throws up the lava of one blow and draws it.
 * HOW: Each blow has 100 drops of its own. In the first two frames 12 drops start, faster and larger when the blow did harm. A drop gets
 *      darker and smaller; it falls faster and faster and is gone when it comes to the ground or after 15 frames. The task ends after 20.
 * Entry: nothing; the running task holds the place, the blow in valueD and the harm in stepD. Exit: the packet pointer moves on.
 */
void EarthRaveLavaTask(void)
{
    ShownEffectTask *lava;
    LavaDrop *drops;
    s32 i;
    s32 j;
    s32 angle;
    s32 speed;
    s32 scale;

    lava = RUNNING_TASK;
    drops = earth_rave_lava_drops[lava->valueD];
    for (i = 0; i < LAVA_DROPS; i++) {
        if (drops[i].used) {
            earth_rave_lava_request.colour.r = earth_rave_lava_request.colour.g = earth_rave_lava_request.colour.b = 128 - (drops[i].time << 3);
            PlaceScaledBillboard(&drops[i].place, drops[i].size, -(drops[i].size >> 3));
            DRAW_SPRITE(&earth_rave_lava_request, earth_rave_packets);
            if (!battle_paused) {
                drops[i].place.vx += drops[i].stepX;
                drops[i].place.vy += drops[i].stepY;
                drops[i].place.vz += drops[i].stepZ;
                drops[i].stepY += drops[i].fall;
                drops[i].fall += drops[i].fall >> 4;
                drops[i].size -= 64;
                if (drops[i].place.vy > 0 || drops[i].time >= 15) {
                    drops[i].used = 0;
                }
                drops[i].time++;
            }
        }
    }
    if (!battle_paused) {
        if (lava->frame >= 20) {
            lava->state = -1;
        }
        if (lava->frame < 2) {
            scale = 0x1800;
            for (j = 0; j < 12; j++) {
                for (i = 0; i < LAVA_DROPS && drops[i].used; i++) {
                }
                if (i >= LAVA_DROPS) {
                    break;
                }
                drops[i].used = 1;
                drops[i].time = 0;
                drops[i].place.vx = lava->place.vx + rand() % 200 - 100;
                drops[i].place.vy = lava->place.vy + rand() % 200 - 100;
                drops[i].place.vz = lava->place.vz + rand() % 200 - 100;
                if (lava->stepD > 0) {
                    angle = rand() % 0x1000;
                    speed = rand() % 190 + 140;
                    drops[i].stepX = -(rsin(angle) * speed >> 12);
                    drops[i].stepY = -(rand() % 270 + 120);
                    drops[i].stepZ = rcos(angle) * speed >> 12;
                    drops[i].fall = rand() % 20 + 16;
                    angle = rand() % 0x900 + 0x600 - lava->frame * 512;
                    drops[i].size = scale * angle >> 12;
                } else {
                    angle = rand() % 0x1000;
                    speed = rand() % 90 + 70;
                    drops[i].stepX = -(rsin(angle) * speed >> 12);
                    drops[i].stepY = -(rand() % 140 + 60);
                    drops[i].stepZ = rcos(angle) * speed >> 12;
                    drops[i].fall = rand() % 10 + 8;
                    angle = rand() % 0x700 + 0x400 - lava->frame * 384;
                    drops[i].size = scale * angle >> 12;
                }
            }
        }
        lava->frame++;
    }
}

/*
 * @routine m_erave 801B0AB0 DrawEarthRaveSmokeTask
 * WHAT IT DOES: Draws one cloud of smoke that a blow drives out.
 * HOW: The sprite is turned from straight up into the way it flies. It gets slower and longer and ends after 15 frames.
 * Entry: nothing; the running task holds the place, the way and the size. Exit: the packet pointer moves on.
 */
void DrawEarthRaveSmokeTask(void)
{
    SmokeTask *smoke;
    MATRIX matrix;
    VECTOR scale;
    VECTOR way;
    VECTOR axis;

    smoke = (SmokeTask *)RUNNING_TASK;
    way = smoke->way;
    BuildAxisAngleMatrix(AngleBetweenVectors(&earth_rave_smoke_up, &way, &axis), &matrix, &axis);
    matrix.t[0] = smoke->place.vx;
    matrix.t[1] = smoke->place.vy;
    matrix.t[2] = smoke->place.vz;
    scale.vx = scale.vz = smoke->width;
    scale.vy = smoke->height;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    earth_rave_smoke_request.frame = smoke->frame;
    DRAW_SPRITE(&earth_rave_smoke_request, earth_rave_packets);
    if (smoke->frame >= 15) {
        smoke->state = -1;
    }
    if (!battle_paused) {
        smoke->place.vx += smoke->place.pad * way.vx >> 12;
        smoke->place.vy += smoke->place.pad * way.vy >> 12;
        smoke->place.vz += smoke->place.pad * way.vz >> 12;
        smoke->place.pad -= smoke->place.pad >> 4;
        smoke->height += smoke->height >> 4;
        smoke->frame++;
    }
}

/*
 * @routine m_erave 801B0C9C DrawEarthRaveWhirlTask
 * WHAT IT DOES: Draws the whirl on the ground of a strong blow.
 * HOW: A half clear model that spins, a little slower each frame, and gets smaller. It ends after 8 frames or when nothing is left of it.
 * Entry: nothing; the running task holds the place, the turn in stepX and the size in stepZ. Exit: the packet pointer moves on.
 */
void DrawEarthRaveWhirlTask(void)
{
    ShownEffectTask *whirl;
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;

    whirl = RUNNING_TASK;
    turn.vx = 0;
    turn.vy = whirl->stepX;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = whirl->place.vx;
    matrix.t[1] = whirl->place.vy;
    matrix.t[2] = whirl->place.vz;
    scale.vx = scale.vy = scale.vz = whirl->stepZ;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    FAST_REQUEST->model = earth_rave_whirl_model;
    FAST_REQUEST->flags = DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    FAST_REQUEST->fade = 0x80;
    FAST_REQUEST->textureScroll = 0;
    FAST_REQUEST->texturePage = 0x20;
    FAST_REQUEST->palette = 0;
    DRAW_MODEL(FAST_REQUEST, earth_rave_packets);
    if (whirl->frame >= 8) {
        whirl->state = -1;
    }
    if (!battle_paused) {
        whirl->stepX += whirl->stepY;
        whirl->stepY -= whirl->stepY >> 5;
        whirl->stepZ -= whirl->valueB;
        whirl->valueB -= whirl->valueB >> 4;
        if (whirl->stepZ < 0) {
            whirl->state = -1;
        }
        whirl->frame++;
    }
}

/*
 * @routine m_erave 801B0E58 DrawEarthRaveRockTask
 * WHAT IT DOES: Draws one rock that a strong blow breaks out of the ground.
 * HOW: One of four models that tumbles and rises faster and faster. From frame 10 on it is half clear and gets darker; it ends after 16.
 * Entry: nothing; the running task holds the place, the turn, the size and which model. Exit: the packet pointer moves on.
 */
void DrawEarthRaveRockTask(void)
{
    ShownEffectTask *rock;
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;

    rock = RUNNING_TASK;
    turn.vx = rock->valueC;
    turn.vy = 0;
    turn.vz = rock->valueD;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = rock->place.vx;
    matrix.t[1] = rock->place.vy;
    matrix.t[2] = rock->place.vz;
    scale.vx = scale.vy = scale.vz = rock->valueE;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    FAST_REQUEST->model = earth_rave_rock_models[rock->valueF];
    FAST_REQUEST->flags = 0;
    FAST_REQUEST->fade = 0x80;
    FAST_REQUEST->textureScroll = 0;
    FAST_REQUEST->texturePage = 0x20;
    FAST_REQUEST->palette = 0;
    if (rock->frame >= 10) {
        FAST_REQUEST->flags = DRAW_HALF_CLEAR;
        FAST_REQUEST->fade = 0x80 - (rock->frame - 10) * 21;
    }
    DRAW_MODEL(FAST_REQUEST, earth_rave_packets);
    if (rock->frame >= 16) {
        rock->state = -1;
    }
    if (!battle_paused) {
        rock->place.vy += rock->stepY;
        rock->stepY += rock->stepY / 7;
        rock->valueC += rock->stepC;
        rock->valueD += rock->stepD;
        rock->frame++;
    }
}

/*
 * @routine m_erave 801B1074 EarthRaveBurstTask
 * WHAT IT DOES: Runs what shows of one blow.
 * HOW: Lava comes with every blow. A blow that misses has nothing else. From the third blow on 12 clouds of smoke fly out one frame later, and
 *      from the fourth on a whirl and rocks come with the lava and the camera shakes for 3 frames. Later blows have more and larger rocks.
 * Entry: nothing; the running task holds the place, the blow in valueD and the harm in stepD. Exit: the tasks of the parts run.
 */
void EarthRaveBurstTask(void)
{
    ShownEffectTask *burst;
    ShownEffectTask *piece;
    SmokeTask *smoke;
    s32 i;
    s32 size;
    s32 scale;
    s32 amount;

    burst = RUNNING_TASK;
    if (!battle_paused) {
        if (burst->frame == 0) {
            piece = START_TASK(EarthRaveLavaTask);
            piece->place = burst->place;
            piece->valueD = burst->valueD;
            if (!burst->valueD) {
                piece->stepD = -1;
            } else {
                piece->stepD = burst->stepD;
            }
        }
        if (burst->stepD < 0) {
            burst->state = -1;
        } else {
            if (burst->frame == 1 && burst->valueD >= 2) {
                for (i = 0; i < 12; i++) {
                    smoke = (SmokeTask *)START_TASK(DrawEarthRaveSmokeTask);
                    smoke->place = burst->place;
                    smoke->place.pad = rand() % 280 + 68;
                    smoke->way.vx = rand() % 0x1000 - 0x800;
                    smoke->way.vy = rand() % 0x1000 - 0x800;
                    smoke->way.vz = rand() % 0x1000 - 0x800;
                    VectorNormal(&smoke->way, &smoke->way);
                    scale = 0x2580;
                    amount = rand() % 0x600 + 0xA00;
                    smoke->width = scale * amount >> 12;
                    smoke->height = smoke->width;
                }
            }
            if (burst->frame == 0 && burst->valueD >= 3) {
                piece = START_TASK(DrawEarthRaveWhirlTask);
                piece->place = burst->place;
                piece->place.vy = 0;
                piece->stepX = rand() % 0x1000;
                piece->stepY = rand() % 220 + 240;
                piece->stepZ = ((burst->valueD - 2) * 200 + 1300 << 12) / 1000;
                piece->valueB = piece->stepZ / 7;
            }
            if (burst->frame == 0 && burst->valueD >= 3) {
                size = burst->valueD * 16 + 200;
                for (i = 0; i < burst->valueD + 8; i++) {
                    piece = START_TASK(DrawEarthRaveRockTask);
                    piece->place.vx = burst->place.vx + rand() % 1800 - 900;
                    piece->place.vy = -(rand() % 780 + 70 + (burst->valueD - 2) * 30);
                    piece->place.vz = burst->place.vz + rand() % 1800 - 900;
                    piece->stepY = -(rand() % 98 + 16 + (burst->valueD - 2) * 10);
                    piece->valueC = piece->valueD = rand() % 0x1000;
                    piece->stepC = rand() % 72 + 96;
                    piece->stepD = rand() % 128 + 74;
                    scale = (size << 12) / 600;
                    amount = rand() % 0xA00 + 0x500;
                    piece->valueE = scale * amount >> 12;
                    piece->valueF = rand() % 4;
                }
            }
            if (burst->frame >= 0 && burst->frame <= 2 && burst->valueD >= 3) {
                cameraShakeY = (burst->frame + 1 & 1) * 140;
            }
            if (burst->frame >= 3) {
                cameraShakeY = 0;
                burst->state = -1;
            }
            burst->frame++;
        }
    }
}
