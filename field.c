#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "field.h"

Field* field_create(int width, int height) {
    if (width < 10 || width > 100 || height < 10 || height > 100) {
        return NULL;
    }

    Field *f = malloc(sizeof(Field));
    if (!f) return NULL;

    f-> width = width;
    f-> height = height;
    f->dino_x = -1;
    f->dino_y = -1;
    f->has_dino = 0;

    f->objects = malloc(height * sizeof(char*));
    f->colors = malloc(height * sizeof(char*));
    if (!f->objects || !f->colors) {
        free(f);
        return NULL;
    } 

    for (int y = 0; y < height; y++) {
        f->objects[y] = malloc(width * sizeof(char));
        f->colors[y] = malloc(width * sizeof(char));
        if (!f->objects[y] || !f->colors[y]) {

            for (int i = 0; i < y; i++) {
                free(f->objects[i]);
                free(f->colors[y]);
            }
            free(f->objects);
            free(f->colors);
            free(f);
            return NULL;
        }

        for (int x = 0; x < width; x++) {
            f->objects[y][x] = '_';
            f->colors[y][x] = 0;
        }
    }
    return f;
}

//void field_destroy(Field *f) {   
  //  if (!f) return;
    
   // #ifdef _WIN32
   //     system("cls");
  //  #else 
  //      system("clear");
   // #endif
//
   // for (int y = 0; y < f->height; y++) {
   //     for (int x = 0; x < f->width; x++) {
   //         if (f->has_dino && f->dino_x == x && f->dino_y == y) {
   //             putchar('#');
   //         } else {
   //             putchar(f->objects[y][x]);
   //         }
   //     }
   //     putchar('\n');
   // }
  //  fflush(stdout);
//}

int field_set_dino(Field *f, int x, int y) {
    if (!f) return 0;
    if (x < 0 || y < 0) return 0;
    if (x >= f->width || y >= f->height) return 0;

    f->dino_x = x ;
    f->dino_y = y ;
    f->has_dino = 1;
    return 1;
}

void field_move_dino(Field *f, int dx, int dy) {
    if (!f || !f->has_dino) return;

    int nx = f->dino_x + dx;
    int ny = f->dino_y + dy;

    nx = (nx % f->width + f->width) % f->width;
    ny = (ny % f->height + f->height) % f->height;

    f->dino_x = nx;
    f->dino_y = ny;
}

//void field_display(Field *f, int dino_x, int dino_y) {
  //  for (int i = 0; i < f->height; i++) {
    //    for (int j = 0; j < f->width; j++) {
      //      if (x == dino_x && y == dino_y) {
        //        putchar('#');
          //  } else {
            //    putchar(f->objects[y][x]);
//            }
  //      }
    //}
//    printf("Field displayed.\n");


//}

void clear_screen(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void field_render(const Field *f, int dino_x, int dino_y) {
    for (int y = 0; y < f->height; y++) {
        for (int x = 0; x < f->width; x++) {
            if (x == dino_x && y == dino_y) {
                putchar('#');
            } else {
                putchar(f->objects[y][x]);
            }
        }
        putchar('\n');
    }
    fflush(stdout);
}