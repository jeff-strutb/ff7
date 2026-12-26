/* How an attack is carried out: the work record of the action, the two sides' records and the tables beside them.
 * The records are those of battle_rules.h with the fields that this part of the rules shows. */
#ifndef ATTACK_H
#define ATTACK_H

#define NOBODY 0xFF
#define NOTHING 0xFFFF
#define UNITS 10
#define PARTY 3
#define FIRST_ENEMY 4
#define PARTY_BITS 0xF
#define ENEMY_BITS 0x3F0

/* The three queues of small jobs. */
#define TO_MENU 0
#define TO_PARTY 1
#define TO_RULES 2

/* The statuses of a unit. */
#define DEAD 1
#define NEAR_DEATH 2
#define ASLEEP 4
#define POISONED 8
#define SAD 0x10
#define FURIOUS 0x20
#define CONFUSED 0x40
#define SILENCED 0x80
#define HASTED 0x100
#define SLOWED 0x200
#define STOPPED 0x400
#define FROG 0x800
#define SMALL 0x1000
#define TURNING_TO_STONE 0x2000
#define STONE 0x4000
#define REGEN 0x8000
#define BARRIER 0x10000
#define MAGIC_BARRIER 0x20000
#define REFLECT 0x40000
#define SHIELDED 0x100000
#define DEATH_SENTENCE 0x200000
#define MANIPULATED 0x400000
#define BERSERK 0x800000
#define PEERLESS 0x1000000
#define PARALYSED 0x2000000
#define BLINDED 0x4000000
#define DRAINED 0x8000000
#define DEATH_FORCE 0x10000000
#define RESISTING 0x20000000
#define ALL_CRITICAL 0x40000000
#define SPECIAL_STATUS 0x80000000

/* attackFlags: what kind of attack it is. A set bit mostly takes a rule away. */
#define ON_HP 1
#define IS_MAGIC 4
#define DRAINS_ONE_KIND 0x20
#define NO_DRAIN 0x10
#define HAS_ELEMENTS 0x80
#define HITS_THE_DEAD 0x100
#define PASSES_REFLECT 0x200
#define USES_DEFENSE 0x400
#define NOT_CRITICAL 0x2000

/* damageFlags: how a target's points change. */
#define HEALS 1
#define CRITICAL 2
#define ON_MP 4

/* resultFlags: what became of the attack on one target. The lower half starts as the action's flags. */
#define MISSED 1
#define NO_NUMBER 2
#define COVERED 0x20
#define BARRIER_SEEN 0x4000
#define MAGIC_BARRIER_SEEN 0x8000
#define STATUS_KEPT 0x800000

/* An action that waits for its turn. */
typedef struct {
    u8 priority;                        /* 0x0  NOBODY: the entry is free */
    u8 order;                           /* 0x1 */
    s8 actor;                           /* 0x2 */
    s8 command;                         /* 0x3 */
    s16 argument;                       /* 0x4 */
    u16 targets;                        /* 0x6 */
} QueuedAction;

/* An enemy as its scene file describes it. */
typedef struct {
    u8 unk00[0x28];                     /* 0x00 */
    u8 elementTypes[8];                 /* 0x28  below 32 an element, from 32 on a status; NOBODY: none */
    u8 elementRates[8];                 /* 0x30  how the enemy takes it, 0 to 7 */
    u8 unk38[0x80];                     /* 0x38 */
} SceneEnemy;

/* A character as the save data keeps it. */
typedef struct {
    u8 character;                       /* 0x00 */
    u8 unk01[0x21];                     /* 0x01 */
    u16 limitsLearned;                  /* 0x22  one bit for each limit */
    u16 kills;                          /* 0x24 */
    u8 unk26[0x1A];                     /* 0x26 */
    s32 weaponMateria[8];               /* 0x40  the number in the low byte, the AP above; -1: none */
    s32 armorMateria[8];                /* 0x60 */
    s32 expToNext;                      /* 0x80 */
} SavedCharacter;

/* What the rules keep of a unit beside its main record. */
typedef struct {
    u16 timeStep;                       /* 0x00 */
    u16 gaugeStep;                      /* 0x02 */
    u16 gauge;                          /* 0x04 */
    s16 hpDrift;                        /* 0x06  HP won or lost with time */
    u16 gaugeFlags;                     /* 0x08 */
    u16 countdownStep;                  /* 0x0A */
    u8 standIn;                         /* 0x0C  the unit that is hit in its place; NOBODY: none */
    u8 accessoryEffect;                 /* 0x0D */
    u8 menuPartsToRefresh;              /* 0x0E */
    u8 sameKindNumber;                  /* 0x0F  tells enemies of one name apart */
    u8 statusTimers[16];                /* 0x10  0: the timer does not run */
    s8 statBonuses[8];                  /* 0x20  percent added to each value */
    u8 reflectsLeft;                    /* 0x28 */
    u8 flags;                           /* 0x29  1: nothing left to steal; 8: changed form */
    u8 turns;                           /* 0x2A */
    u8 firstDeathEffect;                /* 0x2B */
    s32 pendingHp;                      /* 0x2C  points still to be taken, or given below 0 */
    s32 pendingMp;                      /* 0x30 */
    s32 statusImmunity;                 /* 0x34 */
    SceneEnemy *enemy;                  /* 0x38 */
    u16 shownHp;                        /* 0x3C */
    u16 shownMp;                        /* 0x3E */
    u8 unk40[4];                        /* 0x40 */
} ActorTimers;

/* What the rules keep of a party member alone. */
typedef struct {
    SavedCharacter *character;          /* 0x00 */
    u8 limitUses;                       /* 0x04 */
    u8 limitLevel;                      /* 0x05  4 and more: the gauge does not fill */
    u8 manipulatedEnemy;                /* 0x06  the unit it has under its control */
    u8 kills;                           /* 0x07 */
    u16 limitGauge;                     /* 0x08 */
    u16 shownLimitGauge;                /* 0x0A */
    u16 lastMp;                         /* 0x0C */
    u16 unk0E;                          /* 0x0E */
    u16 baseMaxMp;                      /* 0x10 */
    u16 baseMaxHp;                      /* 0x12 */
    u16 mpLimit;                        /* 0x14 */
    u16 hpLimit;                        /* 0x16 */
    u16 repeatLinks[2];                 /* 0x18 */
    u32 limitDivisor;                   /* 0x1C  the larger, the slower the limit gauge fills */
    s32 unk20;                          /* 0x20 */
    s32 knownEnemySkills;               /* 0x24 */
    s32 firstEnemySkills;               /* 0x28 */
    u8 unk2C[8];                        /* 0x2C */
} PartyWork;

/* A party member's weapon, as the attack command uses it. */
typedef struct {
    u8 targetFlags;                     /* 0x00 */
    u8 effect;                          /* 0x01 */
    u8 formula;                         /* 0x02 */
    u8 accuracy;                        /* 0x03 */
    u8 impact;                          /* 0x04 */
    u8 criticalBonus;                   /* 0x05 */
    u8 unk06[0x12];                     /* 0x06 */
} WeaponInUse;

/* All the rules keep from one action to the next. */
typedef struct {
    ActorTimers actorTimers[UNITS];     /* 0x0000 */
    PartyWork partyActors[PARTY];       /* 0x02A8 */
    WeaponInUse partyWeapons[PARTY];    /* 0x0344 */
    SceneEnemy sceneEnemies[3];         /* 0x038C */
    u8 unk5B4[0x9C8];                   /* 0x05B4 */
    QueuedAction heldActions[UNITS];    /* 0x0F7C */
    u8 unkFCC[0x1222];                  /* 0x0FCC */
    u16 battleTimeStep;                 /* 0x21EE */
    u16 partySpeedBase;                 /* 0x21F0 */
    u8 unk21F2[0x18];                   /* 0x21F2 */
    u16 busyActors;                     /* 0x220A */
    u16 selfActingMembers;              /* 0x220C */
    u16 specialStatusMode;              /* 0x220E  what SPECIAL_STATUS stands for */
    u16 battleAttackType;               /* 0x2210 */
    u16 controlledActors;               /* 0x2212 */
    u16 removedActors;                  /* 0x2214 */
    u16 petrifiedActors;                /* 0x2216 */
    u16 randomWord;                     /* 0x2218 */
    u16 mergedActors;                   /* 0x221A */
    u8 unk221C[0xC];                    /* 0x221C */
    u16 unreactingActors;               /* 0x2228 */
    u16 sevensAttacks;                  /* 0x222A */
} BattleWork;

/* The main record of a unit. */
typedef struct {
    s32 statuses;                       /* 0x00 */
    s32 flags;                          /* 0x04  0x40: back row; 0x80: turned round; 0x100, 0x200: safe from blows, from magic */
    s8 kind;                            /* 0x08  -1: nobody is there */
    u8 level;                           /* 0x09 */
    u8 unk0A;                           /* 0x0A */
    u8 elementReaction;                 /* 0x0B */
    u8 nameNumber;                      /* 0x0C */
    u8 attack;                          /* 0x0D */
    u8 magicAttack;                     /* 0x0E */
    u8 evade;                           /* 0x0F */
    u8 idleAnimation;                   /* 0x10 */
    u8 hurtAnimation;                   /* 0x11 */
    u8 backDamageRate;                  /* 0x12  damage from behind, in eighths */
    u8 size;                            /* 0x13 */
    u8 speed;                           /* 0x14 */
    u8 luck;                            /* 0x15 */
    u8 forcedIdleAnimation;             /* 0x16 */
    u8 coveredName;                     /* 0x17  nameNumber of the one it stepped in for; NOBODY: none */
    u8 unk18[8];                        /* 0x18 */
    u16 defense;                        /* 0x20 */
    u16 magicDefense;                   /* 0x22 */
    u16 speciesNumber;                  /* 0x24 */
    u16 absorbedElements;               /* 0x26 */
    u16 mp;                             /* 0x28 */
    u16 maxMp;                          /* 0x2A */
    u32 hp;                             /* 0x2C */
    u32 maxHp;                          /* 0x30 */
    u8 unk34[0x10];                     /* 0x34 */
    s32 previousStatuses;               /* 0x44 */
    u8 unk48[5];                        /* 0x48 */
    u8 magicEvade;                      /* 0x4D */
    u8 row;                             /* 0x4E */
    u8 aimBone;                         /* 0x4F */
    u16 stolenGil;                      /* 0x50 */
    u16 stolenItem;                     /* 0x52 */
    u16 nullifiedElements;              /* 0x54 */
    u8 defaultReaction;                           /* 0x56  what it plays when nothing else is chosen */
    u8 unk57;                           /* 0x57 */
    s32 gil;                            /* 0x58 */
    s32 exp;                            /* 0x5C */
    u8 unk60[8];                        /* 0x60 */
} BattleActor;

/* What the units' scripts can read and write. */
typedef struct {
    u8 unk00[7];                        /* 0x00 */
    u8 transformKind;                   /* 0x07 */
    u8 unk08[6];                        /* 0x08 */
    u16 aiTargetMask;                   /* 0x0E */
    u8 unk10[8];                        /* 0x10 */
    u16 partyActorMask;                 /* 0x18 */
    u8 unk1A[8];                        /* 0x1A */
    u16 battleEndFlags;                 /* 0x22 */
    u8 unk24[8];                        /* 0x24 */
    u16 specialBattleFlags;             /* 0x2C */
    u8 unk2E[0xE];                      /* 0x2E */
    BattleActor battleActors[UNITS];    /* 0x3C */
} ScriptVars;

typedef struct {
    s16 enemy;                          /* 0x0  which of the scene's three kinds */
    s16 x, y, placeZ;                   /* 0x2 */
    u16 row;                            /* 0x8 */
    u16 cover;                          /* 0xA */
    u32 startFlags;                     /* 0xC */
} EnemyPlace;

typedef struct {
    s8 character;                       /* 0x0 */
    u8 idleAnimation;                   /* 0x1 */
    u8 deathCountdown;                  /* 0x2 */
    u8 stoneCountdown;                  /* 0x3 */
    u8 deathEffect;                     /* 0x4 */
    u8 unk5;                            /* 0x5 */
    u16 backRow;                        /* 0x6 */
    s32 statuses;                       /* 0x8 */
    s32 shownStatuses;                  /* 0xC */
} ShownActor;

/* The place of the battle and what the drawing part reads. */
typedef struct {
    u8 unk000[0x10];                    /* 0x000 */
    u16 formationFlags;                 /* 0x010 */
    u8 unk012[0x32];                    /* 0x012 */
    EnemyPlace formationEnemies[6];     /* 0x044 */
    ShownActor shownActors[UNITS];      /* 0x0A4 */
    u16 targetableActors;               /* 0x144 */
    u16 activeActors;                   /* 0x146 */
    u16 uncoveredTargets;               /* 0x148 */
    u16 livingEnemies;                  /* 0x14A */
    u16 unk14C;                         /* 0x14C */
    u16 readyMembers;                   /* 0x14E */
    u16 unk150;                         /* 0x150 */
    u16 deadActors;                     /* 0x152 */
    u16 selfActingActors;               /* 0x154 */
    u16 battleModeFlags;                /* 0x156 */
    u16 arenaBattlesWon;                /* 0x158 */
    u16 targetGroups[3];                /* 0x15A  the units that stand together, for each of three places */
    u8 slotResults[4];                  /* 0x160  where the reels stopped, or the dice, two in a byte */
    u8 tifaReelResults[7];              /* 0x164 */
    u8 unk16B;                          /* 0x16B */
    u16 targetGroup;                    /* 0x16C */
} BattleView;

/* A party member as the menu shows it. */
typedef struct {
    u8 expBonus;                        /* 0x000 */
    u8 coverChance;                     /* 0x001 */
    u8 unk002[0xE];                     /* 0x002 */
    s16 hp;                             /* 0x010 */
    s16 maxHp;                          /* 0x012 */
    s16 mp;                             /* 0x014 */
    s16 maxMp;                          /* 0x016 */
    u16 turnGauge;                      /* 0x018 */
    u16 limitGauge;                     /* 0x01A */
    u16 deathTime;                      /* 0x01C  the time left of a death sentence, doubled */
    u16 stoneTime;                      /* 0x01E  the same for turning to stone */
    u8 unk020[3];                       /* 0x020 */
    u8 flags;                          /* 0x023  4: enemies that stand far off can be hit too */
    u8 unk024[0x1A];                    /* 0x024 */
    u16 halvedElements;                 /* 0x03E */
    u16 nullifiedElements;              /* 0x040 */
    u16 absorbedElements;               /* 0x042 */
    u8 unk044[0x3FC];                   /* 0x044 */
} Member;

typedef struct {
    u8 unk000[0xB7C];                   /* 0x000 */
    u32 partyGil;                       /* 0xB7C */
    volatile u32 playSeconds;           /* 0xB80 */
    u8 unkB84[0x3A];                    /* 0xB84 */
    u8 escapeCount;                     /* 0xBBE */
    u8 escapeCountHigh;                 /* 0xBBF */
} SaveData;

/* What an action's steps hand to each other. From 0x200 on: the target that is being hit. */
typedef struct {
    s32 attacker;                       /* 0x000 */
    s32 attackerLevel;                  /* 0x004 */
    s32 attackerEnemyIndex;             /* 0x008 */
    s32 command;                        /* 0x00C */
    s32 requestedAction;                /* 0x010 */
    s32 magicMenuSlot;                  /* 0x014 */
    s32 targetMask;                     /* 0x018 */
    s32 eventKind;                      /* 0x01C */
    s32 attackerScript;                 /* 0x020  -1: none, the action fails */
    s32 effect;                         /* 0x024 */
    s32 effectKind;                     /* 0x028  the command it is carried out as */
    s32 attackId;                       /* 0x02C */
    s32 attackerBit;                    /* 0x030 */
    s32 unk034;                         /* 0x034 */
    s32 mpCost;                         /* 0x038 */
    s32 hitRate;                        /* 0x03C */
    s32 damageFormula;                  /* 0x040  high half: the way of hitting; low half: the damage */
    s32 elements;                       /* 0x044 */
    s32 power;                          /* 0x048 */
    s32 attackStat;                     /* 0x04C */
    s32 targetFlags;                    /* 0x050 */
    s32 hitSound;                       /* 0x054 */
    s32 criticalSound;                  /* 0x058 */
    s32 missSound;                      /* 0x05C */
    s32 cameraSingleTarget;             /* 0x060 */
    s32 cameraManyTargets;              /* 0x064 */
    s32 impactEffect;                   /* 0x068 */
    s32 attackFlags;                    /* 0x06C */
    s32 unk070[2];                      /* 0x070 */
    s32 hitTargets;                     /* 0x078 */
    s32 killedTargets;                  /* 0x07C */
    s32 statusChange[3];                /* 0x080  given, taken away, changed over */
    s32 statusChance;                   /* 0x08C */
    s32 actionFlags;                    /* 0x090 */
    s32 chosenTargets;                  /* 0x094 */
    s32 actionNameId;                   /* 0x098 */
    s32 unk09C;                         /* 0x09C */
    s32 hitRule;                        /* 0x0A0 */
    s32 damageRule;                     /* 0x0A4 */
    s32 harmedTargets;                  /* 0x0A8 */
    s32 repeatHitsLeft;                 /* 0x0AC */
    s32 randomHitsLeft;                 /* 0x0B0  hits still to come, each on one of the targets by chance */
    s32 runsLeft;                       /* 0x0B4 */
    s32 targetCount;                    /* 0x0B8 */
    s32 specialRoutine;                 /* 0x0BC */
    s32 specialParameter;               /* 0x0C0 */
    s32 basePower;                      /* 0x0C4 */
    s32 attackerStatus;                 /* 0x0C8 */
    s32 hurtAnimation;                  /* 0x0CC */
    u8 attacksToCome[8];                /* 0x0D0  one for each further run; NOBODY: free */
    s32 thrownWeaponPower;              /* 0x0D8 */
    s32 failText;                       /* 0x0DC */
    s32 hitsLanded;                     /* 0x0E0 */
    s32 closingText;                    /* 0x0E4 */
    s32 powerBonusPercent;              /* 0x0E8 */
    s32 runTargets;                     /* 0x0EC  the targets each run starts with */
    s32 pairedBonuses;                  /* 0x0F0 */
    s32 roundActor;                     /* 0x0F4 */
    s32 repeatLevel;                    /* 0x0F8 */
    s32 randomHits;                     /* 0x0FC */
    s32 unk100[0x40];                   /* 0x100 */
    ActorTimers *targetTimers;          /* 0x200 */
    PartyWork *targetPartyData;         /* 0x204  -1: the target is an enemy */
    s32 target;                         /* 0x208 */
    s32 targetEnemyIndex;               /* 0x20C */
    s32 targetDefense;                  /* 0x210 */
    s32 damage;                         /* 0x214 */
    s32 resultFlags;                    /* 0x218 */
    s32 clearedResult;                         /* 0x21C */
    s32 damageFlags;                    /* 0x220 */
    s32 targetReaction;                 /* 0x224  the animation the target plays */
    s32 targetStatus;                   /* 0x228 */
    s32 targetImmunity;                 /* 0x22C */
    s32 elementResult;                  /* 0x230  1: kills; 4: double; 0x10: half; 0x20: nothing; 0x40: turned round; 0x80: full recovery */
    s32 facingFlags;                    /* 0x234  1: hit from behind; 2: the target turns round */
    s32 newStatus[3];                   /* 0x238  statusChange as this target gets it */
    s32 statusesTried;                  /* 0x244 */
    s32 resultSound;                    /* 0x248 */
    s32 resultImpact;                   /* 0x24C */
    s32 shownDamage;                    /* 0x250  -1: not set; -2, -3: a word in place of the number */
    s32 targetLevel;                    /* 0x254 */
    s32 targetHp;                       /* 0x258 */
    s32 targetMp;                       /* 0x25C */
    s32 hitChance;                      /* 0x260 */
} ActionWork;

/* A step of the show an action puts on: an animation, a text, a sound. */
typedef struct {
    s8 actor;                           /* 0x0 */
    u8 kind;                            /* 0x1 */
    u8 action;                          /* 0x2 */
    u8 command;                         /* 0x3 */
    u8 clearedPart;                     /* 0x4 */
    s8 animation;                       /* 0x5 */
    s16 argument;                       /* 0x6 */
    s16 camera;                         /* 0x8 */
    s16 firstTarget;                    /* 0xA */
} AnimRecord;

/* What happens to one target of a step. */
typedef struct {
    s8 target;                          /* 0x0 */
    s8 attacker;                        /* 0x1 */
    s8 reaction;                        /* 0x2 */
    s8 damageRecord;                    /* 0x3  -1: no numbers */
    u16 flags;                          /* 0x4  1: hit; 2: reflected; 4: falls; 8: statuses changed; 0x10, 0x20: a barrier shows */
    u16 unk6;                           /* 0x6 */
    s32 statuses;                       /* 0x8 */
} TargetResult;

/* The numbers a hit shows and leaves behind. */
typedef struct {
    s16 target;                         /* 0x0 */
    s16 amount;                         /* 0x2 */
    s16 flags;                          /* 0x4 */
    u16 hpLeft;                         /* 0x6 */
    u16 mpLeft;                         /* 0x8 */
    s16 sound;                          /* 0xA */
    s16 hitEffect;                      /* 0xC */
} DamageRecord;

extern BattleWork battleWork;
extern ScriptVars battleScriptVars;
extern BattleView battleSetup;
extern SaveData savedGame;
extern Member memberBattleRecords[];
extern ActionWork *currentAttack;

/* The kernel. BattleRandomByte and BattleRandomBelow are declared in each file: not all of them saw the same types. */
extern s32 GetHighestBit(s32 mask);
extern s32 CountBits(s32 mask);
extern s32 PickRandomBit(s32 mask);
extern void NextRandomStream(void);
extern void BattleErrorSet(s32 error);
extern s32 GetCharacterLimitAttack(s32 character, s32 place);

/* The rest of the battle's rules. */
extern void QueueAttackerScript(s32 what);
extern s32 GetTargetHurtAnimation(void);
extern void AddFollowingAttack(s32 attack);
extern AnimRecord *NewAnimRecord(void);
extern TargetResult *NewTargetResult(void);
extern void EndTargetResults(void);
extern void QueueBattleEvent(s32 queue, s32 unit, s32 job, s32 value);
extern void ShowBattleTextWithValues(s32 unit, s32 text, s32 color, void *args);
extern void ShowBattleText(s32 text);
extern void QueueStatusRefresh(s32 unit);
extern s32 ApplyStatBonus(s32 unit, s32 value, s32 stat);
extern void ChangeStatBonus(s32 unit, s32 percent, s32 stats);

/* How an attack is carried out. */
extern void SetTargetFlagsOnce(s32 targetFlags);
extern void LoadAttackData(void);
extern s32 AttackSpecialRuleRun(s32 moment);
extern s32 IsProofAgainstAttack(s32 unit);
extern s32 CannotBeHurt(s32 unit);
extern void ApplyAttackDamage(void);
extern void AddPendingHpMpLoss(s32 unit, s32 from, s32 amount, s32 which);
extern void AbsorbAttackDamage(void);
extern void RunDamageFormula(void);
extern void PrepareDamageFormula(void);
extern void SetAttackReactions(void);
extern void UpdateActorTimeSteps(s32 unit);
extern s32 GetStatusImmunity(s32 unit, s32 withShields, s32 reviving);
extern void AttackTargetsResolve(void);

#endif
