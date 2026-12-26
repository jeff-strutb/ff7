/* The battle's records in full, for the programs that set a battle up and end it and for the arena.
 * They are those of battle_rules.h and attack.h with every field that these programs fill. */
#ifndef BATTLE_RECORDS_H
#define BATTLE_RECORDS_H

#define NOBODY 0xFF
#define NOTHING 0xFFFF
#define UNITS 10
#define PARTY 3
#define FIRST_ENEMY 4
#define ENEMIES 6
#define ACTIONS 64
#define BAG 320
#define CHARACTERS 9
#define LIMITS 12
#define PLAYABLE 9

/* The three queues of small jobs. */
#define TO_MENU 0
#define TO_PARTY 1
#define TO_RULES 2

/* The statuses of a unit. */
#define DEAD 1
#define SAD 0x10
#define FURIOUS 0x20
#define HASTED 0x100
#define FROG 0x800
#define SMALL 0x1000
#define STONE 0x4000
#define BARRIER 0x10000
#define MAGIC_BARRIER 0x20000
#define REFLECT 0x40000
#define DEATH_SENTENCE 0x200000
#define BERSERK 0x800000

/* battleModeFlags */
#define PRE_EMPTIVE 4
#define CANNOT_RUN 8
#define IN_ARENA 0x40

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
    u8 name[0x20];                      /* 0x00 */
    u8 level;                           /* 0x20 */
    u8 speed;                           /* 0x21 */
    u8 luck;                            /* 0x22 */
    u8 evade;                           /* 0x23 */
    u8 attack;                          /* 0x24 */
    u8 defense;                         /* 0x25  half of what counts */
    u8 magicAttack;                     /* 0x26 */
    u8 magicDefense;                    /* 0x27  half of what counts */
    u8 elementTypes[8];                 /* 0x28 */
    u8 elementRates[8];                 /* 0x30 */
    u8 attackAnimations[16];            /* 0x38 */
    u16 attacks[16];                    /* 0x48 */
    u16 attackCameras[16];              /* 0x68 */
    u8 dropRates[4];                    /* 0x88 */
    u16 drops[4];                       /* 0x8C */
    u16 controlledAttacks[3];           /* 0x94 */
    u16 silentFlags;                    /* 0x9A */
    u16 mp;                             /* 0x9C */
    u16 ap;                             /* 0x9E */
    u16 morphItem;                      /* 0xA0 */
    u8 backDamageRate;                  /* 0xA2 */
    u8 unkA3;                           /* 0xA3 */
    s32 hp;                             /* 0xA4 */
    s32 exp;                            /* 0xA8 */
    s32 gil;                            /* 0xAC */
    s32 openStatuses;                   /* 0xB0  the statuses it can get */
    u8 unkB4[4];                        /* 0xB4 */
} SceneEnemy;

/* A character as the save data keeps it. */
typedef struct {
    u8 character;                       /* 0x00 */
    u8 level;                           /* 0x01 */
    u8 strength;                        /* 0x02 */
    u8 vitality;                        /* 0x03 */
    u8 magic;                           /* 0x04 */
    u8 spirit;                          /* 0x05 */
    u8 dexterity;                       /* 0x06 */
    u8 luck;                            /* 0x07 */
    u8 bonuses[6];                      /* 0x08  won with Sources */
    u8 limitLevel;                      /* 0x0E  1 to 4 */
    u8 limitGauge;                      /* 0x0F */
    u8 name[12];                        /* 0x10 */
    u8 weapon;                          /* 0x1C */
    u8 armor;                           /* 0x1D */
    u8 accessory;                       /* 0x1E  NOBODY: none */
    u8 statusFlags;                     /* 0x1F  SAD, FURIOUS */
    u8 row;                             /* 0x20  1: front row */
    u8 levelProgress;                   /* 0x21  0 to 61 */
    u16 limitsLearned;                  /* 0x22  one bit for each limit */
    u16 kills;                          /* 0x24 */
    u16 limitUses[3];                   /* 0x26  how often it used the first limit of each level */
    u16 hp;                             /* 0x2C */
    u16 baseHp;                         /* 0x2E  most HP without materia */
    u16 mp;                             /* 0x30 */
    u16 baseMp;                         /* 0x32 */
    u8 unk34[4];                        /* 0x34 */
    u16 maxHp;                          /* 0x38 */
    u16 maxMp;                          /* 0x3A */
    u32 exp;                            /* 0x3C */
    s32 weaponMateria[8];               /* 0x40  the number in the low byte, the AP above; -1: none */
    s32 armorMateria[8];                /* 0x60 */
    s32 expToNext;                      /* 0x80 */
} SavedCharacter;

/* What the rules keep of a unit beside its main record. */
typedef struct {
    u16 timeStep;                       /* 0x00 */
    u16 gaugeStep;                      /* 0x02 */
    u16 gauge;                          /* 0x04 */
    s16 hpDrift;                        /* 0x06 */
    u16 gaugeFlags;                     /* 0x08  1: the limit is full, the gauge runs fast */
    u16 countdownStep;                  /* 0x0A */
    u8 standIn;                         /* 0x0C  the unit that is hit in its place; NOBODY: none */
    u8 accessoryEffect;                 /* 0x0D */
    u8 menuPartsToRefresh;              /* 0x0E */
    u8 sameKindNumber;                  /* 0x0F  tells enemies of one name apart */
    u8 statusTimers[16];                /* 0x10 */
    u8 statBonuses[8];                  /* 0x20 */
    u8 reflectsLeft;                    /* 0x28 */
    u8 flags;                           /* 0x29  1: nothing left to steal; 2: strikes far off; 8: changed form; 0x10: made an item */
    u8 turns;                           /* 0x2A */
    u8 firstDeathEffect;                /* 0x2B */
    s32 pendingHp;                      /* 0x2C */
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
    u8 limitLevel;                      /* 0x05  counted from 0; NOBODY: has no limit */
    u8 manipulatedEnemy;                /* 0x06 */
    u8 kills;                           /* 0x07 */
    u16 limitGauge;                     /* 0x08 */
    u16 shownLimitGauge;                /* 0x0A */
    u16 lastMp;                         /* 0x0C */
    u16 lastHp;                         /* 0x0E */
    u16 baseMaxMp;                      /* 0x10 */
    u16 baseMaxHp;                      /* 0x12 */
    u16 mpLimit;                        /* 0x14 */
    u16 hpLimit;                        /* 0x16 */
    u16 repeatLinks[2];                 /* 0x18 */
    u32 limitDivisor;                   /* 0x1C  the larger, the slower the limit gauge fills */
    s32 accessoryStatuses;              /* 0x20 */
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
    u8 unk06[2];                        /* 0x06 */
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
    u16 cameras[2];                     /* 0x08 */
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
    u8 unk00[0xA];                      /* 0x00 */
    u16 restrictMask;                   /* 0x0A */
    u8 targetFlags;                     /* 0x0C */
    u8 unk0D[0xF];                      /* 0x0D */
} Item;

typedef struct {
    u8 targetFlags;                     /* 0x00 */
    u8 effect;                          /* 0x01 */
    u8 formula;                         /* 0x02 */
    u8 unk03[4];                        /* 0x03 */
    u8 criticalBonus;                   /* 0x07 */
    u8 accuracy;                        /* 0x08 */
    u8 unk09[2];                        /* 0x09 */
    u8 highSounds;                      /* 0x0B  a bit for each sound that is number 256 and up */
    u16 camera;                         /* 0x0C */
    u8 unk0E[2];                        /* 0x0E */
    u16 elements;                       /* 0x10 */
    u8 unk12[0x12];                     /* 0x12 */
    u8 sounds[3];                       /* 0x24 */
    u8 impact;                          /* 0x27 */
    u16 special;                        /* 0x28 */
    u16 restrictMask;                   /* 0x2A */
} Weapon;

typedef struct {
    u8 unk00[4];                        /* 0x00 */
    u8 evade;                           /* 0x04 */
    u8 magicEvade;                      /* 0x05 */
    u8 unk06[0x1A];                     /* 0x06 */
    u16 restrictMask;                   /* 0x20 */
    u16 unk22;                          /* 0x22 */
} Armor;

typedef struct {
    u8 unk00[5];                        /* 0x00 */
    u8 effect;                          /* 0x05 */
    u8 unk06[8];                        /* 0x06 */
    u16 restrictMask;                   /* 0x0E */
} Accessory;

typedef struct {
    u8 menu;                            /* 0x0 */
    u8 targetFlags;                     /* 0x1 */
    u16 unk2;                           /* 0x2 */
    u16 cameraOne;                      /* 0x4 */
    u16 cameraMany;                     /* 0x6 */
} Command;

typedef struct {
    u8 unk00[0xD];                      /* 0x00 */
    u8 kind;                            /* 0x0D */
    u8 unk0E[6];                        /* 0x0E */
} Materia;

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
    QueuedAction lastCommands[2];       /* 0x0FCC */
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
    u8 enemyKindCounts[3];              /* 0x221C */
    u8 unk221F;                         /* 0x221F */
    u16 reactedActors;                  /* 0x2220 */
    u16 lastCommandSupport[2];          /* 0x2222 */
    s16 lastQueuedPriority;             /* 0x2226 */
    u16 unreactingActors;               /* 0x2228 */
    u16 sevensAttacks;                  /* 0x222A */
} BattleWork;

/* The main record of a unit. */
typedef struct {
    s32 statuses;                       /* 0x00 */
    s32 flags;                          /* 0x04  8: can be aimed at; 0x10: must be beaten; 0x40: back row; 0x80: turned round */
    s8 kind;                            /* 0x08  -1: nobody is there */
    u8 level;                           /* 0x09 */
    u8 unk0A[2];                        /* 0x0A */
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
    u8 unk17[9];                        /* 0x17 */
    u16 defense;                        /* 0x20 */
    u16 magicDefense;                   /* 0x22 */
    u16 speciesNumber;                  /* 0x24 */
    u16 unk26;                          /* 0x26 */
    u16 mp;                             /* 0x28 */
    u16 maxMp;                          /* 0x2A */
    u32 hp;                             /* 0x2C */
    u32 maxHp;                          /* 0x30 */
    u8 unk34[0x10];                     /* 0x34 */
    s32 previousStatuses;               /* 0x44 */
    u8 unk48[4];                        /* 0x48 */
    u8 enemyMark;                           /* 0x4C */
    u8 magicEvade;                      /* 0x4D */
    u8 row;                             /* 0x4E */
    u8 aimBone;                         /* 0x4F */
    u16 stolenGil;                      /* 0x50 */
    u16 stolenItem;                     /* 0x52 */
    u16 unk54;                          /* 0x54 */
    u8 defaultReaction;                           /* 0x56  8 for the party, 2 for enemies */
    u8 unk57;                           /* 0x57 */
    s32 gil;                            /* 0x58 */
    s32 exp;                            /* 0x5C */
    u8 unk60[8];                        /* 0x60 */
} BattleActor;

/* What the units' scripts can read and write. */
typedef struct {
    u8 unk00[4];                        /* 0x00 */
    u8 battleFormationCopy;             /* 0x04 */
    u8 unk05[5];                        /* 0x05 */
    u16 presentActors;                  /* 0x0A */
    u8 unk0C[0xC];                      /* 0x0C */
    u16 partyActorMask;                 /* 0x18 */
    u16 enemyActorMask;                 /* 0x1A */
    u8 unk1C[6];                        /* 0x1C */
    u16 battleEndFlags;                 /* 0x22 */
    u8 unk24[4];                        /* 0x24 */
    u16 battleFormationNumber;          /* 0x28 */
    u8 unk2A[2];                        /* 0x2A */
    u16 specialBattleFlags;             /* 0x2C  4: several parties fight; 8: the last duel; 0x10: Cloud learns his limits; 0x20: nothing won */
    u8 unk2E[2];                        /* 0x2E */
    u16 enemyParty;                     /* 0x30  which of the enemy parties, when several are fought */
    u8 unk32[0xA];                      /* 0x32 */
    BattleActor battleActors[UNITS];    /* 0x3C */
    s32 ownMemory[UNITS][32];           /* 0x44C  what each unit's scripts keep */
} ScriptVars;

typedef struct {
    s16 enemy;                          /* 0x0  -1: the place is empty; which of the scene's three kinds */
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
    u16 stage;                          /* 0x000 */
    u16 nextBattle;                     /* 0x002 */
    u16 runCount;                       /* 0x004 */
    u16 unk006;                         /* 0x006 */
    u16 nextBattles[4];                 /* 0x008 */
    u16 formationFlags;                 /* 0x010  4: the party can run; 8: no victory pose; 0x10: no pre-emptive attack */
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
    u16 battleModeFlags;                /* 0x156 */
    u16 arenaBattlesWon;                /* 0x158 */
    u16 targetGroups[3];                /* 0x15A  the units that stand together, for each of three places */
    u8 unk160[0xC];                     /* 0x160 */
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
    u8 uses;                            /* 0x2 */
    u8 quadraTimes;                     /* 0x3 */
    u8 quadraUses;                      /* 0x4 */
    u8 targetFlags;                     /* 0x5 */
    u8 lock;                            /* 0x6 */
    u8 link;                            /* 0x7 */
} SpellLine;

/* The limits a member can choose from. */
typedef struct {
    u8 ids[3];                          /* 0x00  NOBODY: none */
    u8 targetFlags[3];                  /* 0x03 */
    u8 count;                           /* 0x06 */
    u8 clearedPart;                           /* 0x07 */
    Attack attacks[3];                  /* 0x08 */
} Limits;

/* A party member as the menu shows it. */
typedef struct {
    u8 expBonus;                        /* 0x000  sixteenths of the experience; 0: as always */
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
    u16 magicDefense;                   /* 0x00E */
    s16 hp;                             /* 0x010 */
    s16 maxHp;                          /* 0x012 */
    s16 mp;                             /* 0x014 */
    s16 maxMp;                          /* 0x016 */
    u16 turnGauge;                      /* 0x018 */
    u16 limitGauge;                     /* 0x01A */
    u16 deathTime;                      /* 0x01C */
    u16 stoneTime;                      /* 0x01E */
    u8 limitLevel;                      /* 0x020 */
    u8 commandColumns;                  /* 0x021 */
    u8 clearedPart;                          /* 0x022 */
    u8 flags;                           /* 0x023  4: strikes far off; 8: most HP and most MP changed over */
    u8 reactions[0x18];                 /* 0x024 */
    u16 attackElements;                 /* 0x03C */
    u16 halvedElements;                 /* 0x03E */
    u16 nullifiedElements;              /* 0x040 */
    u16 absorbedElements;               /* 0x042 */
    s32 attackStatuses;                 /* 0x044 */
    s32 resistedStatuses;               /* 0x048 */
    CommandLine commands[16];           /* 0x04C */
    Limits limits;                      /* 0x0AC */
    SpellLine spells[96];               /* 0x108  56 of magic, 16 summons, 24 enemy skills */
    Weapon weapon;                      /* 0x408 */
    u8 unk434[0xC];                     /* 0x434 */
} Member;

/* The saved game. */
typedef struct {
    u8 unk000[0x54];                    /* 0x000 */
    SavedCharacter characterRecords[CHARACTERS]; /* 0x054 */
    u8 partyMembers[4];                 /* 0x4F8 */
    u16 itemStock[BAG];                 /* 0x4FC  the number in the low nine bits, how many above */
    u8 unk77C[0x400];                   /* 0x77C */
    u32 partyGil;                       /* 0xB7C */
    volatile s32 playSeconds;           /* 0xB80 */
    u8 unkB84[0x90];                    /* 0xB84 */
    u8 arenaPoints[4];                  /* 0xC14  the low byte first */
    u8 arenaRound;                      /* 0xC18 */
    u8 unkC19[0x28D];                   /* 0xC19 */
    u8 apWon[4];                        /* 0xEA6  all AP of the game, the low byte first */
    u8 unkEAA[0x1FC];                   /* 0xEAA */
    u16 availableCharacters;            /* 0x10A6 */
    u8 unk10A8[0x30];                   /* 0x10A8 */
    u8 battleSpeed;                     /* 0x10D8 */
    u8 unk10D9;                         /* 0x10D9 */
    u16 optionFlags;                    /* 0x10DA */
} SaveData;

typedef struct {
    u16 item;                           /* 0x0 */
    u8 count;                           /* 0x2 */
    u8 targetFlags;                     /* 0x3 */
    u8 restrictions;                    /* 0x4 */
    u8 unk5;                            /* 0x5 */
} BattleItem;

/* The enemies of a battle fought by several parties: what each has left. It lies in the place that counts
 * the experience after other battles. */
typedef struct {
    s32 metEnemies;                     /* 0x00  six bits for each enemy party; 1: not met yet */
    s32 enemyParty;                     /* 0x04 */
    s32 enemyHp[5][ENEMIES];            /* 0x08 */
} PartyBattles;

/* The enemies of the scene, in front of the place of the battle. */
typedef struct {
    s16 enemyIds[3];                    /* 0x000 */
    s16 unk6;                           /* 0x006 */
    BattleView view;                    /* 0x008 */
} SceneView;

/* How a character grows, and its limits. */
typedef struct {
    u8 curves[9];                       /* 0x00  the curve of each value: six stats, HP, MP, experience */
    u8 unk09[3];                        /* 0x09 */
    u8 limits[12];                      /* 0x0C */
    u16 killsNeeded[2];                 /* 0x18  for the first limit of the second and the third level; 0xFFFF: never */
    u16 usesNeeded[3][2];               /* 0x1C  of a level's first limit, for its second one; 0xFFFF: never */
    s32 limitDivisors[4];               /* 0x28  one for each level of limits */
} CharacterGrowth;

/* What the screen shows of a member after a battle. */
typedef struct {
    s32 toNext;                         /* 0x0 */
    s32 exp;                            /* 0x4 */
    u8 bar;                             /* 0x8 */
    u8 level;                           /* 0x9 */
    u16 limitsLearned;                  /* 0xA */
} ExpShown;

/* An item won. */
typedef struct {
    s16 item;                           /* 0x0 */
    s16 count;                          /* 0x2 */
    u16 taken;                          /* 0x4 */
} ItemWon;

/* What a battle brings in. */
typedef struct {
    s32 exp;                            /* 0x00 */
    s32 ap;                             /* 0x04 */
    s32 gil;                            /* 0x08 */
    ExpShown shown[PARTY];              /* 0x0C */
    ItemWon items[4];                   /* 0x30 */
} Spoils;

extern BattleWork battleWork;
extern ScriptVars battleScriptVars;
extern BattleView battleSetup;
extern SaveData savedGame;
extern CharacterGrowth characterGrowth[];
extern Member memberBattleRecords[];
extern BattleItem battleItems[];
extern SavedCharacter arenaSavedCharacter;
extern Command commandRecords[];
extern Attack attackRecords[];
extern Accessory accessoryRecords[];
extern Armor armorRecords[];
extern Item itemRecords[];
extern Materia materia_records[];
extern Weapon weaponTable[];

#endif
