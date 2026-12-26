/* The arcade's score line, and the setting up of the motorcycle chase and its frames. */
#include "ff7.h"
#include "highway.h"

/*
 * @routine highway 800A34A4 DrawChaseArcadeScore
 * WHAT IT DOES: writes the arcade chase's score, high score and message on the screen.
 * HOW: numbers by their own routine, the words as pieces of a picture.
 * Entry: frame = the frame that is being made; chase_high_score, chase_score, chase_message. Exit: polygons in the frame.
 */
void DrawChaseArcadeScore(Frame *frame)
{
    DrawChaseSmallNumber(frame, chase_high_score, 85, 24, 1);
    DrawChasePicture(frame, 2, 18, 20, 108, 20, 0, 32, 108, 20, 0);
    DrawChaseLargeNumber(frame, chase_score, 248, 26, 1);
    DrawChasePicture(frame, 1, 200, 20, 109, 27, 0, 0, 109, 27, 0);
    if (chase_message == 1) {
        DrawChasePicture(frame, 1, 100, 80, 118, 58, 0, 60, 118, 58, 0);
    }
    if (chase_message == 2) {
        DrawChasePicture(frame, 1, 100, 80, 117, 56, 130, 60, 117, 56, 0);
    }
    if (chase_message == 3) {
        DrawChasePicture(frame, 1, 100, 80, 115, 62, 0, 129, 115, 62, 0);
    }
}

/*
 * @routine highway 800A3668 SetUpChase
 * WHAT IT DOES: sets up everything the chase needs: objects, models, riders, camera, sky and the first 80 pieces of
 *               road.
 * HOW: calls the parts one after another; the corners of a road edge get their heights, 0 for the road and 90 up for
 *      the walls. The pieces' wall pictures repeat after eight.
 * Entry: the files are in memory. Exit: the chase can begin.
 */
void SetUpChase(void)
{
    s32 i;

    SetDrawMode(&chase_draw_mode, 0, 1, GetTPage(1, 1, 0x300, 0), NULL);
    ClearChaseObjects();
    ShareChaseFastRam();
    OpenChaseModels();
    for (i = 0; i < 181; i++) {
        chase_models[i] = MakeChaseModel(i);
    }
    ClearChasePad();
    StartHighwayActors();
    StartRoad();
    MakeChaseViewPlanes();
    SetUpChaseCamera();
    ResetHighwayGame();
    MakeHighwayBackdrop();
    SetUpRiderModels();
    ResetHighwayEffects();
    chase_camera->corners[0].vy = 0;
    chase_camera->corners[0].vz = 0;
    chase_camera->corners[1].vy = 0;
    chase_camera->corners[1].vz = 0;
    chase_camera->corners[2].vy = -90;
    chase_camera->corners[2].vz = 0;
    chase_camera->corners[3].vy = -90;
    chase_camera->corners[3].vz = 0;
    for (i = 0; i < ROAD_PIECES; i++) {
        road_pieces[i].pictures[3] = i % 8;
        LayRoadPiece();
        road_pieces_passed++;
    }
}

/*
 * @routine highway 800A37C4 SetUpChaseFrames
 * WHAT IT DOES: sets up the two frames and the processors that draw.
 * HOW: each frame is drawn while the other is shown, 320 by 240, one below the other in the picture memory. The view's
 *      middle is the screen's, its distance 300; the light fades between 6500 and 11500.
 * Entry: nothing. Exit: chase_frames, chase_frame = the first frame.
 */
void SetUpChaseFrames(void)
{
    SetDefDrawEnv(&chase_frames[0].draw, 0, 0, 320, 240);
    SetDefDispEnv(&chase_frames[0].disp, 0, 240, 320, 240);
    SetDefDrawEnv(&chase_frames[1].draw, 0, 240, 320, 240);
    SetDefDispEnv(&chase_frames[1].disp, 0, 0, 320, 240);
    chase_frames[0].draw.isbg = 0;
    chase_frames[1].draw.isbg = 0;
    chase_frames[0].draw.r0 = 0;
    chase_frames[0].draw.g0 = 0;
    chase_frames[0].draw.b0 = 0;
    chase_frames[1].draw.r0 = 0;
    chase_frames[1].draw.g0 = 0;
    chase_frames[1].draw.b0 = 0;
    SetGeomOffset(160, 120);
    SetGeomScreen(300);
    SetDispMask(1);
    SetBackColor(128, 128, 128);
    SetFarColor(0, 0, 0);
    SetFogNearFar(6500, 11500, 300);
    SetUpChasePolygons(&chase_frames[0].packets);
    SetUpChasePolygons(&chase_frames[1].packets);
    FreeChasePolygons(&chase_frames[0].packets);
    FreeChasePolygons(&chase_frames[1].packets);
    ClearOTagR(chase_frames[0].mainOt, 0x1000);
    ClearOTagR(chase_frames[1].mainOt, 0x1000);
    ClearOTagR(chase_frames[0].farOt, 20);
    ClearOTagR(chase_frames[1].farOt, 20);
    ClearOTagR(chase_frames[0].topOt, 10);
    ClearOTagR(chase_frames[1].topOt, 10);
    chase_frame = &chase_frames[0];
}

/*
 * @routine highway 800A397C EmptyChaseFrame
 * WHAT IT DOES: empties the frame that is being made.
 * HOW: clears its three drawing orders and frees all its polygons.
 * Entry: chase_frame = the frame. Exit: the frame is empty.
 */
void EmptyChaseFrame(void)
{
    ClearOTagR(chase_frame->mainOt, 0x1000);
    ClearOTagR(chase_frame->farOt, 20);
    ClearOTagR(chase_frame->topOt, 10);
    FreeChasePolygons(&chase_frame->packets);
}

/* makes every polygon of one list ready */
#define MAKE_READY(set, list, count) \
    do { \
        for (i = 0; i < (count); i++) { \
            set(&(list)[i]); \
        } \
    } while (0)

/*
 * @routine highway 800A39E0 SetUpChasePolygons
 * WHAT IT DOES: makes the polygons of a frame ready once, each of its kind.
 * HOW: one loop for each kind.
 * Entry: packets = the frame's polygons. Exit: their lengths and codes are set.
 */
void SetUpChasePolygons(Packets *packets)
{
    s32 i;

    MAKE_READY(SetPolyG3, packets->g3s, 2500);
    MAKE_READY(SetPolyG4, packets->g4s, 2);
    MAKE_READY(SetPolyFT3, packets->ft3s, 800);
    MAKE_READY(SetPolyFT4, packets->ft4s, 800);
}

/*
 * @routine highway 800A3AA0 FreeChasePolygons
 * WHAT IT DOES: frees all polygons of a frame.
 * HOW: sets the pointer to the next free one of each kind to the first. Three kinds share the first room, two have none.
 * Entry: packets = the frame's polygons. Exit: its eight pointers.
 */
void FreeChasePolygons(Packets *packets)
{
    packets->f3 = packets->g3s;
    packets->f4 = packets->g3s;
    packets->g3 = packets->g3s;
    packets->g4 = packets->g4s;
    packets->ft3 = packets->ft3s;
    packets->ft4 = packets->ft4s;
    packets->gt3 = packets + 1;
    packets->gt4 = packets + 1;
}
