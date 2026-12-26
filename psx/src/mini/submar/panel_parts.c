/* The parts of the panel that come and go, and the numbers shown when a stage is over. */
#include "ff7.h"
#include "submar.h"

#define EMPTY_DIGIT 12               /* the place of the blank among the pictures of the digits */

#define SHOW_DIGIT(sprite) \
    digit = number; \
    if (digit == 0 && leading == 1) { \
        digit = EMPTY_DIGIT; \
    } else { \
        leading = 0; \
    } \
    (sprite).u0 = digit * 16

/*
 * @routine submar 800A6158 SetSubScoreDigits
 * WHAT IT DOES: Works out the score and writes it into the result's packets.
 * HOW: The hull the enemies lost, the player's own hull and the time left are added up, and 100 is taken off for
 *      each torpedo that missed. The score is kept to 0-99999 and its leading zeros stay blank.
 * Entry: the enemies, the player. Exit: the last five packets of message_score.
 */
void SetSubScoreDigits(void)
{
    EnemySub *enemy;
    s32 score;
    s32 number;
    s32 digit;
    s32 leading;

    score = 0;
    enemy = enemy_subs;
    do {
        if (enemy->flags & (ENEMY_MOVES | ENEMY_STOPPED)) {
            score += enemy->hull;
        }
        enemy++;
    } while (enemy < &enemy_subs[ENEMY_SUBS]);
    score = enemy_hull_total[0] - score;
    score += player_sub.hull;
    score += sub_time_bonus;
    score -= torpedoes_missed * 100;
    if (score < 0) {
        score = 0;
    }
    if (score > 99999) {
        score = 99999;
    }
    leading = 1;
    number = score / 10000;
    SHOW_DIGIT(message_score[5]);
    score -= number * 10000;
    number = score / 1000;
    SHOW_DIGIT(message_score[6]);
    score -= number * 1000;
    number = score / 100;
    SHOW_DIGIT(message_score[7]);
    score -= number * 100;
    number = score / 10;
    SHOW_DIGIT(message_score[8]);
    number = score - number * 10;
    message_score[9].u0 = number * 16;
}

/*
 * @routine submar 800A6384 SetSubTargetDigits
 * WHAT IT DOES: Writes the number of enemies sunk into the result's packets.
 * HOW: Those that still sink count too.
 * Entry: the counts. Exit: two packets of message_targets.
 */
void SetSubTargetDigits(void)
{
    s32 count;
    s32 digit;

    count = enemy_subs_sunk[0] + enemy_subs_sinking[0];
    digit = count / 10;
    message_targets[6].u0 = digit * 16;
    digit = count - digit * 10;
    message_targets[7].u0 = digit * 16;
}

/*
 * @routine submar 800A63E4 SubQuitAnswerShow
 * WHAT IT DOES: Shows which answer to the question whether to quit is chosen.
 * HOW: The chosen word is bright, the other one dark.
 * Entry: not 0 for yes. Exit: the colours of two packets of message_quit.
 */
void SubQuitAnswerShow(s32 yes)
{
    s32 yesColour;
    s32 noColour;

    yesColour = 0x64808080;
    noColour = 0x64202020;
    if (yes == 0) {
        yesColour = 0x64202020;
        noColour = 0x64808080;
    }
    *(s32 *)&message_quit[5].r0 = yesColour;
    *(s32 *)&message_quit[7].r0 = noColour;
}

/*
 * @routine submar 800A6420 SubPanelPartShow
 * WHAT IT DOES: Shows a part of the panel, or takes it away.
 * HOW: Each part has an entry of its own in the panel's order table. The entry is emptied first; to show the part its
 *      chain of packets is put in.
 * Entry: the part, 0-19; 1 to show it. Exit: the order table panel_order_table.
 */
void SubPanelPartShow(s32 layer, s32 on)
{
    u32 *first;
    u32 *last;

    if ((u32)layer < 20) {
        setaddr(&panel_order_table[layer], &panel_order_table[layer + 1]);
        if (on == 1) {
            first = panel_parts[layer].first;
            last = panel_parts[layer].last;
            if (first != NULL && last != NULL) {
                addPrims(&panel_order_table[layer], first, last);
            }
        }
    }
}

/*
 * @routine submar 800A64C0 SubMessageShow
 * WHAT IT DOES: Shows one of the messages in the middle of the picture, or none.
 * HOW: As for a part of the panel, but the entry is always the same one.
 * Entry: the message; 0 for none. Exit: entry 16 of the order table panel_order_table.
 */
void SubMessageShow(s32 message)
{
    u32 *first;
    u32 *last;

    setaddr(&panel_order_table[16], &panel_order_table[17]);
    if (message != 0) {
        first = panel_messages[message].first;
        last = panel_messages[message].last;
        if (first != NULL && last != NULL) {
            addPrims(&panel_order_table[16], first, last);
        }
    }
}

/*
 * @routine submar 800A6548 SubSecondMessageShow
 * WHAT IT DOES: Shows a second message beside the first one, or none.
 * HOW: As the routine before, with the entry that follows.
 * Entry: the message; 0 for none. Exit: entry 17 of the order table panel_order_table.
 */
void SubSecondMessageShow(s32 message)
{
    u32 *first;
    u32 *last;

    setaddr(&panel_order_table[17], &panel_order_table[18]);
    if (message != 0) {
        first = panel_messages[message].first;
        last = panel_messages[message].last;
        if (first != NULL && last != NULL) {
            addPrims(&panel_order_table[17], first, last);
        }
    }
}
