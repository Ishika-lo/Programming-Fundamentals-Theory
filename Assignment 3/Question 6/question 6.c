#include <stdio.h>
#include <stdlib.h>

typedef struct {
    unsigned long long s;
    unsigned int a;
    unsigned int b;
} pair;

int cmp(const void *p1, const void *p2) {
    const pair *x = p1, *y = p2;
    if (x->s < y->s) return -1;
    if (x->s > y->s) return 1;
    if (x->a != y->a) return (x->a < y->a) ? -1 : 1;
    return (x->b < y->b) ? -1 : (x->b > y->b);
}

int main(int argc, char *argv[]) {
    if (argc != 2) return 1;
    int n = atoi(argv[1]);
    if (n < 1) return 1;
    int found = 0;
    unsigned int m = 20;
    while (found < n) {
        size_t cap = (size_t)m * (m + 1) / 2;
        pair *arr = malloc(cap * sizeof(pair));
        if (!arr) return 1;
        size_t idx = 0;
        for (unsigned int a = 1; a <= m; a++) {
            unsigned long long a3 = (unsigned long long)a * a * a;
            for (unsigned int b = a; b <= m; b++) {
                unsigned long long b3 = (unsigned long long)b * b * b;
                arr[idx++] = (pair){a3 + b3, a, b};
            }
        }
        qsort(arr, idx, sizeof(pair), cmp);
        found = 0;
        unsigned long long lim = (unsigned long long)m * m * m;
        for (size_t i = 0; i + 1 < idx; ) {
            size_t j = i + 1;
            while (j < idx && arr[j].s == arr[i].s) j++;
            if (j - i >= 2 && arr[i].s <= lim) found++;
            i = j;
        }
        if (found >= n) {
            int pr = 0;
            for (size_t i = 0; i + 1 < idx && pr < n; ) {
                size_t j = i + 1;
                while (j < idx && arr[j].s == arr[i].s) j++;
                if (j - i >= 2 && arr[i].s <= lim) {
                    pr++;
                    printf("%d. %llu = %u^3 + %u^3 = %u^3 + %u^3\n",
                           pr, arr[i].s, arr[i].a, arr[i].b, arr[i + 1].a, arr[i + 1].b);
                }
                i = j;
            }
        }
        free(arr);
        if (found < n) m *= 2;
    }
    return 0;
}
