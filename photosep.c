#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "bmp.h"

char* data;
int xsize, ysize;

char* prefix;
typedef struct rgb_t {
    unsigned char r,g,b;
} rgb;

rgb readPixel(int x, int y) {
    long offset = (y * xsize + x) * 3;
    rgb r;
    r.r = data[offset + 2];
    r.g = data[offset + 1];
    r.b = data[offset + 0];
    return r;
}

void writePixel(int x, int y, rgb p) {
    long offset = (y * xsize +  x) * 3;
    data[offset + 2] = p.r;
    data[offset + 1] = p.g;
    data[offset + 0] = p.b;
}


typedef struct xy_t {
    int x, y;
} xy;

xy c;


xy stack[100000000];
int sp = 0;

void push(xy d) {
    if (sp > 100000000) {
        fprintf(stderr, "SP exceeded\n");
    }
    stack[sp++] = d;
}

xy pop() {
    return stack[--sp];
}

char* visited;
char* mask;

void mark_visited(int x, int y) {
    visited[y * xsize + x] = 1;
}

int is_visited(int x, int y) {
    return visited[y * xsize + x];
}



long count = 0;

#define max(x, y) (x > y) ? x : y
#define min(x, y) (x < y) ? x : y


void write_section(int min_x, int max_x, int min_y, int max_y) {
    static long c = 0;
    int size_x = max_x - min_x + 1;
    int size_y = max_y - min_y + 1;
    char* d = malloc(sizeof(char) * size_x * size_y * 3);
    for (int i = 0; i < size_x; i++) {
        for (int j = 0; j < size_y; j++) {
            rgb p = readPixel(i + min_x, j + min_y);
            long offset = (j * size_x + i) * 3;
            d[offset + 2] = p.r;
            d[offset + 1] = p.g;
            d[offset + 0] = p.b;
        }
    }
    if (size_x > 1200 && size_y > 1200) {
        char string[120];
        sprintf(string, "/tmp/t%i.bmp", c);
        printf("Writing out region %i, %ix%i from %ix%i\n", c, size_x, size_y, min_x, ysize - min_y);
        generateBmp(string, d, size_x, size_y);
        char command[1024];
        sprintf(command, "convert %s %s_%i.jpg", string, prefix, c);
        system(command);
        c++;
    }
//    else
//        printf("Region too small %ix%i from %ix%i\n", c, size_x, size_y, min_x, ysize - min_y);

    free(d);
}

void iterate(int thresh) {

    mark_visited(c.x, c.y);
    push(c);
    while (sp != 0) {
        c = pop();
        rgb p = readPixel(c.x, c.y);
        int diff_rg = abs(p.r - p.g);
        int diff_rb = abs(p.r - p.b);
        int diff_gb = abs(p.g - p.b);
        int max_diff = max(max(diff_rg, diff_rb), diff_gb);
        if (p.r > thresh && p.g > thresh && p.b > thresh && max_diff < 20 && diff_rg < 12) {
            xy n[4];
            n[0] = (xy){c.x + 1, c.y};
            n[1] = (xy){c.x - 1, c.y};
            n[2] = (xy){c.x, c.y + 1};
            n[3] = (xy){c.x, c.y - 1};
            for (int i = 0; i < 4; i++) {
                if ((n[i].x < xsize) && (n[i].x >= 0) && (n[i].y < ysize) && (n[i].y >= 0)) {
                    if (!is_visited(n[i].x, n[i].y)) {
                        push(n[i]);
                        mark_visited(n[i].x, n[i].y);
                    }
                }
            }
            mask[c.y * xsize + c.x] = 1;
            count++;
        }
    }

    memset(visited, 0, xsize * ysize);
    for (int i = 0; i < xsize; i++) {
        for (int j = 0; j < ysize; j++ ) {
            if (mask[j * xsize + i] != 1 && !is_visited(i, j)) {
                c.x = i;
                c.y = j;
                mark_visited(c.x, c.y);
                push(c);
                int max_x = c.x;
                int max_y = c.y;
                int min_x = c.x;
                int min_y = c.y;
                while(sp != 0) {
                    c = pop();
                    assert(c.x >= 0);
                    assert(c.y >= 0);
                    max_x = max(max_x, c.x);
                    min_x = min(min_x, c.x);
                    max_y = max(max_y, c.y);
                    min_y = min(min_y, c.y);
                    xy n[4];
                    n[0] = (xy){c.x + 1, c.y};
                    n[1] = (xy){c.x - 1, c.y};
                    n[2] = (xy){c.x, c.y + 1};
                    n[3] = (xy){c.x, c.y - 1};
                    for (int i = 0; i < 4; i++) {
                        if ((n[i].x < xsize) && (n[i].x >= 0) && (n[i].y < ysize) && (n[i].y >= 0)) {
                            if (!is_visited(n[i].x, n[i].y) && mask[n[i].y * xsize + n[i].x] == 0) {
                                push(n[i]);
                                mark_visited(n[i].x, n[i].y);
                            }
                        }
                    }
                }
                assert(min_x >= 0);
                assert(min_y >= 0);
                write_section(min_x, max_x, min_y, max_y);
            }
        }
    }
    //sleep(1);
}

int main(int argc, char** argv) {
    if (argc != 4) {
        printf("Invalid arguments\n");
        exit(1);
    }
    data = readBmp(argv[1], &xsize, &ysize);

    visited = malloc(sizeof(char) * xsize * ysize);
    mask = malloc(sizeof(char) * xsize * ysize);
    memset(mask, 0, xsize * ysize);
    memset(visited, 0, xsize * ysize);
    //Find first white pixel
    int startx = 0;
    int starty = 0;
    for (; starty < ysize; starty++ ) {
        for(; startx < xsize; startx++) {
            rgb p = readPixel(startx, starty);
            if (p.r > 240 && p.g > 240 && p.b > 240)
                goto found;
        }
    }
    printf("Could not find starting point, guessing 10000x13000\n");
    startx = 10000;
    starty = ysize - 13000;
found:
    printf("Using start point of %ix%i\n", startx, ysize - starty);
    c = (xy) {startx, starty};
    prefix = strdup(argv[2]);
    iterate(atoi(argv[3]));
}
