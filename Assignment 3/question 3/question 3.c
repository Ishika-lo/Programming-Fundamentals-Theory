/*
 * Question 3
 * 26K-2503
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
typedef struct { int type; float x, y;}dot;
typedef struct { int type; float x1, y1, x2, y2;}line;
typedef struct { int type; float x1, y1, x2, y2, x3, y3;}tri;
typedef struct { int type; float x, y, s;}sq;
typedef struct { int type; float x, y, w, h;}rect;

float dist(float x1, float y1, float x2, float y2){
    return hypotf(x2 - x1, y2 - y1);
}

float calcprop(void *p, int prop){
    int t = *(int *)p;
    switch (t){
        case 0:{
            dot *d =p;
            if (prop ==3)
			return hypotf(d->x, d->y);
            return 0.0f;
        }
        case 1:{
            line *l = p;
            if (prop ==2)
			 return dist(l->x1, l->y1, l->x2, l->y2);
            if (prop ==3) 
			return hypotf((l->x1 + l->x2) / 2.0f, (l->y1 + l->y2) / 2.0f);
            return 0.0f;
        }
        case 2:{
            tri *tr =p;
            float a =dist(tr->x1, tr->y1, tr->x2, tr->y2);
            float b =dist(tr->x2, tr->y2, tr->x3, tr->y3);
            float c =dist(tr->x3, tr->y3, tr->x1, tr->y1);
            if (prop ==1)
			return fabsf(tr->x1 * (tr->y2 - tr->y3) + tr->x2 * (tr->y3 - tr->y1) + tr->x3 * (tr->y1 - tr->y2)) * 0.5f;
            if (prop ==2)
			 return a+b+c;
            if (prop == 3)
			return hypotf((tr->x1 + tr->x2 + tr->x3) / 3.0f, (tr->y1 + tr->y2 + tr->y3) / 3.0f);
            return 0.0f;
        }
        case 3:{
            sq *s =p;
            if (prop ==1)
			return s->s * s->s;
            if (prop ==2)
			return 4.0f * s->s;
            if (prop ==3) 
			return hypotf(s->x + s->s / 2.0f, s->y + s->s / 2.0f);
            return 0.0f;
        }
        case 4:{
            rect *r = p;
            if (prop ==1)
			return r->w * r->h;
            if (prop ==2)
			return 2.0f * (r->w + r->h);
            if (prop ==3) 
			return hypotf(r->x + r->w / 2.0f, r->y + r->h / 2.0f);
            return 0.0f;
        }
        default:
            return 0.0f;
    }
}

int main(void){
    dot *d =malloc(sizeof(dot));
	*d = (dot){0, 3.0f, 4.0f};
    line *l = malloc(sizeof(line)); *l = (line){1, 0.0f, 0.0f, 3.0f, 4.0f};
    tri *t = malloc(sizeof(tri)); *t = (tri){2, 0.0f, 0.0f, 4.0f, 0.0f, 0.0f, 3.0f};
    sq *s = malloc(sizeof(sq)); *s = (sq){3, 0.0f, 0.0f, 5.0f};
    rect *r = malloc(sizeof(rect)); *r = (rect){4, 0.0f, 0.0f, 4.0f, 6.0f};
    void *arr[5] = {d, l, t, s, r};
    for (int i = 0; i < 5; i++) {
    printf("Shape %d -> Area: %.2f | Perim/Len: %.2f | OriginDist: %.2f\n",
           i, calcprop(arr[i], 1), calcprop(arr[i], 2), calcprop(arr[i], 3));
    }
    for (int i = 0; i < 5; i++) free(arr[i]);
    return 0;
}
