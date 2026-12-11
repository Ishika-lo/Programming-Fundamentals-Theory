#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double re;
    double im;
} cplx;

void fft1d(cplx *a, int n, int inv) {
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        while (j & bit) {
            j ^= bit;
            bit >>= 1;
        }
        j ^= bit;
        if (i < j) {
            cplx t = a[i];
            a[i] = a[j];
            a[j] = t;
        }
    }
    for (int len = 2; len <= n; len <<= 1) {
        double ang = (inv ? 2.0 : -2.0) * PI / len;
        cplx wlen = {cos(ang), sin(ang)};
        for (int i = 0; i < n; i += len) {
            cplx w = {1.0, 0.0};
            for (int k = 0; k < len / 2; k++) {
                cplx u = a[i + k];
                cplx t = a[i + k + len / 2];
                cplx v = {w.re * t.re - w.im * t.im, w.re * t.im + w.im * t.re};
                a[i + k] = (cplx){u.re + v.re, u.im + v.im};
                a[i + k + len / 2] = (cplx){u.re - v.re, u.im - v.im};
                double wre = w.re * wlen.re - w.im * wlen.im;
                w.im = w.re * wlen.im + w.im * wlen.re;
                w.re = wre;
            }
        }
    }
    if (inv) {
        for (int i = 0; i < n; i++) {
            a[i].re /= n;
            a[i].im /= n;
        }
    }
}

void fft3d(cplx *g, int nx, int ny, int nz, int inv) {
    int maxn = nx > ny ? nx : ny;
    if (nz > maxn) maxn = nz;
    cplx *buf = malloc(maxn * sizeof(cplx));
    for (int x = 0; x < nx; x++) {
        for (int y = 0; y < ny; y++) {
            for (int z = 0; z < nz; z++) buf[z] = g[(x * ny + y) * nz + z];
            fft1d(buf, nz, inv);
            for (int z = 0; z < nz; z++) g[(x * ny + y) * nz + z] = buf[z];
        }
    }
    for (int x = 0; x < nx; x++) {
        for (int z = 0; z < nz; z++) {
            for (int y = 0; y < ny; y++) buf[y] = g[(x * ny + y) * nz + z];
            fft1d(buf, ny, inv);
            for (int y = 0; y < ny; y++) g[(x * ny + y) * nz + z] = buf[y];
        }
    }
    for (int y = 0; y < ny; y++) {
        for (int z = 0; z < nz; z++) {
            for (int x = 0; x < nx; x++) buf[x] = g[(x * ny + y) * nz + z];
            fft1d(buf, nx, inv);
            for (int x = 0; x < nx; x++) g[(x * ny + y) * nz + z] = buf[x];
        }
    }
    free(buf);
}

int main(int argc, char *argv[]) {
    const char *fn = (argc >= 2) ? argv[1] : "fft3d.txt";
    FILE *fp = fopen(fn, "r");
    if (!fp) return 1;
    int nx, ny, nz;
    fscanf(fp, "%d %d %d", &nx, &ny, &nz);
    int tot = nx * ny * nz;
    cplx *g = malloc(tot * sizeof(cplx));
    for (int i = 0; i < tot; i++) fscanf(fp, "%lf %lf", &g[i].re, &g[i].im);
    fclose(fp);
    fft3d(g, nx, ny, nz, 0);
    printf("3D FFT Output (%dx%dx%d):\n", nx, ny, nz);
    for (int x = 0; x < nx; x++) {
        for (int y = 0; y < ny; y++) {
            for (int z = 0; z < nz; z++) {
                cplx c = g[(x * ny + y) * nz + z];
                printf("(%d,%d,%d): %.4f %+.4fi\n", x, y, z, c.re, c.im);
            }
        }
    }
    free(g);
    return 0;
}
