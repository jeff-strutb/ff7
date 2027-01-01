/* tables.h: the port's own lists, which native/setup/tools/tables.py writes as C from native/config and native/tools. */
#ifndef FC_TABLES_H
#define FC_TABLES_H
#include "fc_int.h"

typedef Bytes Text;                                     /* in the game's letters */
typedef struct Changed { const char *field; int message; Text was, is; } Changed;           /* was empty: the USA disc's */
typedef struct Letter { uint16_t unicode, code; } Letter;
typedef struct Word { uint32_t pc; const char *file; uint32_t at; Text own; } Word;
typedef struct Split { int own, other, scene, which[8]; } Split;
typedef struct Button { int x, y, w, h, cell[16]; } Button;             /* cells of the font, up to -1 */
typedef struct Renamed { const char *pc, *disc; } Renamed;
typedef struct Shelf { const char *field; int at, message; } Shelf;
typedef struct Own { const char *field; int at; Text text; } Own;
typedef struct Shop { int at, message, first, page; } Shop;
typedef struct Sign { Text there, name; } Sign;
typedef struct Shorter { const char *field; Text was, is; } Shorter;

extern const Changed kCorrected[], kUncensored[];
extern const char *const kDarkFields[], *const kVincentFields[];
extern const char kVincentMoves[3][2][5];
extern const Letter kLetters[];
extern const Word kWords[];
extern const Split kSplits[];
extern const Button kButtons[];
extern const Renamed kRenamed[];
extern const Shelf kShelves[];
extern const Own kDoors[], kOwn[];
extern const Shop kShop[];
extern const int kShopWindows[];
extern const Text kShopPages[], kButton, kDefault;
extern const Sign kSigns[];
extern const uint8_t kOpened, kClosed, kQuoted[2];
extern const Shorter kShorter[];
extern const int16_t kWorldWindows[62][4];
extern const int kCorrectedCount, kUncensoredCount, kDarkFieldsCount, kVincentFieldsCount, kLettersCount, kWordsCount, kSplitsCount,
    kButtonsCount, kRenamedCount, kShelvesCount, kDoorsCount, kOwnCount, kShopCount, kShopWindowsCount, kSignsCount, kShorterCount;
#endif
