/* Opcodes that move the view over the field, and the one that shuts the ways out. */
#include "ff7.h"
#include "script_engine.h"

/* How the view moves. */
enum {
    SCROLL_PLAYER,          /* follows the player's model */
    SCROLL_MODEL,           /* stays with a model */
    SCROLL_MODEL_EVEN,      /* goes to a model, all steps alike */
    SCROLL_MODEL_SMOOTH,    /* goes to a model, slow at both ends */
    SCROLL_POINT,           /* stays at a point */
    SCROLL_POINT_EVEN,
    SCROLL_POINT_SMOOTH
};

#define SCROLL_DONE 2

/*
 * @routine field 800CD0C4 SwitchGatewaysOpcode
 * WHAT IT DOES: Opcode D2, mpjpo: shuts the lines that lead to other fields, or opens them.
 * HOW: Puts the argument in the state of the field; 0 is open.
 * Entry: nothing. Exit: goes on.
 */
s32 SwitchGatewaysOpcode(void)
{
    TRACE_OPCODE("mpjpo", 0)
    STATE->gatewaysOff = ARGUMENT(1);
    PLACE += 2;
    return GO_ON;
}

/*
 * @routine field 800CD16C ScrollToPointOpcode
 * WHAT IT DOES: Opcode 64, scr2d: puts the view at a point at once.
 * HOW: The two arguments are the point; the view stays there.
 * Entry: nothing. Exit: goes on.
 */
s32 ScrollToPointOpcode(void)
{
    TRACE_OPCODE("scr2d", 5)
    STATE->scrollMode = SCROLL_POINT;
    STATE->scrollToX = ReadFieldArgumentWord(1, 2);
    STATE->scrollToY = ReadFieldArgumentWord(2, 4);
    STATE->scrollState = 0;
    PLACE += 6;
    return GO_ON;
}

/*
 * @routine field 800CD214 ScrollToPlayerOpcode
 * WHAT IT DOES: Opcode 62, scrlc: moves the view to the player's model.
 * HOW: The arguments are the number of steps and the way to move.
 * Entry: nothing. Exit: goes on.
 */
s32 ScrollToPlayerOpcode(void)
{
    TRACE_OPCODE("scrlc", 0)
    STATE->scrollMode = ARGUMENT(4);
    STATE->scrollModel = STATE->playerSlot;
    STATE->scrollSteps = ReadFieldArgumentWord(2, 2);
    STATE->scrollState = 0;
    PLACE += 5;
    return GO_ON;
}

/*
 * @routine field 800CD2E8 ScrollToEntityOpcode
 * WHAT IT DOES: Opcode 63, scrla: moves the view to the model of an entity.
 * HOW: The arguments are the number of steps, the entity and the way to move. An entity without a model is ignored.
 * Entry: nothing. Exit: goes on.
 */
s32 ScrollToEntityOpcode(void)
{
    s16 entity;

    TRACE_OPCODE("scrla", 0)
    entity = ARGUMENT(4);
    if (entityModel[entity] != NOBODY) {
        STATE->scrollMode = ARGUMENT(5);
        STATE->scrollModel = entityModel[entity];
        STATE->scrollSteps = ReadFieldArgumentWord(2, 2);
        STATE->scrollState = 0;
    }
    PLACE += 6;
    return GO_ON;
}

/*
 * @routine field 800CD3F0 ScrollToPartyMemberOpcode
 * WHAT IT DOES: Opcode 6F, scrlp: moves the view to the model of a member of the party.
 * HOW: The arguments are the number of steps, the place in the party and the way to move. For an empty place it asks
 *      for the model of entity 255, which lies behind the table.
 * Entry: nothing. Exit: goes on.
 */
s32 ScrollToPartyMemberOpcode(void)
{
    s16 entity;
    u8 character;

    TRACE_OPCODE("scrlp", 0)
    character = savedGame.fieldParty[ARGUMENT(4)];
    if (character == EMPTY) {
        entity = NOBODY;
    } else {
        entity = characterEntity[character];
    }
    if (entityModel[entity] != NOBODY) {
        STATE->scrollMode = ARGUMENT(5);
        STATE->scrollModel = entityModel[entity];
        STATE->scrollSteps = ReadFieldArgumentWord(2, 2);
        STATE->scrollState = 0;
    }
    PLACE += 6;
    return GO_ON;
}

/*
 * @routine field 800CD554 EndScrollOpcode
 * WHAT IT DOES: Opcode 65, scrcc: lets the view follow the player's model again.
 * HOW: Sets the way to move to 0.
 * Entry: nothing. Exit: goes on.
 */
s32 EndScrollOpcode(void)
{
    TRACE_OPCODE("scrcc", 0)
    STATE->scrollMode = SCROLL_PLAYER;
    STATE->scrollModel = STATE->playerSlot;
    STATE->scrollState = 0;
    PLACE += 1;
    return GO_ON;
}

/*
 * @routine field 800CD5F0 ScrollToPointSmoothOpcode
 * WHAT IT DOES: Opcode 66, scr2dc: moves the view to a point, slow at both ends.
 * HOW: The arguments are the point and the number of steps.
 * Entry: nothing. Exit: goes on.
 */
s32 ScrollToPointSmoothOpcode(void)
{
    TRACE_OPCODE("scr2dc", 8)
    STATE->scrollMode = SCROLL_POINT_SMOOTH;
    STATE->scrollToX = ReadFieldArgumentWord(1, 3);
    STATE->scrollToY = ReadFieldArgumentWord(2, 5);
    STATE->scrollSteps = ReadFieldArgumentWord(4, 7);
    STATE->scrollState = 0;
    PLACE += 9;
    return GO_ON;
}

/*
 * @routine field 800CD6B0 ScrollToPointEvenOpcode
 * WHAT IT DOES: Opcode 68, scr2dl: moves the view to a point in even steps.
 * HOW: The arguments are the point and the number of steps.
 * Entry: nothing. Exit: goes on.
 */
s32 ScrollToPointEvenOpcode(void)
{
    TRACE_OPCODE("scr2dl", 8)
    STATE->scrollMode = SCROLL_POINT_EVEN;
    STATE->scrollToX = ReadFieldArgumentWord(1, 3);
    STATE->scrollToY = ReadFieldArgumentWord(2, 5);
    STATE->scrollSteps = ReadFieldArgumentWord(4, 7);
    STATE->scrollState = 0;
    PLACE += 9;
    return GO_ON;
}

/*
 * @routine field 800CD770 WaitForScrollOpcode
 * WHAT IT DOES: Opcode 67, scrlw: waits until the view has arrived.
 * HOW: Then a view that went to a model stays with it, and one that went to a point stays there.
 * Entry: nothing. Exit: goes on, or the turn is over while the view moves.
 */
s32 WaitForScrollOpcode(void)
{
    TRACE_OPCODE("scrlw", 0)
    switch (STATE->scrollState) {
    case SCROLL_DONE:
        switch (STATE->scrollMode) {
        case SCROLL_MODEL:
        case SCROLL_MODEL_EVEN:
        case SCROLL_MODEL_SMOOTH:
            STATE->scrollMode = SCROLL_MODEL;
            break;
        case SCROLL_POINT_EVEN:
        case SCROLL_POINT_SMOOTH:
            STATE->scrollMode = SCROLL_POINT;
            break;
        }
        STATE->scrollState = 0;
        PLACE += 1;
        return GO_ON;
    default:
        return TURN_OVER;
    }
}
