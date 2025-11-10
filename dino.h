#ifndef DINO_H
#define DINO_H

struct Field;

typedef struct Dino {
    int x;
    int y;
} Dino;

void dino_init(Dino *d, int x, int y);
void dino_move(Dino *d, const char *direction, int width, int height);
int get_neighbor(int x, int y, const char *direction, int width, int height, int *nx, int *ny);
int dino_jump(Dino *d, const char *dir, int n, struct Field *f);

#endif