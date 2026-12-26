/* The records of the battle's rules: who fights, what is queued, what the action at work needs. */
#ifndef BATTLE_1_H
#define BATTLE_1_H

#define NOBODY 0xFF
#define NOTHING 0xFFFF
#define UNITS 10
#define PARTY 3
#define FIRST_ENEMY 4
#define ENEMIES 6
#define ACTIONS 64
#define BAG 320

/* The three queues of small jobs. */
#define TO_MENU 0
#define TO_PARTY 1
#define TO_RULES 2

/* Places outside the segment that hold a program or a file. */
#define LOAD_BUFFER ((void *)0x801C0000)
#define OVERLAY ((void *)0x801B0000)

/* An action that waits for its turn. */
typedef struct {
    u8 priority;                        /* 0x0  0 first, 6 last; NOBODY: the entry is free */
    u8 order;                           /* 0x1  its number within the priority */
    s8 actor;                           /* 0x2 */
    s8 command;                         /* 0x3  -1: the unit's own script chooses; 0x40: it is a repeat */
    s16 argument;                       /* 0x4  the spell, item or attack */
    u16 targets;                        /* 0x6  one bit for each unit */
} QueuedAction;

/* An enemy as its scene file describes it. */
typedef struct {
    u8 unk00[0x38];                     /* 0x00 */
    u8 attackAnimations[16];            /* 0x38 */
    u16 attacks[16];                    /* 0x48 */
    u16 attackCameras[16];              /* 0x68 */
    u8 dropRates[4];                    /* 0x88 */
    u16 drops[4];                       /* 0x8C */
    u16 controlledAttacks[3];           /* 0x94  what it can be made to do; the first is also its berserk attack */
    u16 silentFlags;                    /* 0x9A  1: silence does not take its script away */
    u16 mp;                             /* 0x9C */
    u16 ap;                             /* 0x9E */
    u16 morphItem;                      /* 0xA0 */
    u8 unkA2[0x16];                     /* 0xA2 */
} SceneEnemy;

/* A character as the save data keeps it. */
typedef struct {
    u8 id;                              /* 0x00 */
    u8 unk01[0x2B];                     /* 0x01 */
    u16 hp;                             /* 0x2C */
    u16 maxHp;                          /* 0x2E */
    u16 mp;                             /* 0x30 */
    u8 unk32[0x52];                     /* 0x32 */
} Character;

/* What the rules keep of a unit beside its main record. */
typedef struct {
    u16 timeStep;                       /* 0x00 */
    u16 gaugeStep;                      /* 0x02 */
    u16 gauge;                          /* 0x04  0xFFFF: its turn has come */
    u16 hpDrift;                        /* 0x06 */
    u16 gaugeFlags;                     /* 0x08  1: the limit is full, the gauge runs fast */
    u16 countdownStep;                  /* 0x0A */
    u8 standIn;                           /* 0x0C */
    u8 accessoryEffect;                 /* 0x0D */
    u8 menuPartsToRefresh;              /* 0x0E  a bit for each list to make again; 0x20 to 0x80: a list is empty */
    u8 sameKindNumber;                  /* 0x0F  tells enemies of one name apart */
    u8 statusTimers[16];                /* 0x10 */
    s8 elementDefence[8];               /* 0x20 */
    u8 reflectsLeft;                    /* 0x28 */
    u8 flags;                           /* 0x29 */
    u8 turns;                           /* 0x2A */
    u8 firstDeathEffect;                /* 0x2B */
    s32 pendingHp;                      /* 0x2C  changes still to be made */
    s32 pendingMp;                      /* 0x30 */
    s32 statusImmunity;                 /* 0x34 */
    SceneEnemy *enemy;                  /* 0x38  for the enemies: their own record */
    u16 shownHp;                        /* 0x3C */
    u16 shownMp;                        /* 0x3E */
    u8 unk40[4];                        /* 0x40 */
} ActorTimers;

/* What the rules keep of a party member alone. */
typedef struct {
    Character *character;               /* 0x00 */
    u8 limitUses;                       /* 0x04 */
    u8 limitLevel;                      /* 0x05  NOBODY: has no limit */
    u8 manipulatedEnemy;                /* 0x06  the unit it has under its control */
    u8 kills;                           /* 0x07 */
    u16 limitGauge;                     /* 0x08 */
    u16 shownLimitGauge;                /* 0x0A */
    u16 lastMp;                         /* 0x0C */
    u16 unk0E;                          /* 0x0E */
    u16 baseMaxMp;                      /* 0x10 */
    u16 baseMaxHp;                      /* 0x12 */
    u16 mpLimit;                        /* 0x14  the most it may ever have */
    u16 hpLimit;                        /* 0x16 */
    u16 repeatLinks[2];                 /* 0x18 */
    u8 unk1C[8];                        /* 0x1C */
    s32 knownEnemySkills;               /* 0x24 */
    s32 firstEnemySkills;               /* 0x28  as the battle began */
    u8 unk2C[8];                        /* 0x2C */
} PartyWork;

/* A party member's weapon, as the attack command uses it. */
typedef struct {
    u8 targetFlags;                     /* 0x00 */
    u8 effect;                          /* 0x01 */
    u8 formula;                         /* 0x02 */
    u8 accuracy;                        /* 0x03 */
    u8 impact;                          /* 0x04 */
    u8 unk05[3];                        /* 0x05 */
    s16 sounds[3];                      /* 0x08 */
    u16 elements;                       /* 0x0E */
    u16 camera;                         /* 0x10 */
    u16 special;                        /* 0x12 */
    s32 statuses;                       /* 0x14 */
} WeaponInUse;

/* A spell, a summon, an enemy's attack or an item. */
typedef struct {
    u8 accuracy;                        /* 0x00 */
    u8 impact;                          /* 0x01 */
    u8 hurtAnimation;                   /* 0x02 */
    u8 unk03;                           /* 0x03 */
    u16 mpCost;                         /* 0x04 */
    s16 sound;                          /* 0x06 */
    u16 cameras[2];                     /* 0x08  for one target, for several */
    u8 targetFlags;                     /* 0x0C */
    u8 effect;                          /* 0x0D */
    u8 formula;                         /* 0x0E */
    u8 power;                           /* 0x0F */
    u8 restores;                        /* 0x10 */
    u8 statusChange;                    /* 0x11 */
    u8 extra;                           /* 0x12 */
    u8 extraParam;                      /* 0x13 */
    s32 statuses;                       /* 0x14 */
    u16 elements;                       /* 0x18 */
    u16 special;                        /* 0x1A */
} Attack;

typedef struct {
    u8 unk00[8];                        /* 0x00 */
    u16 camera;                         /* 0x08 */
    u16 restrictMask;                   /* 0x0A */
    u8 targetFlags;                     /* 0x0C */
    u8 effect;                          /* 0x0D */
    u8 formula;                         /* 0x0E */
    u8 power;                           /* 0x0F */
    u8 restores;                        /* 0x10 */
    u8 statusChange;                    /* 0x11 */
    u8 extra;                           /* 0x12 */
    u8 extraParam;                      /* 0x13 */
    s32 statuses;                       /* 0x14 */
    u16 elements;                       /* 0x18 */
    u16 special;                        /* 0x1A */
} Item;

typedef struct {
    u8 targetFlags;                     /* 0x00 */
    u8 unk01[3];                        /* 0x01 */
    u8 power;                           /* 0x04 */
    u8 unk05[0x22];                     /* 0x05 */
    u8 throwImpact;                     /* 0x27 */
    u8 unk28[2];                        /* 0x28 */
    u16 restrictMask;                   /* 0x2A */
} Weapon;

typedef struct {
    u8 unk00[0x20];                     /* 0x00 */
    u16 restrictMask;                   /* 0x20 */
    u16 unk22;                          /* 0x22 */
} Armor;

typedef struct {
    u8 unk00[0xE];                      /* 0x00 */
    u16 restrictMask;                   /* 0x0E */
} Accessory;

typedef struct {
    u8 menu;                            /* 0x0  what choosing it opens */
    u8 targetFlags;                     /* 0x1 */
    u16 unk2;                           /* 0x2 */
    u16 cameraOne;                      /* 0x4 */
    u16 cameraMany;                     /* 0x6 */
} Command;

/* All the rules keep from one action to the next. */
typedef struct {
    ActorTimers actorTimers[UNITS];     /* 0x0000 */
    PartyWork partyActors[PARTY];       /* 0x02A8 */
    WeaponInUse partyWeapons[PARTY];    /* 0x0344 */
    SceneEnemy sceneEnemies[3];         /* 0x038C */
    Attack sceneAttacks[32];            /* 0x05B4 */
    u16 sceneAttackIds[32];             /* 0x0934 */
    u8 sceneAttackNames[0x400];         /* 0x0974 */
    QueuedAction currentAction;         /* 0x0D74 */
    QueuedAction queuedActions[ACTIONS]; /* 0x0D7C */
    QueuedAction heldActions[UNITS];    /* 0x0F7C */
    QueuedAction lastCommands[2];       /* 0x0FCC  what a mime repeats; order holds the turn */
    u8 actionQueueRead[7];              /* 0x0FDC */
    u8 actionQueueWrite[7];             /* 0x0FE3 */
    u16 unkFEA;                         /* 0x0FEA */
    u16 formationAiScripts[0x100];      /* 0x0FEC */
    u16 enemyAiScripts[0x800];          /* 0x11EC */
    u8 unk21EC[2];                      /* 0x21EC */
    u16 battleTimeStep;                 /* 0x21EE */
    u16 partySpeedBase;                 /* 0x21F0 */
    u16 waitMode;                       /* 0x21F2 */
    u16 openMenus;                      /* 0x21F4 */
    u16 runHeld;                        /* 0x21F6 */
    u16 runFrames;                      /* 0x21F8 */
    u16 escapeCounter;                  /* 0x21FA */
    u16 runTime;                        /* 0x21FC */
    u16 escapeCounterSeen;              /* 0x21FE */
    u16 clearedPerAction;                        /* 0x2200 */
    u16 currentActionPriority;          /* 0x2202 */
    u16 scriptEvents;                   /* 0x2204 */
    s16 messageText;                    /* 0x2206 */
    u16 messageTime;                    /* 0x2208 */
    u16 busyActors;                     /* 0x220A */
    u16 selfActingMembers;              /* 0x220C */
    u16 specialStatusMode;              /* 0x220E */
    u16 battleAttackType;               /* 0x2210 */
    u16 controlledActors;               /* 0x2212 */
    u16 removedActors;                  /* 0x2214 */
    u16 petrifiedActors;                /* 0x2216 */
    u16 randomWord;                     /* 0x2218 */
    u16 mergedActors;                   /* 0x221A */
    u8 unk221C[4];                      /* 0x221C */
    u16 reactedActors;                  /* 0x2220 */
    u16 lastCommandSupport[2];          /* 0x2222 */
    s16 lastQueuedPriority;             /* 0x2226 */
    u16 unreactingActors;               /* 0x2228 */
    u16 sevensAttacks;                  /* 0x222A */
} BattleWork;

/* The main record of a unit. */
typedef struct {
    s32 statuses;                       /* 0x00 */
    s32 flags;                          /* 0x04 */
    s8 kind;                            /* 0x08  -1: nobody is there */
    u8 level;                           /* 0x09 */
    u8 unk0A[2];                        /* 0x0A */
    u8 nameNumber;                      /* 0x0C */
    u8 unk0D[3];                        /* 0x0D */
    u8 idleAnimation;                   /* 0x10 */
    u8 hurtAnimation;                   /* 0x11 */
    u8 backDamageRate;                  /* 0x12 */
    u8 size;                            /* 0x13 */
    u8 unk14[2];                        /* 0x14 */
    u8 forcedIdleAnimation;             /* 0x16 */
    u8 unk17[3];                        /* 0x17 */
    u16 lastActors;                     /* 0x1A */
    u16 hurtBy;                         /* 0x1C */
    u16 hurtByMagic;                    /* 0x1E */
    u8 unk20[4];                        /* 0x20 */
    u16 speciesNumber;                  /* 0x24 */
    u16 unk26;                          /* 0x26 */
    u16 mp;                             /* 0x28 */
    u16 maxMp;                          /* 0x2A */
    u32 hp;                             /* 0x2C */
    u32 maxHp;                          /* 0x30 */
    u8 unk34[0x1A];                     /* 0x34 */
    u8 row;                             /* 0x4E */
    u8 aimBone;                         /* 0x4F */
    u16 stolenGil;                      /* 0x50 */
    u16 stolenItem;                     /* 0x52 */
    u8 unk54[0x14];                     /* 0x54 */
} BattleActor;

/* What the units' scripts can read and write. */
typedef struct {
    u8 lastCommandId;                   /* 0x00 */
    u8 lastArgument;                    /* 0x01 */
    u8 unk02[8];                        /* 0x02 */
    u16 presentActors;                  /* 0x0A */
    u8 unk0C[2];                        /* 0x0C */
    u16 aiTargetMask;                   /* 0x0E */
    u8 unk10[8];                        /* 0x10 */
    u16 partyActorMask;                 /* 0x18 */
    u8 unk1A[8];                        /* 0x1A */
    u16 battleEndFlags;                 /* 0x22  not 0: the battle is over, a bit for each way */
    u16 attackElements;                 /* 0x24 */
    u8 unk26[2];                        /* 0x26 */
    u16 battleFormationNumber;          /* 0x28 */
    u16 attackId;                       /* 0x2A */
    u16 specialBattleFlags;             /* 0x2C  1, 2: time stands still; 8: the limit gauges count down */
    u16 attackFlags;                    /* 0x2E */
    u16 battleCountdown;                /* 0x30 */
    u8 unk32[0xA];                      /* 0x32 */
    BattleActor battleActors[UNITS];    /* 0x3C */
} ScriptVars;

typedef struct {
    s16 enemy;                          /* 0x0 */
    s16 x, y, placeZ;                   /* 0x2 */
    u16 row;                            /* 0x8 */
    u16 cover;                          /* 0xA  the enemies that share a bit hide each other */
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
    u16 stage;                          /* 0x000 */
    u16 nextBattle;                     /* 0x002 */
    u16 runCount;                       /* 0x004 */
    u16 unk006;                         /* 0x006 */
    u16 nextBattles[4];                 /* 0x008 */
    u16 formationFlags;                 /* 0x010 */
    u8 battleFormation;                 /* 0x012 */
    u8 openingCamera;                   /* 0x013 */
    u8 formationCameras[0x30];          /* 0x014 */
    EnemyPlace formationEnemies[ENEMIES]; /* 0x044 */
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
    u16 battleModeFlags;                /* 0x156  2: a clock runs; 8: no running; 0x40: the arena */
    u16 arenaBattlesWon;                /* 0x158 */
    u16 targetGroups[9];                /* 0x15A */
    u16 targetGroup;                    /* 0x16C */
} BattleView;

/* A line of a menu's command list. */
typedef struct {
    u8 id;                              /* 0x0 */
    u8 menu;                            /* 0x1 */
    u8 targetFlags;                     /* 0x2 */
    u8 lock;                            /* 0x3 */
    u8 allUses;                         /* 0x4 */
    u8 link;                            /* 0x5 */
} CommandLine;

/* A line of a menu's list of spells. */
typedef struct {
    u8 id;                              /* 0x0 */
    u8 mpCost;                          /* 0x1 */
    u8 uses;                            /* 0x2  NOBODY: without end */
    u8 quadraTimes;                     /* 0x3 */
    u8 quadraUses;                      /* 0x4 */
    u8 targetFlags;                     /* 0x5 */
    u8 lock;                            /* 0x6 */
    u8 link;                            /* 0x7 */
} SpellLine;

typedef struct {
    u8 event;                           /* 0x0 */
    u8 param;                           /* 0x1 */
    u8 chance;                          /* 0x2 */
} Reaction;

typedef struct {
    u8 ids[8];                          /* 0x00 */
    Attack attacks[3];                  /* 0x08 */
} Limits;

/* A party member as the menu shows it. */
typedef struct {
    u8 expBonus;                        /* 0x000 */
    u8 unk001;                          /* 0x001 */
    u8 strength;                        /* 0x002 */
    u8 vitality;                        /* 0x003 */
    u8 magic;                           /* 0x004 */
    u8 spirit;                          /* 0x005 */
    u8 dexterity;                       /* 0x006 */
    u8 luck;                            /* 0x007 */
    u16 attack;                         /* 0x008 */
    u16 defense;                        /* 0x00A */
    u16 magicAttack;                    /* 0x00C */
    u16 unk00E;                         /* 0x00E */
    s16 hp;                             /* 0x010 */
    s16 maxHp;                          /* 0x012 */
    s16 mp;                             /* 0x014 */
    s16 maxMp;                          /* 0x016 */
    u16 turnGauge;                      /* 0x018 */
    u16 limitGauge;                     /* 0x01A */
    u8 unk01C[5];                       /* 0x01C */
    u8 commandColumns;                  /* 0x021 */
    u8 unk022[2];                       /* 0x022 */
    Reaction reactions[8];              /* 0x024 */
    u16 attackElements;                 /* 0x03C */
    u16 halvedElements;                 /* 0x03E */
    u16 nullifiedElements;              /* 0x040 */
    u16 absorbedElements;               /* 0x042 */
    s32 attackStatuses;                 /* 0x044 */
    s32 resistedStatuses;               /* 0x048 */
    CommandLine commands[16];           /* 0x04C */
    Limits limits;                      /* 0x0AC */
    SpellLine spells[96];               /* 0x108 */
    u8 unk408[0x38];                    /* 0x408 */
} Member;

typedef struct {
    u8 unk000[0x54];                    /* 0x000 */
    Character characterRecords[9];      /* 0x054 */
    u8 partyMembers[4];                 /* 0x4F8 */
    u8 unk4FC[0x680];                   /* 0x4FC */
    u32 partyGil;                       /* 0xB7C */
    u32 playSeconds;                    /* 0xB80 */
    volatile s32 countdownTime;         /* 0xB84 */
} SaveData;

typedef struct {
    u16 battleSceneNumber;              /* 0x0 */
    u16 battleExitFlags;                /* 0x2 */
} BattleRequest;

typedef struct {
    u16 item;                           /* 0x0 */
    u8 count;                           /* 0x2 */
    u8 targetFlags;                     /* 0x3 */
    u8 restrictions;                    /* 0x4 */
    u8 unk5;                            /* 0x5 */
} BattleItem;

/* What an action's steps hand to each other. */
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
    s32 damageFormula;                  /* 0x040 */
    s32 elements;                       /* 0x044 */
    s32 power;                          /* 0x048 */
    s32 attackStat;                     /* 0x04C */
    s32 targetFlags;                    /* 0x050 */
    s32 sounds[3];                      /* 0x054 */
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
    s32 unk09C[3];                      /* 0x09C */
    s32 harmedTargets;                  /* 0x0A8 */
    s32 repeatHitsLeft;                 /* 0x0AC */
    s32 unk0B0;                         /* 0x0B0 */
    s32 runsLeft;                       /* 0x0B4 */
    s32 targetCount;                    /* 0x0B8 */
    s32 specialRoutine;                 /* 0x0BC */
    s32 specialParameter;               /* 0x0C0 */
    s32 basePower;                      /* 0x0C4 */
    s32 attackerStatus;                 /* 0x0C8 */
    s32 hurtAnimation;                  /* 0x0CC */
    u8 reactions[8];                    /* 0x0D0 */
    s32 thrownWeaponPower;              /* 0x0D8 */
    s32 failText;                       /* 0x0DC */
    s32 unk0E0;                         /* 0x0E0 */
    s32 closingText;                    /* 0x0E4 */
    s32 powerBonusPercent;              /* 0x0E8 */
    s32 unk0EC;                         /* 0x0EC */
    s32 pairedBonuses;                  /* 0x0F0 */
    s32 roundActor;                     /* 0x0F4 */
    s32 repeatLevel;                    /* 0x0F8 */
    s32 unk0FC[0x43];                   /* 0x0FC */
    s32 target;                         /* 0x208 */
    s32 targetEnemyIndex;               /* 0x20C */
    s32 unk210[0x11];                   /* 0x210 */
    s32 targetLevel;                    /* 0x254 */
    s32 unk258[0x6A];                   /* 0x258 */
} ActionWork;

/* A step of the show an action puts on: an animation, a text, a sound. */
typedef struct {
    s8 actor;                           /* 0x0  -1: the list ends */
    u8 kind;                            /* 0x1 */
    u8 action;                          /* 0x2 */
    u8 command;                         /* 0x3 */
    u8 clearedPart;                     /* 0x4 */
    u8 animation;                       /* 0x5 */
    s16 argument;                       /* 0x6 */
    s16 camera;                         /* 0x8 */
    s16 firstTarget;                    /* 0xA */
} AnimRecord;

/* What happens to one target of a step. */
typedef struct {
    s8 target;                          /* 0x0  -1: the list ends */
    s8 attacker;                        /* 0x1 */
    s8 reaction;                        /* 0x2 */
    s8 damageRecord;                    /* 0x3 */
    u16 flags;                          /* 0x4  4: the target falls after it */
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
extern ShownActor shown_actors[];
extern SaveData savedGame;
extern Member memberBattleRecords[];
extern BattleItem battleItems[];
extern ActionWork *currentAttack;
extern Command commandRecords[];
extern Attack attackRecords[];
extern Item itemRecords[];
extern Weapon weaponTable[];
extern s32 battle_error;
extern s32 mimicActionsLeft;
extern s32 turnActor;
extern s32 animRecordCount;
extern s32 targetResultCount;
extern AnimRecord animRecords[];
extern TargetResult targetResults[];
extern u8 readyActors[];
extern s16 battleInputWindow;
extern u16 heldButtons;

/* Outside this lot. */
extern void BattleFileLoad(s32 file, void *to, void *done);
extern void DiscWait(void (*wait)(void));
extern s32 GetHighestBit(s32 mask);
extern s32 CountBits(s32 mask);
extern s32 PickRandomBit(s32 mask);
extern s32 BattleRandomBelow(s32 range);
extern u8 *GetBattleText(s32 text);
extern void BattleErrorSet(s32 error);
extern s32 GetCharacterLimitAttack(s32 character, s32 place);
extern void UnpackBinWithClearedEnd(void *from, void *to);
extern void ShowBattleTextWithValues(s32 unit, s32 text, s32 color, void *args);
extern void QueueSingleAnimation(s32 unit, s32 what, s32 kind, s32 effect, s32 value, s16 flags, s32 status);
extern s32 FindSceneAttackIndex(s32 attack);
extern void RunAnimRecords(void);
extern void ShowBattleMessage(s16 message);

/* This lot. */
extern void SetTurnActor(s32 unit);
extern void StartLuckySevens(void);
extern void FindAttackMagicSlot(s32 unit);
extern void QueueAttackerScript(s32 what);
extern AnimRecord *NewAnimRecord(void);
extern TargetResult *NewTargetResult(void);
extern void KeepLastKillFlag(void);
extern void EndTargetResults(void);
extern void QueueAnimNote(s32 unit, s32 kind, s32 what, s32 value);
extern void SetLastAnimRecordAction(s32 command, s32 action);
extern void ClearAnimQueue(void);
extern void UpdateGaugeWait(s32 busy);
extern void RunBattleAnimations(void);
extern void RunPendingAnimations(void);
extern void ClearKillFlags(s32 unit);
extern void ReplaceTargetReaction(s32 unit, s32 from, s32 to, s32 dying_only);
extern s32 RunBattleArenaInterval(void);
extern s32 GetOrSetGaugeWait(s32 state);
extern s32 AreTurnGaugesStopped(void);
extern void QueueBattleAction(QueuedAction *action);
extern void QueueBattleCommand(s32 unit, s32 priority, s32 command, s32 param, s32 targets);
extern void QueuePlayerCommand(s16 unit, s16 command, s16 param, s16 targets);
extern void CopyHpMpToDisplay(void);
extern s32 GetControllingMember(s32 unit);
extern void UpdateTargetMasks(void);
extern s32 RunArenaPrompt(void);
extern s32 RunPartySwitchPrompt(void);
extern s32 IsBattlePictureBusy(void);
extern s32 SetActorAimBone(s32 model, s32 value);
extern s32 GetFirstCommand(s32 unit);
extern s32 GetCommandedActor(s32 unit);
extern void AddReadyActor(s32 unit);
extern void RemoveReadyActor(s32 unit);
extern void ReadyLimitCommand(s32 unit);
extern void ClearLimitCommand(s32 unit);
extern void RefreshCommandMenu(s32 unit, s32 status);
extern s32 RefreshMagicList(s32 unit, s32 status, s32 first, s32 count);
extern void AddEnemySkillToMenu(s32 unit, s32 spell);
extern void RemoveReservedItem(s16 unit, s16 item);
extern void ReserveBattleItem(s16 unit, s16 item);
extern void ReturnReservedItems(s16 unit);
extern void PutBackReturnedItems(void);
extern u16 PickRandomSpareWeapon(void);
extern void QueueSupportReactions(s32 unit, s32 event);
extern s32 MakeBattleMessage(u8 *text, void *args);
extern u8 *FindAiScript(u16 *scripts, s32 owner, s32 event);
extern void RunActorAiScript(s32 unit, s32 event, s32 mode);
extern void RunFormationScripts(void);
extern void HandleActorDeath(s32 by, s32 unit, s32 quiet);
extern void QueueBattleEvent(s32 queue, s32 unit, s32 job, s32 value);
extern void RunBattleEvents(s32 queue);
extern void SetTargetFlagsOnce(s32 target_flags);
extern void SetSpecialRule(s32 extra, s32 param);
extern void SetAttackStatuses(s32 change, s32 statuses);
extern void SetAttackSupportEffect(s32 times);

#endif
