/* fc_main.c: the converter alone, for comparing what it writes with the Python programs in native/tools (compare.sh):
 *   fc_main OUT PC.iso DISC1.bin DISC2.bin DISC3.bin [JAPAN1.bin]
 * and for the sum the builder knows its data by (src/core/build.c), which is printed; with - for OUT nothing is written */
#include <stdio.h>
#include <string.h>
#include "fc.h"
#include "rb_int.h"

static FILE *f;
static const char *dir;
static rb_md5 sum;
static int begin(void *c, const char *name, uint64_t size)
{
    char p[2048], *s;
    (void)c, (void)size;
    rb_md5_update(&sum, name, strlen(name) + 1);
    if (!strcmp(dir, "-"))
        return 1;
    snprintf(p, sizeof p, "%s/%s", dir, name);
    s = strrchr(p, '/');
    *s = 0;
    rb_mkdirs(p);
    *s = '/';
    return (f = rb_fopen(p, "wb")) != NULL;
}
static int put(void *c, const void *p, size_t n) { (void)c; rb_md5_update(&sum, p, n); return !f || fwrite(p, 1, n, f) == n; }
static int end(void *c) { (void)c; return !f || fclose(f) == 0; }
static void say(void *c, double x, const char *s) { (void)c; if (s) fprintf(stderr, "%3.0f%% %s\n", x * 100, s); }

int main(int n, char **a)
{
    FcJob j = { .out = { NULL, begin, put, end }, .progress = say };
    char hex[33] = "", prog[64] = "";
    if (n < 6)
        return 2;
    dir = a[1];
    for (int i = 0; i + 2 < n && i < FC_FILES; i++)
        j.file[i] = a[i + 2];
    fc_pc_md5(a[2], hex, NULL);
    fc_psx_program(a[3], prog, sizeof prog);
    fprintf(stderr, "PC content %s, disc 1 starts %s\n", hex, prog);
    rb_md5_init(&sum);
    if (!fc_convert(&j)) {
        fprintf(stderr, "stopped: %s\n", j.error);
        return 1;
    }
    rb_md5_final(&sum, (uint8_t *)prog);
    rb_md5_hex((uint8_t *)prog, hex);
    printf("%s\n", hex);
    return 0;
}
