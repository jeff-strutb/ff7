/* Lays the road of the motorcycle chase ahead of the riders and finds places on it. */
#include "ff7.h"
#include "highway.h"

/* takes two angles to the same turn of the circle, so that the way between them is the short one */
#define NEAR_ANGLES(from, to) \
    if ((to) - (from) > 0x800) { \
        (from) += 0x1000; \
    } \
    if ((from) - (to) > 0x800) { \
        (to) += 0x1000; \
    }

/*
 * @routine highway 800A5BA8 StartRoad
 * WHAT IT DOES: makes ready to lay the road from its beginning.
 * HOW: takes the story's or the arcade's course and picture patterns and clears all that the laying keeps.
 * Entry: chase_in_arcade = the kind of chase. Exit: the globals of LayRoadPiece.
 */
void StartRoad(void)
{
    s32 i, j;
    s32 arcade;

    SetUpThingRows();
    arcade = chase_in_arcade;
    if (arcade == 0) {
        next_course_step = story_course;
    }
    if (arcade == 1) {
        next_course_step = arcade_course;
    }
    road_heading = 0;
    step_turn_gained = 0;
    road_end_pos.vx = 0;
    road_end_pos.vy = 0;
    road_end_pos.vz = 0;
    new_step_due = 1;
    course_steps_begun = 0;
    turn_per_piece = 0;
    road_heading = 0;
    step_end_pitch = 0;
    step_start_pitch = 0;
    pitch_per_piece = 0;
    step_pitch_gained = 0;
    step_end_roll = 0;
    step_start_roll = 0;
    roll_per_piece = 0;
    step_roll_gained = 0;
    if (arcade == 0) {
        road_patterns = story_road_patterns;
    }
    if (arcade == 1) {
        road_patterns = arcade_road_patterns;
    }
    pattern_length = 0;
    pattern_length_copy = 0;
    pattern_place = 0;
    pattern_place_copy = 0;
    for (i = 0; i < ROAD_PIECES; i++) {
        for (j = 9; j >= 0; j--) {
            road_pieces[i].pictures[j] = 0;
        }
    }
    for (i = 0; i < 10; i++) {
        row_places[i].vx = 0;
        row_places[i].vy = 0;
        row_places[i].vz = 0;
    }
    tunnel_laid = 0;
}

/*
 * @routine highway 800A5D6C LayRoadPiece
 * WHAT IT DOES: lays the next piece of road.
 * HOW: when a course step is over it begins the next: a bend's turn for each piece comes from the step's length
 *      number, and pitch and roll go evenly from their old value to the step's. The piece's picture comes from the
 *      step's pattern, which repeats; from picture 4 on, the tunnel's mouth, all pieces have the tunnel's mark. The road
 *      goes on by 256 in its new direction, and the things beside it are made.
 * Entry: next_road_piece = the piece, next_course_step = the next course step. Exit: the piece; next_road_piece is one further.
 */
void LayRoadPiece(void)
{
    SVECTOR forward = {0, 0, 256, 0};
    SVECTOR step = {0, 0, 256, 0};
    SVECTOR turn = {0, 0, 0, 0};
    MATRIX matrix;
    s32 pitch, roll;
    s32 length;
    s32 radius;
    s32 offset;

    if (new_step_due) {
        step_start_roll = step_end_roll;
        step_roll_gained = 0;
        step_start_pitch = step_end_pitch;
        step_pitch_gained = 0;
        step_pieces_left = next_course_step->count;
        step_bend = next_course_step->bend;
        step_width = next_course_step->width;
        step_end_pitch = next_course_step->pitch;
        step_end_roll = next_course_step->roll;
        step_pattern = next_course_step->pattern;
        length = next_course_step->length;
        radius = csqrt((length * length << 12) - 0x400);
        pitch_per_piece = ((step_end_pitch - step_start_pitch) << 16) / step_pieces_left;
        roll_per_piece = ((step_end_roll - step_start_roll) << 16) / step_pieces_left;
        turn_per_piece = ratan2(0x800, radius) * 2;
        new_step_due = 0;
        step_turn_gained = 0;
        course_step_length = length;
        pattern_place = 0;
        pattern_place_copy = 0;
        pattern_length = *(road_patterns + step_pattern + 1);
        pattern_length_copy = *(road_patterns + step_pattern + 1);
        offset = *(road_patterns + *road_patterns + step_pattern * 2 + 1);
        step_road_pattern = road_patterns + offset;
        step_road_pattern_copy = road_patterns + offset;
        next_course_step++;
        course_steps_begun++;
    }
    pattern_place++;
    pattern_place = pattern_place % pattern_length;
    pattern_place_copy++;
    pattern_place_copy = pattern_place_copy % pattern_length;
    road_pieces[next_road_piece].pictures[0] = step_road_pattern[pattern_place];
    if (tunnel_laid == 1) {
        road_pieces[next_road_piece].pictures[9] = 1;
    }
    if (road_pieces[next_road_piece].pictures[0] == 4) {
        tunnel_laid = 1;
    }
    if (step_bend == 1) {
        road_heading += turn_per_piece;
        step_turn_gained += turn_per_piece;
    }
    if (step_bend == 2) {
        road_heading -= turn_per_piece;
        step_turn_gained += turn_per_piece;
    }
    step_pieces_left--;
    if (!step_pieces_left) {
        new_step_due = 1;
    }
    if (road_heading < 0) {
        road_heading += 0x1000;
    }
    road_heading %= 0x1000;
    step_roll_gained += roll_per_piece;
    roll = step_start_roll + (step_roll_gained >> 16);
    step_pitch_gained += pitch_per_piece;
    pitch = step_start_pitch + (step_pitch_gained >> 16);
    turn.vx = pitch;
    turn.vy = road_heading;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &matrix);
    ApplyMatrixSV(&matrix, &forward, &step);
    road_end_pos.vx += step.vx;
    road_end_pos.vy += step.vy;
    road_end_pos.vz += step.vz;
    road_pieces[next_road_piece].pos.vx = road_end_pos.vx;
    road_pieces[next_road_piece].pos.vy = road_end_pos.vy;
    road_pieces[next_road_piece].pos.vz = road_end_pos.vz;
    road_pieces[next_road_piece].length = course_step_length;
    road_pieces[next_road_piece].bend = step_bend;
    road_pieces[next_road_piece].width = step_width;
    road_pieces[next_road_piece].turn.vx = 0;
    road_pieces[next_road_piece].turn.vy = road_heading;
    road_pieces[next_road_piece].turn.vz = roll;
    RotMatrix(&road_pieces[next_road_piece].turn, &road_pieces[next_road_piece].matrix);
    road_pieces[next_road_piece].turn.vx = pitch;
    MakeRoadThings();
    next_road_piece = (next_road_piece + 1) % ROAD_PIECES;
}

/*
 * @routine highway 800A64B0 RemoveRoadThings
 * WHAT IT DOES: takes away the things beside the piece of road that is laid anew next.
 * HOW: gives each object back.
 * Entry: next_road_piece = the piece. Exit: it has no things.
 */
void RemoveRoadThings(void)
{
    s32 i;

    for (i = 0; i < road_pieces[next_road_piece].thingCount; i++) {
        RemoveChaseObject(road_pieces[next_road_piece].things[i]);
    }
    road_pieces[next_road_piece].thingCount = 0;
}

/*
 * @routine highway 800A65B4 FindRoadPlace
 * WHAT IT DOES: finds the place in the world of a place on the road.
 * HOW: turns the way to the side with the piece and with the next one and goes between the two as far as the place
 *      says. The side is multiplied by 0x40000 for the turn, to lose less.
 * Entry: place = the place along the road, 0x100 for a piece, side = the way from its middle, pos = room for the
 *        result. Exit: pos.
 */
void FindRoadPlace(s32 place, s32 side, VECTOR *pos)
{
    RoadPiece *piece;
    RoadPiece *next;
    s32 n;
    s32 part;

    n = place >> 8;
    part = place & 0xFF;
    chase_work_ram->side.vx = side << 18;
    chase_work_ram->side.vy = 0;
    chase_work_ram->side.vz = 0;
    piece = &road_pieces[n % ROAD_PIECES];
    next = &road_pieces[(n + 1) % ROAD_PIECES];
    ApplyMatrixLV(&piece->matrix, &chase_work_ram->side, &chase_work_ram->here);
    ApplyMatrixLV(&next->matrix, &chase_work_ram->side, &chase_work_ram->ahead);
    chase_work_ram->from.vx = piece->pos.vx + (chase_work_ram->here.vx >> 18);
    chase_work_ram->from.vy = piece->pos.vy + (chase_work_ram->here.vy >> 18);
    chase_work_ram->from.vz = piece->pos.vz + (chase_work_ram->here.vz >> 18);
    chase_work_ram->to.vx = next->pos.vx + (chase_work_ram->ahead.vx >> 18);
    chase_work_ram->to.vy = next->pos.vy + (chase_work_ram->ahead.vy >> 18);
    chase_work_ram->to.vz = next->pos.vz + (chase_work_ram->ahead.vz >> 18);
    pos->vx = ((chase_work_ram->to.vx - chase_work_ram->from.vx) * part >> 8) + chase_work_ram->from.vx;
    pos->vy = ((chase_work_ram->to.vy - chase_work_ram->from.vy) * part >> 8) + chase_work_ram->from.vy;
    pos->vz = ((chase_work_ram->to.vz - chase_work_ram->from.vz) * part >> 8) + chase_work_ram->from.vz;
}

/*
 * @routine highway 800A67B8 FindRoadPlaceAndTurn
 * WHAT IT DOES: finds the place in the world and the three angles of a place on the road.
 * HOW: as FindRoadPlace; each angle goes the short way from the piece's to the next one's.
 * Entry: place, side, pos as there, turn = room for the angles. Exit: pos, turn.
 */
void FindRoadPlaceAndTurn(s32 place, s32 side, VECTOR *pos, SVECTOR *turn)
{
    RoadPiece *piece;
    RoadPiece *next;
    s32 n;
    s32 part;
    s16 from, to;

    n = place >> 8;
    part = place & 0xFF;
    chase_work_ram->side.vx = side << 18;
    chase_work_ram->side.vy = 0;
    chase_work_ram->side.vz = 0;
    piece = &road_pieces[n % ROAD_PIECES];
    next = &road_pieces[(n + 1) % ROAD_PIECES];
    ApplyMatrixLV(&piece->matrix, &chase_work_ram->side, &chase_work_ram->here);
    ApplyMatrixLV(&next->matrix, &chase_work_ram->side, &chase_work_ram->ahead);
    chase_work_ram->from.vx = piece->pos.vx + (chase_work_ram->here.vx >> 18);
    chase_work_ram->from.vy = piece->pos.vy + (chase_work_ram->here.vy >> 18);
    chase_work_ram->from.vz = piece->pos.vz + (chase_work_ram->here.vz >> 18);
    chase_work_ram->to.vx = next->pos.vx + (chase_work_ram->ahead.vx >> 18);
    chase_work_ram->to.vy = next->pos.vy + (chase_work_ram->ahead.vy >> 18);
    chase_work_ram->to.vz = next->pos.vz + (chase_work_ram->ahead.vz >> 18);
    pos->vx = ((chase_work_ram->to.vx - chase_work_ram->from.vx) * part >> 8) + chase_work_ram->from.vx;
    pos->vy = ((chase_work_ram->to.vy - chase_work_ram->from.vy) * part >> 8) + chase_work_ram->from.vy;
    pos->vz = ((chase_work_ram->to.vz - chase_work_ram->from.vz) * part >> 8) + chase_work_ram->from.vz;
    turn->vx = piece->turn.vx;
    turn->vy = piece->turn.vy;
    turn->vz = piece->turn.vz;
    to = next->turn.vx;
    from = piece->turn.vx;
    NEAR_ANGLES(from, to)
    turn->vx += (to - from) * part >> 8;
    to = next->turn.vy;
    from = piece->turn.vy;
    NEAR_ANGLES(from, to)
    turn->vy += (to - from) * part >> 8;
    to = next->turn.vz;
    from = piece->turn.vz;
    NEAR_ANGLES(from, to)
    turn->vz += (to - from) * part >> 8;
}

/*
 * @routine highway 800A6B18 FindRoadPlaceAndHeading
 * WHAT IT DOES: finds the place in the world of a place on the road, its pitch and its direction, without the roll.
 * HOW: as FindRoadPlaceAndTurn, with the side multiplied by 0x10000 for the turn, so that it may lie further out.
 * Entry: as there. Exit: pos, turn with vz 0.
 */
void FindRoadPlaceAndHeading(s32 place, s32 side, VECTOR *pos, SVECTOR *turn)
{
    RoadPiece *piece;
    RoadPiece *next;
    s32 n;
    s32 part;
    s16 from, to;

    n = place >> 8;
    part = place & 0xFF;
    chase_work_ram->side.vx = side << 16;
    chase_work_ram->side.vy = 0;
    chase_work_ram->side.vz = 0;
    piece = &road_pieces[n % ROAD_PIECES];
    next = &road_pieces[(n + 1) % ROAD_PIECES];
    ApplyMatrixLV(&piece->matrix, &chase_work_ram->side, &chase_work_ram->here);
    ApplyMatrixLV(&next->matrix, &chase_work_ram->side, &chase_work_ram->ahead);
    chase_work_ram->from.vx = piece->pos.vx + (chase_work_ram->here.vx >> 16);
    chase_work_ram->from.vy = piece->pos.vy + (chase_work_ram->here.vy >> 16);
    chase_work_ram->from.vz = piece->pos.vz + (chase_work_ram->here.vz >> 16);
    chase_work_ram->to.vx = next->pos.vx + (chase_work_ram->ahead.vx >> 16);
    chase_work_ram->to.vy = next->pos.vy + (chase_work_ram->ahead.vy >> 16);
    chase_work_ram->to.vz = next->pos.vz + (chase_work_ram->ahead.vz >> 16);
    pos->vx = ((chase_work_ram->to.vx - chase_work_ram->from.vx) * part >> 8) + chase_work_ram->from.vx;
    pos->vy = ((chase_work_ram->to.vy - chase_work_ram->from.vy) * part >> 8) + chase_work_ram->from.vy;
    pos->vz = ((chase_work_ram->to.vz - chase_work_ram->from.vz) * part >> 8) + chase_work_ram->from.vz;
    turn->vx = piece->turn.vx;
    turn->vy = piece->turn.vy;
    turn->vz = 0;
    to = next->turn.vx;
    from = piece->turn.vx;
    NEAR_ANGLES(from, to)
    turn->vx += (to - from) * part >> 8;
    to = next->turn.vy;
    from = piece->turn.vy;
    NEAR_ANGLES(from, to)
    turn->vy += (to - from) * part >> 8;
}

/*
 * @routine highway 800A6E00 MakeRoadThings
 * WHAT IT DOES: makes the things that stand beside the piece of road that is being laid.
 * HOW: ten rows of things each say what they have for the piece: a model, the way to the side, the way down, an angle
 *      and flags. Flag 2 without a model only notes the place; flag 1 takes the height that was noted, so that a row of
 *      pillars does not follow the road up and down. Rows 0 to 5 stand upright, the others lean with the road.
 * Entry: next_road_piece = the piece. Exit: its things.
 */
void MakeRoadThings(void)
{
    VECTOR pos;
    SVECTOR turn;
    s32 count = 0;
    SVECTOR unused = {0, 0, 0, 0};
    u8 kind;
    s16 side;
    s16 drop;
    s16 flags;
    s16 angle;
    s32 row;

    for (row = 0; row < 10; row++) {
        StepThingRow(row, &kind, &side, &drop, &flags, &angle);
        if (!kind && flags & 2) {
            FindRoadPlaceAndHeading(next_road_piece << 8, side, &pos, &turn);
            row_places[row].vx = pos.vx;
            row_places[row].vy = pos.vy;
            row_places[row].vz = pos.vz;
        }
        if (kind) {
            if (row < 6) {
                FindRoadPlaceAndHeading(next_road_piece << 8, side, &pos, &turn);
                turn.vx = 0;
                turn.vy += angle;
                turn.vz = 0;
            } else {
                FindRoadPlaceAndTurn(next_road_piece << 8, side, &pos, &turn);
                turn.vy += angle;
            }
            if (flags & 1) {
                pos.vy = row_places[row].vy - drop;
            } else {
                pos.vy = pos.vy - drop;
            }
            road_pieces[next_road_piece].things[count] = MakeChaseObjectFromVectors(kind, &chase_root_object, &pos, &turn);
            road_pieces[next_road_piece].thingCount++;
            count++;
        }
    }
}
