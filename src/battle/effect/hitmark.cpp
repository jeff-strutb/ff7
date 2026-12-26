#include "game.h"

/* WHAT IT DOES: Loads the pictures of the hit marks, the flashes that show on an actor when a
 *      blow lands.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the eight sprites of the folder EFFECT/HITMARK with keep kind 1.
 * Entry: nothing.
 * Exit: the set of the hit marks is loaded. */
/* @implements 0x00438580 ff7 LoadHitMarkEffects */
void LoadHitMarkEffects(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !hitMarkSet) {
        myDrawingCount = 8;
        drawings = hitMarkFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 1;
        setOptions->folder = MakeBattleDataPath("EFFECT/HITMARK", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&hitMarkSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts one hit mark at a point.
 * HOW: The low byte of the kind picks one of the scripts that say which pictures show on which
 *      frame. The high byte is kept as flags; 0x100 mirrors the mark from left to right.
 * Entry: a point of three short words, the kind with its flags, the size with 0x1000 for 1, and
 *        the depth given to the billboard.
 * Exit: nothing; a draw task runs the mark. */
/* @implements 0x00438610 ff7 StartHitMarkScript */
void StartHitMarkScript(int place, int kind, int size, int depth)
{
    HitMarkTask *mark;

    mark = (HitMarkTask *)&drawTasks[StartDrawTask((int)RunHitMark)];
    mark->flags = kind & 0xff00;
    mark->script = (HitMarkScriptBytes *)hitMarkScripts[kind & 0xff];
    *(Block8 *)((char *)mark + 4) = *(Block8 *)place;
    mark->size = size;
    mark->depth = depth;
}

/* WHAT IT DOES: Draw task of a hit mark: starts each picture of the mark on the frame its
 *      script names.
 * HOW: Reads the whole script on every frame. An entry is a frame number and a part of five
 *      bytes; -1 ends the script. When the part begins with -2 the next byte names a shared
 *      list of parts, whose frames count from the frame of the entry. A part whose frame is now
 *      is started; the task ends on the first frame after which no part is left. Halts while
 *      the battle is paused.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x0043867E ff7 RunHitMark */
void RunHitMark(void)
{
    int notUsed;
    HitMarkScriptBytes *script;
    HitMarkTask *mark;
    s8 listFrame;
    s8 startFrame;
    HitMarkScriptBytes *thePartList;
    int partsLeft;

    mark = (HitMarkTask *)&drawTasks[currentDrawTask];
    if (battlePaused) {
        return;
    }
    script = mark->script;
    partsLeft = 0;
    while ((startFrame = *(u8 *)(*(char **)&script)++) != -1) {
        if (script->value != -2) {
            if (startFrame == mark->frame) {
                StartHitMarkPart(script, (int)mark + 4, mark);
            } else if (startFrame > mark->frame) {
                partsLeft = 1;
            }
            *(int *)&script += 5;
        } else {
            thePartList = (HitMarkScriptBytes *)hitMarkPartLists[script->listNumber];
            *(int *)&script += 2;
            while ((listFrame = *(u8 *)(*(char **)&thePartList)++) != -1) {
                if (startFrame + listFrame == mark->frame) {
                    StartHitMarkPart(thePartList, (int)mark + 4, mark);
                } else if (startFrame + listFrame > mark->frame) {
                    partsLeft = 1;
                }
                *(int *)&thePartList += 5;
            }
        }
    }
    if (!partsLeft) {
        mark->flags = 0xffff;
    }
    mark->frame++;
}

/* WHAT IT DOES: Starts one picture of a hit mark.
 * HOW: Reads five bytes: the number of the picture plus 1, the shift to the side and up or down
 *      in steps of 8, the size in steps of 0x100, and the palette row in steps of 64. Shift and
 *      size grow with the size of the mark, and the size stops at 0x7fff. The shift to the side
 *      changes its sign when the mark is mirrored.
 * Entry: the five bytes, the point of the mark, and the mark's task.
 * Exit: nothing; a draw task shows the picture. */
/* @implements 0x004387DE ff7 StartHitMarkPart */
void StartHitMarkPart(HitMarkScriptBytes *reader, int place, HitMarkTask *mark)
{
    HitMarkTask *part;
    int size;

    part = (HitMarkTask *)&drawTasks[StartDrawTask((int)DrawHitMarkPart)];
    *(Block8 *)((char *)part + 4) = *(Block8 *)place;
    part->flags = reader->value - 1 | mark->flags;
    (*(int *)&reader)++;
    if (mark->flags & 0x100) {
        part->shiftX = -(reader->value * 8) * mark->size >> 12;
        (*(int *)&reader)++;
    } else {
        part->shiftX = reader->value * 8 * mark->size >> 12;
        (*(int *)&reader)++;
    }
    part->shiftY = reader->value * 8 * mark->size >> 12;
    (*(int *)&reader)++;
    part->depth = mark->depth;
    size = reader->value * 256 * mark->size >> 12;
    (*(int *)&reader)++;
    part->size = size <= 0x7fff ? size : 0x7fff;
    part->palette = reader->value * 64;
    (*(int *)&reader)++;
}

/* WHAT IT DOES: Draw task of one picture of a hit mark: shows the next frame of its sprite,
 *      turned to the camera.
 * HOW: Fills a sprite request with the colour 0x808080 and the hit mark's own palette. Picture
 *      8 is one of the others turned by 512, an eighth of a circle. A mirrored mark has the
 *      first row of its matrix negated. The billboard is set at the point, then shifted by the
 *      part's own shift. The task ends after the last frame of the sprite; the frame stands
 *      still while the battle is paused.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x00438926 ff7 DrawHitMarkPart */
void DrawHitMarkPart(void)
{
    EffectScratchWork *requestHeld;
    int pictureNumber;
    PsxTurnMatrix *matrix;
    HitMarkTask *part;

    part = (HitMarkTask *)&drawTasks[currentDrawTask];
    requestHeld = (EffectScratchWork *)GetScratchpad(0);
    requestHeld->z = 0x2c808080;
    requestHeld->spriteFrame = part->frame | 0x8000;
    requestHeld->spritePalette = part->palette;
    hitMarkMatrixScaleZ = part->size;
    hitMarkMatrixScaleY = hitMarkMatrixScaleZ;
    hitMarkMatrix = hitMarkMatrixScaleY;
    pictureNumber = part->flags & 0xff;
    if (pictureNumber != 8) {
        requestHeld->x = (int)GetSecondOfSet(hitMarkSprites[pictureNumber], hitMarkSet);
        requestHeld->y = (int)GetBattleTexture(3, battleResources);
        matrix = (PsxTurnMatrix *)&hitMarkMatrix;
    } else {
        requestHeld->x = (int)GetSecondOfSet(tiltedHitMarkSprite, hitMarkSet);
        requestHeld->y = (int)GetBattleTexture(3, battleResources);
        matrix = (PsxTurnMatrix *)((int)requestHeld + 16);
        *(Block30 *)matrix = *(Block30 *)&hitMarkMatrix;
        PsxRotMatrixZ(512, (PsxMatrix *)matrix);
    }
    if (part->flags & 0x100) {
        matrix->m00 = -matrix->m00;
        matrix->m01 = -matrix->m01;
        matrix->m02 = -matrix->m02;
    }
    PlaceBillboard((EffectScratchVector *)((int)part + 4), part->depth, (PsxMatrix *)matrix);
    matrix->transX += part->shiftX;
    matrix->transY += part->shiftY;
    PsxSetRotMatrix(matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)requestHeld, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused && requestHeld->x) {
        part->frame++;
        if (part->frame >= *(int *)((char *)*(int *)requestHeld->x + 4)) {
            part->flags = 0xffff;
        }
    }
}

/* WHAT IT DOES: Starts a hit mark on an actor with a given size.
 * HOW: Takes the place of the body part that effects are aimed at, and brings the mark nearer
 *      to the camera by the radius of the body.
 * Entry: the actor, the kind of the mark with its flags, and the size with 0x1000 for 1. The
 *        pictures must be loaded already.
 * Exit: nothing. */
/* @implements 0x00438B54 ff7 StartHitMarkScaled */
void StartHitMarkScaled(int actor, int kind, int size)
{
    int place[2];

    GetActorBonePosition(actor, battleActorStates[actor].centerPart, (PointWork *)place);
    StartHitMarkScript((int)place, kind, size, -battleActorStates[actor].bodyRadius);
}

/* WHAT IT DOES: Starts a hit mark of a given kind on an actor in its normal size.
 * HOW: Loads the pictures first when they are not there.
 * Entry: the actor, and the kind of the mark with its flags.
 * Exit: nothing. */
/* @implements 0x00438BA6 ff7 StartHitMark */
void StartHitMark(int actor, int kind)
{
    LoadHitMarkEffects();
    StartHitMarkScaled(actor, kind, 0x1000);
}

/* WHAT IT DOES: Starts a hit mark at a point in its normal size.
 * HOW: Loads the pictures first when they are not there.
 * Entry: a point of three short words, the kind of the mark with its flags, and the depth given
 *        to the billboard.
 * Exit: nothing. */
/* @implements 0x00438BC5 ff7 StartHitMarkAt */
void StartHitMarkAt(int place, int kind, int depth)
{
    LoadHitMarkEffects();
    StartHitMarkScript(place, kind, 0x1000, depth);
}
