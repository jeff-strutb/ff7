/* The kernel's side of a battle: loads the programs a battle is made of and reads the two
 * archives of the kernel, KERNEL.BIN and WINDOW.BIN, when the game starts. */
#include "ff7.h"

#define PROGRAM_BUFFER 0x801B0000       /* where a packed program or an archive is read to */
#define PROGRAM_START 0x800A0000        /* where it runs */
#define PICTURE_BUFFER 0x801C0000
#define FAST_RAM 0x1F800000

#define ARCHIVE_END 0xFFFF
#define TEXT_ENTRY 9                    /* this kind of KERNEL.BIN and all after it are text */

typedef struct {
    s32 sector;
    s32 size;
} DiscFile;

/* The numbers of the entries of battle_files. */
enum { FILE_WINDOW = 1, FILE_KERNEL = 2, FILE_BATTLE_ROOM = 3, FILE_BATTLE = 5 };

/* A picture as Sony's tools write it. The palette stands before the picture when bit 3 says so. */
typedef struct {
    /* 0x00 */ u32 id;
    /* 0x04 */ u32 flags;
    /* 0x08 */ u32 size;
    /* 0x0C */ RECT area;
    /* 0x14 */ u32 pixels[1];
} Picture;

extern DiscFile battle_files[];
extern u8 *kernel_table_places[];
extern u8 letter_width_table[];
extern s32 multiPartyBattleFlags;
extern u32 currentAttack;
extern u16 battleExitFlags;
extern u8 *letter_widths;
extern s32 next_program_sector;
extern s32 next_program_size;
extern s32 next_program_memory;
extern volatile s16 game_mode;
extern u8 character_records[];

extern void DiscSeek(s32 sector, s32 done);
extern void DiscRead(s32 sector, s32 size, void *dest, void (*done)(void));
extern s32 DiscStep(void);
extern void LoadImage(RECT *area, u32 *pixels);
extern s32 DrawSync(s32 mode);
extern void SetBinArchive(void *archive);
extern u16 GetBinEntryType(void);
extern u16 GetBinEntrySize(void);
extern s32 UnpackNextBinEntry(void *dest);
extern s32 UnpackBinEntryOfType(void *archive, void *dest, s32 kind);
extern void UnpackBinWithClearedEnd(void *packed, void *dest);
extern u8 *ReserveKernelText(s32 size);
extern void TextSectionsClear(void);
extern void SwirlStart(void);
extern void BattleMainLoop(void);
extern void RunBattleChooser(void);

void DiscSeekSector(s32 sector);
void BattleFileLoad(s32 file, void *dest, void (*done)(void));
void DiscWait(void (*work)(void));
void BattleProgramRun(s32 file, void (*start)(void));
void PictureLoad(Picture *picture);
void DrawWait(void);
void CopyWords(s32 *dest, s32 *source, s32 bytes);

/*
 * @routine main 800144D8 BattleFileSector
 * WHAT IT DOES: Tells where on the disc a file of the battle's table begins.
 * HOW: Reads the first word of the table's entry.
 * Entry: the file's number. Exit: its first sector.
 */
s32 BattleFileSector(s32 file)
{
    return battle_files[file].sector;
}

/*
 * @routine main 800144F0 DiscSeekSector
 * WHAT IT DOES: Moves the disc's head to a sector.
 * HOW: Asks the disc reader for it, with nothing to call when it is there.
 * Entry: the sector. Exit: nothing.
 */
void DiscSeekSector(s32 sector)
{
    DiscSeek(sector, 0);
}

/*
 * @routine main 80014510 BattleFileSeek
 * WHAT IT DOES: Moves the disc's head to a file of the battle's table. Nothing is known to reach it.
 * HOW: Looks the file's sector up and passes it on.
 * Entry: the file's number. Exit: nothing.
 */
void BattleFileSeek(s32 file)
{
    DiscSeekSector(battle_files[file].sector);
}

/*
 * @routine main 80014540 NextProgramLoad
 * WHAT IT DOES: Starts to load the program that follows the battle, the field or the world map.
 * HOW: Sector, size and place were left in globals before the battle began.
 * Entry: nothing. Exit: nothing; the load runs on by itself.
 */
void NextProgramLoad(void)
{
    DiscRead(next_program_sector, next_program_size, (void *)next_program_memory, 0);
}

/*
 * @routine main 80014578 BattleFileLoad
 * WHAT IT DOES: Starts to load a file of the battle's table.
 * HOW: Looks sector and size up and hands them to the disc reader.
 * Entry: the file's number, where it goes, what to call when it is there. Exit: nothing.
 */
void BattleFileLoad(s32 file, void *dest, void (*done)(void))
{
    DiscRead(battle_files[file].sector, battle_files[file].size, dest, done);
}

/*
 * @routine main 800145BC DiscWait
 * WHAT IT DOES: Waits until the disc reader has nothing more to do.
 * HOW: Steps the reader until it says it is done, and calls a routine each time it is not.
 * Entry: the routine to call while waiting, or none. Exit: nothing.
 */
void DiscWait(void (*work)(void))
{
    while (DiscStep() != 0) {
        if (work != 0) {
            work();
        }
    }
}

/*
 * @routine main 80014608 BattleNothing
 * WHAT IT DOES: Nothing. Nothing is known to reach it.
 * HOW: An empty routine.
 * Entry: nothing. Exit: nothing.
 */
void BattleNothing(void)
{
}

/*
 * @routine main 80014610 BattleFileTableLoad
 * WHAT IT DOES: Reads the battle's table of files from the disc.
 * HOW: Loads one sector to the stack and copies the ten entries over the table in the program.
 * Entry: nothing. Exit: battle_files is filled.
 */
void BattleFileTableLoad(void)
{
    s32 sector[512];

    DiscRead(614, sizeof(sector), sector, 0);
    DiscWait(0);
    CopyWords((s32 *)battle_files, sector, 10 * sizeof(DiscFile));
}

/*
 * @routine main 80014658 BattleProgramRun
 * WHAT IT DOES: Loads a program of the battle and runs it.
 * HOW: Reads it packed to the buffer, waits, unpacks it to the place it runs at and calls its start.
 * Entry: the file's number, the program's first routine. Exit: nothing, after the program has ended.
 */
void BattleProgramRun(s32 file, void (*start)(void))
{
    BattleFileLoad(file, (void *)PROGRAM_BUFFER, 0);
    DiscWait(0);
    UnpackBinWithClearedEnd((void *)PROGRAM_BUFFER, (void *)PROGRAM_START);
    start();
}

/*
 * @routine main 800146A4 BattleRun
 * WHAT IT DOES: Runs the battle, and the battle's test menu, until the game is in another mode.
 * HOW: Mode 2 starts the swirl and the battle program. Mode 4 starts BROM.X. Every other mode ends
 *      the loop.
 * Entry: the game's mode in game_mode. Exit: nothing.
 */
void BattleRun(void)
{
    s32 running = -1;

    do {
        switch (game_mode) {
        case 4:
            DiscWait(0);
            BattleProgramRun(FILE_BATTLE_ROOM, RunBattleChooser);
            break;
        case 2:
            SwirlStart();
            BattleProgramRun(FILE_BATTLE, BattleMainLoop);
            break;
        default:
            running = 0;
        }
    } while (running != 0);
}

/*
 * @routine main 80014750 KernelUnpack
 * WHAT IT DOES: Unpacks KERNEL.BIN once it is in memory: the game's tables and all its texts.
 * HOW: Goes through the archive. The first nine kinds have a table of their own each, or none. A text
 *      gets the next free piece of the text memory, as long as its number says.
 * Entry: the archive at 801B0000. Exit: nothing.
 */
void KernelUnpack(void)
{
    u16 kind;
    s32 size;

    SetBinArchive((void *)PROGRAM_BUFFER);
    while ((kind = GetBinEntryType()) != ARCHIVE_END) {
        size = GetBinEntrySize();
        if (kind == TEXT_ENTRY) {
            UnpackNextBinEntry(ReserveKernelText(size));
        } else if (kernel_table_places[kind] != 0) {
            UnpackNextBinEntry(kernel_table_places[kind]);
        }
    }
}

/*
 * @routine main 80014804 WindowUnpack
 * WHAT IT DOES: Unpacks WINDOW.BIN once it is in memory: the menu's pictures and the letters' widths.
 * HOW: Kind 0 is a picture. It is unpacked to a buffer and, when the screen is idle, moved to the
 *      picture memory. Kind 1 goes to the table of widths.
 * Entry: the archive at 801B0000. Exit: nothing.
 */
void WindowUnpack(void)
{
    u16 kind;

    SetBinArchive((void *)PROGRAM_BUFFER);
    while ((kind = GetBinEntryType()) != ARCHIVE_END) {
        switch (kind) {
        case 0:
            UnpackNextBinEntry((void *)PICTURE_BUFFER);
            DrawWait();
            PictureLoad((Picture *)PICTURE_BUFFER);
            break;
        case 1:
            UnpackNextBinEntry(letter_width_table);
            break;
        }
    }
}

/*
 * @routine main 800148A0 BattleSettingsClear
 * WHAT IT DOES: Clears what is left of the last battle's settings.
 * HOW: Sets two globals to 0.
 * Entry: nothing. Exit: multiPartyBattleFlags and battleExitFlags are 0.
 */
void BattleSettingsClear(void)
{
    multiPartyBattleFlags = 0;
    battleExitFlags = 0;
}

/*
 * @routine main 800148B4 KernelInit
 * WHAT IT DOES: Sets up what the battle and the menus share when the game starts.
 * HOW: Clears the settings, reads the table of files, empties the text memory, then loads WINDOW.BIN
 *      and KERNEL.BIN one after the other. Each is unpacked by the routine called when it is there.
 * Entry: nothing. Exit: 1.
 */
s32 KernelInit(void)
{
    BattleSettingsClear();
    currentAttack = FAST_RAM;
    letter_widths = letter_width_table;
    BattleFileTableLoad();
    TextSectionsClear();
    BattleFileLoad(FILE_WINDOW, (void *)PROGRAM_BUFFER, WindowUnpack);
    DiscWait(0);
    BattleFileLoad(FILE_KERNEL, (void *)PROGRAM_BUFFER, KernelUnpack);
    DiscWait(0);
    return 1;
}

/*
 * @routine main 80014934 SavedGameInit
 * WHAT IT DOES: Sets the saved game back to the one a new game starts with.
 * HOW: Loads KERNEL.BIN again and unpacks its entry of kind 3 over the characters and all after them.
 * Entry: nothing. Exit: nothing.
 */
void SavedGameInit(void)
{
    BattleSettingsClear();
    BattleFileLoad(FILE_KERNEL, (void *)PROGRAM_BUFFER, 0);
    DiscWait(0);
    UnpackBinEntryOfType((void *)PROGRAM_BUFFER, character_records, 3);
}

/*
 * @routine main 80014980 PictureLoad
 * WHAT IT DOES: Moves a picture, with its palette if it has one, to the picture memory.
 * HOW: The palette's block comes first and says how long it is. The picture's block follows it and
 *      is laid out the same.
 * Entry: the picture. Exit: nothing.
 */
void PictureLoad(Picture *picture)
{
    if (picture->flags & 8) {
        LoadImage(&picture->area, picture->pixels);
        picture = (Picture *)((u32 *)picture + (picture->size >> 2));
    }
    LoadImage(&picture->area, picture->pixels);
}

/*
 * @routine main 800149E0 DrawWait
 * WHAT IT DOES: Waits until everything that was to be drawn is drawn.
 * HOW: Asks Sony's library to wait.
 * Entry: nothing. Exit: nothing.
 */
void DrawWait(void)
{
    DrawSync(0);
}
