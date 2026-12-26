# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data battle 800A0000 commandStarts
.section .data.commandStarts, "aw", @progbits
.globl commandStarts
commandStarts:
    .incbin "orig/psx/img/BATTLE.X", 0x0, 0x1
.globl D_800A0001
D_800A0001:
    .incbin "orig/psx/img/BATTLE.X", 0x1, 0x1
.globl D_800A0002
D_800A0002:
    .incbin "orig/psx/img/BATTLE.X", 0x2, 0x96
.globl commandSteps
commandSteps:
    .incbin "orig/psx/img/BATTLE.X", 0x98, 0x70
.globl effectKindChanges
effectKindChanges:
    .incbin "orig/psx/img/BATTLE.X", 0x108, 0x4
.globl D_800A010C
D_800A010C:
    .incbin "orig/psx/img/BATTLE.X", 0x10C, 0x14

# @data battle 800A01A8 memberHurtAnimations
.section .data.memberHurtAnimations, "aw", @progbits
.globl memberHurtAnimations
memberHurtAnimations:
    .incbin "orig/psx/img/BATTLE.X", 0x1A8, 0x8

# @data battle 800A0278 randomReactionCommands
.section .data.randomReactionCommands, "aw", @progbits
.globl randomReactionCommands
randomReactionCommands:
    .incbin "orig/psx/img/BATTLE.X", 0x278, 0x8
    .word PickRandomCommand
    .word PickRandomMagic
    .word PickRandomSummon
.globl reactionCommands
reactionCommands:
    .incbin "orig/psx/img/BATTLE.X", 0x28C, 0x4
.globl D_800A0290
D_800A0290:
    .incbin "orig/psx/img/BATTLE.X", 0x290, 0xC
.globl D_800A029C
D_800A029C:
    .incbin "orig/psx/img/BATTLE.X", 0x29C, 0x24
.globl specialRuleMoments
specialRuleMoments:
    .incbin "orig/psx/img/BATTLE.X", 0x2C0, 0x48

# @data battle 800A0398 mergeStatPercents
.section .data.mergeStatPercents, "aw", @progbits
.globl mergeStatPercents
mergeStatPercents:
    .incbin "orig/psx/img/BATTLE.X", 0x398, 0x8
.globl opposedStatusPairs
opposedStatusPairs:
    .incbin "orig/psx/img/BATTLE.X", 0x3A0, 0x10

# @data battle 800A042C D_800A042C
.section .data.D_800A042C, "aw", @progbits
.globl D_800A042C
D_800A042C:
    .incbin "orig/psx/img/BATTLE.X", 0x42C, 0x4

# @data battle 800A04B0 formulaSpecialRules
.section .data.formulaSpecialRules, "aw", @progbits
.globl formulaSpecialRules
formulaSpecialRules:
    .incbin "orig/psx/img/BATTLE.X", 0x4B0, 0xC
.globl statusTimerLengths
statusTimerLengths:
    .incbin "orig/psx/img/BATTLE.X", 0x4BC, 0x14
.globl timedStatusBits
timedStatusBits:
    .incbin "orig/psx/img/BATTLE.X", 0x4D0, 0x10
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
    .incbin "orig/psx/img/BATTLE.X", 0x564, 0x4

# @data battle 800A05D8 D_800A05D8
.section .data.D_800A05D8, "aw", @progbits
.globl D_800A05D8
D_800A05D8:
    .incbin "orig/psx/img/BATTLE.X", 0x5D8, 0x4

# @data battle 800A05F8 D_800A05F8
.section .data.D_800A05F8, "aw", @progbits
.globl D_800A05F8
D_800A05F8:
    .incbin "orig/psx/img/BATTLE.X", 0x5F8, 0x4

# @data battle 800A0630 D_800A0630
.section .data.D_800A0630, "aw", @progbits
.globl D_800A0630
D_800A0630:
    .incbin "orig/psx/img/BATTLE.X", 0x630, 0x4

# @data battle 800A0720 D_800A0720
.section .data.D_800A0720, "aw", @progbits
.globl D_800A0720
D_800A0720:
    .incbin "orig/psx/img/BATTLE.X", 0x720, 0x4

# @data battle 800A0AC4 D_800A0AC4
.section .data.D_800A0AC4, "aw", @progbits
.globl D_800A0AC4
D_800A0AC4:
    .incbin "orig/psx/img/BATTLE.X", 0xAC4, 0x4

# @data battle 800A0AE4 D_800A0AE4
.section .data.D_800A0AE4, "aw", @progbits
.globl D_800A0AE4
D_800A0AE4:
    .incbin "orig/psx/img/BATTLE.X", 0xAE4, 0x4

# @data battle 800A0B34 D_800A0B34
.section .data.D_800A0B34, "aw", @progbits
.globl D_800A0B34
D_800A0B34:
    .incbin "orig/psx/img/BATTLE.X", 0xB34, 0x4

# @data battle 800A0B84 D_800A0B84
.section .data.D_800A0B84, "aw", @progbits
.globl D_800A0B84
D_800A0B84:
    .incbin "orig/psx/img/BATTLE.X", 0xB84, 0x4

# @data battle 800A0C04 D_800A0C04
.section .data.D_800A0C04, "aw", @progbits
.globl D_800A0C04
D_800A0C04:
    .incbin "orig/psx/img/BATTLE.X", 0xC04, 0x4

# @data battle 800A0CD4 D_800A0CD4
.section .data.D_800A0CD4, "aw", @progbits
.globl D_800A0CD4
D_800A0CD4:
    .incbin "orig/psx/img/BATTLE.X", 0xCD4, 0x4

# @data battle 800A0D54 D_800A0D54
.section .data.D_800A0D54, "aw", @progbits
.globl D_800A0D54
D_800A0D54:
    .incbin "orig/psx/img/BATTLE.X", 0xD54, 0x4

# @data battle 800A0D98 D_800A0D98
.section .data.D_800A0D98, "aw", @progbits
.globl D_800A0D98
D_800A0D98:
    .incbin "orig/psx/img/BATTLE.X", 0xD98, 0x20
.globl D_800A0DB8
D_800A0DB8:
    .incbin "orig/psx/img/BATTLE.X", 0xDB8, 0x10
.globl D_800A0DC8
D_800A0DC8:
    .incbin "orig/psx/img/BATTLE.X", 0xDC8, 0xC

# @data battle 800A0E48 D_800A0E48
.section .data.D_800A0E48, "aw", @progbits
.globl D_800A0E48
D_800A0E48:
    .incbin "orig/psx/img/BATTLE.X", 0xE48, 0xC

# @data battle 800A0ED8 D_800A0ED8
.section .data.D_800A0ED8, "aw", @progbits
.globl D_800A0ED8
D_800A0ED8:
    .incbin "orig/psx/img/BATTLE.X", 0xED8, 0x4

# @data battle 800A0F40 D_800A0F40
.section .data.D_800A0F40, "aw", @progbits
.globl D_800A0F40
D_800A0F40:
    .incbin "orig/psx/img/BATTLE.X", 0xF40, 0x4

# @data battle 800A0FB8 D_800A0FB8
.section .data.D_800A0FB8, "aw", @progbits
.globl D_800A0FB8
D_800A0FB8:
    .incbin "orig/psx/img/BATTLE.X", 0xFB8, 0x4

# @data battle 800A0FD8 D_800A0FD8
.section .data.D_800A0FD8, "aw", @progbits
.globl D_800A0FD8
D_800A0FD8:
    .incbin "orig/psx/img/BATTLE.X", 0xFD8, 0x4

# @data battle 800A10E0 D_800A10E0
.section .data.D_800A10E0, "aw", @progbits
.globl D_800A10E0
D_800A10E0:
    .incbin "orig/psx/img/BATTLE.X", 0x10E0, 0x20

# @data battle 800A1124 D_800A1124
.section .data.D_800A1124, "aw", @progbits
.globl D_800A1124
D_800A1124:
    .incbin "orig/psx/img/BATTLE.X", 0x1124, 0x4

# @data battle 800D1530 ClearCodeCache
.section .data.ClearCodeCache, "aw", @progbits
.globl ClearCodeCache
ClearCodeCache:
    .incbin "orig/psx/img/BATTLE.X", 0x31530, 0x1000

# @data battle 800D3544 model_faces_read
.section .data.model_faces_read, "aw", @progbits
.globl model_faces_read
model_faces_read:
    .incbin "orig/psx/img/BATTLE.X", 0x33544, 0x2
.globl model_faces_drawn
model_faces_drawn:
    .incbin "orig/psx/img/BATTLE.X", 0x33546, 0x2

# @data battle 800E7A38 turnActor
.section .data.turnActor, "aw", @progbits
.globl turnActor
turnActor:
    .incbin "orig/psx/img/BATTLE.X", 0x47A38, 0x10
.globl readyActors
readyActors:
    .incbin "orig/psx/img/BATTLE.X", 0x47A48, 0x1
.globl D_800E7A49
D_800E7A49:
    .incbin "orig/psx/img/BATTLE.X", 0x47A49, 0xF
.globl characterAiScriptSets
characterAiScriptSets:
    .incbin "orig/psx/img/BATTLE.X", 0x47A58, 0xC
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
    .incbin "orig/psx/img/BATTLE.X", 0x47B1C, 0xC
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
    .incbin "orig/psx/img/BATTLE.X", 0x47BA4, 0x1
.globl D_800E7BA5
D_800E7BA5:
    .incbin "orig/psx/img/BATTLE.X", 0x47BA5, 0x1
.globl D_800E7BA6
D_800E7BA6:
    .incbin "orig/psx/img/BATTLE.X", 0x47BA6, 0x16
.globl manyTargetAnimations
manyTargetAnimations:
    .incbin "orig/psx/img/BATTLE.X", 0x47BBC, 0x1
.globl D_800E7BBD
D_800E7BBD:
    .incbin "orig/psx/img/BATTLE.X", 0x47BBD, 0xF
.globl hitTestLists
hitTestLists:
    .incbin "orig/psx/img/BATTLE.X", 0x47BCC, 0x20
.globl hitRuleFlags
hitRuleFlags:
    .incbin "orig/psx/img/BATTLE.X", 0x47BEC, 0x10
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
    .incbin "orig/psx/img/BATTLE.X", 0x47C28, 0x14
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
    .incbin "orig/psx/img/BATTLE.X", 0x47C74, 0x8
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
    .incbin "orig/psx/img/BATTLE.X", 0x47CBC, 0x20
.globl statusEndJobs
statusEndJobs:
    .incbin "orig/psx/img/BATTLE.X", 0x47CDC, 0x20
.globl aiConstantTypes
aiConstantTypes:
    .incbin "orig/psx/img/BATTLE.X", 0x47CFC, 0xC
.globl no_offset
no_offset:
    .incbin "orig/psx/img/BATTLE.X", 0x47D08, 0x8
.globl cameraUpDirection
cameraUpDirection:
    .incbin "orig/psx/img/BATTLE.X", 0x47D10, 0x10
.globl battle_world_scale
battle_world_scale:
    .incbin "orig/psx/img/BATTLE.X", 0x47D20, 0x24
.globl D_800E7D44
D_800E7D44:
    .incbin "orig/psx/img/BATTLE.X", 0x47D44, 0xC
.globl cameraScriptFiles
cameraScriptFiles:
    .incbin "orig/psx/img/BATTLE.X", 0x47D50, 0x48
.globl stageFiles
stageFiles:
    .incbin "orig/psx/img/BATTLE.X", 0x47D98, 0x2B8
.globl enemyModelFiles
enemyModelFiles:
    .incbin "orig/psx/img/BATTLE.X", 0x48050, 0x18
.globl partyModelFiles
partyModelFiles:
    .incbin "orig/psx/img/BATTLE.X", 0x48068, 0xC28
.globl effect_files
effect_files:
    .incbin "orig/psx/img/BATTLE.X", 0x48C90, 0x4
.globl D_800E8C94
D_800E8C94:
    .incbin "orig/psx/img/BATTLE.X", 0x48C94, 0x164
.globl sword_face_places
sword_face_places:
    .incbin "orig/psx/img/BATTLE.X", 0x48DF8, 0x88
.globl sword_shade
sword_shade:
    .incbin "orig/psx/img/BATTLE.X", 0x48E80, 0x2
.globl sword_shade_before
sword_shade_before:
    .incbin "orig/psx/img/BATTLE.X", 0x48E82, 0x2
.globl partyPlaces
partyPlaces:
    .incbin "orig/psx/img/BATTLE.X", 0x48E84, 0x2
.globl D_800E8E86
D_800E8E86:
    .incbin "orig/psx/img/BATTLE.X", 0x48E86, 0x2
.globl D_800E8E88
D_800E8E88:
    .incbin "orig/psx/img/BATTLE.X", 0x48E88, 0xA0
.globl pairPlaces
pairPlaces:
    .incbin "orig/psx/img/BATTLE.X", 0x48F28, 0x2
.globl D_800E8F2A
D_800E8F2A:
    .incbin "orig/psx/img/BATTLE.X", 0x48F2A, 0x2
.globl D_800E8F2C
D_800E8F2C:
    .incbin "orig/psx/img/BATTLE.X", 0x48F2C, 0x68
.globl partyTurns
partyTurns:
    .incbin "orig/psx/img/BATTLE.X", 0x48F94, 0x38
.globl pairTurns
pairTurns:
    .incbin "orig/psx/img/BATTLE.X", 0x48FCC, 0x24
    .word opening_eye_scripts
    .word opening_target_scripts
    .incbin "orig/psx/img/BATTLE.X", 0x48FF8, 0xE64
.globl opening_eye_scripts
opening_eye_scripts:
    .incbin "orig/psx/img/BATTLE.X", 0x49E5C, 0x19C
.globl opening_target_scripts
opening_target_scripts:
    .incbin "orig/psx/img/BATTLE.X", 0x49FF8, 0x19C
.globl idle_eye_script
idle_eye_script:
    .incbin "orig/psx/img/BATTLE.X", 0x4A194, 0x4
.globl idle_target_script
idle_target_script:
    .incbin "orig/psx/img/BATTLE.X", 0x4A198, 0x4
.globl statusColours
statusColours:
    .incbin "orig/psx/img/BATTLE.X", 0x4A19C, 0x1
.globl D_800EA19D
D_800EA19D:
    .incbin "orig/psx/img/BATTLE.X", 0x4A19D, 0x1
.globl D_800EA19E
D_800EA19E:
    .incbin "orig/psx/img/BATTLE.X", 0x4A19E, 0x1
.globl D_800EA19F
D_800EA19F:
    .incbin "orig/psx/img/BATTLE.X", 0x4A19F, 0x29
.globl statusPictureCorners
statusPictureCorners:
    .incbin "orig/psx/img/BATTLE.X", 0x4A1C8, 0x20
.globl statusPictureU
statusPictureU:
    .incbin "orig/psx/img/BATTLE.X", 0x4A1E8, 0x4
.globl statusPictureCounter
statusPictureCounter:
    .incbin "orig/psx/img/BATTLE.X", 0x4A1EC, 0x4
.globl countdownDigitCorners
countdownDigitCorners:
    .incbin "orig/psx/img/BATTLE.X", 0x4A1F0, 0x40
.globl hitNumberBounces
hitNumberBounces:
    .incbin "orig/psx/img/BATTLE.X", 0x4A230, 0xA
.globl vanishScatterSteps
vanishScatterSteps:
    .incbin "orig/psx/img/BATTLE.X", 0x4A23A, 0x1E
.globl bandShadeDarkAbove
bandShadeDarkAbove:
    .incbin "orig/psx/img/BATTLE.X", 0x4A258, 0x4
.globl bandShadeDark
bandShadeDark:
    .incbin "orig/psx/img/BATTLE.X", 0x4A25C, 0x4
.globl bandShadeDarkBelow
bandShadeDarkBelow:
    .incbin "orig/psx/img/BATTLE.X", 0x4A260, 0x4
.globl rainSplashCorners
rainSplashCorners:
    .incbin "orig/psx/img/BATTLE.X", 0x4A264, 0x20
.globl rainStreakEnds
rainStreakEnds:
    .incbin "orig/psx/img/BATTLE.X", 0x4A284, 0x10
.globl shadow_model
shadow_model:
    .incbin "orig/psx/img/BATTLE.X", 0x4A294, 0x1DC
.globl turnMarkModel
turnMarkModel:
    .incbin "orig/psx/img/BATTLE.X", 0x4A470, 0x84
.globl creatureCameraViews
creatureCameraViews:
    .incbin "orig/psx/img/BATTLE.X", 0x4A4F4, 0x18
.globl frogModelFile
frogModelFile:
    .incbin "orig/psx/img/BATTLE.X", 0x4A50C, 0x453C
.globl formFiles
formFiles:
    .incbin "orig/psx/img/BATTLE.X", 0x4EA48, 0x38
.globl gunFlashDistances
gunFlashDistances:
    .incbin "orig/psx/img/BATTLE.X", 0x4EA80, 0x20
.globl takeHitScript
takeHitScript:
    .incbin "orig/psx/img/BATTLE.X", 0x4EAA0, 0x10
.globl dieAtOnceScript
dieAtOnceScript:
    .incbin "orig/psx/img/BATTLE.X", 0x4EAB0, 0x8
.globl turnHomeScript
turnHomeScript:
    .incbin "orig/psx/img/BATTLE.X", 0x4EAB8, 0x10
.globl emptyScriptA
emptyScriptA:
    .incbin "orig/psx/img/BATTLE.X", 0x4EAC8, 0x4
.globl emptyScriptB
emptyScriptB:
    .incbin "orig/psx/img/BATTLE.X", 0x4EACC, 0x4
.globl fadeInScript
fadeInScript:
    .incbin "orig/psx/img/BATTLE.X", 0x4EAD0, 0x8
.globl effectOnlyScript
effectOnlyScript:
    .incbin "orig/psx/img/BATTLE.X", 0x4EAD8, 0x8
.globl stepToBackRowScript
stepToBackRowScript:
    .incbin "orig/psx/img/BATTLE.X", 0x4EAE0, 0xC
.globl stepToFrontRowScript
stepToFrontRowScript:
    .incbin "orig/psx/img/BATTLE.X", 0x4EAEC, 0xC
.globl approachWithAuraScriptA
approachWithAuraScriptA:
    .incbin "orig/psx/img/BATTLE.X", 0x4EAF8, 0xC
.globl approachWithAuraScriptB
approachWithAuraScriptB:
    .incbin "orig/psx/img/BATTLE.X", 0x4EB04, 0xC
.globl approachWithAuraScriptC
approachWithAuraScriptC:
    .incbin "orig/psx/img/BATTLE.X", 0x4EB10, 0xC
.globl standWithAuraScript
standWithAuraScript:
    .incbin "orig/psx/img/BATTLE.X", 0x4EB1C, 0x8
.globl runSoundPlayed
runSoundPlayed:
    .incbin "orig/psx/img/BATTLE.X", 0x4EB24, 0x4
.globl hop_curves
hop_curves:
    .incbin "orig/psx/img/BATTLE.X", 0x4EB28, 0x90
.globl effect_program_files
effect_program_files:
    .incbin "orig/psx/img/BATTLE.X", 0x4EBB8, 0x4
.globl D_800EEBBC
D_800EEBBC:
    .incbin "orig/psx/img/BATTLE.X", 0x4EBBC, 0x2C
.globl D_800EEBE8
D_800EEBE8:
    .incbin "orig/psx/img/BATTLE.X", 0x4EBE8, 0x4
.globl D_800EEBEC
D_800EEBEC:
    .incbin "orig/psx/img/BATTLE.X", 0x4EBEC, 0x9C
.globl D_800EEC88
D_800EEC88:
    .incbin "orig/psx/img/BATTLE.X", 0x4EC88, 0x4
.globl D_800EEC8C
D_800EEC8C:
    .incbin "orig/psx/img/BATTLE.X", 0x4EC8C, 0x2C
.globl D_800EECB8
D_800EECB8:
    .incbin "orig/psx/img/BATTLE.X", 0x4ECB8, 0x4
.globl D_800EECBC
D_800EECBC:
    .incbin "orig/psx/img/BATTLE.X", 0x4ECBC, 0x164
.globl D_800EEE20
D_800EEE20:
    .incbin "orig/psx/img/BATTLE.X", 0x4EE20, 0x4
.globl D_800EEE24
D_800EEE24:
    .incbin "orig/psx/img/BATTLE.X", 0x4EE24, 0x47C
.globl D_800EF2A0
D_800EF2A0:
    .incbin "orig/psx/img/BATTLE.X", 0x4F2A0, 0x4
.globl D_800EF2A4
D_800EF2A4:
    .incbin "orig/psx/img/BATTLE.X", 0x4F2A4, 0x10C
.globl D_800EF3B0
D_800EF3B0:
    .incbin "orig/psx/img/BATTLE.X", 0x4F3B0, 0x4
.globl D_800EF3B4
D_800EF3B4:
    .incbin "orig/psx/img/BATTLE.X", 0x4F3B4, 0x1FC
.globl item_effect_programs
item_effect_programs:
    .incbin "orig/psx/img/BATTLE.X", 0x4F5B0, 0x8C
.globl magic_effect_programs
magic_effect_programs:
    .incbin "orig/psx/img/BATTLE.X", 0x4F63C, 0x6C
.globl enemy_skill_effect_programs
enemy_skill_effect_programs:
    .incbin "orig/psx/img/BATTLE.X", 0x4F6A8, 0x30
.globl summon_effect_programs
summon_effect_programs:
    .incbin "orig/psx/img/BATTLE.X", 0x4F6D8, 0x24
.globl enemy_attack_effect_programs
enemy_attack_effect_programs:
    .incbin "orig/psx/img/BATTLE.X", 0x4F6FC, 0x13C
.globl limit_effect_programs
limit_effect_programs:
    .incbin "orig/psx/img/BATTLE.X", 0x4F838, 0xA0
.globl thrown_weapon_effect_programs
thrown_weapon_effect_programs:
    .incbin "orig/psx/img/BATTLE.X", 0x4F8D8, 0x100
.globl item_effect_starts
item_effect_starts:
    .incbin "orig/psx/img/BATTLE.X", 0x4F9D8, 0x50
    .word StartPlainHit
    .incbin "orig/psx/img/BATTLE.X", 0x4FA2C, 0xC
    .word StartSpecialActionEffect
    .incbin "orig/psx/img/BATTLE.X", 0x4FA3C, 0x10
    .word StartSpecialActionEffect
    .incbin "orig/psx/img/BATTLE.X", 0x4FA50, 0xA0
.globl magic_effect_starts
magic_effect_starts:
    .incbin "orig/psx/img/BATTLE.X", 0x4FAF0, 0x1C
    .word StartSpecialActionEffect
    .word StartSpecialActionEffect
    .incbin "orig/psx/img/BATTLE.X", 0x4FB14, 0xC
    .word StartSpecialActionEffect
    .incbin "orig/psx/img/BATTLE.X", 0x4FB24, 0x2C
    .word StartSpecialActionEffect
    .incbin "orig/psx/img/BATTLE.X", 0x4FB54, 0x74
.globl enemy_skill_effect_starts
enemy_skill_effect_starts:
    .incbin "orig/psx/img/BATTLE.X", 0x4FBC8, 0x14
    .word StartSpecialActionEffect
    .incbin "orig/psx/img/BATTLE.X", 0x4FBE0, 0x30
    .word StartSpecialActionEffect
    .incbin "orig/psx/img/BATTLE.X", 0x4FC14, 0x4
    .word StartSpecialActionEffect
    .word StartSpecialActionEffect
    .incbin "orig/psx/img/BATTLE.X", 0x4FC20, 0x8
.globl enemy_attack_effect_starts
enemy_attack_effect_starts:
    .incbin "orig/psx/img/BATTLE.X", 0x4FC28, 0xC8
    .word StartSpecialActionEffect
    .incbin "orig/psx/img/BATTLE.X", 0x4FCF4, 0x174
    .word StartSpecialActionEffect
    .incbin "orig/psx/img/BATTLE.X", 0x4FE6C, 0x8
    .word StartLastBossScene
    .incbin "orig/psx/img/BATTLE.X", 0x4FE78, 0x28
.globl limit_effect_starts
limit_effect_starts:
    .incbin "orig/psx/img/BATTLE.X", 0x4FEA0, 0xE4
    .word StartSpecialActionEffect
    .word StartSpecialActionEffect
    .incbin "orig/psx/img/BATTLE.X", 0x4FF8C, 0x8
    .word StartSpecialActionEffect
    .incbin "orig/psx/img/BATTLE.X", 0x4FF98, 0x48
.globl thrown_weapon_effect_starts
thrown_weapon_effect_starts:
    .incbin "orig/psx/img/BATTLE.X", 0x4FFE0, 0x1FC
.globl image_queue_end
image_queue_end:
    .incbin "orig/psx/img/BATTLE.X", 0x501DC, 0x4
.globl tim_palette_place
tim_palette_place:
    .incbin "orig/psx/img/BATTLE.X", 0x501E0, 0x4
.globl tim_picture_place
tim_picture_place:
    .incbin "orig/psx/img/BATTLE.X", 0x501E4, 0x8
.globl D_800F01EC
D_800F01EC:
    .incbin "orig/psx/img/BATTLE.X", 0x501EC, 0xC
.globl dust_puff_matrix
dust_puff_matrix:
    .incbin "orig/psx/img/BATTLE.X", 0x501F8, 0x8
.globl D_800F0200
D_800F0200:
    .incbin "orig/psx/img/BATTLE.X", 0x50200, 0x1C
.globl D_800F021C
D_800F021C:
    .incbin "orig/psx/img/BATTLE.X", 0x5021C, 0xC
.globl billboard_matrix
billboard_matrix:
    .incbin "orig/psx/img/BATTLE.X", 0x50228, 0x8
.globl D_800F0230
D_800F0230:
    .incbin "orig/psx/img/BATTLE.X", 0x50230, 0x8
.globl D_800F0238
D_800F0238:
    .incbin "orig/psx/img/BATTLE.X", 0x50238, 0x8
.globl D_800F0240
D_800F0240:
    .incbin "orig/psx/img/BATTLE.X", 0x50240, 0x4
.globl D_800F0244
D_800F0244:
    .incbin "orig/psx/img/BATTLE.X", 0x50244, 0x8D0
.globl hit_mark_animations
hit_mark_animations:
    .incbin "orig/psx/img/BATTLE.X", 0x50B14, 0x14
.globl D_800F0B28
D_800F0B28:
    .incbin "orig/psx/img/BATTLE.X", 0x50B28, 0x11C
.globl hit_mark_shared_scripts
hit_mark_shared_scripts:
    .incbin "orig/psx/img/BATTLE.X", 0x50C44, 0x354
.globl hit_mark_scripts
hit_mark_scripts:
    .incbin "orig/psx/img/BATTLE.X", 0x50F98, 0x120
.globl hit_mark_matrix
hit_mark_matrix:
    .incbin "orig/psx/img/BATTLE.X", 0x510B8, 0x8
.globl D_800F10C0
D_800F10C0:
    .incbin "orig/psx/img/BATTLE.X", 0x510C0, 0x8
.globl D_800F10C8
D_800F10C8:
    .incbin "orig/psx/img/BATTLE.X", 0x510C8, 0x10
.globl effect_message_next
effect_message_next:
    .incbin "orig/psx/img/BATTLE.X", 0x510D8, 0x4
.globl effect_message_read
effect_message_read:
    .incbin "orig/psx/img/BATTLE.X", 0x510DC, 0x4
.globl screen_fade
screen_fade:
    .incbin "orig/psx/img/BATTLE.X", 0x510E0, 0x4
.globl stage_fade
stage_fade:
    .incbin "orig/psx/img/BATTLE.X", 0x510E4, 0x4
.globl trail_edge_turn
trail_edge_turn:
    .incbin "orig/psx/img/BATTLE.X", 0x510E8, 0x3E8
.globl barrier_request
barrier_request:
    .incbin "orig/psx/img/BATTLE.X", 0x514D0, 0x4
.globl D_800F14D4
D_800F14D4:
    .incbin "orig/psx/img/BATTLE.X", 0x514D4, 0x6
.globl D_800F14DA
D_800F14DA:
    .incbin "orig/psx/img/BATTLE.X", 0x514DA, 0x6
.globl limit_aura_pillar_model
limit_aura_pillar_model:
    .incbin "orig/psx/img/BATTLE.X", 0x514E0, 0xCC
.globl limit_aura_ground_model
limit_aura_ground_model:
    .incbin "orig/psx/img/BATTLE.X", 0x515AC, 0xEC
.globl limit_aura_request
limit_aura_request:
    .incbin "orig/psx/img/BATTLE.X", 0x51698, 0x4
.globl D_800F169C
D_800F169C:
    .incbin "orig/psx/img/BATTLE.X", 0x5169C, 0x4
.globl D_800F16A0
D_800F16A0:
    .incbin "orig/psx/img/BATTLE.X", 0x516A0, 0x2
.globl D_800F16A2
D_800F16A2:
    .incbin "orig/psx/img/BATTLE.X", 0x516A2, 0x4
.globl D_800F16A6
D_800F16A6:
    .incbin "orig/psx/img/BATTLE.X", 0x516A6, 0x2
.globl limit_ground_matrix
limit_ground_matrix:
    .incbin "orig/psx/img/BATTLE.X", 0x516A8, 0x8
.globl D_800F16B0
D_800F16B0:
    .incbin "orig/psx/img/BATTLE.X", 0x516B0, 0x8
.globl D_800F16B8
D_800F16B8:
    .incbin "orig/psx/img/BATTLE.X", 0x516B8, 0x4
.globl D_800F16BC
D_800F16BC:
    .incbin "orig/psx/img/BATTLE.X", 0x516BC, 0x4
.globl D_800F16C0
D_800F16C0:
    .incbin "orig/psx/img/BATTLE.X", 0x516C0, 0x4
.globl D_800F16C4
D_800F16C4:
    .incbin "orig/psx/img/BATTLE.X", 0x516C4, 0x4
.globl limit_ground_view
limit_ground_view:
    .incbin "orig/psx/img/BATTLE.X", 0x516C8, 0x4
.globl limit_pillar_matrix
limit_pillar_matrix:
    .incbin "orig/psx/img/BATTLE.X", 0x516CC, 0x8
.globl D_800F16D4
D_800F16D4:
    .incbin "orig/psx/img/BATTLE.X", 0x516D4, 0x8
.globl D_800F16DC
D_800F16DC:
    .incbin "orig/psx/img/BATTLE.X", 0x516DC, 0x4
.globl D_800F16E0
D_800F16E0:
    .incbin "orig/psx/img/BATTLE.X", 0x516E0, 0x4
.globl D_800F16E4
D_800F16E4:
    .incbin "orig/psx/img/BATTLE.X", 0x516E4, 0x4
.globl D_800F16E8
D_800F16E8:
    .incbin "orig/psx/img/BATTLE.X", 0x516E8, 0x4
.globl limit_pillar_view
limit_pillar_view:
    .incbin "orig/psx/img/BATTLE.X", 0x516EC, 0x4
.globl limit_closing_matrix
limit_closing_matrix:
    .incbin "orig/psx/img/BATTLE.X", 0x516F0, 0x8
.globl D_800F16F8
D_800F16F8:
    .incbin "orig/psx/img/BATTLE.X", 0x516F8, 0x8
.globl D_800F1700
D_800F1700:
    .incbin "orig/psx/img/BATTLE.X", 0x51700, 0x4
.globl D_800F1704
D_800F1704:
    .incbin "orig/psx/img/BATTLE.X", 0x51704, 0x4
.globl D_800F1708
D_800F1708:
    .incbin "orig/psx/img/BATTLE.X", 0x51708, 0x4
.globl D_800F170C
D_800F170C:
    .incbin "orig/psx/img/BATTLE.X", 0x5170C, 0x4
.globl limit_closing_view
limit_closing_view:
    .incbin "orig/psx/img/BATTLE.X", 0x51710, 0xE
.globl D_800F171E
D_800F171E:
    .incbin "orig/psx/img/BATTLE.X", 0x5171E, 0x2
.globl limit_spark_palettes
limit_spark_palettes:
    .incbin "orig/psx/img/BATTLE.X", 0x51720, 0x1E4
.globl cartridge_request
cartridge_request:
    .incbin "orig/psx/img/BATTLE.X", 0x51904, 0x10
.globl gun_light_corner_0
gun_light_corner_0:
    .incbin "orig/psx/img/BATTLE.X", 0x51914, 0x8
.globl gun_light_corner_1
gun_light_corner_1:
    .incbin "orig/psx/img/BATTLE.X", 0x5191C, 0x8
.globl gun_light_corner_2
gun_light_corner_2:
    .incbin "orig/psx/img/BATTLE.X", 0x51924, 0x8
.globl gun_light_corner_3
gun_light_corner_3:
    .incbin "orig/psx/img/BATTLE.X", 0x5192C, 0x8
.globl gun_light_matrix
gun_light_matrix:
    .incbin "orig/psx/img/BATTLE.X", 0x51934, 0x14
.globl D_800F1948
D_800F1948:
    .incbin "orig/psx/img/BATTLE.X", 0x51948, 0x8
.globl D_800F1950
D_800F1950:
    .incbin "orig/psx/img/BATTLE.X", 0x51950, 0x6
.globl D_800F1956
D_800F1956:
    .incbin "orig/psx/img/BATTLE.X", 0x51956, 0x22
.globl D_800F1978
D_800F1978:
    .incbin "orig/psx/img/BATTLE.X", 0x51978, 0x4
.globl gun_fire_request
gun_fire_request:
    .incbin "orig/psx/img/BATTLE.X", 0x5197C, 0x10
.globl readyMembersShown
readyMembersShown:
    .incbin "orig/psx/img/BATTLE.X", 0x5198C, 0x4
.globl shown_frame_side
shown_frame_side:
    .incbin "orig/psx/img/BATTLE.X", 0x51990, 0x4
.globl menu_buffer_side
menu_buffer_side:
    .incbin "orig/psx/img/BATTLE.X", 0x51994, 0x4
.globl battleMenuFrame
battleMenuFrame:
    .incbin "orig/psx/img/BATTLE.X", 0x51998, 0x4
.globl battle_menu_list_count
battle_menu_list_count:
    .incbin "orig/psx/img/BATTLE.X", 0x5199C, 0x8
.globl battle_picture_refreshes
battle_picture_refreshes:
    .incbin "orig/psx/img/BATTLE.X", 0x519A4, 0x4AB
.globl battle_message_shown
battle_message_shown:
    .incbin "orig/psx/img/BATTLE.X", 0x51E4F, 0x1
.globl battle_message_number
battle_message_number:
    .incbin "orig/psx/img/BATTLE.X", 0x51E50, 0x4
.globl battleWindows
battleWindows:
    .incbin "orig/psx/img/BATTLE.X", 0x51E54, 0x2
.globl D_800F1E56
D_800F1E56:
    .incbin "orig/psx/img/BATTLE.X", 0x51E56, 0x2
.globl D_800F1E58
D_800F1E58:
    .incbin "orig/psx/img/BATTLE.X", 0x51E58, 0x2
.globl D_800F1E5A
D_800F1E5A:
    .incbin "orig/psx/img/BATTLE.X", 0x51E5A, 0x2
.globl D_800F1E5C
D_800F1E5C:
    .incbin "orig/psx/img/BATTLE.X", 0x51E5C, 0x2
.globl D_800F1E5E
D_800F1E5E:
    .incbin "orig/psx/img/BATTLE.X", 0x51E5E, 0x2
.globl D_800F1E60
D_800F1E60:
    .incbin "orig/psx/img/BATTLE.X", 0x51E60, 0x2
.globl D_800F1E62
D_800F1E62:
    .incbin "orig/psx/img/BATTLE.X", 0x51E62, 0x2
.globl D_800F1E64
D_800F1E64:
    .incbin "orig/psx/img/BATTLE.X", 0x51E64, 0x2
.globl D_800F1E66
D_800F1E66:
    .incbin "orig/psx/img/BATTLE.X", 0x51E66, 0x2
.globl D_800F1E68
D_800F1E68:
    .incbin "orig/psx/img/BATTLE.X", 0x51E68, 0x2
.globl D_800F1E6A
D_800F1E6A:
    .incbin "orig/psx/img/BATTLE.X", 0x51E6A, 0x2
.globl D_800F1E6C
D_800F1E6C:
    .incbin "orig/psx/img/BATTLE.X", 0x51E6C, 0x7C
.globl D_800F1EE8
D_800F1EE8:
    .incbin "orig/psx/img/BATTLE.X", 0x51EE8, 0x4
.globl D_800F1EEC
D_800F1EEC:
    .incbin "orig/psx/img/BATTLE.X", 0x51EEC, 0x2
.globl D_800F1EEE
D_800F1EEE:
    .incbin "orig/psx/img/BATTLE.X", 0x51EEE, 0x2
.globl D_800F1EF0
D_800F1EF0:
    .incbin "orig/psx/img/BATTLE.X", 0x51EF0, 0x12
.globl D_800F1F02
D_800F1F02:
    .incbin "orig/psx/img/BATTLE.X", 0x51F02, 0x4AA
.globl D_800F23AC
D_800F23AC:
    .incbin "orig/psx/img/BATTLE.X", 0x523AC, 0x2
.globl D_800F23AE
D_800F23AE:
    .incbin "orig/psx/img/BATTLE.X", 0x523AE, 0x5EE
.globl D_800F299C
D_800F299C:
    .incbin "orig/psx/img/BATTLE.X", 0x5299C, 0x2
.globl D_800F299E
D_800F299E:
    .incbin "orig/psx/img/BATTLE.X", 0x5299E, 0x96
.globl D_800F2A34
D_800F2A34:
    .incbin "orig/psx/img/BATTLE.X", 0x52A34, 0x2
.globl D_800F2A36
D_800F2A36:
    .incbin "orig/psx/img/BATTLE.X", 0x52A36, 0x25E
.globl D_800F2C94
D_800F2C94:
    .incbin "orig/psx/img/BATTLE.X", 0x52C94, 0x2
.globl D_800F2C96
D_800F2C96:
    .incbin "orig/psx/img/BATTLE.X", 0x52C96, 0x4
.globl D_800F2C9A
D_800F2C9A:
    .incbin "orig/psx/img/BATTLE.X", 0x52C9A, 0x12
.globl D_800F2CAC
D_800F2CAC:
    .incbin "orig/psx/img/BATTLE.X", 0x52CAC, 0x80
.globl D_800F2D2C
D_800F2D2C:
    .incbin "orig/psx/img/BATTLE.X", 0x52D2C, 0x2
.globl D_800F2D2E
D_800F2D2E:
    .incbin "orig/psx/img/BATTLE.X", 0x52D2E, 0x1C6
.globl D_800F2EF4
D_800F2EF4:
    .incbin "orig/psx/img/BATTLE.X", 0x52EF4, 0x2
.globl D_800F2EF6
D_800F2EF6:
    .incbin "orig/psx/img/BATTLE.X", 0x52EF6, 0x96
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
    .incbin "orig/psx/img/BATTLE.X", 0x5310C, 0x2
.globl targetNotAllowed
targetNotAllowed:
    .incbin "orig/psx/img/BATTLE.X", 0x5310E, 0x2
.globl battleMenuStarting
battleMenuStarting:
    .incbin "orig/psx/img/BATTLE.X", 0x53110, 0xC
.globl target_hand_drawn
target_hand_drawn:
    .incbin "orig/psx/img/BATTLE.X", 0x5311C, 0x4
.globl pointerNeedsErase
pointerNeedsErase:
    .incbin "orig/psx/img/BATTLE.X", 0x53120, 0x2
.globl clearedMenuValueH
clearedMenuValueH:
    .incbin "orig/psx/img/BATTLE.X", 0x53122, 0x2
.globl gil_divisors
gil_divisors:
    .incbin "orig/psx/img/BATTLE.X", 0x53124, 0x14
.globl action_name_wanted
action_name_wanted:
    .incbin "orig/psx/img/BATTLE.X", 0x53138, 0x4
.globl action_name_command
action_name_command:
    .incbin "orig/psx/img/BATTLE.X", 0x5313C, 0x4
.globl action_name_number
action_name_number:
    .incbin "orig/psx/img/BATTLE.X", 0x53140, 0x4
.globl no_help_text
no_help_text:
    .incbin "orig/psx/img/BATTLE.X", 0x53144, 0x4
.globl battle_pause_text
battle_pause_text:
    .incbin "orig/psx/img/BATTLE.X", 0x53148, 0x6
.globl firstChoiceAction
firstChoiceAction:
    .incbin "orig/psx/img/BATTLE.X", 0x5314E, 0x2
.globl limitReadyBefore
limitReadyBefore:
    .incbin "orig/psx/img/BATTLE.X", 0x53150, 0x13
.globl D_800F3163
D_800F3163:
    .incbin "orig/psx/img/BATTLE.X", 0x53163, 0x5
.globl limitWindowHeights
limitWindowHeights:
    .incbin "orig/psx/img/BATTLE.X", 0x53168, 0x4
.globl battleTimerDivisors
battleTimerDivisors:
    .incbin "orig/psx/img/BATTLE.X", 0x5316C, 0x18
.globl battleStatusNames
battleStatusNames:
    .incbin "orig/psx/img/BATTLE.X", 0x53184, 0x140
.globl timePulse
timePulse:
    .incbin "orig/psx/img/BATTLE.X", 0x532C4, 0x2
.globl timePulseStep
timePulseStep:
    .incbin "orig/psx/img/BATTLE.X", 0x532C6, 0x2
.globl shownHpReady
shownHpReady:
    .incbin "orig/psx/img/BATTLE.X", 0x532C8, 0x4
.globl limitBarColours
limitBarColours:
    .incbin "orig/psx/img/BATTLE.X", 0x532CC, 0x1
.globl D_800F32CD
D_800F32CD:
    .incbin "orig/psx/img/BATTLE.X", 0x532CD, 0x1
.globl D_800F32CE
D_800F32CE:
    .incbin "orig/psx/img/BATTLE.X", 0x532CE, 0x4
.globl D_800F32D2
D_800F32D2:
    .incbin "orig/psx/img/BATTLE.X", 0x532D2, 0x1
.globl D_800F32D3
D_800F32D3:
    .incbin "orig/psx/img/BATTLE.X", 0x532D3, 0x1
.globl D_800F32D4
D_800F32D4:
    .incbin "orig/psx/img/BATTLE.X", 0x532D4, 0x10
.globl shownStatusNumbers
shownStatusNumbers:
    .incbin "orig/psx/img/BATTLE.X", 0x532E4, 0xB
.globl limitGlowHeights
limitGlowHeights:
    .incbin "orig/psx/img/BATTLE.X", 0x532EF, 0x4
.globl limitLevelPictures
limitLevelPictures:
    .incbin "orig/psx/img/BATTLE.X", 0x532F3, 0x5
.globl coinWindowTitle
coinWindowTitle:
    .incbin "orig/psx/img/BATTLE.X", 0x532F8, 0x1C
.globl coinThrownText
coinThrownText:
    .incbin "orig/psx/img/BATTLE.X", 0x53314, 0x4
.globl coinLeftText
coinLeftText:
    .incbin "orig/psx/img/BATTLE.X", 0x53318, 0x8
.globl coinOwnedText
coinOwnedText:
    .incbin "orig/psx/img/BATTLE.X", 0x53320, 0xC
.globl caitReelPictures
caitReelPictures:
    .incbin "orig/psx/img/BATTLE.X", 0x5332C, 0x30
.globl caitPicturePlaces
caitPicturePlaces:
    .incbin "orig/psx/img/BATTLE.X", 0x5335C, 0x1
.globl D_800F335D
D_800F335D:
    .incbin "orig/psx/img/BATTLE.X", 0x5335D, 0x2F
.globl reelPositions
reelPositions:
    .incbin "orig/psx/img/BATTLE.X", 0x5338C, 0x14
.globl reelsStopped
reelsStopped:
    .incbin "orig/psx/img/BATTLE.X", 0x533A0, 0x2
.globl D_800F33A2
D_800F33A2:
    .incbin "orig/psx/img/BATTLE.X", 0x533A2, 0x4
.globl D_800F33A6
D_800F33A6:
    .incbin "orig/psx/img/BATTLE.X", 0x533A6, 0x4
.globl stoppedReelCount
stoppedReelCount:
    .incbin "orig/psx/img/BATTLE.X", 0x533AA, 0x2
.globl reelStepsPerPicture
reelStepsPerPicture:
    .incbin "orig/psx/img/BATTLE.X", 0x533AC, 0x4
.globl tifaReelPictures
tifaReelPictures:
    .incbin "orig/psx/img/BATTLE.X", 0x533B0, 0xA0
.globl arenaReelPalettes
arenaReelPalettes:
    .incbin "orig/psx/img/BATTLE.X", 0x53450, 0x18
.globl arenaReelCleared
arenaReelCleared:
    .incbin "orig/psx/img/BATTLE.X", 0x53468, 0x4
.globl arenaGoOnText
arenaGoOnText:
    .incbin "orig/psx/img/BATTLE.X", 0x5346C, 0xC
.globl arenaAnswersText
arenaAnswersText:
    .incbin "orig/psx/img/BATTLE.X", 0x53478, 0x18
.globl arenaCurrentPointsText
arenaCurrentPointsText:
    .incbin "orig/psx/img/BATTLE.X", 0x53490, 0x16
.globl arenaSlotStartText
arenaSlotStartText:
    .incbin "orig/psx/img/BATTLE.X", 0x534A6, 0x16
.globl arenaPraiseText
arenaPraiseText:
    .incbin "orig/psx/img/BATTLE.X", 0x534BC, 0x2C
.globl arenaHandicapTexts
arenaHandicapTexts:
    .incbin "orig/psx/img/BATTLE.X", 0x534E8, 0x320
.globl arenaReelPositions
arenaReelPositions:
    .incbin "orig/psx/img/BATTLE.X", 0x53808, 0x14
.globl arenaReelsStopped
arenaReelsStopped:
    .incbin "orig/psx/img/BATTLE.X", 0x5381C, 0xC
.globl worryTexts
worryTexts:
    .incbin "orig/psx/img/BATTLE.X", 0x53828, 0x22
.globl worry_answer_text
worry_answer_text:
    .incbin "orig/psx/img/BATTLE.X", 0x5384A, 0x4A
.globl targetReturnWindow
targetReturnWindow:
    .incbin "orig/psx/img/BATTLE.X", 0x53894, 0x2
.globl battleInputWindow
battleInputWindow:
    .incbin "orig/psx/img/BATTLE.X", 0x53896, 0x2
.globl menu_hand_x
menu_hand_x:
    .incbin "orig/psx/img/BATTLE.X", 0x53898, 0x2
.globl menu_hand_y
menu_hand_y:
    .incbin "orig/psx/img/BATTLE.X", 0x5389A, 0x2
.globl chosenCommand
chosenCommand:
    .incbin "orig/psx/img/BATTLE.X", 0x5389C, 0x1
.globl commandMenuKind
commandMenuKind:
    .incbin "orig/psx/img/BATTLE.X", 0x5389D, 0x1
.globl chosenAction
chosenAction:
    .incbin "orig/psx/img/BATTLE.X", 0x5389E, 0x2
.globl commandMember
commandMember:
    .incbin "orig/psx/img/BATTLE.X", 0x538A0, 0x1
.globl limitMember
limitMember:
    .incbin "orig/psx/img/BATTLE.X", 0x538A1, 0x1
.globl chosenTargetFlags
chosenTargetFlags:
    .incbin "orig/psx/img/BATTLE.X", 0x538A2, 0x2
.globl doubleChoiceStep
doubleChoiceStep:
    .incbin "orig/psx/img/BATTLE.X", 0x538A4, 0x1
.globl ignoresCover
ignoresCover:
    .incbin "orig/psx/img/BATTLE.X", 0x538A5, 0x1
.globl targetMode
targetMode:
    .incbin "orig/psx/img/BATTLE.X", 0x538A6, 0x1
.globl chosenTarget
chosenTarget:
    .incbin "orig/psx/img/BATTLE.X", 0x538A7, 0x1
.globl chosenGroupTarget
chosenGroupTarget:
    .incbin "orig/psx/img/BATTLE.X", 0x538A8, 0x1
.globl pointedActor
pointedActor:
    .incbin "orig/psx/img/BATTLE.X", 0x538A9, 0x3
