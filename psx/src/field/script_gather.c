/* Opcodes that make a model solid, raise the view, and let the party walk into its first member or out of him. */
#include "ff7.h"
#include "script_engine.h"

/* How far a member of the party is on his way. */
enum { GATHER_BEGIN, GATHER_WALK, GATHER_TURN, GATHER_DONE };

#define ANIM_WALK 1
#define ANIM_RUN 2
#define RUN_SPEED 0x600     /* the fastest a model walks */
#define TURN_SMOOTH 2
#define TURN_DONE 3
#define MOVE_FREE 0
#define MOVE_WALK 1
#define MOVE_BEGINS 0
#define MOVE_DONE 2

#define SET_POINT(p, x, y, z) (p)->vx = (x), (p)->vy = (y), (p)->vz = (z)

extern u8 partyGatherEntity;
extern u8 partyGatherStep[];
extern u8 scriptLocksPlayer;
extern u16 walkSpeedKept[];
extern u8 modelAnimState[];
extern FieldModel field_models[];
extern ModelEntry *model_entries;
extern ModelSet *model_set;

u8 GetFieldDirection(VECTOR *from, VECTOR *to, s32 *distance);
s32 GatherPartyMember(s16 entity, s16 frames);
s32 SpreadPartyMember(s16 entity, s16 x, s16 y, u8 direction, s16 frames);
void StartPartyWalk(s16 entity, s16 x, s16 y, s16 frames, s16 from_leader);
s32 EndPartyWalk(s16 entity);
void StartPartyTurn(s16 entity, u8 from, u8 to);
s32 EndPartyTurn(s16 entity);

/*
 * @routine field 800CFC1C SwitchSolidOpcode
 * WHAT IT DOES: Opcode C7, solid: says whether others can walk through the entity's model.
 * HOW: 0 makes it solid. An entity without a model is ignored.
 * Entry: nothing. Exit: goes on.
 */
s32 SwitchSolidOpcode(void)
{
    TRACE_OPCODE("solid", 1)
    if (entityModel[currentEntity] != NOBODY) {
        MODEL_OF(currentEntity).solidOff = ARGUMENT(1);
    }
    PLACE += 2;
    return GO_ON;
}

/*
 * @routine field 800CFCE4 SetFocusHeightOpcode
 * WHAT IT DOES: Opcode 6A, vwoft: changes the height above a model that the view looks at.
 * HOW: The arguments are the height, the number of steps and the way to go there; way 0 sets it at once.
 * Entry: nothing. Exit: goes on.
 */
s32 SetFocusHeightOpcode(void)
{
    TRACE_OPCODE("vwoft", 6)
    switch (ARGUMENT(6)) {
    case 0:
        STATE->focusHeight = ReadFieldArgumentWord(1, 2);
        STATE->focusSteps = 0;
        STATE->focusStep = 0;
        STATE->focusMode = 0;
        STATE->focusFrom = 0;
        STATE->focusTo = 0;
        PLACE += 7;
        return GO_ON;
    default:
        STATE->focusFrom = STATE->focusHeight;
        STATE->focusTo = ReadFieldArgumentWord(1, 2);
        STATE->focusSteps = ReadFieldArgumentWord(2, 4);
        STATE->focusMode = ARGUMENT(6);
        STATE->focusStep = 0;
        PLACE += 7;
        return GO_ON;
    }
}

/*
 * @routine field 800CFE78 GatherPartyOpcode
 * WHAT IT DOES: Opcode 08, join: lets the party walk into its first member.
 * HOW: Moves the second and the third one step on each time. The player is locked until both are done; then the first
 *      member is solid again.
 * Entry: nothing. Exit: goes on, or the turn is over while they walk.
 */
s32 GatherPartyOpcode(void)
{
    u8 second;
    u8 third;
    s16 second_done;
    s16 third_done;

    TRACE_OPCODE("join", 1)
    partyGatherEntity = currentEntity;
    second = savedGame.fieldParty[1];
    if (second != EMPTY) {
        second_done = GatherPartyMember(characterEntity[second], ARGUMENT(1));
    } else {
        second_done = 1;
    }
    third = savedGame.fieldParty[2];
    if (third != EMPTY) {
        third_done = GatherPartyMember(characterEntity[third], ARGUMENT(1));
    } else {
        third_done = 1;
    }
    if (second_done && third_done) {
        s16 i;

        for (i = 0; i < PARTY_SIZE; i++) {
            u8 character = savedGame.fieldParty[i];

            if (character == EMPTY) {
                continue;
            }
            partyGatherStep[characterEntity[character]] = GATHER_BEGIN;
            if (i == 0) {
                s16 entity = characterEntity[character];

                if (entity != NOBODY) {
                    MODEL_OF(entity).solidOff = 0;
                }
            }
        }
        STATE->playerLocked = scriptLocksPlayer;
        partyGatherEntity = NOBODY;
        PLACE += 2;
        return GO_ON;
    } else {
        u8 leader;

        STATE->playerLocked = 1;
        leader = savedGame.fieldParty[0];
        if (leader != EMPTY) {
            s16 entity = characterEntity[leader];

            if (entity != NOBODY) {
                partyGatherStep[entity] = GATHER_WALK;
                MODEL_OF(entity).moveMode = MOVE_FREE;
                MODEL_OF(entity).moveState = MOVE_BEGINS;
                MODEL_OF(entity).solidOff = 1;
            }
        }
        return TURN_OVER;
    }
}

/*
 * @routine field 800D0180 SpreadPartyOpcode
 * WHAT IT DOES: Opcode 09, split: lets the party walk out of its first member.
 * HOW: The second and the third have a place, a direction and share the number of frames. The rest is as in
 *      GatherPartyOpcode.
 * Entry: nothing. Exit: goes on, or the turn is over while they walk.
 */
s32 SpreadPartyOpcode(void)
{
    s16 third_done;
    s16 i;
    s16 value;              /* the second member's result, later the first member's entity */
    u8 character;

    TRACE_OPCODE("split", 8)
    partyGatherEntity = currentEntity;
    character = savedGame.fieldParty[1];
    if (character == EMPTY) {
        value = 1;
    } else {
        value = SpreadPartyMember(characterEntity[character], ReadFieldArgumentWord(1, 4), ReadFieldArgumentWord(2, 6), ReadFieldArgumentByte(3, 8), ARGUMENT(14));
    }
    character = savedGame.fieldParty[2];
    if (character == EMPTY) {
        third_done = 1;
    } else {
        third_done = SpreadPartyMember(characterEntity[character], ReadFieldArgumentWord(4, 9), ReadFieldArgumentWord(5, 11), ReadFieldArgumentByte(6, 13), ARGUMENT(14));
    }
    if (value && third_done) {
        for (i = 0; i < PARTY_SIZE; i++) {
            character = savedGame.fieldParty[i];
            if (character == EMPTY) {
                continue;
            }
            partyGatherStep[characterEntity[character]] = GATHER_BEGIN;
            if (i == 0) {
                value = characterEntity[character];
                if (value != NOBODY) {
                    MODEL_OF(value).solidOff = 0;
                }
            }
        }
        STATE->playerLocked = scriptLocksPlayer;
        partyGatherEntity = NOBODY;
        PLACE += 15;
        return GO_ON;
    } else {
        STATE->playerLocked = 1;
        character = savedGame.fieldParty[0];
        if (character != EMPTY) {
            value = characterEntity[character];
            if (value != NOBODY) {
                partyGatherStep[value] = GATHER_WALK;
                MODEL_OF(value).moveMode = MOVE_FREE;
                MODEL_OF(value).moveState = MOVE_BEGINS;
                MODEL_OF(value).solidOff = 1;
            }
        }
        return TURN_OVER;
    }
}

/*
 * @routine field 800D0518 GatherPartyMember
 * WHAT IT DOES: Moves one member of the party a step on his way to the first one.
 * HOW: He turns to him, walks there, and is hidden and no longer solid when he has arrived.
 * Entry: his entity, the time for the walk. Exit: 1 when he is done or cannot walk, else 0.
 */
s32 GatherPartyMember(s16 entity, s16 frames)
{
    u8 character;
    s16 leader;
    u8 direction;
    VECTOR from;
    VECTOR to;
    s32 distance;

    character = savedGame.fieldParty[0];
    if (character == EMPTY) {
        return 1;
    }
    leader = characterEntity[character];
    TRACE_VALUE("join p0=", leader, 2)
    TRACE_VALUE("join p1=", entity, 2)
    if (leader == NOBODY || entity == NOBODY) {
        return 1;
    }
    switch (partyGatherStep[entity]) {
    case GATHER_BEGIN:
        SET_POINT(&from, MODEL_OF(entity).x >> 12, MODEL_OF(entity).y >> 12, MODEL_OF(entity).z >> 12);
        SET_POINT(&to, MODEL_OF(leader).x >> 12, MODEL_OF(leader).y >> 12, MODEL_OF(leader).z >> 12);
        direction = GetFieldDirection(&from, &to, &distance);
        StartPartyTurn(entity, MODEL_OF(entity).direction, direction);
        partyGatherStep[entity] = GATHER_TURN;
        break;
    case GATHER_WALK:
        if (EndPartyWalk(entity)) {
            MODEL_OF(entity).solidOff = 1;
            MODEL_OF(entity).talkOff = 1;
            MODEL_OF(entity).visible = 0;
            partyGatherStep[entity] = GATHER_DONE;
            return 1;
        }
        break;
    case GATHER_TURN:
        if (EndPartyTurn(entity)) {
            StartPartyWalk(entity, MODEL_OF(leader).x >> 12, MODEL_OF(leader).y >> 12, frames, 0);
            partyGatherStep[entity] = GATHER_WALK;
            TRACE_VALUE("end setmove", 0, 0)
        }
        break;
    case GATHER_DONE:
        return 1;
    }
    return 0;
}

/*
 * @routine field 800D0938 SpreadPartyMember
 * WHAT IT DOES: Moves one member of the party a step on his way out of the first one.
 * HOW: He appears where the first one stands, walks to his place, becomes solid there and turns.
 * Entry: his entity, the place, the direction to look in at the end, the time for the walk. Exit: 1 when he is done, else 0.
 */
s32 SpreadPartyMember(s16 entity, s16 x, s16 y, u8 direction, s16 frames)
{
    TRACE_VALUE("split p1=", entity, 2)
    if (entity == NOBODY) {
        return 1;
    }
    switch (partyGatherStep[entity]) {
    case GATHER_BEGIN:
        StartPartyWalk(entity, x, y, frames, 1);
        partyGatherStep[entity] = GATHER_WALK;
        break;
    case GATHER_WALK:
        if (EndPartyWalk(entity)) {
            MODEL_OF(entity).solidOff = 0;
            MODEL_OF(entity).talkOff = 0;
            StartPartyTurn(entity, MODEL_OF(entity).direction, direction);
            partyGatherStep[entity] = GATHER_TURN;
        }
        break;
    case GATHER_TURN:
        if (EndPartyTurn(entity)) {
            partyGatherStep[entity] = GATHER_DONE;
            return 1;
        }
        break;
    case GATHER_DONE:
        return 1;
    }
    return 0;
}

/* Starts the animation n on the entity's model unless it is on. */
#define START_ANIMATION(entity, n) \
    if (MODEL_OF(entity).anim != (n)) { \
        MODEL_OF(entity).anim = (n); \
        MODEL_OF(entity).animSpeed = 16; \
        MODEL_OF(entity).animFrame = 0; \
        number = model_entries[entityModel[entity]].model; \
        model = &model_set->models[number]; \
        animations = (Animation *)(model->data + model->animations_at); \
        MODEL_OF(entity).lastFrame = animations[field_models[entityModel[entity]].animation].frames - 1; \
    }

/*
 * @routine field 800D0B4C StartPartyWalk
 * WHAT IT DOES: Sends a member of the party to a place, in a given time.
 * HOW: Shows his model, which nobody can touch or speak to, and works the speed out from the distance and the time.
 *      His usual speed is kept for later. Over a speed of 0x600 he runs.
 * Entry: his entity, the place, the time in frames, and whether he starts where the first member stands. Exit: nothing.
 */
void StartPartyWalk(s16 entity, s16 x, s16 y, s16 frames, s16 from_leader)
{
    u8 character;
    s16 leader;
    VECTOR from;
    VECTOR to;
    s32 distance;
    s32 number;
    Model *model;
    Animation *animations;

    character = savedGame.fieldParty[0];
    if (character != EMPTY) {
        leader = characterEntity[character];
        if (leader != NOBODY) {
            TRACE_VALUE("set move x=", x, 4)
            TRACE_VALUE("set move y=", y, 4)
            MODEL_OF(entity).visible = 1;
            MODEL_OF(entity).solidOff = 1;
            MODEL_OF(entity).talkOff = 1;
            if (from_leader) {
                MODEL_OF(entity).x = MODEL_OF(leader).x;
                MODEL_OF(entity).y = MODEL_OF(leader).y;
                MODEL_OF(entity).z = MODEL_OF(leader).z;
                MODEL_OF(entity).triangle = MODEL_OF(leader).triangle;
            }
            MODEL_OF(entity).moveRange = 0;
            MODEL_OF(entity).keepsFacing = 0;
            MODEL_OF(entity).goalX = x << 12;
            MODEL_OF(entity).goalY = y << 12;
            walkSpeedKept[entityModel[entity]] = MODEL_OF(entity).moveSpeed;
            SET_POINT(&from, MODEL_OF(entity).x >> 12, MODEL_OF(entity).y >> 12, MODEL_OF(entity).z >> 12);
            SET_POINT(&to, x, y, MODEL_OF(entity).z >> 12);
            GetFieldDirection(&from, &to, &distance);
            MODEL_OF(entity).moveSpeed = distance * 256 / frames;
            if (MODEL_OF(entity).moveSpeed > RUN_SPEED) {
                START_ANIMATION(entity, ANIM_RUN)
            } else {
                START_ANIMATION(entity, ANIM_WALK)
            }
            modelAnimState[entityModel[entity]] = ANIMATION_MOVE;
            MODEL_OF(entity).moveMode = MOVE_WALK;
            MODEL_OF(entity).moveState = MOVE_BEGINS;
        }
    }
}

/*
 * @routine field 800D1200 EndPartyWalk
 * WHAT IT DOES: Tells whether a member of the party has reached his place, and ends the walk.
 * HOW: Frees his model and its animation and gives him his usual speed back.
 * Entry: his entity. Exit: 1 when he is there, else 0.
 */
s32 EndPartyWalk(s16 entity)
{
    if (MODEL_OF(entity).moveState == MOVE_DONE) {
        TRACE_VALUE("end move", 0, 0)
        MODEL_OF(entity).moveMode = MOVE_FREE;
        MODEL_OF(entity).moveState = MOVE_BEGINS;
        modelAnimState[entityModel[entity]] = ANIMATION_FREE;
        MODEL_OF(entity).moveSpeed = walkSpeedKept[entityModel[entity]];
        return 1;
    }
    return 0;
}

/*
 * @routine field 800D1350 StartPartyTurn
 * WHAT IT DOES: Starts a smooth turn of an entity's model.
 * HOW: It takes 16 steps and goes the shorter way round.
 * Entry: the entity, the direction it begins at, the one it ends at. Exit: nothing.
 */
void StartPartyTurn(s16 entity, u8 from, u8 to)
{
    s16 way;

    TRACE_VALUE("set turn=", to, 2)
    if (entityModel[entity] != NOBODY) {
        MODEL_OF(entity).turnFrom = from;
        MODEL_OF(entity).turnMode = TURN_SMOOTH;
        MODEL_OF(entity).turnStep = 0;
        MODEL_OF(entity).turnSteps = 16;
        MODEL_OF(entity).turnTo = to;
        way = MODEL_OF(entity).turnTo - MODEL_OF(entity).turnFrom;
        if (way < 0) {
            way = ~way;
            way++;
        }
        if (way > 128) {
            if (MODEL_OF(entity).turnTo > MODEL_OF(entity).turnFrom) {
                MODEL_OF(entity).turnTo -= 256;
            } else {
                MODEL_OF(entity).turnTo += 256;
            }
        }
    }
}

/*
 * @routine field 800D152C EndPartyTurn
 * WHAT IT DOES: Tells whether an entity's model has finished its turn, and ends the turn.
 * HOW: An entity without a model is always done.
 * Entry: the entity. Exit: 1 when it is done, else 0.
 */
s32 EndPartyTurn(s16 entity)
{
    if (entityModel[entity] == NOBODY) {
        return 1;
    }
    if (MODEL_OF(entity).turnMode == TURN_DONE) {
        TRACE_VALUE("end turn", 0, 0)
        MODEL_OF(entity).turnMode = 0;
        MODEL_OF(entity).turnStep = 0;
        MODEL_OF(entity).turnSteps = 0;
        return 1;
    }
    return 0;
}
