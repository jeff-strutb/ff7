/* The snowfield: gusts that turn the player round, and the three markers the player can set. */
#include "world_models.h"

extern s16 snow_marker;
extern s16 snow_gust_turn;
extern s16 snow_gust_time;
extern s16 snow_gust_length;
extern s16 snow_gust_first_time;
extern s16 snow_gust_angle;

s32 GetWorldViewAngle(void);
Unit *AddWorldEntity(void);
void SelectPlayerEntity(void);
void SetActiveEntityModel(s32);
void TurnActiveEntity(s16);
void FaceActiveEntity(s16);
s16 GetActiveEntityFacing(void);
s32 SelectEntityByModel(s32);
void PlaceActiveEntity(VECTOR *);
void GetPlayerEntityPosition(VECTOR *);
s32 GetWorldRandom(void);
void RotateWorldOffset(SVECTOR *, s16);
void ShowSnowLayer(s32);

/*
 * @routine world 800B3044 ResetSnowfield
 * WHAT IT DOES: Starts the snowfield anew.
 * HOW: Keeps the number of the next marker and clears the times of the gust, so that the next frame chooses new ones.
 * Entry: the next marker, 0 to 2. Exit: nothing.
 */
void ResetSnowfield(s32 marker)
{
    snow_marker = marker;
    snow_gust_turn = snow_gust_time = snow_gust_length = snow_gust_first_time = snow_gust_angle = 0;
}

/*
 * @routine world 800B307C UpdateSnowfield
 * WHAT IT DOES: One frame of the snowfield.
 * HOW: A time runs down, while it is still long only as the player moves. When it comes to the length of the gust,
 *      both sheets of snow are shown; from then on the view turns by 16 a frame to a side chosen by chance, and the
 *      current model keeps the way it looked. At 0 new times are chosen. Between gusts the player can set the next of
 *      three markers, the models of kinds 21 to 23, 300 ahead in the direction of the view.
 * Entry: whether the player moves, whether a marker is wanted. Exit: how far the view is to turn.
 */
s32 UpdateSnowfield(s32 moves, s32 wants_marker)
{
    VECTOR place;
    SVECTOR step;
    s16 view;

    view = GetWorldViewAngle();
    if (snow_gust_time == snow_gust_length) {
        snow_gust_angle = GetActiveEntityFacing() + view;
        ShowSnowLayer(1);
        ShowSnowLayer(2);
    } else if (snow_gust_time < snow_gust_length) {
        TurnActiveEntity(snow_gust_angle - view);
    }
    snow_gust_time -= moves || snow_gust_time < snow_gust_length;
    if (snow_gust_time <= 0) {
        snow_gust_time = snow_gust_first_time = GetWorldRandom() + 128;
        snow_gust_length = (GetWorldRandom() >> 3) + 64;
        snow_gust_turn = ((GetWorldRandom() & 2) - 1) * 16;
    }
    if (snow_gust_time >= snow_gust_length && wants_marker) {
        if (!SelectEntityByModel(snow_marker + 21)) {
            AddWorldEntity();
            SetActiveEntityModel(snow_marker + 21);
        }
        snow_marker = (snow_marker + 1) % 3;
        step.vx = step.vy = 0;
        step.vz = 300;
        RotateWorldOffset(&step, -view);
        GetPlayerEntityPosition(&place);
        place.vx += step.vx;
        place.vz += step.vz;
        PlaceActiveEntity(&place);
        FaceActiveEntity(-view);
        SelectPlayerEntity();
    }
    return snow_gust_time < snow_gust_length ? snow_gust_turn : 0;
}

/*
 * @routine world 800B32F0 GetSnowMarker
 * WHAT IT DOES: Gives the number of the marker that is set next.
 * HOW: Reads it, for the save data.
 * Entry: nothing. Exit: 0 to 2.
 */
s32 GetSnowMarker(void)
{
    return snow_marker;
}
