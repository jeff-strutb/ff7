/* pads_gc.h: the game controllers through GameController (pads_gc.m has host.h's host_pad_...). */
#ifndef FF7_PADS_GC_H
#define FF7_PADS_GC_H

void pads_open(void);                   /* before any other call */
void pads_close(void);                  /* the motors stopped, the controllers let go */

#endif
