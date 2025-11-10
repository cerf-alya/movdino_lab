#ifndef FIELD_H
#define FIELD_H

typedef struct Field {
    int width;
    int height;
    char **objects;
    char **colors;
    int dino_x;
    int dino_y;
    int has_dino;
} Field;



Field* field_create(int width, int height);
void field_destroy(Field *f);
//void field_display(Field *f, int dino_x, int dino_y, int has_dino);
void field_init(Field* f, int width, int height);
void field_print(const Field *f);
void field_move_dino(Field *f, int dx, int dy);
int field_set_dino(Field *f, int x, int y);
void clear_screen(void);
void field_render(const Field *f, int dino_x, int dino_y);

#endif 