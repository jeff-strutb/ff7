/* The routes and the enemies of a stage, brought from the stage's file into the form the game uses. */
#include "ff7.h"
#include "submar.h"

/*
 * @routine submar 800A4B50 LoadEnemyRoutes
 * WHAT IT DOES: Makes the points of the enemies' routes ready.
 * HOW: The places are given in cells. The number of the point that follows becomes its address; one above 128 stands
 *      for the first point.
 * Entry: the points. Exit: the points.
 */
void LoadEnemyRoutes(EnemyRoutePoint *point)
{
    u32 number;

    do {
        point->pos.vx = CELL_OF(point->pos.vx);
        point->pos.vy = CELL_OF(point->pos.vy);
        point->pos.vz = CELL_OF(point->pos.vz);
        number = (u32)point->next;
        if (number > WAYPOINTS) {
            number = 0;
        }
        point->next = &enemy_route_points[number];
        point++;
    } while (point < &enemy_route_points[WAYPOINTS]);
}

/*
 * @routine submar 800A4BBC PlaceEnemySubs
 * WHAT IT DOES: Puts the enemies at their first places.
 * HOW: Their places are given in cells, their models and points of the route by number. Those that move are counted
 *      and their hulls added up, for the end of the stage and the score.
 * Entry: the enemies' starts. Exit: enemy_subs and the counts.
 */
void PlaceEnemySubs(EnemySubStart *start)
{
    EnemySub *enemy;
    s32 row;
    s32 column;

    enemy = enemy_subs;
    enemy_sub_total[0] = 0;
    enemy_subs_sunk[0] = 0;
    enemy_subs_sinking[0] = 0;
    enemy_hull_total[0] = 0;
    do {
        enemy->pos.vx = CELL_OF(start->cell.vx);
        enemy->pos.vy = CELL_OF(start->cell.vy);
        enemy->pos.vz = CELL_OF(start->cell.vz);
        row = enemy->pos.vz >> 12;
        column = enemy->pos.vx >> 12;
        column = (column + 0x800) / 64;
        if (column < 0) {
            column = 0;
        }
        if (column > SEA_ROW - 1) {
            column = SEA_ROW - 1;
        }
        row = (0x800 - row) / 64;
        if (row < 0) {
            row = 0;
        }
        if (row > SEA_ROW - 1) {
            row = SEA_ROW - 1;
        }
        enemy->cell = row * SEA_ROW + column;
        enemy->hull = start->hull;
        enemy->rot.vx = start->rot.vx;
        enemy->rot.vy = start->rot.vy;
        enemy->rot.vz = start->rot.vz;
        enemy->speed = start->speed;
        enemy->targetSpeed = start->targetSpeed;
        enemy->flags = start->flags;
        if (start->flags & ENEMY_MOVES) {
            enemy->waypoint = &enemy_route_points[start->waypoint];
            enemy->model = &sub_models[start->model];
            enemy_sub_total[0]++;
            enemy_hull_total[0] += start->hull;
        }
        start++;
        enemy++;
    } while (enemy < &enemy_subs[ENEMY_SUBS]);
}
