/* cli.c: a build without a window, the same on every system:
 *
 *   --cli --target mac|ios|windows|linux|linux-x86_64|linux-arm64|android|android-arm64|android-x86_64
 *         --disc FILE [--disc FILE...] --dest DIR
 *
 * --target is this system by default; android is the same as android-arm64. --disc names each of the player's disc
 * images, in any order: which one a file is, it says itself. An earlier build of this builder's is replaced. */
#include <string.h>
#include "rb_int.h"

static void said(void *ctx, double f, const char *s)
{
    static char last[256];
    (void)ctx;
    if (!s || !strcmp(s, last))                         /* (each step once) */
        return;
    snprintf(last, sizeof last, "%s", s);
    printf("%3d%%  %s\n", (int)(f * 100), s);
}

int rb_cli(int argc, char **argv)
{
    int t[RB_TARGETS], n = rb_targets(t), i, f, ours = 0, missing = 0;
    volatile int cancel = 0;
    char err[2048], out[2048];
    rb_job job;
    rb_check c;

    setvbuf(stdout, NULL, _IONBF, 0);                   /* (what is said and what went wrong, in their order) */
    memset(&job, 0, sizeof job);
    job.target = t[0];
    for (i = 1; i < argc; i++) {
        const char *k = argv[i], *v = i + 1 < argc ? argv[i + 1] : "";
        if (!strcmp(k, "--cli"))
            continue;
        if (!strcmp(k, "--target")) {
            job.target = rb_target_arg(v);
        } else if (!strcmp(k, "--disc")) {
            if ((f = rb_file_of(v)) < 0) {
                rb_check_file(v, RB_PC, &c, NULL, NULL, NULL);
                fprintf(stderr, "%s is none of the game's discs. %s\n", v, c.note);
                return 2;
            }
            job.file[f] = v;
        } else if (!strcmp(k, "--dest")) {
            job.dest_dir = v;
        } else {
            fprintf(stderr, "unknown argument %s\n", k);
            return 2;
        }
        i++;
    }
    for (f = 0; f < RB_FILES; f++)
        missing |= rb_file_needed(f) && !job.file[f];
    if (job.target < 0 || missing || !job.dest_dir || !job.dest_dir[0]) {
        fprintf(stderr, RB_PRODUCT " " RB_VERSION "\n--cli --target");
        for (i = 0; i < n; i++)
            fprintf(stderr, "%s%s", i ? "|" : " ", rb_target_arg_of(t[i]));
        fprintf(stderr, " --disc FILE [--disc FILE...] --dest DIR\nThe discs:\n");
        for (f = 0; f < RB_FILES; f++)
            fprintf(stderr, "  %s, MD5 %s%s. %s\n", rb_file_name(f), rb_file_md5(f), job.file[f] ? " (given)" : "", rb_file_adds(f));
        return 2;
    }
    for (f = 0; f < RB_FILES; f++) {
        if (!job.file[f])
            continue;
        rb_check_file(job.file[f], f, &c, NULL, NULL, NULL);
        printf("%s: %s  %s%s%s\n", job.file[f], c.md5, c.ok ? "matches" : "does not match", c.note[0] ? "  " : "", c.note);
        if (!c.ok) {
            fprintf(stderr, "expected %s, MD5 %s\n", rb_file_name(f), rb_file_md5(f));
            return 2;
        }
    }
    rb_output_path(&job, out, sizeof out);
    if (rb_output_exists(&job, &ours) && !ours) {
        fprintf(stderr, "%s already exists and was not made by this builder\n", out);
        return 1;
    }
    printf("Building " RB_GAME " for %s\n", rb_target_name(job.target));
    if (!rb_build(&job, said, NULL, &cancel, err, sizeof err)) {
        fprintf(stderr, RB_GAME " could not be built: %s\n", err);
        return 1;
    }
    printf("Built %s\n", out);
    if (job.target == RB_IOS) {
        if (rb_ios_signing(err, sizeof err))
            printf("Signed by %s\n", err);
        else
            printf("Not signed: sign it when you install it\n");
    }
    if (rb_is_android(job.target)) {
        rb_android_key_path(out, sizeof out);
        printf("Signed with your key, %s: keep it, for Android takes an update only with the same one\n", out);
    }
    return 0;
}
