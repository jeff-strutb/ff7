/* The smoke that rolls over the enemies when the summon Hades empties his cauldron. */
#include "hades.h"

#define CURRENTS 20
#define PUFF_PICTURES 16
#define FARTHEST 0x7FFFFFFF
#define SPRITE_KIND 0x2E000000          /* over the three bytes of a sprite's colour */

/* A place that pushes the smoke near it. */
typedef struct {
    s16 x, y, z;                /* 0 */
    s16 unk6;                   /* 6 */
    s16 speedX, speedY, speedZ; /* 8 */
    s16 unkE;                   /* E */
} Current;

/* The working memory of the smoke, at the start of the fast RAM. */
typedef struct {
    s32 near;                   /* 00: the way to the nearest current */
    s32 second;                 /* 04: to the one that was the nearest before it */
    s32 unk08[2];               /* 08 */
    s32 nearCurrent;            /* 10 */
    s32 secondCurrent;          /* 14 */
    s32 unk18[2];               /* 18 */
    MATRIX view;                /* 20 */
    MATRIX size;                /* 40 */
    MATRIX placed;              /* 60 */
    TintedSpriteRequest request;        /* 80 */
    Current currents[CURRENTS]; /* 8C */
} CloudWork;

extern Current smoke_currents[CURRENTS];

extern void DrawHadesSmokeCloud(HadesPuff *puffs, CloudWork *work);

/*
 * @routine m_hades 801B8404 DrawHadesSmokeCloud
 * WHAT IT DOES: Draws the smoke and moves it with its currents.
 * HOW: For each puff it looks for the nearest current and the one that was nearest before that was found; it moves with
 *      all of the first and half of the second, divided by its slowness. A puff only ends at the last of its sixteen
 *      pictures; until then its time is made longer. Its colour goes from red to blue and back.
 * Entry: the puffs, the working memory with view, sprite and currents. Exit: the packet pointer moves on.
 */
void DrawHadesSmokeCloud(HadesPuff *puffs, CloudWork *work)
{
    s32 x, y, z;
    s32 awayX, awayY, awayZ;    /* to a current, then the puff's own step */
    s32 i;
    s32 j;                      /* a current, then the slowness of the puff */

    for (i = 0; i < CLOUD_PUFFS; i++) {
        if (!puffs[i].frame) {
            continue;
        }
        x = puffs[i].x;
        y = puffs[i].y;
        z = puffs[i].z;
        work->near = work->second = FARTHEST;
        work->nearCurrent = work->secondCurrent = 0;
        for (j = 0; j < CURRENTS; j++) {
            awayX = x - work->currents[j].x;
            awayX = awayX < 0 ? -awayX : awayX;
            awayY = y - work->currents[j].y;
            awayY = awayY < 0 ? -awayY : awayY;
            awayZ = z - work->currents[j].z;
            awayZ = awayZ < 0 ? -awayZ : awayZ;
            awayX = awayX + awayY + awayZ;
            if (awayX < work->near) {
                if (work->near < work->second) {
                    work->second = work->near;
                    work->secondCurrent = work->nearCurrent;
                }
                work->near = awayX;
                work->nearCurrent = j;
            }
        }
        j = puffs[i].slowness;
        work->request.frame = puffs[i].frame & (PUFF_PICTURES - 1);
        setSpriteColour(work->request, *(u32 *)&puffs[i].red | SPRITE_KIND);
        if (battle_paused) {
            awayX = awayY = awayZ = 0;
        } else {
            awayX = work->currents[work->nearCurrent].speedX / j + (work->currents[work->secondCurrent].speedX >> 1) / j;
            awayY = work->currents[work->nearCurrent].speedY / j + (work->currents[work->secondCurrent].speedY >> 1) / j;
            awayZ = work->currents[work->nearCurrent].speedZ / j + (work->currents[work->secondCurrent].speedZ >> 1) / j;
            puffs[i].frame++;
            if (puffs[i].frame >= puffs[i].lastFrame) {
                if ((puffs[i].frame & (PUFF_PICTURES - 1)) == PUFF_PICTURES - 1) {
                    puffs[i].frame = 0;
                } else {
                    puffs[i].lastFrame += PUFF_PICTURES - 1 - (puffs[i].frame & (PUFF_PICTURES - 1));
                }
            }
            if (puffs[i].slowness > 5) {
                puffs[i].slowness--;
            }
            puffs[i].size += puffs[i].size >> 5;
            if (puffs[i].toBlue) {
                puffs[i].red -= puffs[i].shadeStep;
                puffs[i].blue += puffs[i].shadeStep;
                if (puffs[i].red < 0) {
                    puffs[i].red = 0;
                    puffs[i].toBlue ^= 1;
                }
            } else {
                puffs[i].red += puffs[i].shadeStep;
                puffs[i].blue -= puffs[i].shadeStep;
                if (puffs[i].blue < 0) {
                    puffs[i].blue = 0;
                    puffs[i].toBlue ^= 1;
                }
            }
        }
        work->size.m[0][0] = work->size.m[1][1] = work->size.m[2][2] = puffs[i].size;
        work->size.t[0] = puffs[i].x = x + awayX;
        work->size.t[1] = puffs[i].y = y + awayY;
        work->size.t[2] = puffs[i].z = z + awayZ;
        ApplyMatrixLV(&work->view, (VECTOR *)work->size.t, (VECTOR *)work->placed.t);
        work->placed.t[0] += work->view.t[0];
        work->placed.t[1] += work->view.t[1];
        work->placed.t[2] += work->view.t[2];
        SetRotMatrix(&work->size);
        SetTransMatrix(&work->placed);
        battle_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&work->request, battle_frame->depths, 12, battle_packet_pointer);
    }
}

/*
 * @routine m_hades 801B8888 RunHadesCauldronCloud
 * WHAT IT DOES: A task that lets smoke with currents rise from the cauldron. Only a task that nothing starts starts it.
 * HOW: The same smoke as that over the enemies, but the puffs begin on a circle at the cauldron. New ones come for 40 frames.
 * Entry: nothing; the running task. Exit: the task ends after 68 frames.
 */
void RunHadesCauldronCloud(void)
{
    ShownEffectTask *task;
    CloudWork *work;
    HadesPuff *puffs;
    s32 i;
    s32 free;
    s32 count;
    s32 scale;
    s32 angle;                  /* at the end a size by chance */
    s32 length;                 /* a distance, then a time */

    work = (CloudWork *)0x1F800000;
    task = RUNNING_TASK;
    puffs = particles->early.puffs;
    work->view = hades_view;
    work->size.m[0][1] = work->size.m[0][2] = work->size.m[1][0] = work->size.m[1][2] = work->size.m[2][0] = work->size.m[2][1] = 0;
    work->request.animation = &smoke_sprite;
    setSpriteColour(work->request, SPRITE_KIND | 0x686868);
    for (i = 0; i < CURRENTS; i++) {
        work->currents[i] = smoke_currents[i];
    }
    DrawHadesSmokeCloud(puffs, work);
    if (task->frame >= 68) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame < 40) {
            scale = 0x1B80 * SUMMON_SCALE >> 12;
            count = (60 - task->frame) / 8 + rand() % 6;
            for (i = 0; i < count; i++) {
                for (free = 0; free < CLOUD_PUFFS; free++) {
                    if (!puffs[free].frame) {
                        break;
                    }
                }
                if (free >= CLOUD_PUFFS) {
                    break;
                }
                puffs[free].frame = rand() % 8;
                puffs[free].lastFrame = puffs[free].frame + (rand() % 24 + 24);
                angle = rand() % 4096;
                length = rand() % 460 + 60;
                puffs[free].x = rcos(angle) * length >> 12;
                puffs[free].y = -(rand() % 550 + 30);
                puffs[free].z = -(rsin(angle) * length >> 12);
                length = rand() % 6 + 6;
                puffs[free].red = 128;
                puffs[free].blue = 0;
                puffs[free].shadeStep = 128 / length;
                puffs[free].toBlue = 0;
                puffs[free].slowness = rand() % 40 + 22;
                angle = rand() % 3584 + 0x800;
                puffs[free].size = scale * angle >> 12;
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_hades 801B9378 RunHadesSmokeCloud
 * WHAT IT DOES: A task that covers the enemies with smoke.
 * HOW: Copies the currents and the view of Hades' space to the fast RAM and draws the smoke with them. For 40 frames new puffs begin
 *      anywhere in a wide box before him, fewer and fewer in a frame.
 * Entry: nothing; the running task. Exit: the task ends after 68 frames.
 */
void RunHadesSmokeCloud(void)
{
    ShownEffectTask *task;
    CloudWork *work;
    HadesPuff *puffs;
    s32 i;
    s32 free;
    s32 count;
    s32 scale;
    s32 steps;
    s32 size;

    work = (CloudWork *)0x1F800000;
    task = RUNNING_TASK;
    puffs = particles->early.puffs;
    work->view = hades_view;
    work->size.m[0][1] = work->size.m[0][2] = work->size.m[1][0] = work->size.m[1][2] = work->size.m[2][0] = work->size.m[2][1] = 0;
    work->request.animation = &smoke_sprite;
    setSpriteColour(work->request, SPRITE_KIND | 0x686868);
    for (i = 0; i < CURRENTS; i++) {
        work->currents[i] = smoke_currents[i];
    }
    DrawHadesSmokeCloud(puffs, work);
    if (task->frame >= 68) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame < 40) {
            scale = 0x1B80 * SUMMON_SCALE >> 12;
            count = (80 - task->frame) / 6 + rand() % 6;
            for (i = 0; i < count; i++) {
                for (free = 0; free < CLOUD_PUFFS; free++) {
                    if (!puffs[free].frame) {
                        break;
                    }
                }
                if (free >= CLOUD_PUFFS) {
                    break;
                }
                puffs[free].frame = rand() % 8;
                puffs[free].lastFrame = puffs[free].frame + (rand() % 14 + 16);
                puffs[free].x = rand() % 8000 - 4000;
                puffs[free].y = rand() % 2100 - 940;
                puffs[free].z = -(rand() % 1500 + 400);
                steps = rand() % 6 + 6;
                puffs[free].red = 128;
                puffs[free].blue = 0;
                puffs[free].shadeStep = 128 / steps;
                puffs[free].toBlue = 0;
                puffs[free].slowness = rand() % 40 + 22;
                size = rand() % 3584 + 0x800;
                puffs[free].size = scale * size >> 12;
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_hades 801B9820 StartHadesCauldronCloud
 * WHAT IT DOES: A task that starts the cauldron's smoke with currents after two frames. Nothing is known to start it.
 * HOW: Empties the places of all puffs.
 * Entry: nothing; the running task. Exit: the task ends with that start.
 */
void StartHadesCauldronCloud(void)
{
    ShownEffectTask *task;
    s32 i;

    if (!battle_paused) {
        task = RUNNING_TASK;
        if (task->frame == 2) {
            StartEffectTask(RunHadesCauldronCloud);
            for (i = 0; i < CLOUD_PUFFS; i++) {
                particles->early.puffs[i].frame = 0;
            }
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_hades 801B9960 StartHadesSmokeCloud
 * WHAT IT DOES: A task that starts the smoke over the enemies after two frames.
 * HOW: It empties the places of the cauldron's spray, not those of the puffs, which keep what the dust before them left there.
 * Entry: nothing; the running task. Exit: the task ends with that start.
 */
void StartHadesSmokeCloud(void)
{
    ShownEffectTask *task;
    s32 i;

    if (!battle_paused) {
        task = RUNNING_TASK;
        if (task->frame == 2) {
            StartEffectTask(RunHadesSmokeCloud);
            for (i = 0; i < SPRAY_DROPS; i++) {
                particles->spray[i].active = 0;
            }
            task->state = -1;
        }
        task->frame++;
    }
}
