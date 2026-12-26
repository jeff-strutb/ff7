/* Drawing the enemies: their models, the lines under them that show their depth, and the frames around them. */
#include "ff7.h"
#include "gte.h"
#include "submar.h"
#include "submar_gte.h"

#define ENEMIES_END (&enemy_subs[ENEMY_SUBS])
#define WORD_OF(member) (*(s32 *)&(member))
#define LINK_TO(entry) (((u32)(entry) << 8) >> 8)
#define LINE_END 0x55555555
#define FRAME(line) ((EnemyFrame *)(line))

/*
 * @routine submar 800A44A4 DrawEnemySubs
 * WHAT IT DOES: Draws the enemies that can be seen.
 * HOW: Those are the sinking ones, and the living ones in range whose alarm is on.
 * Entry: the enemies. Exit: the packets of their models; the camera's matrix is set again.
 */
void DrawEnemySubs(void)
{
    u8 *packet;
    EnemySub *enemy;

    packet = enemy_model_packets[sub_draw_buffer[0]];
    enemy = enemy_subs;
    do {
        if ((enemy->flags & ENEMY_SINKS) || ((enemy->flags & (ENEMY_MOVES | ENEMY_STOPPED)) &&
            (enemy->flags & ENEMY_IN_RANGE) && (enemy->alert & 0xF00))) {
            sub_model_place.vx = enemy->pos.vx >> 12;
            sub_model_place.vy = enemy->pos.vy >> 12;
            sub_model_place.vz = enemy->pos.vz >> 12;
            sub_model_turn.vx = enemy->rot.vx;
            sub_model_turn.vy = enemy->rot.vy;
            sub_model_turn.vz = enemy->rot.vz;
            packet = SubModelDraw(packet, enemy->model);
        }
        enemy++;
    } while (enemy < ENEMIES_END);
    gte_SetRotMatrix(&sub_camera_matrix);
    gte_SetTransMatrix(&sub_camera_matrix);
}

/*
 * @routine submar 800A4624 DrawEnemyDepthLines
 * WHAT IT DOES: Draws a line from the ground up to each enemy.
 * HOW: In pieces of 64, each of a colour that follows from its height. The alarm chooses between a strong or weak
 *      yellow and a green; one behind the player is blue. All pieces but the last are two dots wide at their end.
 * Entry: the camera's matrix is set. Exit: the packets in the order table.
 */
void DrawEnemyDepthLines(void)
{
    EnemySub *enemy;
    LINE_F3 *line;
    u32 *order;
    u32 y;
    u32 bottom;
    s32 x;
    u32 z;
    s32 point;
    u32 colour;
    s32 flags;

    enemy = enemy_subs;
    order = sub_order_tables[sub_draw_buffer[0]];
    line = (LINE_F3 *)enemy_line_packets[sub_draw_buffer[0]];
    do {
        if ((enemy->flags & (ENEMY_MOVES | ENEMY_STOPPED)) && (enemy->flags & ENEMY_IN_RANGE) &&
            (enemy->alert & 0xF00)) {
            z = enemy->pos.vz;
            z >>= 12;
            bottom = enemy->pos.vy >> 12;
            y = sea_cells[enemy->cell].ground;
            gte_ldVZ0(z);
            gte_ldVZ1(z);
            gte_ldVZ2(z);
            x = enemy->pos.vx >> 12;
            while (y > bottom) {
                gte_ldVXY0((y << 16) | (x & 0xFFFF));
                y -= 64;
                if (y <= bottom) {
                    y = bottom;
                }
                gte_ldVXY1((y << 16) | (x & 0xFFFF));
                gte_ldVXY2((y << 16) | (x & 0xFFFF));
                gte_rtpt();
                colour = (y >> 2) & 0xFF;
                if (enemy->aheadShare <= 0) {
                    colour = ((colour >> 1) + (colour >> 2)) << 16;
                } else {
                    switch (enemy->alert) {
                    case ALERT_LOCKED:
                        colour = (colour >> 1) + (colour >> 2);
                        break;
                    case ALERT_HIGH:
                        colour = (colour >> 1) | (colour >> 1 << 8);
                        break;
                    case ALERT_LOW:
                        colour = (colour >> 2) | (colour >> 2 << 8);
                        break;
                    case ALERT_FOUND:
                        colour = (colour >> 1) << 8;
                        break;
                    }
                }
                if (y != bottom) {
                    colour |= 0x4A000000;
                    WORD_OF(line->r0) = colour;
                    colour = LINE_END;
                    line->pad = colour;
                } else {
                    colour |= 0x42000000;
                    WORD_OF(line->r0) = colour;
                }
                gte_getflg(flags);
                gte_nop();
                if (flags >= 0) {
                    if (y != bottom) {
                        s32 depth, otherDepth;
                        u32 *entry;

                        gte_stsxy0_at(line, 8);
                        gte_getsxy1(point);
                        gte_nop();
                        WORD_OF(line->x1) = point;
                        point = ((u32)point >> 16 << 16) | (((s16)point + 2) & 0xFFFF);
                        WORD_OF(line->x2) = point;
                        gte_getsz12(otherDepth, depth);
                        gte_nop();
                        if (otherDepth < depth) {
                            depth = otherDepth;
                        }
                        depth >>= 2;
                        if (depth >= ORDER_ENTRIES) {
                            break;
                        }
                        entry = &order[depth];
                        line->tag = LINK_TO(*entry) | 0x5000000;
                        *entry = LINK_TO(line);
                        line++;
                    } else {
                        s32 depth, otherDepth;
                        u32 *entry;

                        gte_stsxy0_at(line, 8);
                        gte_stsxy1_at(line, 12);
                        gte_getsz12(otherDepth, depth);
                        gte_nop();
                        if (otherDepth < depth) {
                            depth = otherDepth;
                        }
                        depth >>= 2;
                        if (depth >= ORDER_ENTRIES) {
                            break;
                        }
                        entry = &order[depth];
                        line->tag = LINK_TO(*entry) | 0x3000000;
                        *entry = LINK_TO(line);
                        line = (LINE_F3 *)((LINE_F2 *)line + 1);
                    }
                }
            }
        }
        enemy++;
    } while (enemy < ENEMIES_END);
}

/*
 * @routine submar 800A4914 DrawEnemyFrames
 * WHAT IT DOES: Draws a square frame around every enemy whose alarm is on.
 * HOW: Two lines of three points make the square. The nearer the enemy, the larger it is, by a table of eight sizes.
 *      The alarm chooses the colour, and an enemy behind the player gets blue. The lines hang in a list of their own.
 * Entry: the camera's matrix is set. Exit: the list enemy_frame_packets.
 */
void DrawEnemyFrames(void)
{
    EnemySub *enemy;
    LINE_F3 *line;
    LINE_F3 *last;
    s32 word;
    s32 flags;
    s32 x, y;
    s16 size;
    s16 centreX, centreY;

    enemy = enemy_subs;
    last = enemy_frame_packets[sub_draw_buffer[0]];
    line = last;
    do {
        if (enemy->alert != 0) {
            word = (enemy->pos.vx >> 12 & 0xFFFF) | (enemy->pos.vy >> 12 << 16);
            gte_ldVXY0(word);
            word = enemy->pos.vz >> 12 & 0xFFFF;
            gte_ldVZ0(word);
            gte_rtps();
            gte_nop();
            switch (enemy->alert) {
            case ALERT_LOCKED:
                word = 0xC0;
                break;
            case ALERT_HIGH:
                word = 0x8080;
                break;
            case ALERT_LOW:
                word = 0x4040;
                break;
            case ALERT_FOUND:
                word = 0x8000;
                break;
            }
            if (enemy->aheadShare <= 0) {
                word = 0xC00000;
            }
            word |= 0x4A000000;
            WORD_OF(FRAME(line)->upper.r0) = word;
            WORD_OF(FRAME(line)->lower.r0) = word;
            FRAME(line)->upper.pad = LINE_END;
            FRAME(line)->lower.pad = LINE_END;
            gte_getflg(flags);
            gte_nop();
            if (flags >= 0) {
                gte_getsxy2(word);
                gte_nop();
                x = (s16)word;
                y = word >> 16;
                size = enemy->distance / 64;
                if (size > 7) {
                    size = 7;
                }
                if (size < 0) {
                    size = 0;
                }
                size = enemy_frame_sizes[size];
                centreX = x;
                centreY = y;
                line->tag = 0x5000000;
                line->x0 = centreX - size;
                line->y0 = centreY - size;
                line->y1 = centreY - size;
                line->x1 = centreX + size;
                line->x2 = centreX + size;
                line->y2 = centreY + size;
                last->tag = (((P_TAG *)last)->len << 24) | LINK_TO(line);
                last = line;
                line = last + 1;
                last[1].x0 = centreX - size;
                last[1].y0 = centreY - size;
                last[1].x1 = centreX - size;
                last[1].y1 = centreY + size;
                last[1].x2 = centreX + size;
                last[1].y2 = centreY + size;
                last[1].tag = 0x5000000;
                last->tag = (((P_TAG *)last)->len << 24) | LINK_TO(line);
                last = line;
                line = last + 1;
            }
        }
        enemy++;
    } while (enemy < ENEMIES_END);
    last->tag |= 0xFFFFFF;
}
