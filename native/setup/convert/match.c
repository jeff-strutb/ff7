/* match.c: the common runs of two lists, found as Python's difflib.SequenceMatcher finds them (without its "junk"):
 * the longest one first, the earliest of those, then the same before and after it. */
#include <stdlib.h>
#include "fc_int.h"

static int by_place(const void *a, const void *b)
{
    const Run *x = a, *y = b;
    return x->a != y->a ? (x->a > y->a) - (x->a < y->a) : (x->b > y->b) - (x->b < y->b);
}

Run *fc_match(Fc *fc, const int *a, int na, const int *b, int nb, int *runs)
{
    typedef struct Part { int a0, a1, b0, b1; } Part;
    int most = (na < nb ? na : nb) + 1, n = 0, parts = 0, kept = 0;
    Run *run = fc_new(fc, ((size_t)most + 1) * sizeof *run);
    Part *part = fc_new(fc, ((size_t)most * 2 + 2) * sizeof *part);
    int *row = fc_new(fc, ((size_t)nb + 1) * 2 * sizeof *row), *next = row + nb + 1;

    part[parts++] = (Part){ 0, na, 0, nb };
    while (parts) {
        Part p = part[--parts];
        Run best = { p.a0, p.b0, 0 };
        memset(row + p.b0, 0, (size_t)(p.b1 - p.b0 + 1) * sizeof *row);
        for (int i = p.a0; i < p.a1; i++) {             /* row[j + 1]: how long the run is that ends at i - 1 and j */
            int *t;
            next[p.b0] = 0;
            for (int j = p.b0; j < p.b1; j++) {
                int k = next[j + 1] = a[i] == b[j] ? row[j] + 1 : 0;
                if (k > best.n)
                    best = (Run){ i - k + 1, j - k + 1, k };
            }
            t = row, row = next, next = t;
        }
        if (!best.n)
            continue;
        run[n++] = best;
        if (p.a0 < best.a && p.b0 < best.b)
            part[parts++] = (Part){ p.a0, best.a, p.b0, best.b };
        if (best.a + best.n < p.a1 && best.b + best.n < p.b1)
            part[parts++] = (Part){ best.a + best.n, p.a1, best.b + best.n, p.b1 };
    }
    qsort(run, (size_t)n, sizeof *run, by_place);
    for (int i = 0; i < n; i++) {
        Run *l = &run[kept - 1];
        if (kept && l->a + l->n == run[i].a && l->b + l->n == run[i].b)
            l->n += run[i].n;
        else
            run[kept++] = run[i];
    }
    run[kept++] = (Run){ na, nb, 0 };
    *runs = kept;
    return run;
}
