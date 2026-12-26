/* The world map's scripts. A script is words of 16 bits: below 0x100 an operator, below 0x200 a value for the
 * stack, below 0x300 a jump, a return or a call, and above that a command. Each model and the map itself run one. */
#include "world_models.h"

/* Cell.kind: the low two bits choose the memory, 3 stands for the numbers of the map. */
#define CELL_VALUE 272
#define CELL_BIT 276
#define CELL_BYTE 280
#define CELL_WORD 284

/* The ways a script is asked for, from 0 to 3. */
#define CLAMP_LEVEL(n) (((n) < 0 ? 0 : (n)) > 3 ? 3 : (n) < 0 ? 0 : (n))

extern u16 *script_entries;
extern u16 *script_code;
extern Cell script_stack[4];
extern Cell *script_stack_top;
extern u8 *script_memories[4];
extern u8 savedVars[];
extern u8 script_shared_bytes[64];
extern Unit *script_unit;
extern s32 script_has_waited;
extern s32 script_first_runs;
extern s16 script_last_ground;
extern VECTOR script_places[3];
extern s32 script_bits_come[2];
extern s32 script_bits_gone[2];
extern VECTOR script_return_place;

/* The place of a model as the save data keeps it. */
typedef struct {
    s32 x;                      /* bits 0-18 x, 19-23 the kind, 24-31 the angle */
    s32 z;                      /* bits 0-17 z, 18-31 the height */
} KeptPlace;

extern u8 unit_kept_entry[];
extern KeptPlace *kept_places;

void ReportWorldError(s32);
void GetWorldMeshPlace(VECTOR *, SVECTOR *, s16 *, s16 *);
s32 SelectEntityByModel(s32);
s32 GetWorldExitKind(void);
s32 GetWorldExitPlace(void);
s32 GetWorldMapOptions(void);
s32 GetPlayerEntityModel(void);
s32 GetLastChocoboClass(void);
s32 HasFledLastBattle(void);
s32 GetSwampEntrySide(void);
s16 GetWorldChoice(void);
s32 GetPartyLeaderModel(void);
s32 GetWorldRandom(void);
void SelectWorldPoint(s32, s32);
void GetActiveEntityPosition(VECTOR *);
s32 GetSelectedPointDistance(VECTOR *);
s16 GetSelectedPointAngle(VECTOR *);
s32 GetWorldDistance(VECTOR *, VECTOR *);
s16 GetAngleToWorldPoint(VECTOR *, VECTOR *);
Unit *AddWorldEntity(void);
void SetActiveEntityModel(s32);
void PushBoardedModel(s32);
void DetachWorldEntity(Unit *);
void MakeActiveEntityPlayer(void);
void SetWorldWalkAngle(s16);
void SetWorldPlayerControl(s32, s32);
void PlacePlayerEntityAtRest(VECTOR *);
void RestoreActiveEntityPosition(void);
s32 CanPlayerBoardActiveEntity(void);
void UpdateWorldBoarding(s32);
void RemoveActiveWorldEntity(void);
void StartWorldFadeIn(s32, s32);
void StartWorldFadeOut(s32, s32);
void SetWorldPointMesh(s32, s32);
void SetWorldPointOffset(s32, s32);
void SetWorldPointLight(s32, s32, s32);
void SetWorldPointRadius(s32);
void SetWorldPointFadeRange(s32);
void SetWorldPointSkyTop(s32, s32, s32);
void SetWorldPointSkyBottom(s32, s32, s32);
void SetWorldCameraMode(s32);
void SetWorldViewAngleTarget(s32);
void SetWorldViewAngle(s32);
void SetWorldViewTurnSpeed(s32);
void SetWorldViewPitchSpeed(s32);
void SetWorldViewZoomSpeed(s32);
void SetWorldShake(s32);
void PlayWorldSound(s32);
void StartMidgarZolom(void);
void SetWorldMusicChangeOn(s32);
void PlayWorldMusic(s32);
void StartWorldBattle(s32);
void StartWorldCountdown(s32);
void SetWorldEncountersOn(s32);
void EnterFieldFromWorld(s32);
void LeaveWorldForField(s32);
void SetWorldMapOptions(s32);
void TryWorldDismount(void);
void StartSubmarineRise(void);
void ReleasePlayerRider(void);
void SetChocoboPathStep(s32);
void AllowTinyBroncoFlight(s32);
void SetWorldChocoboColour(s32);
void SetWorldModelColour(s32, s16);
void SetWorldChangeStage(s32);
void StartWorldEntityEffect(Unit *, s32);
void SetWorldEffectTimer(s32, s32, s32, s32);
void StopWorldEffectTimer(s32);
void SetMeteorShown(s32);
void SetWorldMusicVolume(s32);
void SetWorldMessageFrame(RECT *);
void SetWorldMessageStyle(s32, s32);
void ShowWorldMessage(s16);
void AskWorldChoice(s16, s16, s16);
s32 CloseWorldMessage(void);
s32 IsWorldMessageOpen(void);
void RequestChocoboPath(void);
s32 GetChocoboPathResult(void);
void PlaceChocoboOnPath(s32);
s32 IsChocoboWalking(void);
void RotateWorldOffset(SVECTOR *, s16);
void MoveActiveEntity(s32, s32);
void EaseActiveEntityTurn(s16);
s32 HasWorldPlayerControl(void);
s32 PadReadInOwnOrder(void);
s32 IsPlayerModelInMask(s32);
s32 GetPlayerGroundTrigger(void);
void RestorePlayerEntityPosition(void);

void CallCommonEntityScript(s32);
void CallEntityScript(s32, s32);
void CallWorldSystemScript(s32);

/*
 * @routine world 800AB5E4 StartWorldScripts
 * WHAT IT DOES: Sets the world map's scripts up.
 * HOW: Behind the 0x400 bytes of entries lies the code. Memory 0 is in the save data, 1 to 3 are one area of
 *      64 bytes here, which is cleared with the three kept places and the rest.
 * Entry: the loaded script file. Exit: the globals of the scripts are set.
 */
void StartWorldScripts(u16 *file)
{
    s32 i;

    script_entries = file;
    script_code = file + 0x200;
    script_stack_top = script_stack;
    script_memories[0] = savedVars;
    script_memories[1] = script_memories[2] = script_memories[3] = script_shared_bytes;
    script_unit = NULL;
    script_has_waited = script_first_runs = script_last_ground = 0;
    for (i = 0; i < 64; i++) {
        script_shared_bytes[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        script_places[i].vx = script_places[i].vy = script_places[i].vz = 0;
    }
    script_bits_come[0] = script_bits_come[1] = 0;
    script_bits_gone[0] = script_bits_gone[1] = 0;
    script_return_place.vx = script_return_place.vy = script_return_place.vz = 0;
}

/*
 * @routine world 800AB6E4 StartEntityScript
 * WHAT IT DOES: Starts a script for the current model.
 * HOW: Not while one of the same or a higher level runs, but level 3 also stops level 3. The one that runs is
 *      put aside, up to four, error 65 above that. Finds the script by halves in the second part of the table of
 *      entries, whose numbers rise. When there is no such script, the one put aside goes on.
 * Entry: the script's number, the level from 0 to 3. Exit: nothing.
 */
void StartEntityScript(s32 id, s32 level)
{
    s32 pushed;
    Entry *entry;
    Call *call;
    s32 step;

    pushed = 0;
    if (current_unit && (current_unit->level < level || (current_unit->level == level && level == 3) || !current_unit->at)) {
        if (current_unit->depth >= 4) {
            ReportWorldError(65);
        }
        if (current_unit->at) {
            call = &current_unit->calls[current_unit->depth++];
            call->at = current_unit->at;
            call->wait = current_unit->wait;
            call->level = current_unit->level;
            pushed = 1;
        }
        entry = (Entry *)script_entries + 128;
        for (step = 64; step && entry->id != id; step >>= 1) {
            if (entry->id < id) {
                entry += step;
            } else {
                entry -= step;
            }
        }
        if (entry->id == id) {
            current_unit->at = entry->at;
            current_unit->level = level;
        } else {
            current_unit->at = 0;
            current_unit->level = 0;
        }
        if (pushed && !current_unit->at) {
            call = &current_unit->calls[--current_unit->depth];
            current_unit->at = call->at;
            current_unit->wait = call->wait;
            current_unit->level = call->level;
        }
    }
}

/*
 * @routine world 800AB8EC ClosePlayerEntity
 * WHAT IT DOES: Says whether the player's model can be touched and asked for its scripts.
 * HOW: Sets or clears its flag.
 * Entry: 1 for not, 0 for yes. Exit: nothing.
 */
void ClosePlayerEntity(s32 on)
{
    if (player_unit) {
        if (on) {
            player_unit->flags |= NO_TOUCH;
        } else {
            player_unit->flags &= 0xFF & ~NO_TOUCH;
        }
    }
}

/*
 * @routine world 800AB92C CallCommonEntityScript
 * WHAT IT DOES: Starts one of the map's own scripts for the current model.
 * HOW: The level is the script's number less 2, from 0 to 3. A model that cannot be touched does not start it.
 * Entry: the script's number. Exit: nothing.
 */
void CallCommonEntityScript(s32 number)
{
    if (current_unit && !(current_unit->flags & NO_TOUCH)) {
        StartEntityScript(number & 0xFF, CLAMP_LEVEL(number - 2));
    }
}

/*
 * @routine world 800AB988 CallEntityScript
 * WHAT IT DOES: Starts a script of a kind of model.
 * HOW: Makes the model of that kind the current one, if it is on the map. The scripts of models have
 *      numbers 0x4000 and up: the kind in bits 8 to 13, the script in the low byte.
 * Entry: the kind, the script. Exit: nothing.
 */
void CallEntityScript(s32 kind, s32 number)
{
    SelectEntityByModel(kind);
    if (current_unit && !(current_unit->flags & NO_TOUCH)) {
        StartEntityScript(((kind << 8) & 0x3F00) | 0x4000 | (number & 0xFF), CLAMP_LEVEL(number - 2));
    }
}

/*
 * @routine world 800ABA18 CallWorldSystemScript
 * WHAT IT DOES: Starts a script of the map itself.
 * HOW: Runs it with the map's own record. Number 1 also sets script_first_runs, which holds back many commands
 *      and the scripts of touched models.
 * Entry: the script's number. Exit: nothing.
 */
void CallWorldSystemScript(s32 number)
{
    current_unit = &map_script_unit;
    if (number == 1) {
        script_first_runs = 1;
    }
    StartEntityScript(number & 0xFF, CLAMP_LEVEL(number - 2));
}

/*
 * @routine world 800ABA78 CallMeshScript
 * WHAT IT DOES: Starts the script of the ground the player stands on.
 * HOW: Those scripts have numbers 0x8000 and up: the block in bits 4 to 13, the ground's number in the low
 *      four. They run with the map's own record at the highest level.
 * Entry: the ground's number, and a second number that counts five. Exit: nothing.
 */
void CallMeshScript(s16 number, s16 group)
{
    s16 x, z;

    current_unit = &map_script_unit;
    GetWorldMeshPlace(&player_unit->pos, NULL, &x, &z);
    StartEntityScript((((z * 36 + x) * 16) & 0x3FF0) | 0x8000 | ((number + group * 5) & 0xF), 3);
}

/*
 * @routine world 800ABB24 PopScriptValue
 * WHAT IT DOES: Takes the last value off the stack of the scripts.
 * HOW: A cell is a value, a bit, a byte or a word of one of the memories, or a number of the map: places,
 *      buttons, kinds, chance and so on. Error 62 for an empty stack, 63 for a word at an odd address.
 * Entry: nothing. Exit: the value.
 */
s32 PopScriptValue(void)
{
    s32 value;
    s16 *word;

    value = 0;
    if (script_stack_top-- <= script_stack) {
        ReportWorldError(62);
    }
    if ((script_stack_top->kind & 3) < 3) {
        switch (script_stack_top->kind & ~3) {
        case CELL_VALUE:
            value = script_stack_top->value;
            break;
        case CELL_BIT:
            value = (script_memories[script_stack_top->kind & 3][script_stack_top->value >> 3] >> (script_stack_top->value & 7)) & 1;
            break;
        case CELL_BYTE:
            value = script_memories[script_stack_top->kind & 3][script_stack_top->value];
            break;
        case CELL_WORD:
            word = (s16 *)(script_memories[script_stack_top->kind & 3] + script_stack_top->value);
            if ((s32)word & 1) {
                ReportWorldError(63);
            }
            value = *word;
            break;
        }
    } else {
        switch (script_stack_top->value) {
        case 0:
            value = current_unit->pos.vx >> 13;
            break;
        case 1:
            value = current_unit->pos.vz >> 13;
            break;
        case 2:
            value = current_unit->pos.vx & 0x1FFF;
            break;
        case 3:
            value = current_unit->pos.vz & 0x1FFF;
            break;
        case 4:
            value = (u8)(current_unit->aim >> 4);
            break;
        case 5:
            value = GetWorldExitKind();
            break;
        case 6:
            value = GetWorldExitPlace();
            break;
        case 7:
            value = GetWorldMapOptions();
            break;
        case 8:
            value = GetPlayerEntityModel();
            break;
        case 15:
            value = current_unit->kind;
            break;
        case 9:
            value = GetLastChocoboClass();
            break;
        case 10:
            value = HasFledLastBattle();
            break;
        case 11:
            value = GetSwampEntrySide();
            break;
        case 12:
            value = GetWorldChoice();
            break;
        case 13:
            value = (current_unit->terrain >> 5) & 7;
            break;
        case 14:
            value = GetPartyLeaderModel();
            break;
        case 16:
            value = GetWorldRandom();
            break;
        case 17:
            value = script_bits_come[0];
            break;
        case 18:
            value = script_bits_come[1];
            break;
        case 19:
            value = script_bits_gone[0];
            break;
        case 20:
            value = script_bits_gone[1];
            break;
        }
    }
    return value;
}

/*
 * @routine world 800ABE58 StoreScriptValue
 * WHAT IT DOES: Writes a value to the place the last cell of the stack names.
 * HOW: The place is a bit, a byte or a word of one of the memories. The cell then holds the value.
 *      Error 64 when the cell is no place, 62 and 63 as in PopScriptValue.
 * Entry: the value. Exit: nothing.
 */
void StoreScriptValue(s32 value)
{
    u8 *place;
    s32 bit;

    if (script_stack_top-- <= script_stack) {
        ReportWorldError(62);
    }
    place = script_memories[script_stack_top->kind & 3];
    switch (script_stack_top->kind & ~3) {
    case CELL_BIT:
        place += script_stack_top->value >> 3;
        bit = 1 << (script_stack_top->value & 7);
        *place &= ~bit;
        *place |= value ? bit : 0;
        break;
    case CELL_BYTE:
        place[script_stack_top->value] = value;
        break;
    case CELL_WORD:
        place += script_stack_top->value;
        if ((s32)place & 1) {
            ReportWorldError(63);
        }
        *(s16 *)place = value;
        break;
    default:
        ReportWorldError(64);
    }
    script_stack_top->value = value;
    script_stack_top->kind = CELL_VALUE;
    script_stack_top++;
}

/*
 * @routine world 800ABFC0 RunScriptOperator
 * WHAT IT DOES: Does an operator of a script.
 * HOW: Takes one or two values off the stack and puts the result there. 24 and 27 ask how far away and in what
 *      direction one of the marked points is, 25 how far a model is, 26 how far a kept place is.
 * Entry: the operator. Exit: nothing.
 */
void RunScriptOperator(u16 operator)
{
    VECTOR place;
    Unit *unit;
    s32 a, b;

    switch (operator) {
    case 21:
        script_stack_top->value = -PopScriptValue();
        break;
    case 23:
        script_stack_top->value = !PopScriptValue();
        break;
    case 48:
        b = PopScriptValue();
        a = PopScriptValue();
        script_stack_top->value = a * b;
        break;
    case 64:
        b = PopScriptValue();
        a = PopScriptValue();
        script_stack_top->value = a + b;
        break;
    case 65:
        b = PopScriptValue();
        a = PopScriptValue();
        script_stack_top->value = a - b;
        break;
    case 96:
        b = PopScriptValue();
        a = PopScriptValue();
        script_stack_top->value = a < b;
        break;
    case 97:
        b = PopScriptValue();
        a = PopScriptValue();
        script_stack_top->value = a > b;
        break;
    case 98:
        b = PopScriptValue();
        a = PopScriptValue();
        script_stack_top->value = a <= b;
        break;
    case 99:
        b = PopScriptValue();
        a = PopScriptValue();
        script_stack_top->value = a >= b;
        break;
    case 112:
        b = PopScriptValue();
        a = PopScriptValue();
        script_stack_top->value = a == b;
        break;
    case 113:
        b = PopScriptValue();
        a = PopScriptValue();
        script_stack_top->value = a != b;
        break;
    case 80:
        b = PopScriptValue();
        a = PopScriptValue();
        script_stack_top->value = a << b;
        break;
    case 81:
        b = PopScriptValue();
        a = PopScriptValue();
        script_stack_top->value = a >> b;
        break;
    case 128:
        b = PopScriptValue();
        a = PopScriptValue();
        script_stack_top->value = a & b;
        break;
    case 160:
        b = PopScriptValue();
        a = PopScriptValue();
        script_stack_top->value = a | b;
        break;
    case 176:
        b = PopScriptValue();
        a = PopScriptValue();
        script_stack_top->value = a && b;
        break;
    case 192:
        b = PopScriptValue();
        a = PopScriptValue();
        script_stack_top->value = a || b;
        break;
    case 224:
        StoreScriptValue(PopScriptValue());
        break;
    case 24:
        SelectWorldPoint(PopScriptValue(), -1);
        GetActiveEntityPosition(&place);
        script_stack_top->value = GetSelectedPointDistance(&place) >> 5;
        break;
    case 25:
        unit = current_unit;
        script_stack_top->value = 0;
        if (SelectEntityByModel(PopScriptValue())) {
            script_stack_top->value = GetWorldDistance(&current_unit->pos, &unit->pos) >> 4;
        }
        current_unit = unit;
        break;
    case 26:
        a = PopScriptValue();
        place = current_unit->pos;
        place.vy = 0;
        script_stack_top->value = a >= 0 && a < 3 ? GetWorldDistance(&place, &script_places[a]) >> 4 : 0;
        break;
    case 27:
        SelectWorldPoint(PopScriptValue(), -1);
        GetActiveEntityPosition(&place);
        script_stack_top->value = GetSelectedPointAngle(&place) >> 4;
        break;
    }
    script_stack_top->kind = CELL_VALUE;
    script_stack_top++;
}

/*
 * @routine world 800AC3C0 PushScriptValue
 * WHAT IT DOES: Puts a value or the name of a place on the stack of the scripts.
 * HOW: The word that follows in the script goes with it. 256 empties the stack. Error 61 without a script.
 * Entry: what kind of cell it is. Exit: nothing.
 */
void PushScriptValue(u16 kind)
{
    if (kind == 256) {
        script_stack_top = script_stack;
    } else {
        if (!script_stack_top || !script_unit) {
            ReportWorldError(61);
        }
        script_stack_top->kind = kind;
        script_stack_top->value = script_code[script_unit->at++];
        script_stack_top++;
    }
}

/*
 * @routine world 800AC484 RunScriptJump
 * WHAT IT DOES: Does a jump, a return or a call of a script.
 * HOW: 512 jumps, 513 jumps when the last value is 0, 515 returns to the script put aside. When none is, the
 *      script starts again at its second entry, or once script_first_runs is set, the map's own starts the first
 *      entry of every model. 516 and up call a script of a model; a kind from 64 on means the current model.
 * Entry: the word. Exit: 1 when the script gives way in this frame, 0 when it goes on.
 */
s32 RunScriptJump(u16 word)
{
    s32 stop;
    Unit *unit;
    Call *call;

    stop = 0;
    switch (word) {
    case 512:
        word = script_code[script_unit->at++];
        script_unit->at = word;
        break;
    case 513:
        word = script_code[script_unit->at++];
        if (!PopScriptValue()) {
            script_unit->at = word;
        }
        break;
    case 515:
        if (script_unit->depth > 0) {
            call = &script_unit->calls[--script_unit->depth];
            script_unit->at = call->at;
            script_unit->wait = call->wait;
            script_unit->level = call->level;
        } else {
            script_unit->at = script_unit->level = 0;
            if (script_first_runs) {
                if (script_unit == &map_script_unit) {
                    for (unit = active_units; unit; unit = unit->next) {
                        CallEntityScript(unit->kind, 1);
                    }
                }
            } else if (script_unit == &map_script_unit) {
                CallWorldSystemScript(2);
            } else {
                CallEntityScript(script_unit->kind, 2);
            }
            stop = 1;
        }
        break;
    default:
        script_unit->callee = PopScriptValue();
        if (script_unit->callee < 64) {
            CallEntityScript(script_unit->callee, word - 516);
        } else {
            script_unit->callee = current_unit->kind;
            CallCommonEntityScript(word - 516);
        }
        stop = 1;
    }
    return stop;
}

/*
 * @routine world 800AC700 RunScriptCommand
 * WHAT IT DOES: Does a command of a script.
 * HOW: The values it needs are on the stack, the last one first. Most commands work on the current model. Those
 *      that wait for something put the script back on themselves. Error 67 without a current model.
 * Entry: the command, 768 and up. Exit: 1 when the script gives way in this frame, 0 when it goes on.
 */
s32 RunScriptCommand(u16 command)
{
    SVECTOR step;
    RECT box;
    VECTOR place;
    Unit *unit;
    s32 a, b, c;

    if (!current_unit) {
        ReportWorldError(67);
    }
    switch (command) {
    case 768:
        a = PopScriptValue();
        if (!SelectEntityByModel(a)) {
            AddWorldEntity();
            SetActiveEntityModel(a);
            CallEntityScript(a, 0);
        }
        break;
    case 835:
        PushBoardedModel(current_unit->kind);
        unit = current_unit;
        DetachWorldEntity(unit);
        a = PopScriptValue();
        if (!SelectEntityByModel(a)) {
            AddWorldEntity();
            SetActiveEntityModel(a);
        }
        current_unit->carried = unit;
        current_unit->flags |= SHOWN;
        break;
    case 770:
        MakeActiveEntityPlayer();
        SetWorldWalkAngle(player_unit->aim);
        break;
    case 816:
        SelectEntityByModel(PopScriptValue());
        break;
    case 838:
        current_unit->kind = PopScriptValue();
        break;
    case 775:
        SetWorldPlayerControl(PopScriptValue(), 3);
        break;
    case 822:
        current_unit->speed = PopScriptValue();
        current_unit->flags |= FAST;
        break;
    case 771:
        current_unit->speed = PopScriptValue();
        current_unit->flags &= 0xFF & ~FAST;
        break;
    case 772:
        current_unit->course = current_unit->aim = (PopScriptValue() * 16) & 0xFFF;
        if (current_unit == player_unit) {
            SetWorldWalkAngle(current_unit->aim);
        }
        break;
    case 808:
        current_unit->course = (PopScriptValue() * 16) & 0xFFF;
        break;
    case 819:
        unit = current_unit;
        a = PopScriptValue() * 16;
        if (current_unit && SelectEntityByModel(PopScriptValue())) {
            unit->aim = GetAngleToWorldPoint(&unit->pos, &current_unit->pos) + a;
        }
        current_unit = unit;
        break;
    case 836:
        a = PopScriptValue();
        if (a >= 0 && a < 3) {
            script_places[a] = current_unit->pos;
            script_places[a].vy = 0;
        }
        break;
    case 837:
        a = PopScriptValue();
        if (a >= 0 && a < 3) {
            current_unit->course = current_unit->aim = GetAngleToWorldPoint(&current_unit->pos, &script_places[a]);
        }
        break;
    case 776:
        b = PopScriptValue();
        a = PopScriptValue();
        current_unit->pos.vx &= 0x1FFF;
        current_unit->pos.vx |= a << 13;
        current_unit->pos.vz &= 0x1FFF;
        current_unit->pos.vz |= b << 13;
        if (current_unit->pos.vx != current_unit->before.vx || current_unit->pos.vz != current_unit->before.vz) {
            current_unit->flags |= MOVED;
        }
        break;
    case 777:
        b = PopScriptValue();
        a = PopScriptValue();
        current_unit->pos.vx &= ~0x1FFF;
        current_unit->pos.vx |= a & 0x1FFF;
        current_unit->pos.vz &= ~0x1FFF;
        current_unit->pos.vz |= b & 0x1FFF;
        if (current_unit->pos.vx != current_unit->before.vx || current_unit->pos.vz != current_unit->before.vz) {
            current_unit->flags |= MOVED;
        }
        break;
    case 839:
        unit = current_unit;
        if (unit && SelectEntityByModel(PopScriptValue())) {
            unit->pos = current_unit->pos;
            unit->before = current_unit->before;
            unit->flags |= MOVED;
        }
        current_unit = unit;
        break;
    case 782:
        if (PopScriptValue()) {
            current_unit->flags &= 0xFF & ~HOLDS_LAST;
        } else {
            current_unit->flags |= HOLDS_LAST;
        }
        current_unit->pose = PopScriptValue();
        current_unit->frame = 0;
        break;
    case 851:
        PlacePlayerEntityAtRest(&script_return_place);
        break;
    case 778:
        current_unit->sink = PopScriptValue();
        break;
    case 779:
        current_unit->lift = PopScriptValue();
        break;
    case 826:
        current_unit->climb = PopScriptValue();
        current_unit->flags |= IN_AIR;
        break;
    case 847:
        current_unit->pos.vy = PopScriptValue();
        current_unit->flags |= IN_AIR;
        break;
    case 781:
        RestoreActiveEntityPosition();
        break;
    case 780:
        if (CanPlayerBoardActiveEntity()) {
            UpdateWorldBoarding(1);
        }
        break;
    case 794:
        RemoveActiveWorldEntity();
        break;
    case 824:
        current_unit->flags &= 0xFF & ~HIDDEN;
        break;
    case 825:
        current_unit->flags |= HIDDEN;
        break;
    case 840:
        b = PopScriptValue();
        a = PopScriptValue();
        StartWorldFadeIn(a, b);
        break;
    case 827:
        b = PopScriptValue();
        a = PopScriptValue();
        StartWorldFadeOut(a, b);
        break;
    case 784:
        b = PopScriptValue();
        a = PopScriptValue();
        SelectWorldPoint(a, b);
        break;
    case 785:
        b = PopScriptValue();
        a = PopScriptValue();
        SetWorldPointMesh(a, b);
        break;
    case 786:
        b = PopScriptValue();
        a = PopScriptValue();
        SetWorldPointOffset(a, b);
        break;
    case 787:
        c = PopScriptValue();
        b = PopScriptValue();
        a = PopScriptValue();
        SetWorldPointLight(a, b, c);
        break;
    case 788:
        SetWorldPointRadius(PopScriptValue());
        SetWorldPointFadeRange(PopScriptValue());
        break;
    case 789:
        c = PopScriptValue();
        b = PopScriptValue();
        a = PopScriptValue();
        SetWorldPointSkyTop(a, b, c);
        break;
    case 790:
        c = PopScriptValue();
        b = PopScriptValue();
        a = PopScriptValue();
        SetWorldPointSkyBottom(a, b, c);
        break;
    case 796:
        SetWorldCameraMode(PopScriptValue());
        break;
    case 798:
        SetWorldViewAngleTarget(PopScriptValue() * 16);
        break;
    case 815:
        SetWorldViewAngle(PopScriptValue() * 16);
        break;
    case 799:
        SetWorldViewTurnSpeed(PopScriptValue());
        break;
    case 809:
        SetWorldViewPitchSpeed(PopScriptValue());
        break;
    case 810:
        SetWorldViewZoomSpeed(PopScriptValue());
        break;
    case 850:
        SetWorldShake(PopScriptValue());
        break;
    case 797:
        PlayWorldSound(PopScriptValue());
        break;
    case 800:
        StartMidgarZolom();
        break;
    case 791:
        SetWorldMusicChangeOn(1);
        PlayWorldMusic(4);
        StartWorldBattle(PopScriptValue());
        break;
    case 853:
        StartWorldCountdown(PopScriptValue());
        break;
    case 811:
        SetWorldEncountersOn(PopScriptValue());
        break;
    case 792:
        b = PopScriptValue();
        a = PopScriptValue();
        EnterFieldFromWorld((a << 8) | b);
        break;
    case 829:
        LeaveWorldForField(PopScriptValue());
        break;
    case 793:
        SetWorldMapOptions(PopScriptValue());
        break;
    case 773:
        script_unit->wait = PopScriptValue();
        break;
    case 817:
        TryWorldDismount();
        break;
    case 828:
        StartSubmarineRise();
        break;
    case 821:
        ReleasePlayerRider();
        break;
    case 852:
        if (PopScriptValue()) {
            current_unit->flags &= 0xFF & ~NO_TOUCH;
        } else {
            current_unit->flags |= NO_TOUCH;
        }
        break;
    case 818:
        current_unit->flags |= NO_TOUCH;
        SetChocoboPathStep(3);
        break;
    case 823:
        AllowTinyBroncoFlight(PopScriptValue());
        break;
    case 843:
        a = PopScriptValue();
        SetWorldChocoboColour(a);
        SetWorldModelColour(19, a);
        break;
    case 844:
        SetWorldModelColour(13, PopScriptValue() + 5);
        break;
    case 801:
        if (current_unit) {
            SelectWorldPoint(PopScriptValue(), -1);
            GetActiveEntityPosition(&place);
            current_unit->course = current_unit->aim = current_unit->facing = GetSelectedPointAngle(&place);
            current_unit->lean = 0;
        }
        break;
    case 841:
        SetWorldChangeStage(PopScriptValue());
        break;
    case 842:
        StartWorldEntityEffect(current_unit, PopScriptValue());
        break;
    case 845:
        c = PopScriptValue();
        b = PopScriptValue();
        a = PopScriptValue();
        if (current_unit) {
            SetWorldEffectTimer(a, current_unit->kind, b, c);
        }
        break;
    case 846:
        StopWorldEffectTimer(PopScriptValue());
        break;
    case 848:
        SetMeteorShown(PopScriptValue());
        break;
    case 830:
        SetWorldMusicChangeOn(1);
        a = PopScriptValue();
        PlayWorldMusic(a);
        if (a) {
            SetWorldMusicChangeOn(0);
        }
        break;
    case 849:
        SetWorldMusicVolume(PopScriptValue());
        break;
    case 804:
        box.h = PopScriptValue();
        box.w = PopScriptValue();
        box.y = PopScriptValue();
        box.x = PopScriptValue();
        SetWorldMessageFrame(&box);
        break;
    case 812:
        b = PopScriptValue();
        a = PopScriptValue();
        SetWorldMessageStyle(a, b);
        break;
    case 805:
        ShowWorldMessage(PopScriptValue());
        break;
    case 806:
        c = PopScriptValue();
        b = PopScriptValue();
        a = PopScriptValue();
        AskWorldChoice(a, b, c);
        break;
    case 807:
        if (GetWorldChoice() < 0 && !script_first_runs) {
            current_unit->at--;
            return 1;
        }
        break;
    case 813:
        if (!script_first_runs) {
            a = CloseWorldMessage();
            current_unit->at -= a;
            return a;
        }
        break;
    case 814:
        if (!script_first_runs) {
            a = IsWorldMessageOpen();
            current_unit->at -= a;
            return a;
        }
        break;
    case 820:
        if (!script_first_runs) {
            unit = current_unit;
            SelectEntityByModel(script_unit->callee);
            a = current_unit->level > 0;
            unit->at -= a;
            current_unit = unit;
            return a;
        }
        break;
    case 831:
        RequestChocoboPath();
        break;
    case 833:
        if (!script_first_runs) {
            a = !GetChocoboPathResult();
            script_unit->at -= a;
            return a;
        }
        break;
    case 832:
        PlaceChocoboOnPath(PopScriptValue());
        break;
    case 834:
        if (!script_first_runs) {
            a = IsChocoboWalking();
            script_unit->at -= a;
            return a;
        }
        break;
    case 774:
        if (script_has_waited) {
            script_unit->at--;
            return 1;
        }
        if (--script_unit->wait) {
            script_unit->at--;
        } else {
            script_has_waited = 1;
        }
        step.vx = step.vy = 0;
        step.vz = current_unit->speed << (current_unit->flags & FAST ? 4 : 0);
        RotateWorldOffset(&step, current_unit->course);
        MoveActiveEntity(step.vx, step.vz);
        current_unit->lift -= current_unit->sink;
        current_unit->pos.vy += current_unit->climb;
        return script_unit->wait > 0;
    }
    return 0;
}

/*
 * @routine world 800AD63C RunEntityScript
 * WHAT IT DOES: Runs the script of a model for one frame and turns the model.
 * HOW: Takes words and does them until one gives way. Then, when the model has run into another and the map lets
 *      it, starts script 3 of that one, or script 4 while button 0x20 is held.
 * Entry: the model, which is also the current one. Exit: nothing.
 */
void RunEntityScript(Unit *unit)
{
    s32 stop;
    u16 word;

    script_has_waited = 0;
    if (script_unit->at) {
        stop = 0;
        while (!stop) {
            word = script_code[script_unit->at++];
            if (word < 0x100) {
                RunScriptOperator(word);
            } else if (word < 0x200) {
                PushScriptValue(word);
            } else if (word < 0x300) {
                stop = RunScriptJump(word);
            } else {
                stop = RunScriptCommand(word);
            }
        }
    }
    EaseActiveEntityTurn(unit->aim);
    if (unit->touched && !script_first_runs && HasWorldPlayerControl()) {
        CallEntityScript(unit->touched->kind, PadReadInOwnOrder() & 0x20 ? 4 : 3);
    }
}

/*
 * @routine world 800AD788 RunWorldScripts
 * WHAT IT DOES: Runs all scripts of the world map for one frame.
 * HOW: First the map's own, then that of each model in the list.
 * Entry: nothing. Exit: nothing.
 */
void RunWorldScripts(void)
{
    Unit *unit;

    current_unit = script_unit = &map_script_unit;
    RunEntityScript(&map_script_unit);
    for (unit = active_units; unit; unit = unit->next) {
        script_unit = current_unit = unit;
        RunEntityScript(unit);
    }
}

/*
 * @routine world 800AD804 CallTerrainScript
 * WHAT IT DOES: Starts the script of the ground when the player comes on it.
 * HOW: The player's model must stand on the ground; kind 13 may be up to 500 above it. The script starts once
 *      for each stay on the same number. Number 7 also stops every kind but 13 there.
 * Entry: nothing. Exit: nothing.
 */
void CallTerrainScript(void)
{
    s32 number;

    if (!script_first_runs && !(player_unit->flags & HIDDEN)
        && (IsPlayerModelInMask(1 << 13) ? player_unit->pos.vy - player_unit->floor < 500 : !(player_unit->flags & IN_AIR))) {
        number = GetPlayerGroundTrigger();
        if (number >= 3) {
            if (script_last_ground != number) {
                script_last_ground = number;
                CallMeshScript(number - 3, 0);
            }
            if (number == 7 && !IsPlayerModelInMask(1 << 13)) {
                RestorePlayerEntityPosition();
            }
        } else {
            script_last_ground = 0;
        }
    }
}

/*
 * @routine world 800AD928 AreWorldScriptsRunning
 * WHAT IT DOES: Says whether any script of the world map still runs.
 * HOW: Looks at the map's own record, then at the models up to the first that runs one.
 * Entry: nothing. Exit: 1 or 0.
 */
s32 AreWorldScriptsRunning(void)
{
    s32 runs;
    Unit *unit;

    runs = map_script_unit.at != 0;
    for (unit = active_units; unit && !runs; unit = unit->next) {
        runs |= unit->at != 0;
    }
    return runs;
}

/*
 * @routine world 800AD970 SaveWorldEntityPlace
 * WHAT IT DOES: Writes the place of a model to the save data.
 * HOW: A table gives the entry of its kind; 9 there means it is not kept. Packs the place, the kind, the
 *      height and the angle into two words.
 * Entry: the model. Exit: nothing.
 */
void SaveWorldEntityPlace(Unit *unit)
{
    KeptPlace *kept;

    if (unit_kept_entry[unit->kind] < 6) {
        kept = &kept_places[unit_kept_entry[unit->kind]];
        kept->x = (unit->before.vx & 0x7FFFF) | ((unit->kind << 19) & 0xF80000) | ((unit->aim << 20) & 0xFF000000);
        kept->z = (unit->before.vz & 0x3FFFF) | (unit->before.vy << 18);
    }
}

/*
 * @routine world 800ADA08 SaveWorldEntityPlaces
 * WHAT IT DOES: Writes the places of all models to the save data.
 * HOW: Leaves out the hidden ones.
 * Entry: nothing. Exit: nothing.
 */
void SaveWorldEntityPlaces(void)
{
    Unit *unit;

    for (unit = active_units; unit; unit = unit->next) {
        if (!(unit->flags & HIDDEN)) {
            SaveWorldEntityPlace(unit);
        }
    }
}

/*
 * @routine world 800ADA64 RestoreWorldEntityPlace
 * WHAT IT DOES: Brings a model to the place the save data keeps for its kind.
 * HOW: Finds the entry by the kind and unpacks it. The model stays when there is none.
 * Entry: the model. Exit: nothing.
 */
void RestoreWorldEntityPlace(Unit *unit)
{
    KeptPlace *kept;

    for (kept = kept_places; kept < kept_places + 6 && ((kept->x >> 19) & 0x1F) != unit->kind; kept++) {
    }
    if (kept < kept_places + 6 && unit) {
        unit->pos.vx = unit->before.vx = kept->x & 0x7FFFF;
        unit->pos.vy = unit->before.vy = kept->z >> 18;
        unit->pos.vz = unit->before.vz = kept->z & 0x3FFFF;
        unit->course = unit->facing = unit->aim = (kept->x >> 20) & 0xFF0;
        unit->lean = 0;
    }
}

/*
 * @routine world 800ADB30 NotePartyChangeModels
 * WHAT IT DOES: Says for the scripts which bits of a set have gone and which have come.
 * HOW: Up to two of each, as the bit's number and 32. Bit 6 is looked at first. 0 stands for none.
 * Entry: the set before, the set now. Exit: the four numbers of the scripts are set.
 */
void NotePartyChangeModels(s32 before, s32 now)
{
    s32 first;
    u32 rest;
    u32 count;
    s32 i;

    script_bits_come[0] = script_bits_come[1] = 0;
    script_bits_gone[0] = script_bits_gone[1] = 0;
    first = 0x40;
    rest = before & ~now;
    count = 0;
    if (rest & first) {
        script_bits_gone[count++] = 38;
        rest &= ~first;
    }
    for (i = 0; count < 2 && rest; i++, rest >>= 1) {
        if (rest & 1) {
            script_bits_gone[count++] = i + 32;
        }
    }
    rest = ~before & now;
    count = 0;
    if (rest & first) {
        script_bits_come[count++] = 38;
        rest &= ~first;
    }
    for (i = 0; count < 2 && rest; i++, rest >>= 1) {
        if (rest & 1) {
            script_bits_come[count++] = i + 32;
        }
    }
}

/*
 * @routine world 800ADC3C SetScriptReturnPlace
 * WHAT IT DOES: Keeps the place a script can bring the player to.
 * HOW: Copies it to script_return_place, which command 851 reads.
 * Entry: the place. Exit: nothing.
 */
void SetScriptReturnPlace(VECTOR *place)
{
    script_return_place = *place;
}
