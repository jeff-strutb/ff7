/* Sony's macros for the texture page and the colour table of a primitive. The page's bits differ with the graphics chip. */
#ifndef GPU_VALUES_H
#define GPU_VALUES_H

s32 GetGraphType(void);

#define GetTPage(tp, abr, x, y) \
    ((GetGraphType() == 1 || GetGraphType() == 2) \
        ? ((((tp) & 3) << 9) | (((abr) & 3) << 7) | (((y) & 0x300) >> 3) | (((x) & 0x3FF) >> 6)) \
        : ((((tp) & 3) << 7) | (((abr) & 3) << 5) | (((y) & 0x100) >> 4) | (((x) & 0x3FF) >> 6) | (((y) & 0x200) << 2)))
#define GetClut(x, y) (((y) << 6) | ((x) >> 4))

void SetDrawMode(DR_MODE *, s32, s32, s32, RECT *);

#endif
