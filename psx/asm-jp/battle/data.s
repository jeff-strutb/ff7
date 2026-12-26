# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data battle 800A0000 commandStarts
.section .data.commandStarts, "aw", @progbits
.globl commandStarts
commandStarts:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x0, 0x1
.globl D_800A0001
D_800A0001:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x1, 0x1
.globl D_800A0002
D_800A0002:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x2, 0x96
.globl commandSteps
commandSteps:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x98, 0x70
.globl effectKindChanges
effectKindChanges:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x108, 0x4
.globl D_800A010C
D_800A010C:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x10C, 0x14

# @data battle 800A01A8 memberHurtAnimations
.section .data.memberHurtAnimations, "aw", @progbits
.globl memberHurtAnimations
memberHurtAnimations:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x1A8, 0x8

# @data battle 800A0278 randomReactionCommands
.section .data.randomReactionCommands, "aw", @progbits
.globl randomReactionCommands
randomReactionCommands:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x278, 0x8
    .word PickRandomCommand
    .word PickRandomMagic
    .word PickRandomSummon
.globl reactionCommands
reactionCommands:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x28C, 0x4
.globl D_800A0290
D_800A0290:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x290, 0xC
.globl D_800A029C
D_800A029C:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x29C, 0x24
.globl specialRuleMoments
specialRuleMoments:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x2C0, 0x48

# @data battle 800A0398 mergeStatPercents
.section .data.mergeStatPercents, "aw", @progbits
.globl mergeStatPercents
mergeStatPercents:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x398, 0x8
.globl opposedStatusPairs
opposedStatusPairs:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x3A0, 0x10

# @data battle 800A042C D_800A042C
.section .data.D_800A042C, "aw", @progbits
.globl D_800A042C
D_800A042C:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x42C, 0x4

# @data battle 800A04B0 formulaSpecialRules
.section .data.formulaSpecialRules, "aw", @progbits
.globl formulaSpecialRules
formulaSpecialRules:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4B0, 0xC
.globl statusTimerLengths
statusTimerLengths:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4BC, 0x14
.globl timedStatusBits
timedStatusBits:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4D0, 0x10
.globl hitTestRoutines
hitTestRoutines:
    .word CheckPhysicalHit
    .word CheckMagicHit
    .word CheckCriticalHit
    .word SkipHitCheck
    .word SkipHitCheck
    .word SkipHitCheck
    .word TryManipulateEnemy
    .word CheckLevelDivisibleHit

# @data battle 800A0564 D_800A0564
.section .data.D_800A0564, "aw", @progbits
.globl D_800A0564
D_800A0564:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x564, 0x4

# @data battle 800A05D8 D_800A05D8
.section .data.D_800A05D8, "aw", @progbits
.globl D_800A05D8
D_800A05D8:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x5D8, 0x4

# @data battle 800A05F8 D_800A05F8
.section .data.D_800A05F8, "aw", @progbits
.globl D_800A05F8
D_800A05F8:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x5F8, 0x4

# @data battle 800A0630 D_800A0630
.section .data.D_800A0630, "aw", @progbits
.globl D_800A0630
D_800A0630:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x630, 0x4

# @data battle 800A0720 D_800A0720
.section .data.D_800A0720, "aw", @progbits
.globl D_800A0720
D_800A0720:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x720, 0x4

# @data battle 800A0AC4 D_800A0AC4
.section .data.D_800A0AC4, "aw", @progbits
.globl D_800A0AC4
D_800A0AC4:
    .incbin "orig/psx-jp/img/BATTLE.X", 0xAC4, 0x4

# @data battle 800A0AE4 D_800A0AE4
.section .data.D_800A0AE4, "aw", @progbits
.globl D_800A0AE4
D_800A0AE4:
    .incbin "orig/psx-jp/img/BATTLE.X", 0xAE4, 0x4

# @data battle 800A0B34 D_800A0B34
.section .data.D_800A0B34, "aw", @progbits
.globl D_800A0B34
D_800A0B34:
    .incbin "orig/psx-jp/img/BATTLE.X", 0xB34, 0x4

# @data battle 800A0B84 D_800A0B84
.section .data.D_800A0B84, "aw", @progbits
.globl D_800A0B84
D_800A0B84:
    .incbin "orig/psx-jp/img/BATTLE.X", 0xB84, 0x4

# @data battle 800A0C04 D_800A0C04
.section .data.D_800A0C04, "aw", @progbits
.globl D_800A0C04
D_800A0C04:
    .incbin "orig/psx-jp/img/BATTLE.X", 0xC04, 0x4

# @data battle 800A0CD4 D_800A0CD4
.section .data.D_800A0CD4, "aw", @progbits
.globl D_800A0CD4
D_800A0CD4:
    .incbin "orig/psx-jp/img/BATTLE.X", 0xCD4, 0x4

# @data battle 800A0D54 D_800A0D54
.section .data.D_800A0D54, "aw", @progbits
.globl D_800A0D54
D_800A0D54:
    .incbin "orig/psx-jp/img/BATTLE.X", 0xD54, 0x4

# @data battle 800A0D98 D_800A0D98
.section .data.D_800A0D98, "aw", @progbits
.globl D_800A0D98
D_800A0D98:
    .incbin "orig/psx-jp/img/BATTLE.X", 0xD98, 0x20
.globl D_800A0DB8
D_800A0DB8:
    .incbin "orig/psx-jp/img/BATTLE.X", 0xDB8, 0x10
.globl D_800A0DC8
D_800A0DC8:
    .incbin "orig/psx-jp/img/BATTLE.X", 0xDC8, 0xC

# @data battle 800A0E48 D_800A0E48
.section .data.D_800A0E48, "aw", @progbits
.globl D_800A0E48
D_800A0E48:
    .incbin "orig/psx-jp/img/BATTLE.X", 0xE48, 0xC

# @data battle 800A0ED8 D_800A0ED8
.section .data.D_800A0ED8, "aw", @progbits
.globl D_800A0ED8
D_800A0ED8:
    .incbin "orig/psx-jp/img/BATTLE.X", 0xED8, 0x4

# @data battle 800A0F40 D_800A0F40
.section .data.D_800A0F40, "aw", @progbits
.globl D_800A0F40
D_800A0F40:
    .incbin "orig/psx-jp/img/BATTLE.X", 0xF40, 0x4

# @data battle 800A0FB8 D_800A0FB8
.section .data.D_800A0FB8, "aw", @progbits
.globl D_800A0FB8
D_800A0FB8:
    .incbin "orig/psx-jp/img/BATTLE.X", 0xFB8, 0x4

# @data battle 800A0FD8 D_800A0FD8
.section .data.D_800A0FD8, "aw", @progbits
.globl D_800A0FD8
D_800A0FD8:
    .incbin "orig/psx-jp/img/BATTLE.X", 0xFD8, 0x4

# @data battle 800A10E0 D_800A10E0
.section .data.D_800A10E0, "aw", @progbits
.globl D_800A10E0
D_800A10E0:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x10E0, 0x20

# @data battle 800A1124 D_800A1124
.section .data.D_800A1124, "aw", @progbits
.globl D_800A1124
D_800A1124:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x1124, 0x4

# @data battle 800D1530 ClearCodeCache
.section .data.ClearCodeCache, "aw", @progbits
.globl ClearCodeCache
ClearCodeCache:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x31530, 0x1000

# @data battle 800D3544 model_faces_read
.section .data.model_faces_read, "aw", @progbits
.globl model_faces_read
model_faces_read:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x33544, 0x2
.globl model_faces_drawn
model_faces_drawn:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x33546, 0x2

# @data battle 800E7FC0 turnActor
.section .data.turnActor, "aw", @progbits
.globl turnActor
turnActor:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x47FC0, 0x10
.globl readyActors
readyActors:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x47FD0, 0x1
.globl D_800E7FD1
D_800E7FD1:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x47FD1, 0xF
.globl characterAiScriptSets
characterAiScriptSets:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x47FE0, 0xC
    .word EventResetTurnGauge
    .word EventEmptyLimitGauge
    .word EventDropActor
    .word EventAddItemToList
    .word EventLeaveCommandLine
    .word EventEndActorTurn
    .word EventRenewCommandLine
    .word EventSetGaugeWait
    .word EventStartActingAlone
    .word EventStopActingAlone
    .word EventSetManipulated
    .word EventStealRandomItem
    .word EventRefreshMenu
    .word EventAddEnemySkill
    .word EventForgetEnemies
    .word EventFreeBusyMembers
    .word EventRemoveThrownWeapon
    .word EventWithoutEffect
    .word EventShowLimitMessage
    .word EventKeepStolenItem
    .word EventStatusRunsOut
    .word EventStatusRunsOut
    .word EventDeathSentenceEnds
    .word EventTurnToStone
    .word EventStatusRunsOut
    .word EventStatusRunsOut
    .word EventPoisonHurts
    .word EventStatusRunsOut
    .word EventStatusRunsOut
    .word EventStatusRunsOut
    .word EventStatusRunsOut
    .word EventStatusRunsOut
    .word EventUnusedTimerEnds
    .word EventUnusedTimerEnds
    .word EventUnusedTimerEnds
    .word EventUnusedTimerEnds
    .word EventNothing16
    .word EventLimitBreakUsed
    .word EventEnemySkillLearned
    .word EventRemoveMembers
    .word EventShowStolenItem
    .word EventAskMenuRefresh
    .word EventSetTimerFlag64
    .word EventShowArenaHandicap
    .word EventSetShownMaximum
    .word EventNothing25
.globl battleEventRoutines
battleEventRoutines:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x480A4, 0xC
.globl commandStepRoutines
commandStepRoutines:
    .word SetupMagicCommand
    .word SetupSummonCommand
    .word SetupItemCommand
    .word SetupEnemySkillCommand
    .word SetupRowChangeCommand
    .word SetupDefendCommand
    .word SetupLimitCommand
    .word SetupSceneAttackCommand
    .word ShowScriptMessage
    .word RunCurrentAttack
    .word ResolveTargetsStep
    .word TargetOnlySelf
    .word LoadAttackRecord
    .word LoadItemRecord
    .word LoadWeaponRecord
    .word QueueAttackerAnimation
    .word SetupQuadCut
    .word RunScriptsOfTargets
    .word SetupDoubleCut
    .word SetupPoisonTick
    .word WaitForBattleMessage
    .word SetupRandomTargetAct
    .word ShowSenseResults
    .word QueueMimickedCommands
    .word SetupFlash
    .word SetupThrowCommand
    .word SetupManipulateCommand
    .word SetupDeathblow
    .word SetupMorph
    .word SetupCoinCommand
    .word SetupStealTargets
.globl slotReelRows
slotReelRows:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4812C, 0x1
.globl D_800E812D
D_800E812D:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4812D, 0x1
.globl D_800E812E
D_800E812E:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4812E, 0x16
.globl manyTargetAnimations
manyTargetAnimations:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x48144, 0x1
.globl D_800E8145
D_800E8145:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x48145, 0xF
.globl hitTestLists
hitTestLists:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x48154, 0x20
.globl hitRuleFlags
hitRuleFlags:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x48174, 0x10
.globl damageRuleRoutines
damageRuleRoutines:
    .word SetNoDamage
    .word CalcPhysicalDamage
    .word CalcMagicDamage
    .word CalcShareOfPoints
    .word CalcShareOfMaxPoints
    .word CalcHealing
    .word CalcFixedDamage
    .word CalcPowerAgainstDefence
    .word SetFullRecovery
    .word CalcThrownWeaponDamage
    .word CalcDamageSharedByTargets
    .incbin "orig/psx-jp/img/BATTLE.X", 0x481B0, 0x14
    .word CalcAttackerHpDamage
    .word CalcAttackerLostHpDamage
    .word EmptyDamageRuleA
    .word EmptyDamageRuleB
    .word EmptyDamageRuleC
    .word EmptyDamageRuleD
    .word EmptyDamageRuleE
    .word EmptyDamageRuleF
    .word CalcDiceDamage
    .word CalcEscapeCountDamage
    .word CalcAllButOneHp
    .word CalcPlayTimeDamage
    .word CalcKillCountDamage
    .word CalcMateriaCountDamage
    .incbin "orig/psx-jp/img/BATTLE.X", 0x481FC, 0x8
.globl statusChangeRoutines
statusChangeRoutines:
    .word OnActorDeath
    .word OnActorRevival
    .word OnSpeedStatusChange
    .word OnMagicStatusChange
    .word OnActorHalted
    .word OnActorReleased
    .word UpdateHpDrift
    .word OnReflectGained
    .word OnControlLoss
    .word LetActorActAgain
    .word OnControlReturn
    .word OnSpecialStatusChange
    .word OnManipulateChange
    .word StartStatusTimer
    .word StopStatusTimer
    .word OnReflectLost
.globl statusStartJobs
statusStartJobs:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x48244, 0x20
.globl statusEndJobs
statusEndJobs:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x48264, 0x20
.globl aiConstantTypes
aiConstantTypes:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x48284, 0xC
.globl no_offset
no_offset:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x48290, 0x8
.globl cameraUpDirection
cameraUpDirection:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x48298, 0x10
.globl battle_world_scale
battle_world_scale:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x482A8, 0x24
.globl D_800E82CC
D_800E82CC:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x482CC, 0xC
.globl cameraScriptFiles
cameraScriptFiles:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x482D8, 0x48
.globl stageFiles
stageFiles:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x48320, 0x2B8
.globl enemyModelFiles
enemyModelFiles:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x485D8, 0x18
.globl partyModelFiles
partyModelFiles:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x485F0, 0xC28
.globl effect_files
effect_files:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x49218, 0x4
.globl D_800E921C
D_800E921C:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4921C, 0x164
.globl sword_face_places
sword_face_places:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x49380, 0x88
.globl sword_shade
sword_shade:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x49408, 0x2
.globl sword_shade_before
sword_shade_before:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4940A, 0x2
.globl partyPlaces
partyPlaces:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4940C, 0x2
.globl D_800E940E
D_800E940E:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4940E, 0x2
.globl D_800E9410
D_800E9410:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x49410, 0xA0
.globl pairPlaces
pairPlaces:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x494B0, 0x2
.globl D_800E94B2
D_800E94B2:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x494B2, 0x2
.globl D_800E94B4
D_800E94B4:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x494B4, 0x68
.globl partyTurns
partyTurns:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4951C, 0x38
.globl pairTurns
pairTurns:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x49554, 0x24
    .word opening_eye_scripts
    .word opening_target_scripts
    .incbin "orig/psx-jp/img/BATTLE.X", 0x49580, 0xE64
.globl opening_eye_scripts
opening_eye_scripts:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4A3E4, 0x19C
.globl opening_target_scripts
opening_target_scripts:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4A580, 0x19C
.globl idle_eye_script
idle_eye_script:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4A71C, 0x4
.globl idle_target_script
idle_target_script:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4A720, 0x4
.globl statusColours
statusColours:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4A724, 0x1
.globl D_800EA725
D_800EA725:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4A725, 0x1
.globl D_800EA726
D_800EA726:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4A726, 0x1
.globl D_800EA727
D_800EA727:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4A727, 0x29
.globl statusPictureCorners
statusPictureCorners:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4A750, 0x20
.globl statusPictureU
statusPictureU:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4A770, 0x4
.globl statusPictureCounter
statusPictureCounter:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4A774, 0x4
.globl countdownDigitCorners
countdownDigitCorners:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4A778, 0x40
.globl hitNumberBounces
hitNumberBounces:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4A7B8, 0xA
.globl vanishScatterSteps
vanishScatterSteps:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4A7C2, 0x1E
.globl bandShadeDarkAbove
bandShadeDarkAbove:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4A7E0, 0x4
.globl bandShadeDark
bandShadeDark:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4A7E4, 0x4
.globl bandShadeDarkBelow
bandShadeDarkBelow:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4A7E8, 0x4
.globl rainSplashCorners
rainSplashCorners:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4A7EC, 0x20
.globl rainStreakEnds
rainStreakEnds:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4A80C, 0x10
.globl shadow_model
shadow_model:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4A81C, 0x1DC
.globl turnMarkModel
turnMarkModel:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4A9F8, 0x84
.globl creatureCameraViews
creatureCameraViews:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4AA7C, 0x18
.globl frogModelFile
frogModelFile:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4AA94, 0x453C
.globl formFiles
formFiles:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4EFD0, 0x38
.globl gunFlashDistances
gunFlashDistances:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4F008, 0x20
.globl takeHitScript
takeHitScript:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4F028, 0x10
.globl dieAtOnceScript
dieAtOnceScript:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4F038, 0x8
.globl turnHomeScript
turnHomeScript:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4F040, 0x10
.globl emptyScriptA
emptyScriptA:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4F050, 0x4
.globl emptyScriptB
emptyScriptB:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4F054, 0x4
.globl fadeInScript
fadeInScript:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4F058, 0x8
.globl effectOnlyScript
effectOnlyScript:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4F060, 0x8
.globl stepToBackRowScript
stepToBackRowScript:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4F068, 0xC
.globl stepToFrontRowScript
stepToFrontRowScript:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4F074, 0xC
.globl approachWithAuraScriptA
approachWithAuraScriptA:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4F080, 0xC
.globl approachWithAuraScriptB
approachWithAuraScriptB:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4F08C, 0xC
.globl approachWithAuraScriptC
approachWithAuraScriptC:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4F098, 0xC
.globl standWithAuraScript
standWithAuraScript:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4F0A4, 0x8
.globl runSoundPlayed
runSoundPlayed:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4F0AC, 0x4
.globl hop_curves
hop_curves:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4F0B0, 0x90
.globl effect_program_files
effect_program_files:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4F140, 0x4
.globl D_800EF144
D_800EF144:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4F144, 0x2C
.globl D_800EF170
D_800EF170:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4F170, 0x4
.globl D_800EF174
D_800EF174:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4F174, 0x9C
.globl D_800EF210
D_800EF210:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4F210, 0x4
.globl D_800EF214
D_800EF214:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4F214, 0x2C
.globl D_800EF240
D_800EF240:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4F240, 0x4
.globl D_800EF244
D_800EF244:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4F244, 0x164
.globl D_800EF3A8
D_800EF3A8:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4F3A8, 0x4
.globl D_800EF3AC
D_800EF3AC:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4F3AC, 0x47C
.globl D_800EF828
D_800EF828:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4F828, 0x4
.globl D_800EF82C
D_800EF82C:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4F82C, 0x10C
.globl D_800EF938
D_800EF938:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4F938, 0x4
.globl D_800EF93C
D_800EF93C:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4F93C, 0x1FC
.globl item_effect_programs
item_effect_programs:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4FB38, 0x8C
.globl magic_effect_programs
magic_effect_programs:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4FBC4, 0x6C
.globl enemy_skill_effect_programs
enemy_skill_effect_programs:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4FC30, 0x30
.globl summon_effect_programs
summon_effect_programs:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4FC60, 0x24
.globl enemy_attack_effect_programs
enemy_attack_effect_programs:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4FC84, 0x13C
.globl limit_effect_programs
limit_effect_programs:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4FDC0, 0xA0
.globl thrown_weapon_effect_programs
thrown_weapon_effect_programs:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4FE60, 0x100
.globl item_effect_starts
item_effect_starts:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4FF60, 0x50
    .word StartPlainHit
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4FFB4, 0xC
    .word StartSpecialActionEffect
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4FFC4, 0x10
    .word StartSpecialActionEffect
    .incbin "orig/psx-jp/img/BATTLE.X", 0x4FFD8, 0xA0
.globl magic_effect_starts
magic_effect_starts:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x50078, 0x1C
    .word StartSpecialActionEffect
    .word StartSpecialActionEffect
    .incbin "orig/psx-jp/img/BATTLE.X", 0x5009C, 0xC
    .word StartSpecialActionEffect
    .incbin "orig/psx-jp/img/BATTLE.X", 0x500AC, 0x2C
    .word StartSpecialActionEffect
    .incbin "orig/psx-jp/img/BATTLE.X", 0x500DC, 0x74
.globl enemy_skill_effect_starts
enemy_skill_effect_starts:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x50150, 0x14
    .word StartSpecialActionEffect
    .incbin "orig/psx-jp/img/BATTLE.X", 0x50168, 0x30
    .word StartSpecialActionEffect
    .incbin "orig/psx-jp/img/BATTLE.X", 0x5019C, 0x4
    .word StartSpecialActionEffect
    .word StartSpecialActionEffect
    .incbin "orig/psx-jp/img/BATTLE.X", 0x501A8, 0x8
.globl enemy_attack_effect_starts
enemy_attack_effect_starts:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x501B0, 0xC8
    .word StartSpecialActionEffect
    .incbin "orig/psx-jp/img/BATTLE.X", 0x5027C, 0x174
    .word StartSpecialActionEffect
    .incbin "orig/psx-jp/img/BATTLE.X", 0x503F4, 0x8
    .word StartLastBossScene
    .incbin "orig/psx-jp/img/BATTLE.X", 0x50400, 0x28
.globl limit_effect_starts
limit_effect_starts:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x50428, 0xE4
    .word StartSpecialActionEffect
    .word StartSpecialActionEffect
    .incbin "orig/psx-jp/img/BATTLE.X", 0x50514, 0x8
    .word StartSpecialActionEffect
    .incbin "orig/psx-jp/img/BATTLE.X", 0x50520, 0x48
.globl thrown_weapon_effect_starts
thrown_weapon_effect_starts:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x50568, 0x1FC
.globl image_queue_end
image_queue_end:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x50764, 0x4
.globl tim_palette_place
tim_palette_place:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x50768, 0x4
.globl tim_picture_place
tim_picture_place:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x5076C, 0x8
.globl D_800F0774
D_800F0774:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x50774, 0xC
.globl dust_puff_matrix
dust_puff_matrix:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x50780, 0x8
.globl D_800F0788
D_800F0788:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x50788, 0x1C
.globl D_800F07A4
D_800F07A4:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x507A4, 0xC
.globl billboard_matrix
billboard_matrix:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x507B0, 0x8
.globl D_800F07B8
D_800F07B8:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x507B8, 0x8
.globl D_800F07C0
D_800F07C0:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x507C0, 0x8
.globl D_800F07C8
D_800F07C8:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x507C8, 0x4
.globl D_800F07CC
D_800F07CC:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x507CC, 0x8D0
.globl hit_mark_animations
hit_mark_animations:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x5109C, 0x14
.globl D_800F10B0
D_800F10B0:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x510B0, 0x11C
.globl hit_mark_shared_scripts
hit_mark_shared_scripts:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x511CC, 0x354
.globl hit_mark_scripts
hit_mark_scripts:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51520, 0x120
.globl hit_mark_matrix
hit_mark_matrix:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51640, 0x8
.globl D_800F1648
D_800F1648:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51648, 0x8
.globl D_800F1650
D_800F1650:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51650, 0x10
.globl effect_message_next
effect_message_next:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51660, 0x4
.globl effect_message_read
effect_message_read:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51664, 0x4
.globl screen_fade
screen_fade:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51668, 0x4
.globl stage_fade
stage_fade:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x5166C, 0x4
.globl trail_edge_turn
trail_edge_turn:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51670, 0x3E8
.globl barrier_request
barrier_request:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51A58, 0x4
.globl D_800F1A5C
D_800F1A5C:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51A5C, 0x6
.globl D_800F1A62
D_800F1A62:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51A62, 0x6
.globl limit_aura_pillar_model
limit_aura_pillar_model:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51A68, 0xCC
.globl limit_aura_ground_model
limit_aura_ground_model:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51B34, 0xEC
.globl limit_aura_request
limit_aura_request:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51C20, 0x4
.globl D_800F1C24
D_800F1C24:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51C24, 0x4
.globl D_800F1C28
D_800F1C28:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51C28, 0x2
.globl D_800F1C2A
D_800F1C2A:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51C2A, 0x4
.globl D_800F1C2E
D_800F1C2E:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51C2E, 0x2
.globl limit_ground_matrix
limit_ground_matrix:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51C30, 0x8
.globl D_800F1C38
D_800F1C38:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51C38, 0x8
.globl D_800F1C40
D_800F1C40:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51C40, 0x4
.globl D_800F1C44
D_800F1C44:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51C44, 0x4
.globl D_800F1C48
D_800F1C48:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51C48, 0x4
.globl D_800F1C4C
D_800F1C4C:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51C4C, 0x4
.globl limit_ground_view
limit_ground_view:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51C50, 0x4
.globl limit_pillar_matrix
limit_pillar_matrix:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51C54, 0x8
.globl D_800F1C5C
D_800F1C5C:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51C5C, 0x8
.globl D_800F1C64
D_800F1C64:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51C64, 0x4
.globl D_800F1C68
D_800F1C68:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51C68, 0x4
.globl D_800F1C6C
D_800F1C6C:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51C6C, 0x4
.globl D_800F1C70
D_800F1C70:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51C70, 0x4
.globl limit_pillar_view
limit_pillar_view:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51C74, 0x4
.globl limit_closing_matrix
limit_closing_matrix:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51C78, 0x8
.globl D_800F1C80
D_800F1C80:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51C80, 0x8
.globl D_800F1C88
D_800F1C88:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51C88, 0x4
.globl D_800F1C8C
D_800F1C8C:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51C8C, 0x4
.globl D_800F1C90
D_800F1C90:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51C90, 0x4
.globl D_800F1C94
D_800F1C94:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51C94, 0x4
.globl limit_closing_view
limit_closing_view:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51C98, 0xE
.globl D_800F1CA6
D_800F1CA6:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51CA6, 0x2
.globl limit_spark_palettes
limit_spark_palettes:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51CA8, 0x1E4
.globl cartridge_request
cartridge_request:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51E8C, 0x10
.globl gun_light_corner_0
gun_light_corner_0:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51E9C, 0x8
.globl gun_light_corner_1
gun_light_corner_1:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51EA4, 0x8
.globl gun_light_corner_2
gun_light_corner_2:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51EAC, 0x8
.globl gun_light_corner_3
gun_light_corner_3:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51EB4, 0x8
.globl gun_light_matrix
gun_light_matrix:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51EBC, 0x14
.globl D_800F1ED0
D_800F1ED0:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51ED0, 0x8
.globl D_800F1ED8
D_800F1ED8:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51ED8, 0x6
.globl D_800F1EDE
D_800F1EDE:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51EDE, 0x22
.globl D_800F1F00
D_800F1F00:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51F00, 0x4
.globl gun_fire_request
gun_fire_request:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51F04, 0x10
.globl readyMembersShown
readyMembersShown:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51F14, 0x4
.globl shown_frame_side
shown_frame_side:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51F18, 0x4
.globl menu_buffer_side
menu_buffer_side:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51F1C, 0x4
.globl battleMenuFrame
battleMenuFrame:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51F20, 0x4
.globl battle_menu_list_count
battle_menu_list_count:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51F24, 0x8
.globl battle_picture_refreshes
battle_picture_refreshes:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x51F2C, 0x4AB
.globl battle_message_shown
battle_message_shown:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x523D7, 0x1
.globl battle_message_number
battle_message_number:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x523D8, 0x4
.globl battleWindows
battleWindows:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x523DC, 0x2
.globl D_800F23DE
D_800F23DE:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x523DE, 0x2
.globl D_800F23E0
D_800F23E0:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x523E0, 0x2
.globl D_800F23E2
D_800F23E2:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x523E2, 0x2
.globl D_800F23E4
D_800F23E4:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x523E4, 0x2
.globl D_800F23E6
D_800F23E6:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x523E6, 0x2
.globl D_800F23E8
D_800F23E8:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x523E8, 0x2
.globl D_800F23EA
D_800F23EA:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x523EA, 0x2
.globl D_800F23EC
D_800F23EC:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x523EC, 0x2
.globl D_800F23EE
D_800F23EE:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x523EE, 0x2
.globl D_800F23F0
D_800F23F0:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x523F0, 0x2
.globl D_800F23F2
D_800F23F2:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x523F2, 0x2
.globl D_800F23F4
D_800F23F4:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x523F4, 0x7C
.globl D_800F2470
D_800F2470:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x52470, 0x4
.globl D_800F2474
D_800F2474:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x52474, 0x2
.globl D_800F2476
D_800F2476:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x52476, 0x2
.globl D_800F2478
D_800F2478:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x52478, 0x12
.globl D_800F248A
D_800F248A:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x5248A, 0x4AA
.globl D_800F2934
D_800F2934:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x52934, 0x2
.globl D_800F2936
D_800F2936:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x52936, 0x5EE
.globl D_800F2F24
D_800F2F24:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x52F24, 0x2
.globl D_800F2F26
D_800F2F26:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x52F26, 0x96
.globl D_800F2FBC
D_800F2FBC:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x52FBC, 0x2
.globl D_800F2FBE
D_800F2FBE:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x52FBE, 0x25E
.globl D_800F321C
D_800F321C:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x5321C, 0x2
.globl D_800F321E
D_800F321E:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x5321E, 0x4
.globl D_800F3222
D_800F3222:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x53222, 0x12
.globl D_800F3234
D_800F3234:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x53234, 0x248
.globl D_800F347C
D_800F347C:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x5347C, 0x2
.globl D_800F347E
D_800F347E:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x5347E, 0x96
.globl battle_window_openers
battle_window_openers:
    .word StartStatusWindow
    .word StartCommandWindow
    .word StartChangeWindow
    .word StartDefendWindow
    .word StartEnemySkillWindow
    .word StartItemWindow
    .word StartMagicWindow
    .word StartSummonWindow
    .word StartPlainWindow
    .word StartWorryWindow
    .word StartPlainWindow
    .word StartCoinWindow
    .word StartTargetInfoWindow
    .word StartPlainWindow
    .word StartPlainWindow
    .word StartLimitWindow
    .word StartPlainWindow
    .word StartPlainWindow
    .word StartPlainWindow
    .word StartManipulateWindow
    .word StartCoinWindow
    .word StartTargetInfoWindow
    .word StartPlainWindow
    .word StartPlainWindow
    .word StartLimitWindow
    .word StartPlainWindow
    .word StartCaitSlotWindow
    .word StartTifaReelWindow
    .word StartArenaWindow
    .word StartPlainWindow
    .word StartPlainWindow
    .word StartPlainWindow
.globl battleWindowRunners
battleWindowRunners:
    .word RunStatusWindow
    .word RunCommandWindow
    .word RunChangeWindow
    .word RunDefendWindow
    .word RunEnemySkillWindow
    .word RunItemWindow
    .word RunMagicWindow
    .word RunSummonWindow
    .word RunPlainWindow
    .word RunWorryWindow
    .word RunPlainWindow
    .word RunCoinWindow
    .word RunTargetInfoWindow
    .word RunPlainWindow
    .word RunPlainWindow
    .word RunLimitWindow
    .word RunPlainWindow
    .word RunPlainWindow
    .word RunPlainWindow
    .word RunManipulateWindow
    .word RunCoinWindow
    .word RunTargetInfoWindow
    .word RunPlainWindow
    .word RunPlainWindow
    .word RunLimitWindow
    .word RunPlainWindow
    .word RunCaitSlotWindow
    .word RunTifaReelWindow
    .word RunArenaWindow
    .word RunPlainWindow
    .word RunPlainWindow
    .word RunPlainWindow
    .word EndStatusWindow
    .word EndCommandWindow
    .word EndChangeWindow
    .word EndDefendWindow
    .word EndEnemySkillWindow
    .word EndItemWindow
    .word EndMagicWindow
    .word EndSummonWindow
    .word EndPlainWindow
    .word EndPlainWindow
    .word EndPlainWindow
    .word EndCoinWindow
    .word EndTargetInfoWindow
    .word EndPlainWindow
    .word EndPlainWindow
    .word EndLimitWindow
    .word EndPlainWindow
    .word EndPlainWindow
    .word EndPlainWindow
    .word EndManipulateWindow
    .word EndCoinWindow
    .word EndTargetInfoWindow
    .word EndPlainWindow
    .word EndPlainWindow
    .word EndLimitWindow
    .word EndPlainWindow
    .word EndCaitSlotWindow
    .word EndTifaReelWindow
    .word EndArenaWindow
    .word EndPlainWindow
    .word EndPlainWindow
    .word EndPlainWindow
    .incbin "orig/psx-jp/img/BATTLE.X", 0x53694, 0x2
.globl targetNotAllowed
targetNotAllowed:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x53696, 0x2
.globl battleMenuStarting
battleMenuStarting:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x53698, 0xC
.globl target_hand_drawn
target_hand_drawn:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x536A4, 0x4
.globl pointerNeedsErase
pointerNeedsErase:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x536A8, 0x2
.globl clearedMenuValueH
clearedMenuValueH:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x536AA, 0x2
.globl gil_divisors
gil_divisors:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x536AC, 0x14
.globl action_name_wanted
action_name_wanted:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x536C0, 0x4
.globl action_name_command
action_name_command:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x536C4, 0x4
.globl action_name_number
action_name_number:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x536C8, 0x4
.globl no_help_text
no_help_text:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x536CC, 0x4
.globl battle_pause_text
battle_pause_text:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x536D0, 0x6
.globl firstChoiceAction
firstChoiceAction:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x536D6, 0x2
.globl limitReadyBefore
limitReadyBefore:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x536D8, 0x13
.globl D_800F36EB
D_800F36EB:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x536EB, 0x5
.globl limitWindowHeights
limitWindowHeights:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x536F0, 0x4
.globl battleTimerDivisors
battleTimerDivisors:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x536F4, 0x18
.globl battleStatusNames
battleStatusNames:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x5370C, 0x180
.globl timePulse
timePulse:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x5388C, 0x2
.globl timePulseStep
timePulseStep:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x5388E, 0x2
.globl shownHpReady
shownHpReady:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x53890, 0x4
.globl limitBarColours
limitBarColours:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x53894, 0x1
.globl D_800F3895
D_800F3895:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x53895, 0x1
.globl D_800F3896
D_800F3896:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x53896, 0x4
.globl D_800F389A
D_800F389A:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x5389A, 0x1
.globl D_800F389B
D_800F389B:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x5389B, 0x1
.globl D_800F389C
D_800F389C:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x5389C, 0x10
.globl shownStatusNumbers
shownStatusNumbers:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x538AC, 0xB
.globl limitGlowHeights
limitGlowHeights:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x538B7, 0x4
.globl limitLevelPictures
limitLevelPictures:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x538BB, 0x5
.globl coinWindowTitle
coinWindowTitle:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x538C0, 0x10
.globl coinThrownText
coinThrownText:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x538D0, 0x4
.globl coinLeftText
coinLeftText:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x538D4, 0x8
.globl coinOwnedText
coinOwnedText:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x538DC, 0x8
.globl caitReelPictures
caitReelPictures:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x538E4, 0x30
.globl caitPicturePlaces
caitPicturePlaces:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x53914, 0x1
.globl D_800F3915
D_800F3915:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x53915, 0x2F
.globl reelPositions
reelPositions:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x53944, 0x14
.globl reelsStopped
reelsStopped:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x53958, 0x2
.globl D_800F395A
D_800F395A:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x5395A, 0x4
.globl D_800F395E
D_800F395E:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x5395E, 0x4
.globl stoppedReelCount
stoppedReelCount:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x53962, 0x2
.globl reelStepsPerPicture
reelStepsPerPicture:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x53964, 0x4
.globl tifaReelPictures
tifaReelPictures:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x53968, 0xA0
.globl arenaReelPalettes
arenaReelPalettes:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x53A08, 0x18
.globl arenaReelCleared
arenaReelCleared:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x53A20, 0x4
.globl arenaGoOnText
arenaGoOnText:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x53A24, 0x10
.globl arenaAnswersText
arenaAnswersText:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x53A34, 0x10
.globl arenaCurrentPointsText
arenaCurrentPointsText:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x53A44, 0x10
.globl arenaSlotStartText
arenaSlotStartText:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x53A54, 0x10
.globl arenaPraiseText
arenaPraiseText:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x53A64, 0x20
.globl arenaHandicapTexts
arenaHandicapTexts:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x53A84, 0x1AC
.globl arenaReelPositions
arenaReelPositions:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x53C30, 0x14
.globl arenaReelsStopped
arenaReelsStopped:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x53C44, 0xC
.globl worryTexts
worryTexts:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x53C50, 0x40
.globl targetReturnWindow
targetReturnWindow:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x53C90, 0x2
.globl battleInputWindow
battleInputWindow:
    .incbin "orig/psx-jp/img/BATTLE.X", 0x53C92, 0x2
