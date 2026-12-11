#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    int type;
    double x;
    double y;
} Dot;

typedef struct {
    int type;
    double x1, y1;
    double x2, y2;
} Line;

float calculateProperty(void *shapePtr, int propertyType) {
    int t = *(int *)shapePtr;
    if (t == 1) {
        Line *l = shapePtr;
        if (propertyType == 2) return (float)hypot(l->x2 - l->x1, l->y2 - l->y1);
        if (propertyType == 3) return (float)hypot((l->x1 + l->x2) / 2.0, (l->y1 + l->y2) / 2.0);
    } else if (t == 0) {
        Dot *d = shapePtr;
        if (propertyType == 3) return (float)hypot(d->x, d->y);
    }
    return 0.0f;
}

double cross(Dot p, Dot q, Dot r) {
    return (q.x - p.x) * (r.y - q.y) - (q.y - p.y) * (r.x - q.x);
}

Line *computeConvexHull(const Dot *points, int n, int *hullEdgeCount) {
    int *hull = malloc(n * sizeof(int));
    int hcnt = 0;
    int l = 0;
    for (int i = 1; i < n; i++) {
        if (points[i].x < points[l].x || (points[i].x == points[l].x && points[i].y < points[l].y)) {
            l = i;
        }
    }
    int p = l;
    do {
        hull[hcnt++] = p;
        int q = (p + 1) % n;
        for (int i = 0; i < n; i++) {
            if (cross(points[p], points[i], points[q]) < 0.0) q = i;
        }
        p = q;
    } while (p != l);
    Line *edges = malloc(hcnt * sizeof(Line));
    for (int i = 0; i < hcnt; i++) {
        Dot a = points[hull[i]];
        Dot b = points[hull[(i + 1) % hcnt]];
        edges[i] = (Line){1, a.x, a.y, b.x, b.y};
    }
    *hullEdgeCount = hcnt;
    free(hull);
    return edges;
}

int main(void) {
    FILE *fp = fopen("points.txt", "r");
    if (!fp) return 1;
    int n;
    fscanf(fp, "%d", &n);
    Dot *pts = malloc(n * sizeof(Dot));
    for (int i = 0; i < n; i++) {
        pts[i].type = 0;
        fscanf(fp, "%lf,%lf", &pts[i].x, &pts[i].y);
    }
    fclose(fp);
    int cnt = 0;
    Line *edges = computeConvexHull(pts, n, &cnt);
    double perim = 0.0;
    for (int i = 0; i < cnt; i++) {
        float len = calculateProperty(&edges[i], 2);
        perim += len;
        printf("Edge %d: (%.4f, %.4f) -> (%.4f, %.4f) | Length: %.4f\n",
               i + 1, edges[i].x1, edges[i].y1, edges[i].x2, edges[i].y2, len);
    }
    printf("Total Perimeter: %.4f\n", perim);
    free(edges);
    free(pts);
    return 0;
}
