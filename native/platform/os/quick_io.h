/* quick_io.h: how the parts of the platform put their state into a quick save and take it out again.
 *
 * Each part has one function for both ways, which names what it keeps in one order:
 * quick_bytes copies out of the program when the game is saved and into it when it is loaded. */
#ifndef FF7_QUICK_IO_H
#define FF7_QUICK_IO_H
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct quick_io {
    int saving;
    uint8_t *data;
    size_t n, cap;                               /* what is there; the room for it (saving) */
    size_t at;                                   /* loading: how far it has been read */
    int bad;                                     /* no room, or it ends too soon */
} quick_io;

void quick_bytes(quick_io *q, void *p, size_t n);
int  quick_int(quick_io *q, int v);              /* saving: v goes in and comes back; loading: what went in */
/* A pointer to something of the program's own, a function or fixed data: 0 for any other. */
void quick_ptr(quick_io *q, void *pointer_to_pointer);

/* the parts, in the order they are kept (quick.cpp) */
void os_data_quick(quick_io *q);                 /* data.cpp: the game's variables */
void os_mem_quick(quick_io *q);                  /* mem.c: its heap */
void os_clock_quick(quick_io *q);                /* sys.c */
void os_files_quick(quick_io *q);                /* crt.cpp: open files, chance */
void gfx_textures_quick(quick_io *q);            /* gfx/dev.c */
void gfx_frame_quick(quick_io *q);               /* gfx/frame.c */
void gfx_pieces_quick(quick_io *q);              /* gfx/textures.cpp */
void gfx_driver_quick(quick_io *q);              /* gfx/driver.cpp */
void film_quick(quick_io *q);                    /* movie/movie_seam.cpp */
void snd_quick(quick_io *q);                     /* audio/sound.c */
void snd_seam_quick(quick_io *q);                /* audio/sound_seam.cpp */
void ak_quick(quick_io *q);                      /* audio/ak_state.c, for sound.c */
void spu_lib_quick(quick_io *q);                 /* audio/spulib.c, for sound.c */

int  os_mem_plain(void);                         /* mem.c: 0 while FF7_HEAP checks the heap */
int  os_threads(void);                           /* mem.c: the game's threads that run beside the first */
#ifdef __cplusplus
}
#endif
#endif
