#include <stdio.h>
#include "dino.h"
#include <string.h>
#include "field.h"

void dino_init(Dino *d, int x, int y) {
    d->x = x;
    d->y = y;
}

void dino_move(Dino *d, const char *direction, int width, int height) {
    if (strcmp(direction, "UP") == 0) {
        d->y = (d->y - 1 + height) % height;
    } else if (strcmp(direction, "DOWN") == 0) {
        d->y = (d->y + 1) % height;
    } else if (strcmp(direction, "LEFT") == 0) {
        d->x = (d->x - 1 + width) % width;
    } else if (strcmp(direction, "RIGHT") == 0) {
        d->x = (d->x + 1) % width;
    }
}

int get_neighbor(int x, int y, const char *direction, int width, int height, int *nx, int *ny) {
    if (strcmp(direction, "UP") == 0) {
        *nx = x;
        *ny = (y - 1 + height) % height;
    } else if (strcmp(direction, "DOWN") == 0) {
        *nx = x;
        *ny = (y + 1) % height;
    } else if (strcmp(direction, "LEFT") == 0) {
        *nx = (x - 1 + width) % width;
        *ny = y;
    } else if (strcmp(direction, "RIGHT") == 0) {
        *nx = (x + 1) % width;
        *ny = y;
    } else {
        return 0;
    }
    return 1;
}

int dino_jump(Dino *d, const char *dir, int n, Field *f) {
    int nx = d->x;
    int ny = d->y;
    int step_x = 0, step_y = 0;

    if (strcmp(dir, "UP") == 0) {
        step_y = -1;
    } else if (strcmp(dir, "DOWN") == 0) {
        step_y = 1;
    } else if (strcmp(dir, "LEFT") == 0) {
        step_x = -1;
    } else if (strcmp(dir, "RIGHT") == 0) {
        step_x = 1;
    } else {
        return -1;
    }

    for (int i = 1; i <= n; i++) {
        int next_x = (nx + step_x + f->width) % f->width;
        int next_y = (ny + step_y + f->height) % f->height;

        if (f->objects[next_y][next_x] == '^') {
            printf("Jump stopped at (%d, %d): montain ahead\n", nx, ny);
            d->x = nx;
            d->y = ny;
            return 0;
        }

        nx = next_x;
        ny = next_y;
    }

    if (f->objects[ny][nx] == '%') {
        fprintf(stderr, "Error: landed in a hole at(%d, %d)\n", nx, ny);
        return -2;
    }

    d->x = nx;
    d->y = ny;
    return 1;
}