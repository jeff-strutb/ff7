/* fc_main.c: the converter alone, for comparing what it writes with the Python programs in native/tools (compare.sh):
 *   fc_main OUT PC.iso DISC1.bin DISC2.bin DISC3.bin [JAPAN1.bin]
 *   fc_main OUT --add DATA JAPAN1.bin        only what the Japanese disc gives, to the data in DATA
 * and for the sums that the setup knows its data by (sums.h), which are printed; with - for OUT nothing is written */
#include <stdio.h>
#include <string.h>
#include "fc.h"
#include "files.h"

static FILE *f;
static const char *dir;
static su_md5 sum[2];                                   /* of what the Japanese disc gives, and of all else */
static su_md5 *to;
static int begin(void *c, const char *name, uint64_t size)
{
    char p[SU_PATH], *s;
    (void)c, (void)size;
    to = &sum[!fc_is_japanese(name)];
    su_md5_update(to, name, strlen(name) + 1);
    if (!strcmp(dir, "-"))
        return 1;
    snprintf(p, sizeof p, "%s/%s", dir, name);
    s = strrchr(p, '/');
    *s = 0;
    su_mkdirs(p);
    *s = '/';
    return (f = su_fopen(p, "wb")) != NULL;
}
static int put(void *c, const void *p, size_t n) { (void)c; su_md5_update(to, p, n); return !f || fwrite(p, 1, n, f) == n; }
static int end(void *c) { FILE *was = f; (void)c; f = NULL; return !was || fclose(was) == 0; }
static void say(void *c, double x, const char *s) { (void)c; if (s) fprintf(stderr, "%3.0f%% %s\n", x * 100, s); }

int main(int n, char **a)
{
    static const char *const names[2] = { "SETUP_JAPANESE_MD5", "SETUP_DATA_MD5" };
    FcJob j = { .out = { NULL, begin, put, end }, .progress = say };
    char hex[33] = "", prog[64] = "";
    uint8_t is[16];
    int i;
    if (n < 5)
        return 2;
    dir = a[1];
    if (!strcmp(a[2], "--add")) {
        j.data = a[3];
        j.file[FC_JAPAN] = a[4];
    } else {
        for (i = 0; i + 2 < n && i < FC_FILES; i++)
            j.file[i] = a[i + 2];
        fc_pc_md5(a[2], hex, NULL);
        fc_psx_program(a[3], prog, sizeof prog);
        fprintf(stderr, "PC content %s, disc 1 starts %s\n", hex, prog);
    }
    for (i = 0; i < 2; i++)
        su_md5_init(&sum[i]);
    if (!fc_convert(&j)) {
        fprintf(stderr, "stopped: %s\n", j.error);
        return 1;
    }
    for (i = 1; i >= 0; i--)
        if (i ? !j.data : j.file[FC_JAPAN] != NULL) {
            su_md5_final(&sum[i], is);
            su_md5_hex(is, hex);
            printf("#define %-18s \"%s\"\n", names[i], hex);
        }
    return 0;
}
