/* The program with the first picture of the game, its opening names and its ending. A script says what happens: it
 * reads files, starts movies and music and puts figures on the screen. Tasks move and draw those, one call each a
 * picture. */
#ifndef ENDING_H
#define ENDING_H

#define FIGURE_COUNT 32
#define STAR_COUNT 256
#define READ_BUFFER 0x800D0000          /* where the script's files are read to */
#ifdef JAPAN
#define UNPACK_BUFFER 0x80180000
#else
#define UNPACK_BUFFER 0x80120000
#endif
#define MOVIE_BUFFER 0x801A0000
#define PACKET_BUFFER 0x801F0000
#define ONE 4096                        /* 1 in sizes and in places with a fraction */

#define SOUND_MUSIC 16                  /* plays a piece from memory */
#define SOUND_MUSIC_VOLUME 193          /* lets the music go to a volume in a time */
#define ANY_BUTTON 0x9F0

/* One part of a model or a figure that hangs on another one. */
typedef struct Node {
    /* 0x00 */ struct Node *parent;
    /* 0x04 */ struct Node *child;                  /* the one that was hung on last */
    /* 0x08 */ MATRIX matrix;
    /* 0x28 */ VECTOR scale;
    /* 0x38 */ SVECTOR angle;
    /* 0x40 */ SVECTOR position;
    /* 0x48 */ s32 unk48;
} Node;                                             /* 0x4C bytes */

/* A picture made of parts, with cels that change. */
typedef struct {
    /* 0x00 */ u16 flags;
    /* 0x02 */ s16 fadeTime;                        /* pictures until the fade ends */
    /* 0x04 */ s16 speed;                           /* the way in one picture, 4096: one point */
    /* 0x06 */ u16 celTime;                         /* pictures until the next cel */
    /* 0x08 */ u16 cel;
    /* 0x0C */ u16 *file;                           /* begins with the count of its cels */
    /* 0x10 */ u8 red, green, blue, unk13;
    /* 0x14 */ u8 redStep, greenStep, blueStep, unk17;
    /* 0x18 */ u8 redEnd, greenEnd, blueEnd, unk1B;
    /* 0x1C */ Node node;
    /* 0x68 */ VECTOR place;                        /* the position with 12 bits of fraction */
    /* 0x78 */ VECTOR target;                       /* where it moves to */
} Figure;                                           /* 0x88 bytes */

/* flags of a figure. The two bits 0x6000 are the kind of blending. */
#define FIGURE_SHOWN 1
#define FIGURE_PLAYS 2
#define FIGURE_REPEATS 4
#define FIGURE_FADES 8
#define FIGURE_MOVES 0x10
#define FIGURE_BLENDING 0x6000
#define FIGURE_BLENDS 0x8000

/* What the kernel finds for a cel: the cel and its first part. */
typedef struct {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 time;                             /* pictures */
    /* 0x02 */ s16 parts;
    /* 0x04 */ s16 y;                               /* the point of the cel that lies at the figure's position */
    /* 0x06 */ s16 x;
} Cel;                                              /* 8 bytes */

typedef struct {
    /* 0x00 */ u8 x, y;
    /* 0x02 */ u8 u, v;
    /* 0x04 */ u16 w, h;
    /* 0x08 */ u16 page;
    /* 0x0A */ u16 clut;
} CelPart;                                          /* 0x0C bytes */

/* Something that is called once a picture. The list is sorted: the highest rank first. */
typedef struct Task {
    /* 0x00 */ struct Task *previous;
    /* 0x04 */ struct Task *next;
    /* 0x08 */ void (*run)(struct Task *task);
    /* 0x0C */ u16 kind;
    /* 0x0E */ u8 state;
    /* 0x0F */ u8 rank;
} Task;                                             /* 0x10 bytes */

/* state of a task */
#define TASK_IS_END 1
#define TASK_IS_NEW 2                               /* runs from the next picture on */
#define TASK_RUNS 4
#define TASK_RESTS 8
#define TASK_IS_OVER 16

#define KIND_FIGURES 4                              /* the one task that moves and draws the figures */

extern s16 sound_command;
extern s32 sound_first_value;
extern s32 sound_second_value;
extern Cel *found_cel;
extern CelPart *found_cel_parts;
extern DRAWENV *shown_scene_area;
extern DISPENV *shown_display;
extern s32 order_is_new;
extern s32 order_goes_on;
extern s16 *ending_script_next;
extern Figure figures[];
extern Task figures_task;
extern u32 *drawing_list;
extern u32 first_pad_pressed;
extern u32 first_pad_held;
extern POLY_FT4 *next_figure_packet;
extern s32 drawn_picture;
extern s32 picture_time;
extern s32 script_runs;

s32 RunSoundCommand(void);
s32 DiscStep(void);
void *FileFindEntry(void *file, s32 entry);
u32 CelFind(u16 *file, s32 cel);
s32 VSync(s32 mode);
s32 DrawSync(s32 mode);
s32 ResetGraph(s32 mode);
void SetDispMask(s32 on);
s32 ClearImage(RECT *area, u8 r, u8 g, u8 b);
s32 LoadImage(RECT *area, u32 *data);
u32 *ClearOTag(u32 *ot, s32 count);
u32 *ClearOTagR(u32 *ot, s32 count);
void DrawOTag(u32 *ot);
void AddPrim(void *ot, void *packet);
void SetSemiTrans(void *packet, s32 on);
void SetTile(TILE *tile);
void SetLineG2(LINE_G2 *line);
void SetPolyFT4(POLY_FT4 *poly);
void SetDrawMode(DR_MODE *mode, s32 dfe, s32 dtd, s32 page, RECT *window);
u16 GetTPage(s32 depth, s32 blend, s32 x, s32 y);
s32 BreakDraw(void);
s32 IsIdleGPU(s32 tries);
void SetRotMatrix(MATRIX *matrix);
void SetTransMatrix(MATRIX *matrix);
s32 VectorNormal(VECTOR *from, VECTOR *to);

void FirstPictureShow(void);
void EndingRun(s32 ending);
void StillFiguresStep(Task *task);
s32 ScriptStartStillFigures(void);
s32 ScriptShowFigure(void);
s32 ScriptFadeFigure(void);
void RollingNamesStep(Task *task);
s32 ScriptStartRollingNames(void);
s32 ScriptAddRollingName(void);
void MovingFiguresStep(Task *task);
s32 ScriptStartMovingFigures(void);
s32 ScriptPlaceFigure(void);
s32 ScriptMoveFigure(void);
s32 ScriptStartStars(void);
s32 ScriptRunStars(void);
void ScriptStep(void);
void ScriptSet(s16 *script);
void DrawingStop(void);
void ScreenSet(s32 width, s32 height, s32 distance, u8 red, u8 green, u8 blue);
s32 ScreenShowNext(s32 wait);
void ScreenPictureLoad(u32 *file, s16 *page, s16 *clut);
void NodeHang(Node *parent, Node *node);
void ViewFromAngles(MATRIX *matrix, SVECTOR *from, SVECTOR *angle);
void ViewFromPlaces(MATRIX *matrix, SVECTOR *from, SVECTOR *to, VECTOR *down);
void MatrixFromPlaces(MATRIX *matrix, SVECTOR *from, SVECTOR *to, VECTOR *down);
s32 NodeMatrix(Node *node);
s32 NodeMatrixUprightFirst(Node *node);
s32 NodeStepToward(Node *node, VECTOR *target, VECTOR *step, s32 speed);
void TasksClear(void);
void TaskAdd(Task *task, s32 kind, u8 rank, void (*run)(Task *task));
void TasksRun(void);
void TaskRemove(Task *task);
void TaskRest(Task *task);
void TaskResume(Task *task);
void TaskMarkOver(Task *task);
Task *TaskFind(s16 kind);
void FigureMove(Figure *figure);
void FigureFade(Figure *figure);
void FigurePlay(Figure *figure);
POLY_FT4 *FigureDraw(u32 *ot, s32 unused, POLY_FT4 *poly, Figure *figure);
s32 NodeStepOnScreen(Node *node, VECTOR *target, VECTOR *step, s32 speed);

#define setRECT(r, left, top, width, height) (r)->x = (left), (r)->y = (top), (r)->w = (width), (r)->h = (height)
#define setVector(v, x, y, z) (v).vx = (x), (v).vy = (y), (v).vz = (z)
#define setRGB0(p, r, g, b) (p)->r0 = (r), (p)->g0 = (g), (p)->b0 = (b)
#define setRGB1(p, r, g, b) (p)->r1 = (r), (p)->g1 = (g), (p)->b1 = (b)
#define setXY0(p, x, y) (p)->x0 = (x), (p)->y0 = (y)
#define setWH(p, width, height) (p)->w = (width), (p)->h = (height)

#endif
