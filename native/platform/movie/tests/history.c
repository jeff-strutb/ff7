/* Build with the eight-input wide.c benchmark and the POSIX host.
 * Repeating or skipping a frame must behave like starting a fresh stream. */
#include "../sharp.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    enum { W = 320, H = 224, SIZE = W*H*64 };
    static uint8_t src[W*H*4], first[SIZE], mixed[SIZE], reset[SIZE];
    sharp *net = sharp_new("OPENINGE.MOV", W, H);
    assert(net);
    memset(src, 90, sizeof src);
    sharp_picture(net, src, 4, 988, first);
    memset(src, 95, sizeof src);
    sharp_picture(net, src, 4, 989, mixed);
    memset(src, 90, sizeof src);
    sharp_picture(net, src, 4, 990, mixed);
    assert(memcmp(first, mixed, SIZE) != 0);
    sharp_picture(net, src, 4, 990, reset);
    assert(memcmp(first, reset, SIZE) == 0);
    memset(src, 95, sizeof src);
    sharp_picture(net, src, 4, 991, mixed);
    memset(src, 90, sizeof src);
    sharp_picture(net, src, 4, 994, reset);
    assert(memcmp(first, reset, SIZE) == 0);
    sharp_free(net);
}
