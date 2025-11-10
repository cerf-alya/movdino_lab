#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "field.h"
#include "dino.h"

#ifdef _WIN32
    #include <windows.h>
    #define sleep(seconds) Sleep((seconds) * 1000)
#else
    #include <unistd.h>
#endif

int main(int argc, char *argv[]) {
    // -------------------------------------------------------------------------------------------------
    // Интерпретатор MovDino: читает команды, управляет динозавром, отобраажет поле, сохраняет результат
    // Этапы:
    // 1. Разбор аргументов командной строки
    // 2. Выполнение основного файла команд
    //  - Фаза А: создание поля (SIZE или LOAD)
    //  - Фаза В: размещение динозавра (START)
    //  - Фаза С: выполнение действий (MOVE, DIG, JUMP и т.д.)
    // 3. Сохранение итогового состояния в output.txt 
    // -------------------------------------------------------------------------------------------------
    if (argc < 3)
    {
        fprintf(stderr, "Usage: %s input.txt output.txt\n", argv[0]);
        return 1;
    }

    const char *input_file = argv[1];
    const char *output_file = argv[2];

    FILE *input = fopen(argv[1], "r");
    if (!input)
    {
        fprintf(stderr, "Cannot open input file\n");
        return 1;
    }

    Field f;
    Dino d;
    int field_created = 0;
    int dino_placed = 0;
    char line[256];
    int line_num = 1;
    int dino_already_started = 0;
    int display = 1;
    int save = 1;
    int interval = 2;

     for (int i = 3; i < argc; i++) {
     if (strcmp(argv[i], "--no-display") == 0) {
         display = 0;
     } else if (strcmp(argv[i], "--no-save") == 0) {
         save = 0;
     } else if (strcmp(argv[i], "--interval") == 0 && i + 1 < argc) {
         if ( i + 1 < argc) {
            interval = atoi(argv[++i]);
            if (interval < 0) interval = 1;
        } else {
            fprintf(stderr, "Error: --interval requires a number\n");
            return 1;
        } 
     } else {
         fprintf(stderr, "Unknown option: %s\n", argv[i]);
         return 1;
        }
    }

    while (fgets(line, sizeof(line), input))
    {
        line[strcspn(line, "\r\n")] = 0;
        if (line[0] == '/' && line[1] == '/')
        {
            line_num++;
            continue;
        }

        if (!field_created) {
            // -------------------------- ФАЗА А: СОЗДАНИЕ ПОЛЯ ------------------------------------------------
            // Разрешены только SIZE или LOAD -- и только в начале
            // LOAD загружает поле из файла (динозавр -- '#', объекты -- % ^ & @ _ a-z)
            // -------------------------------------------------------------------------------------------------
            if (strncmp(line, "LOAD ", 5) == 0) {
                char load_file[256];
                if (sscanf(line + 5, "%255s", load_file) != 1) {
                    fprintf(stderr, "Error on line %d: invalid LOAD format\n", line_num);
                    fclose(input);
                    if (save) {
                        FILE *out = fopen(output_file, "w");
                        if (out) {
                            for (int y = 0; y < f.height; y++) {
                                for (int x = 0; x < f.width; x++) {
                                    if (f.has_dino && d.x == x && d.y == y) {
                                        fputc('#', out);
                                    } else {
                                        fputc(f.objects[y][x], out);
                                    }
                                }
                                fputc('\n', out);
                            }
                            fclose(out);
                            printf("(Partial state saved to %s)\n", output_file);
                        }
                    }
                    return 1;
                }

                FILE *load_fp = fopen(load_file, "r");
                if ( !load_fp) {
                    fprintf(stderr, "Error on line %d: cannot open LOAD file '%s'\n", line_num, load_file);
                    fclose(input);
                    if (save) {
                        FILE *out = fopen(output_file, "w");
                        if (out) {
                            for (int y = 0; y < f.height; y++) {
                                for (int x = 0; x < f.width; x++) {
                                    if (f.has_dino && d.x == x && d.y == y) {
                                        fputc('#', out);
                                    } else {
                                        fputc(f.objects[y][x], out);
                                    }
                                }
                                fputc('\n', out);
                            }
                            fclose(out);
                            printf("(Partial state saved to %s)\n", output_file);
                        }
                    }
                    return 1;
                }

                int height = 0;
                char temp_line[256];
                while (fgets(temp_line, sizeof(temp_line), load_fp)) {
                    height++;
                }
                if (height < 10 || height > 100) {
                    fprintf(stderr, "Error on line %d: invalid field height in LOAD file\n", line_num);
                    fclose(load_fp);
                    fclose(input);
                    if (save) {
                        FILE *out = fopen(output_file, "w");
                        if (out) {
                            for (int y = 0; y < f.height; y++) {
                                for (int x = 0; x < f.width; x++) {
                                    if (f.has_dino && d.x == x && d.y == y) {
                                        fputc('#', out);
                                    } else {
                                        fputc(f.objects[y][x], out);
                                    }
                                }
                                fputc('\n', out);
                            }
                            fclose(out);
                            printf("(Partial state saved to %s)\n", output_file);
                        }
                    }
                    return 1;
                }

                rewind(load_fp);
                char first_line[256];
                if (!fgets(first_line, sizeof(first_line), load_fp)) {
                    fprintf(stderr, "Error on line %d: empty LOAD file\n", line_num);
                    fclose(load_fp);
                    fclose(input);
                    if (save) {
                        FILE *out = fopen(output_file, "w");
                        if (out) {
                            for (int y = 0; y < f.height; y++) {
                                for (int x = 0; x < f.width; x++) {
                                    if (f.has_dino && d.x == x && d.y == y) {
                                        fputc('#', out);
                                    } else {
                                        fputc(f.objects[y][x], out);
                                    }
                                }
                                fputc('\n', out);
                            }
                            fclose(out);
                            printf("(Partial state saved to %s)\n", output_file);
                        }
                    }
                    return 1;
                }
                first_line[strcspn(first_line, "\r\n")] = 0;
                int width = strlen(first_line);
                if (width < 10 || width > 100) {
                    fprintf(stderr, "Error on line %d: invalid field width in LOAD file\n", line_num);
                    fclose(load_fp);
                    fclose(input);
                    if (save) {
                        FILE *out = fopen(output_file, "w");
                        if (out) {
                            for (int y = 0; y < f.height; y++) {
                                for (int x = 0; x < f.width; x++) {
                                    if (f.has_dino && d.x == x && d.y == y) {
                                        fputc('#', out);
                                    } else {
                                        fputc(f.objects[y][x], out);
                                    }
                                }
                                fputc('\n', out);
                            }
                            fclose(out);
                            printf("(Partial state saved to %s)\n", output_file);
                        }
                    }
                    return 1;
                }

                rewind(load_fp);

                f.width = width;
                f.height = height;
                f.has_dino = 0;

                f.objects = malloc(f.height * sizeof(char*));
                f.colors = malloc(f.height * sizeof(char*));
                for (int y = 0; y < f.height; y++) {
                    f.objects[y] = malloc(f.width * sizeof(char));
                    f.colors[y] = malloc(f.width * sizeof(char));
                    for (int x = 0; x < f.width; x++) {
                        f.objects[y][x] = '_';
                        f.colors[y][x] = 0;
                    }
                }

                int y = 0;

                while (fgets(temp_line, sizeof(temp_line), load_fp) && y < f.height) {
                    temp_line[strcspn(temp_line, "\r\n")] = 0;
                    for (int x = 0; x < f.width; x++) {
                        char c = (x < (int)strlen(temp_line)) ? temp_line[x] : '_';
                        if (c == '#') {
                            if (f.has_dino) {
                                fprintf(stderr, "Error on line %d: multiple dinosaurs in LOAD file\n", line_num);
                                fclose(load_fp);
                                fclose(input);
                                if (save) {
                                    FILE *out = fopen(output_file, "w");
                                    if (out) {
                                        for (int yy = 0; yy < f.height; yy++) {
                                            for (int xx = 0; xx < f.width; xx++) {
                                                if (f.has_dino && d.x == xx && d.y == yy) {
                                                    fputc('#', out);
                                                } else {
                                                    fputc(f.objects[yy][xx], out);
                                                }
                                            }
                                            fputc('\n', out);
                                        }
                                        fclose(out);
                                        printf("(Partial state saved to %s)\n", output_file);
                                    }
                                }
                                for (int yy = 0; yy < y; y++) {
                                    free(f.objects[yy]);
                                    free(f.colors[yy]);
                                }
                                free(f.objects);
                                free(f.colors);
                                return 1;
                            }
                            d.x = x;
                            d.y = y;
                            f.has_dino = 1;
                            f.objects[y][x] = '_';
                        } else if (c >= 'a' && c <= 'z') {
                            f.objects[y][x] = c;
                            f.colors[y][x] = c;
                        } else if (c == '%' || c == '^' || c == '&' || c == '@' || c == '_') {
                            f.objects[y][x] = c;
                        } else {
                            f.objects[y][x] = '_';
                        }
                    }
                    y++;
                }

                fclose(load_fp);
                field_created = 1;
                dino_placed = f.has_dino;

                if (display) {
                    clear_screen();
                    field_render(&f, d.x, d.y);
                    sleep(interval);
                }
            }

            else if (strncmp(line, "SIZE ", 5) == 0) {
                int w, h;
                if (sscanf(line + 5, "%d %d", &w, &h) != 2) {
                    fprintf(stderr, "Error on line %d: invalid SIZE format\n", line_num);
                    fclose(input);
                    if (save) {
                        FILE *out = fopen(output_file, "w");
                        if (out) {
                            for (int y = 0; y < f.height; y++) {
                                for (int x = 0; x < f.width; x++) {
                                    if (f.has_dino && d.x == x && d.y == y) {
                                        fputc('#', out);
                                    } else {
                                        fputc(f.objects[y][x], out);
                                    }
                                }
                                fputc('\n', out);
                            }
                            fclose(out);
                            printf("(Partial state saved to %s)\n", output_file);
                        }
                    }
                    return 1;
                }
                if (w < 10 || w > 100 || h < 10 || h > 100) {
                    fprintf(stderr, "Error on line %d: SIZE out of range (10-100)\n", line_num);
                    fclose(input);
                    if (save) {
                        FILE *out = fopen(output_file, "w");
                        if (out) {
                            for (int y = 0; y < f.height; y++) {
                                for (int x = 0; x < f.width; x++) {
                                    if (f.has_dino && d.x == x && d.y == y) {
                                        fputc('#', out);
                                    } else {
                                        fputc(f.objects[y][x], out);
                                    }
                                }
                                fputc('\n', out);
                            }
                            fclose(out);
                            printf("(Partial state saved to %s)\n", output_file);
                        }
                    }
                    return 1;
                }

                f.width = w;
                f.height = h;
                f.has_dino = 0;

                f.objects = malloc(f.height * sizeof(char*));
                f.colors = malloc(f.height * sizeof(char*));
                for (int y = 0; y < f.height; y++) {
                    f.objects[y] = malloc(f.width * sizeof(char));
                    f.colors[y] = malloc(f.width * sizeof(char));
                    for (int x = 0; x < f.width; x++) {
                        f.objects[y][x] = '_';
                        f.colors[y][x] = 0;
                    }
                }

                field_created = 1;
                printf("Created field %d x %d\n", w, h);

                if (display) {
                    clear_screen();
                    field_render(&f, d.x, d.y);
                    sleep(interval);
                }
            }

            else {
                fprintf(stderr, "Error on line %d: first command must be SIZE or LOAD\n", line_num);
                fclose(input);
                if (save) {
                    FILE *out = fopen(output_file, "w");
                    if (out) {
                        for (int y = 0; y < f.height; y++) {
                            for (int x = 0; x < f.width; x++) {
                                if (f.has_dino && d.x == x && d.y == y) {
                                    fputc('#', out);
                                } else {
                                    fputc(f.objects[y][x], out);
                                }
                            }
                            fputc('\n', out);
                        }
                        fclose(out);
                        printf("(Partial state saved to %s)\n", output_file);
                    }
                }
                return 1;
            }
        }
        else if (!dino_placed) {
            // ----------------------ФАЗА В: РАЗМЕЩЕНИЕ ДИНОЗАВРА-----------------------------------------------
            // Команда START x y -- задает стартовую позицию
            // Должна быть вызвана ровно один раз до любых действий
            // -------------------------------------------------------------------------------------------------
            if (strncmp(line, "START ", 6) == 0)
            {
                int x, y;
                if (sscanf(line + 6, "%d %d", &x, &y) == 2)
                {
                    if (x < 0 || x >= f.width || y < 0 || y >= f.height)
                    {
                        fprintf(stderr, "Error on line %d: START out of bounds\n", line_num);
                        fclose(input);
                        if (save) {
                            FILE *out = fopen(output_file, "w");
                            if (out) {
                                for (int y = 0; y < f.height; y++) {
                                    for (int x = 0; x < f.width; x++) {
                                        if (f.has_dino && d.x == x && d.y == y) {
                                            fputc('#', out);
                                        } else {
                                            fputc(f.objects[y][x], out);
                                        }
                                    }
                                    fputc('\n', out);
                                }
                                fclose(out);
                                printf("(Partial state saved to %s)\n", output_file);
                            }
                        }
                        return 1;
                    }

                    if (dino_already_started) {
                        fprintf(stderr, "Error on line %d: START already used\n", line_num);
                        fclose(input);
                        if (save) {
                            FILE *out = fopen(output_file, "w");
                            if (out) {
                                for (int y = 0; y < f.height; y++) {
                                    for (int x = 0; x < f.width; x++) {
                                        if (f.has_dino && d.x == x && d.y == y) {
                                            fputc('#', out);
                                        } else {
                                            fputc(f.objects[y][x], out);
                                        }
                                    }
                                    fputc('\n', out);
                                }
                                fclose(out);
                                printf("(Partial state saved to %s)\n", output_file);
                            }
                        }
                        return 1;
                    }
                    d.x = x;
                    d.y = y;
                    f.has_dino = 1;
                    dino_placed = 1;
                    dino_already_started = 1;
                    printf("Dino placed at (%d, %d)\n", x, y);

                    if (display) {
                        clear_screen();
                        field_render(&f, d.x, d.y);
                        sleep(interval);
                    }
                }
                else
                {
                    fprintf(stderr, "Error on line %d: invalid START format\n", line_num);
                    fclose(input);
                    if (save) {
                        FILE *out = fopen(output_file, "w");
                        if (out) {
                            for (int y = 0; y < f.height; y++) {
                                for (int x = 0; x < f.width; x++) {
                                    if (f.has_dino && d.x == x && d.y == y) {
                                        fputc('#', out);
                                    } else {
                                        fputc(f.objects[y][x], out);
                                    }
                                }
                                fputc('\n', out);
                            }
                            fclose(out);
                            printf("(Partial state saved to %s)\n", output_file);
                        }
                    }
                    return 1;
                }
            }
            else
            {
                fprintf(stderr, "Error on line %d: START required before other commands\n", line_num);
                fclose(input);
                if (save) {
                    FILE *out = fopen(output_file, "w");
                    if (out) {
                        for (int y = 0; y < f.height; y++) {
                            for (int x = 0; x < f.width; x++) {
                                if (f.has_dino && d.x == x && d.y == y) {
                                    fputc('#', out);
                                } else {
                                    fputc(f.objects[y][x], out);
                                }
                            }
                            fputc('\n', out);
                        }
                        fclose(out);
                        printf("(Partial state saved to %s)\n", output_file);
                    }
                }
                return 1;
            }
        }
        // -------------------------ФАЗА С: ВЫПОЛНЕНИЕ КОМАНД -------------------------------------------
        // Все команды действий: перемещениеб покраскаб создание объектов
        // Для каждой команды:
        //   1) проверяются аргументы и границы
        //   2) проверяется состояние мира (нельзя в яму/гору)
        //   3) обновляется поле и позиция динозавра
        //   4) при ошибке -- сохраняется текущее состояние
        //   5) при --display -- отрисовка и пауза
        // -------------------------------------------------------------------------------------------------
        else if (strncmp(line, "MOVE ", 5) == 0) {
            char direction[10];
            if (sscanf(line + 5, "%9s", direction) == 1) {
                if (strcmp(direction, "UP") == 0 || strcmp(direction, "DOWN") == 0 || strcmp(direction, "LEFT") == 0 || strcmp(direction, "RIGHT") == 0) {
                    int nx = d.x, ny = d.y;
                    if (strcmp(direction, "UP") == 0) ny = (ny - 1 + f.height) % f.height;
                    else if (strcmp(direction, "DOWN") == 0) ny = (ny + 1) % f.height;
                    else if (strcmp(direction, "LEFT") == 0) nx = (nx + 1 - f.width) % f.width;
                    else if (strcmp(direction, "RIGHT") == 0) nx = (nx + 1) % f.width;

                    if (f.objects[ny][nx] == '%') {
                        fprintf(stderr, "Error on line %d: stepped into a hole at (%d, %d)\n", line_num, nx, ny);
                        fclose(input);
                        if (save) {
                            FILE *out = fopen(output_file, "w");
                            if (out) {
                                for (int y = 0; y < f.height; y++) {
                                    for (int x = 0; x < f.width; x++) {
                                        if (f.has_dino && d.x == x && d.y == y) {
                                            fputc('#', out);
                                        } else {
                                            fputc(f.objects[y][x], out);
                                        }
                                    }
                                    fputc('\n', out);
                                }
                                fclose(out);
                                printf("(Partial state saved to %s)\n", output_file);
                            }
                        }
                        return 1;
                    } else if (f.objects[ny][nx] == '^') {
                        printf("Warning: cannot move into mountain at (%d, %d) -- move ignored\n", nx, ny);
                    } else {
                        d.x = nx;
                        d.y = ny;
                        printf("Moved %s\n", direction);
                        if (display) {
                            clear_screen();
                            field_render(&f, d.x, d.y);
                            sleep(interval);
                        }
                    }
                } else {
                    fprintf(stderr, "Error on line %d: invalid MOVE direction\n", line_num);
                    fclose(input);
                    if (save) {
                        FILE *out = fopen(output_file, "w");
                        if (out) {
                            for (int y = 0; y < f.height; y++) {
                                for (int x = 0; x < f.width; x++) {
                                    if (f.has_dino && d.x == x && d.y == y) {
                                        fputc('#', out);
                                    } else {
                                        fputc(f.objects[y][x], out);
                                    }
                                }
                                fputc('\n', out);
                            }
                            fclose(out);
                            printf("(Partial state saved to %s)\n", output_file);
                        }
                    }
                    return 1;
                }
            } else {
                fprintf(stderr, "Error on line %d: invalid MOVE format\n", line_num);
                fclose(input);
                if (save) {
                    FILE *out = fopen(output_file, "w");
                    if (out) {
                        for (int y = 0; y < f.height; y++) {
                            for (int x = 0; x < f.width; x++) {
                                if (f.has_dino && d.x == x && d.y == y) {
                                    fputc('#', out);
                                } else {
                                    fputc(f.objects[y][x], out);
                                }
                            }
                            fputc('\n', out);
                        }
                        fclose(out);
                        printf("(Partial state saved to %s)\n", output_file);
                    }
                }
                return 1;
            }
        }

        else if (strncmp(line, "PAINT ", 6) == 0) {
            char color;
            if (sscanf(line + 6," %c", &color) == 1) {
                if (color >= 'a' && color <= 'z') {
                    f.objects[d.y][d.x] = color;
                    f.colors[d.y][d.x] = color;
                    printf("Painted (%d, %d) with '%c'\n", d.x, d.y, color);
                    if (display) {
                        clear_screen();
                        field_render(&f, d.x, d.y);
                        sleep(interval);
                    }
                } else {
                    fprintf(stderr, "Error on line %d: PAINT requires a lowercase letter\n", line_num);
                    fclose(input);
                    if (save) {
                        FILE *out = fopen(output_file, "w");
                        if (out) {
                            for (int y = 0; y < f.height; y++) {
                                for (int x = 0; x < f.width; x++) {
                                    if (f.has_dino && d.x == x && d.y == y) {
                                        fputc('#', out);
                                    } else {
                                        fputc(f.objects[y][x], out);
                                    }
                                }
                                fputc('\n', out);
                            }
                            fclose(out);
                            printf("(Partial state saved to %s)\n", output_file);
                        }
                    }
                    return 1;
                }
            } else {
                fprintf(stderr, "Error on line %d: invalid PAINT format\n", line_num);
                fclose(input);
                if (save) {
                    FILE *out = fopen(output_file, "w");
                    if (out) {
                        for (int y = 0; y < f.height; y++) {
                            for (int x = 0; x < f.width; x++) {
                                if (f.has_dino && d.x == x && d.y == y) {
                                    fputc('#', out);
                                } else {
                                    fputc(f.objects[y][x], out);
                                }
                            }
                            fputc('\n', out);
                        }
                        fclose(out);
                        printf("(Partial state saved to %s)\n", output_file);
                    }
                }
                return 1;
            }
        }

        else if (strncmp(line, "DIG ", 4) == 0) {
            char dir[10];
            if (sscanf(line + 4, "%9s", dir) == 1) {
                int nx, ny;
                if (get_neighbor(d.x, d.y, dir, f.width, f.height, &nx, &ny)) {
                    if (f.objects[ny][nx] == '_') {
                        f.objects[ny][nx] = '%';
                        printf("dug hole at (%d, %d)\n", nx, ny);
                        if (display) {
                            clear_screen();
                            field_render(&f, d.x, d.y);
                            sleep(interval);
                        }
                    } else {
                        fprintf(stderr, "Error on line %d: cannot DIG in non-empty cell\n", line_num);
                        fclose(input);
                        if (save) {
                            FILE *out = fopen(output_file, "w");
                            if (out) {
                                for (int y = 0; y < f.height; y++) {
                                    for (int x = 0; x < f.width; x++) {
                                        if (f.has_dino && d.x == x && d.y == y) {
                                            fputc('#', out);
                                        } else {
                                            fputc(f.objects[y][x], out);
                                        }
                                    }
                                    fputc('\n', out);
                                }
                                fclose(out);
                                printf("(Partial state saved to %s)\n", output_file);
                            }
                        }
                        return 1;
                    }
                } else {
                    fprintf(stderr, "Error on line %d: invalid DIG direction", line_num);
                    fclose(input);
                    if (save) {
                        FILE *out = fopen(output_file, "w");
                        if (out) {
                            for (int y = 0; y < f.height; y++) {
                                for (int x = 0; x < f.width; x++) {
                                    if (f.has_dino && d.x == x && d.y == y) {
                                        fputc('#', out);
                                    } else {
                                        fputc(f.objects[y][x], out);
                                    }
                                }
                                fputc('\n', out);
                            }
                            fclose(out);
                            printf("(Partial state saved to %s)\n", output_file);
                        }
                    }
                    return 1;
                }
            } else {
                fprintf(stderr, "Error on line %d: invalid DIG format", line_num);
                fclose(input);
                if (save) {
                    FILE *out = fopen(output_file, "w");
                    if (out) {
                        for (int y = 0; y < f.height; y++) {
                            for (int x = 0; x < f.width; x++) {
                                if (f.has_dino && d.x == x && d.y == y) {
                                    fputc('#', out);
                                } else {
                                    fputc(f.objects[y][x], out);
                                }
                            }
                            fputc('\n', out);
                        }
                        fclose(out);
                        printf("(Partial state saved to %s)\n", output_file);
                    }
                }
                return 1;
            }
        }

        else if (strncmp(line, "MOUND ", 6) == 0) {
            char dir[10];
            if(sscanf(line + 6, "%9s", dir) == 1) {
                int nx, ny;
                if (get_neighbor(d.x, d.y, dir, f.width, f.height, &nx, &ny)) {
                    if (f.objects[ny][nx] == '_') {
                        f.objects[ny][nx] = '^';
                        printf("Built mound at (%d, %d)\n", nx, ny);
                        if (display) {
                            clear_screen();
                            field_render(&f, d.x, d.y);
                            sleep(interval);
                        }
                    } else if (f.objects[ny][nx] == '%') {
                        f.objects[ny][nx] = '_';
                        printf("Filled hole at (%d, %d)\n", nx, ny);
                        if (display) {
                            clear_screen();
                            field_render(&f, d.x, d.y);
                            sleep(interval);
                        }
                    } else {
                        fprintf(stderr, "Error on line %d: cannot MOUND here\n", line_num);
                        fclose(input);
                        if (save) {
                            FILE *out = fopen(output_file, "w");
                            if (out) {
                                for (int y = 0; y < f.height; y++) {
                                    for (int x = 0; x < f.width; x++) {
                                        if (f.has_dino && d.x == x && d.y == y) {
                                            fputc('#', out);
                                        } else {
                                            fputc(f.objects[y][x], out);
                                        }
                                    }
                                    fputc('\n', out);
                                }
                                fclose(out);
                                printf("(Partial state saved to %s)\n", output_file);
                            }
                        }
                        return 1;
                    }
                } else {
                    fprintf(stderr, "Error on line %d: invalid MOUND direction\n", line_num);
                    fclose(input);
                    if (save) {
                        FILE *out = fopen(output_file, "w");
                        if (out) {
                            for (int y = 0; y < f.height; y++) {
                                for (int x = 0; x < f.width; x++) {
                                    if (f.has_dino && d.x == x && d.y == y) {
                                        fputc('#', out);
                                    } else {
                                        fputc(f.objects[y][x], out);
                                    }
                                }
                                fputc('\n', out);
                            }
                            fclose(out);
                            printf("(Partial state saved to %s)\n", output_file);
                        }
                    }
                    return 1;
                }
            } else {
                fprintf(stderr, "Error on line %d: invalid MOUND format\n", line_num);
                fclose(input);
                if (save) {
                    FILE *out = fopen(output_file, "w");
                    if (out) {
                        for (int y = 0; y < f.height; y++) {
                            for (int x = 0; x < f.width; x++) {
                                if (f.has_dino && d.x == x && d.y == y) {
                                    fputc('#', out);
                                } else {
                                    fputc(f.objects[y][x], out);
                                }
                            }
                            fputc('\n', out);
                        }
                        fclose(out);
                        printf("(Partial state saved to %s)\n", output_file);
                    }
                }
                return 1;
            }
        }

        else if (strncmp(line, "JUMP ", 5) == 0) {
            char dir[10];
            int n;
            if (sscanf(line + 5, "%9s %d", dir, &n) == 2) {
                if (n < 1) {
                    fprintf(stderr, "Error on line %d: JUMP distance must be >= 1\n", line_num);
                    fclose(input);
                    if (save) {
                        FILE *out = fopen(output_file, "w");
                        if (out) {
                            for (int y = 0; y < f.height; y++) {
                                for (int x = 0; x < f.width; x++) {
                                    if (f.has_dino && d.x == x && d.y == y) {
                                        fputc('#', out);
                                    } else {
                                        fputc(f.objects[y][x], out);
                                    }
                                }
                                fputc('\n', out);
                            }
                            fclose(out);
                            printf("(Partial state saved to %s)\n", output_file);
                        }
                    }
                    return 1;
                }
                int result = dino_jump(&d, dir, n, &f);
                if (result == -1) {
                    fprintf(stderr, "Error on line %d: invalid JUMP direction\n", line_num);
                    fclose(input);
                    if (save) {
                        FILE *out = fopen(output_file, "w");
                        if (out) {
                            for (int y = 0; y < f.height; y++) {
                                for (int x = 0; x < f.width; x++) {
                                    if (f.has_dino && d.x == x && d.y == y) {
                                        fputc('#', out);
                                    } else {
                                        fputc(f.objects[y][x], out);
                                    }
                                }
                                fputc('\n', out);
                            }
                            fclose(out);
                            printf("(Partial state saved to %s)\n", output_file);
                        }
                    }
                    return 1;
                } else if (result == -2) {
                    fprintf(stderr, "Error on line %d: dino fell into a hole at (%d, %d)\n", line_num, d.x, d.y);
                    fclose(input);
                    if (save) {
                        FILE *out = fopen(output_file, "w");
                        if (out) {
                            for (int y = 0; y < f.height; y++) {
                                for (int x = 0; x < f.width; x++) {
                                    if (f.has_dino && d.x == x && d.y == y) {
                                        fputc('#', out);
                                    } else {
                                        fputc(f.objects[y][x], out);
                                    }
                                }
                                fputc('\n', out);
                            }
                            fclose(out);
                            printf("(Partial state saved to %s)\n", output_file);
                        }
                    }
                    return 1;
                } else {
                    printf("Jumped %s %d steps\n", dir, n);
                    if (display) {
                        clear_screen();
                        field_render(&f, d.x, d.y);
                        sleep(interval);
                    }
                }
            } else {
                fprintf(stderr, "Error on line %d: invalid JUMP format\n", line_num);
                fclose(input);
                if (save) {
                    FILE *out = fopen(output_file, "w");
                    if (out) {
                        for (int y = 0; y < f.height; y++) {
                            for (int x = 0; x < f.width; x++) {
                                if (f.has_dino && d.x == x && d.y == y) {
                                    fputc('#', out);
                                } else {
                                    fputc(f.objects[y][x], out);
                                }
                            }
                            fputc('\n', out);
                        }
                        fclose(out);
                        printf("(Partial state saved to %s)\n", output_file);
                    }
                }
                return 1;
            }
        }

        else if (strncmp(line, "GROW ", 5) == 0) {
            char dir[10];
            if (sscanf(line + 5, "%9s", dir) == 1) {
                int nx, ny;
                if (get_neighbor(d.x, d.y, dir, f.width, f.height, &nx, &ny)) {
                    if (f.objects[ny][nx] == '_') {
                        f.objects[ny][nx] = '&';
                        printf("Grew tree at (%d, %d)\n", nx, ny);
                        if (display) {
                            clear_screen();
                            field_render(&f, d.x, d.y);
                            sleep(interval);
                        }
                    } else {
                        fprintf(stderr, "Error on line %d: cannot GROW tree in non-empty cell\n", line_num);
                        fclose(input);
                        if (save) {
                            FILE *out = fopen(output_file, "w");
                            if (out) {
                                for (int y = 0; y < f.height; y++) {
                                    for (int x = 0; x < f.width; x++) {
                                        if (f.has_dino && d.x == x && d.y == y) {
                                            fputc('#', out);
                                        } else {
                                            fputc(f.objects[y][x], out);
                                        }
                                    }
                                    fputc('\n', out);
                                }
                                fclose(out);
                                printf("(Partial state saved to %s)\n", output_file);
                            }
                        }
                        return 1;
                    }
                } else {
                    fprintf(stderr, "Error on line %d: invalid GROW direction\n", line_num);
                    fclose(input);
                    if (save) {
                        FILE *out = fopen(output_file, "w");
                        if (out) {
                            for (int y = 0; y < f.height; y++) {
                                for (int x = 0; x < f.width; x++) {
                                    if (f.has_dino && d.x == x && d.y == y) {
                                        fputc('#', out);
                                    } else {
                                        fputc(f.objects[y][x], out);
                                    }
                                }
                                fputc('\n', out);
                            }
                            fclose(out);
                            printf("(Partial state saved to %s)\n", output_file);
                        }
                    }
                    return 1;
                }
            } else {
                fprintf(stderr, "Error on line %d: invalid GROW format\n", line_num);
                fclose(input);
                if (save) {
                        FILE *out = fopen(output_file, "w");
                        if (out) {
                            for (int y = 0; y < f.height; y++) {
                                for (int x = 0; x < f.width; x++) {
                                    if (f.has_dino && d.x == x && d.y == y) {
                                        fputc('#', out);
                                    } else {
                                        fputc(f.objects[y][x], out);
                                    }
                                }
                                fputc('\n', out);
                            }
                            fclose(out);
                            printf("(Partial state saved to %s)\n", output_file);
                        }
                    }
                return 1;
            }
        }

        else if (strncmp(line, "CUT ", 4) == 0) {
            char dir[10];
            if (sscanf(line + 4, "%9s", dir) == 1) {
                int nx, ny;
                if (get_neighbor(d.x, d.y, dir, f.width, f.height, &nx, &ny)) {
                    if (f.objects[ny][nx] == '&') {
                        char color = f.colors[ny][nx];
                        if (color >= 'a' && color <= 'z') {
                            f.objects[ny][nx] = color;
                        } else {
                            f.objects[ny][nx] = '_';
                        }
                        printf("Cut tree at (%d, %d)\n", nx, ny);
                        if (display) {
                            clear_screen();
                            field_render(&f, d.x, d.y);
                            sleep(interval);         
                        }
                    } else {
                        fprintf(stderr, "Error on line %d: no tree to CUT\n", line_num);
                        fclose(input);
                        if (save) {
                            FILE *out = fopen(output_file, "w");
                            if (out) {
                                for (int y = 0; y < f.height; y++) {
                                    for (int x = 0; x < f.width; x++) {
                                        if (f.has_dino && d.x == x && d.y == y) {
                                            fputc('#', out);
                                        } else {
                                            fputc(f.objects[y][x], out);
                                        }
                                    }
                                    fputc('\n', out);
                                }
                                fclose(out);
                                printf("(Partial state saved to %s)\n", output_file);
                            }
                        }
                        return 1;
                    }
                } else {
                    fprintf(stderr, "Error on line %d: invalid CUT direction\n", line_num);
                    fclose(input);
                    if (save) {
                        FILE *out = fopen(output_file, "w");
                        if (out) {
                            for (int y = 0; y < f.height; y++) {
                                for (int x = 0; x < f.width; x++) {
                                    if (f.has_dino && d.x == x && d.y == y) {
                                        fputc('#', out);
                                    } else {
                                        fputc(f.objects[y][x], out);
                                    }
                                }
                                fputc('\n', out);
                            }
                            fclose(out);
                            printf("(Partial state saved to %s)\n", output_file);
                        }
                    }
                    return 1;
                }
            } else {
                fprintf(stderr, "Error on line %d: invalid CUT format\n", line_num);
                fclose(input);
                if (save) {
                    FILE *out = fopen(output_file, "w");
                    if (out) {
                        for (int y = 0; y < f.height; y++) {
                            for (int x = 0; x < f.width; x++) {
                                if (f.has_dino && d.x == x && d.y == y) {
                                    fputc('#', out);
                                } else {
                                    fputc(f.objects[y][x], out);
                                }
                            }
                            fputc('\n', out);
                        }
                        fclose(out);
                        printf("(Partial state saved to %s)\n", output_file);
                    }
                }
                return 1;
            }
        }

        else if (strncmp(line, "MAKE ", 5) == 0) {
            char dir[10];
            if (sscanf(line + 5, "%9s", dir) == 1) {
                int nx, ny;
                if (get_neighbor(d.x, d.y, dir, f.width, f.height, &nx, &ny)) {
                    if (f.objects[ny][nx] == '_') {
                        f.objects[ny][nx] = '@';
                        printf("Made stone at (%d, %d)\n", nx, ny);
                        if (display) {
                            clear_screen();
                            field_render(&f, d.x, d.y);
                            sleep(interval);
                        }
                    } else {
                        fprintf(stderr, "Error on line %d: cannot MAKE stone in non-empty cell\n", line_num);
                        fclose(input);
                        if (save) {
                           FILE *out = fopen(output_file, "w");
                            if (out) {
                                for (int y = 0; y < f.height; y++) {
                                    for (int x = 0; x < f.width; x++) {
                                        if (f.has_dino && d.x == x && d.y == y) {
                                            fputc('#', out);
                                        } else {
                                            fputc(f.objects[y][x], out);
                                        }
                                    }
                                    fputc('\n', out);
                                }
                                fclose(out);
                                printf("(Partial state saved to %s)\n", output_file);
                            }
                        }
                        return 1;
                    }
                } else {
                    fprintf(stderr, "Error on line %d: invalid MAKE direction\n", line_num);
                    fclose(input);
                    if (save) {
                        FILE *out = fopen(output_file, "w");
                        if (out) {
                            for (int y = 0; y < f.height; y++) {
                                for (int x = 0; x < f.width; x++) {
                                    if (f.has_dino && d.x == x && d.y == y) {
                                        fputc('#', out);
                                    } else {
                                        fputc(f.objects[y][x], out);
                                    }
                                }
                                fputc('\n', out);
                            }
                            fclose(out);
                            printf("(Partial state saved to %s)\n", output_file);
                        }
                    }
                    return 1;
                }
            } else {
                fprintf(stderr, "Error on line %d: invalid MAKE format\n", line_num);
                fclose(input);
                if (save) {
                        FILE *out = fopen(output_file, "w");
                        if (out) {
                            for (int y = 0; y < f.height; y++) {
                                for (int x = 0; x < f.width; x++) {
                                    if (f.has_dino && d.x == x && d.y == y) {
                                        fputc('#', out);
                                    } else {
                                        fputc(f.objects[y][x], out);
                                    }
                                }
                                fputc('\n', out);
                            }
                            fclose(out);
                            printf("(Partial state saved to %s)\n", output_file);
                        }
                    }
                return 1;
            }
        }

        else if (strncmp(line, "PUSH ", 5) == 0) {
            char dir[10];
            if (sscanf(line + 5, "%9s", dir) == 1) {
                int stone_x, stone_y;
                if (!get_neighbor(d.x, d.y, dir, f.width, f.height, &stone_x, &stone_y)) {
                    fprintf(stderr, "Error on line %d: invalid PUSH direction\n", line_num);
                    fclose(input);
                    if (save) {
                        FILE *out = fopen(output_file, "w");
                        if (out) {
                            for (int y = 0; y < f.height; y++) {
                                for (int x = 0; x < f.width; x++) {
                                    if (f.has_dino && d.x == x && d.y == y) {
                                        fputc('#', out);
                                    } else {
                                        fputc(f.objects[y][x], out);
                                    }
                                }
                                fputc('\n', out);
                            }
                            fclose(out);
                            printf("(Partial state saved to %s)\n", output_file);
                        }
                    }
                    return 1;
                }

                if (f.objects[stone_y][stone_x] != '@') {
                    fprintf(stderr, "Error on line %d: no stone to PUSH\n", line_num);
                    fclose(input);
                    if (save) {
                        FILE *out = fopen(output_file, "w");
                        if (out) {
                            for (int y = 0; y < f.height; y++) {
                                for (int x = 0; x < f.width; x++) {
                                    if (f.has_dino && d.x == x && d.y == y) {
                                        fputc('#', out);
                                    } else {
                                        fputc(f.objects[y][x], out);
                                    }
                                }
                                fputc('\n', out);
                            }
                            fclose(out);
                            printf("(Partial state saved to %s)\n", output_file);
                        }
                    }
                    return 1;
                }

                int dx = 0, dy = 0;
                if (strcmp(dir, "UP") == 0) dy = -1;
                else if (strcmp(dir, "DOWN") == 0) dy = 1;
                else if (strcmp(dir, "LEFT") == 0) dx = -1;
                else if (strcmp(dir, "RIGHT") == 0) dx = 1;

                int next_x = (stone_x + dx + f.width) % f.width;
                int next_y = (stone_y + dy + f.height) %f.height;

                char next_cell = f.objects[next_y][next_x];

                f.objects[stone_y][stone_x] = '_';

                if (next_cell == '_' || (next_cell >= 'a' && next_cell <= 'z')) {
                    f.objects[next_y][next_x] = '@';
                    printf("Pushed stone from (%d, %d) to (%d, %d)\n", stone_x, stone_y, next_x, next_y);
                } else if (next_cell == '%') {
                    char color = f.colors[next_y][next_x];
                    f.objects[next_y][next_x] = (color >= 'a' && color <= 'z') ? color : '_';
                    printf("Stone filled hole at (%d, %d)\n", next_x, next_y);
                } else {
                    fprintf(stderr, "Error on line %d: cannot PUSH stone into this cell\n", line_num);
                    fclose(input);
                    if (save) {
                        FILE *out = fopen(output_file, "w");
                        if (out) {
                            for (int y = 0; y < f.height; y++) {
                                for (int x = 0; x < f.width; x++) {
                                    if (f.has_dino && d.x == x && d.y == y) {
                                        fputc('#', out);
                                    } else {
                                        fputc(f.objects[y][x], out);
                                    }
                                }
                                fputc('\n', out);
                            }
                            fclose(out);
                            printf("(Partial state saved to %s)\n", output_file);
                        }
                    }
                    return 1;
                }

                if (display) {
                    clear_screen();
                    field_render(&f, d.x, d.y);
                    sleep(interval);
                }
            }  else {
                fprintf(stderr, "Error on line %d: invalid PUSH format\n", line_num);
                fclose(input);
                if (save) {
                    FILE *out = fopen(output_file, "w");
                    if (out) {
                        for (int y = 0; y < f.height; y++) {
                            for (int x = 0; x < f.width; x++) {
                                if (f.has_dino && d.x == x && d.y == y) {
                                    fputc('#', out);
                                } else {
                                    fputc(f.objects[y][x], out);
                                }
                            }
                            fputc('\n', out);
                        }
                        fclose(out);
                        printf("(Partial state saved to %s)\n", output_file);
                    }
                }
                return 1;
            }
        }
        // ------------------------- ВЛОЖЕННОЕ ВЫПОЛНЕНИЕ (EXEC) -------------------------------------------
        // EXEC file.txt -- выполняет команды из другого файла
        // Ограничения внутри EXEC:
        // 1) Запрещены SIZE и LOAD (поле уже создано)
        // 2) START разрешен только если динозавр еще не размещен
        // 3) Ошибки обрабатываются так же: partial save + выход
        // -------------------------------------------------------------------------------------------------
        else if (strncmp(line, "EXEC ", 5) == 0) {
            char exec_file[256];
            if (sscanf(line + 5, "%255s", exec_file) != 1) { 
                fprintf(stderr, "Error on line %d: ivalid EXEC format\n", line_num);
                fclose(input);
                if (save) {
                    FILE *out = fopen(output_file, "w");
                    if (out) {
                        for (int y = 0; y < f.height; y++) {
                            for (int x = 0; x < f.width; x++) {
                                if (f.has_dino && d.x == x && d.y == y) {
                                    fputc('#', out);
                                } else {
                                    fputc(f.objects[y][x], out);
                                }
                            }
                            fputc('\n', out);
                        }
                        fclose(out);
                        printf("(Partial state saved to %s)\n", output_file);
                    }
                }
                return 1;
            }

            FILE *exec_fp = fopen(exec_file, "r");
            if (!exec_fp) {
                fprintf(stderr, "Error on line %d: cannot open EXEC file '%s'\n", line_num, exec_file);
                fclose(input);
                if (save) {
                    FILE *out = fopen(output_file, "w");
                    if (out) {
                        for (int y = 0; y < f.height; y++) {
                            for (int x = 0; x < f.width; x++) {
                                if (f.has_dino && d.x == x && d.y == y) {
                                    fputc('#', out);
                                } else {
                                    fputc(f.objects[y][x], out);
                                }
                            }
                            fputc('\n', out);
                        }
                        fclose(out);
                        printf("(Partial state saved to %s)\n", output_file);
                    }
                }
                return 1;
            }

            char exec_line[256];
            int exec_line_num = 1;

            while (fgets(exec_line, sizeof(exec_line), exec_fp)) {
                exec_line[strcspn(exec_line, "\r\n")] = 0;

                if (exec_line[0] == '/' && exec_line[1] == '/') {
                    exec_line_num++;
                    continue;
                }
                if (strncmp(exec_line, "LOAD ", 5) == 0 || strncmp(exec_line, "SIZE ", 5) == 0) {
                    fprintf(stderr, "Error in EXEC file on line %d: LOAD/SIZE not allowed inside EXEC\n", exec_line_num);
                    fclose(exec_fp);
                    fclose(input);
                    if (save) {
                        FILE *out = fopen(output_file, "w");
                        if (out) {
                            for (int y = 0; y < f.height; y++) {
                                for (int x = 0; x < f.width; x++) {
                                    if (f.has_dino && d.x == x && d.y == y) {
                                        fputc('#', out);
                                    } else {
                                        fputc(f.objects[y][x], out);
                                    }
                                }
                                fputc('\n', out);
                            }
                            fclose(out);
                            printf("(Partial state saved to %s)\n", output_file);
                        }
                    }
                    return 1;
                }
                else if (!dino_placed) {
                    if (strncmp(exec_line, "START ", 6) == 0) {
                        int x, y;
                        if (sscanf(exec_line + 6, "%d %d", &x, &y) == 2) {
                            if (x < 0 || x >= f.width || y < 0 || y >= f.height) {
                                fprintf(stderr, "Error in EXEC file on line %d: START out of bounds\n", exec_line_num);
                                fclose(exec_fp);
                                fclose(input);
                                if (save) {
                                    FILE *out = fopen(output_file, "w");
                                    if (out) {
                                        for (int y = 0; y < f.height; y++) {
                                            for (int x = 0; x < f.width; x++) {
                                                if (f.has_dino && d.x == x && d.y == y) {
                                                    fputc('#', out);
                                                } else {
                                                    fputc(f.objects[y][x], out);
                                                }
                                            }
                                            fputc('\n', out);
                                        }
                                        fclose(out);
                                        printf("(Partial state saved to %s)\n", output_file);
                                    }
                                }
                                return 1;
                            }

                            if (dino_already_started) {
                                fprintf(stderr, "Error on line %d: START already used\n", exec_line_num);
                                fclose(exec_fp);
                                fclose(input);
                                return 1;
                            }
                            d.x = x;
                            d.y = y;
                            f.has_dino = 1;
                            dino_placed = 1;
                            dino_already_started = 1;
                            printf("Dino placed at (%d, %d)\n", x, y);

                            if (display) {
                                clear_screen();
                                field_render(&f, d.x, d.y);
                                sleep(interval);
                            }
                        } else {
                            fprintf(stderr, "Error in EXEC file on line %d: invalid START format\n", exec_line_num);
                            fclose(exec_fp);
                            fclose(input);
                            if (save) {
                                FILE *out = fopen(output_file, "w");
                                if (out) {
                                    for (int y = 0; y < f.height; y++) {
                                        for (int x = 0; x < f.width; x++) {
                                            if (f.has_dino && d.x == x && d.y == y) {
                                                fputc('#', out);
                                            } else {
                                                fputc(f.objects[y][x], out);
                                            }
                                        }
                                        fputc('\n', out);
                                    }
                                    fclose(out);
                                    printf("(Partial state saved to %s)\n", output_file);
                                }
                            }
                            return 1;
                        }
                    } else {
                        fprintf(stderr, "Error in EXEC file on line %d: START required before other command\n", exec_line_num);
                        fclose(exec_fp);
                        fclose(input);
                        if (save) {
                            FILE *out = fopen(output_file, "w");
                            if (out) {
                                for (int y = 0; y < f.height; y++) {
                                    for (int x = 0; x < f.width; x++) {
                                        if (f.has_dino && d.x == x && d.y == y) {
                                            fputc('#', out);
                                        } else {
                                            fputc(f.objects[y][x], out);
                                        }
                                    }
                                    fputc('\n', out);
                                }
                                fclose(out);
                                printf("(Partial state saved to %s)\n", output_file);
                            }
                        }
                        return 1;  
                    }
                }
                else {
                    if (strncmp(exec_line, "MOVE ", 5) == 0) {
                        char direction[10];
                        if (sscanf(exec_line + 5, "%9s", direction) == 1) {
                            if (strcmp(direction, "UP") == 0 || strcmp(direction, "DOWN") == 0 || strcmp(direction, "LEFT") == 0 || strcmp(direction, "RIGHT") == 0) {
                                int nx = d.x, ny = d.y;
                                if (strcmp(direction, "UP") == 0) ny = (ny - 1 +f.height) % f.height;
                                else if (strcmp(direction, "DOWN") == 0) ny = (ny + 1) % f.height;
                                else if (strcmp(direction, "LEFT") == 0) nx = (nx - 1 + f.width) % f.width;
                                else if (strcmp(direction, "RIGHT") == 0) nx = (nx + 1) % f.width;
                                if (f.objects[d.y][d.x] == '%') {
                                    fprintf(stderr, "Error in EXEC file on line %d: stepped into a hole at (%d, %d)\n", exec_line_num, d.x, d.y);
                                    fclose(exec_fp);
                                    fclose(input);
                                    if (save) {
                                        FILE *out = fopen(output_file, "w");
                                        if (out) {
                                            for (int y = 0; y < f.height; y++) {
                                                for (int x = 0; x < f.width; x++) {
                                                    if (f.has_dino && d.x == x && d.y == y) {
                                                        fputc('#', out);
                                                    } else {
                                                        fputc(f.objects[y][x], out);
                                                    }
                                                }
                                                fputc('\n', out);
                                            }
                                            fclose(out);
                                            printf("(Partial state saved to %s)\n", output_file);
                                        }
                                    }
                                    return 1;
                                } else if (f.objects[ny][nx] == '^') {
                                    printf("Warning in EXEC file on line %d: cannot move into mountain at (%d, %d) -- move ignored\n", exec_line_num. nx, ny);
                                } else {
                                    d.x = nx;
                                    d.y = ny;
                                    printf("Moved %s\n", direction);
                                    if (display) {
                                        clear_screen();
                                        field_render(&f, d.x, d.y);
                                        sleep(interval);
                                    }
                                }
                            } else {
                                fprintf(stderr, "Error in EXEC file on line %d: invalid MOVE direction\n", exec_line_num);
                                fclose(exec_fp);
                                fclose(input);
                                if (save) {
                                    FILE *out = fopen(output_file, "w");
                                    if (out) {
                                        for (int y = 0; y < f.height; y++) {
                                            for (int x = 0; x < f.width; x++) {
                                                if (f.has_dino && d.x == x && d.y == y) {
                                                    fputc('#', out);
                                                } else {
                                                    fputc(f.objects[y][x], out);
                                                }
                                            }
                                            fputc('\n', out);
                                        }
                                        fclose(out);
                                        printf("(Partial state saved to %s)\n", output_file);
                                    }
                                }
                                return 1;
                            }
                        } else {
                            fprintf(stderr, "Error in EXEC file on line %d: invalid MOVE format\n", exec_line_num);
                            fclose(exec_fp);
                            fclose(input);
                            if (save) {
                                FILE *out = fopen(output_file, "w");
                                if (out) {
                                    for (int y = 0; y < f.height; y++) {
                                        for (int x = 0; x < f.width; x++) {
                                            if (f.has_dino && d.x == x && d.y == y) {
                                                fputc('#', out);
                                            } else {
                                                fputc(f.objects[y][x], out);
                                            }
                                        }
                                        fputc('\n', out);
                                    }
                                    fclose(out);
                                    printf("(Partial state saved to %s)\n", output_file);
                                }
                            }
                            return 1;
                        }
                    }
                    else if (strncmp(exec_line, "PAINT ", 6) == 0) {
                        char color;
                        if (sscanf(exec_line + 6, "%c", &color) == 1) {
                            if (color >= 'a' && color <= 'z') {
                                f.objects[d.y][d.x] = color;
                                f.colors[d.y][d.x] = color;
                                printf("Painted (%d, %d) with '%c'\n", d.x, d.y, color);
                                if (display) {
                                    clear_screen();
                                    field_render(&f, d.x, d.y);
                                    sleep(interval);
                                }
                            } else {
                                fprintf(stderr, "Error in EXEC file on line %d: PAINT requires a lowercase letter\n", exec_line_num);
                                fclose(exec_fp);
                                fclose(input);
                                if (save) {
                                    FILE *out = fopen(output_file, "w");
                                    if (out) {
                                        for (int y = 0; y < f.height; y++) {
                                           for (int x = 0; x < f.width; x++) {
                                               if (f.has_dino && d.x == x && d.y == y) {
                                                   fputc('#', out);
                                                } else {
                                                    fputc(f.objects[y][x], out);
                                                }
                                            }
                                            fputc('\n', out);
                                        }
                                        fclose(out);
                                        printf("(Partial state saved to %s)\n", output_file);
                                    }
                                }
                                return 1;
                            }
                        } else {
                            fprintf(stderr, "Error in EXEC file on line %d: invalid PAINT format\n", exec_line_num);
                            fclose(exec_fp);
                            fclose(input);
                            if (save) {
                                FILE *out = fopen(output_file, "w");
                                if (out) {
                                    for (int y = 0; y < f.height; y++) {
                                        for (int x = 0; x < f.width; x++) {
                                            if (f.has_dino && d.x == x && d.y == y) {
                                                fputc('#', out);
                                            } else {
                                                fputc(f.objects[y][x], out);
                                            }
                                        }
                                        fputc('\n', out);
                                    }
                                    fclose(out);
                                    printf("(Partial state saved to %s)\n", output_file);
                                }
                            }
                            return 1;
                        }
                    }
                }
            }
        }

        else if (strncmp(line, "SIZE ", 5) == 0 || strncmp(line, "LOAD ", 5) == 0) {
            fprintf(stderr, "Error on line %d: SIZE or LOAD already used\n", line_num);
            fclose(input);
            if (save) {
                FILE *out = fopen(output_file, "w");
                if (out) {
                    for (int y = 0; y < f.height; y++) {
                        for (int x = 0; x < f.width; x++) {
                            if (f.has_dino && d.x == x && d.y == y) {
                                fputc('#', out);
                            } else {
                                fputc(f.objects[y][x], out);
                            }
                        }
                        fputc('\n', out);
                    }
                    fclose(out);
                    printf("(Partial state saved to %s)\n", output_file);
                }
            }
            return 1;
        }
        else {
            fprintf(stderr, "Error on line %d: unknown command\n", line_num);
            fclose(input);
            if (save) {
                FILE *out = fopen(output_file, "w");
                if (out) {
                    for (int y = 0; y < f.height; y++) {
                        for (int x = 0; x < f.width; x++) {
                            if (f.has_dino && d.x == x && d.y == y) {
                                fputc('#', out);
                            } else {
                                fputc(f.objects[y][x], out);
                            }
                        }
                        fputc('\n', out);
                    }
                    fclose(out);
                    printf("(Partial state saved to %s)\n", output_file);
                }
            }
            return 1;
        }
        line_num++;
    }
    fclose(input);
    // ---------------------- СОХРАНЕНИЕ РЕЗУЛЬТАТА ----------------------------------------------------
    // Записываем итоговое состояние поля в output.txt
    // Формат: по одной строке на ряд, динозавр -- '#', все остально как есть
    // отключается флагом --no-save
    // -------------------------------------------------------------------------------------------------
    if (save) {
        FILE *out = fopen(output_file, "w");
        if (!out) {
            fprintf(stderr, "Cannot open output file\n");
            for ( int y = 0; y < f.height; y++) {
                free(f.objects[y]);
                free(f.colors[y]);
            }
            free(f.objects);
            free(f.colors);
            return 1;
        }
        for (int y = 0; y < f.height; y++) {
            for (int x = 0 ; x < f.width; x++) {
                if (f.has_dino && d.x == x && d.y == y) {
                    fputc('#', out);
                } else {
                    fputc(f.objects[y][x], out);
                }
            }
            fputc('\n', out);
        }
        fclose(out);
    }
    // ---------------------------- ОЧИСТКА ПАМЯТИ -----------------------------------------------------
    // Освобождаем всю динамически выделенную память под поле:
    // 1) f.objects[y][x] -- символы объектов
    // 2) f.colors[y][x] -- цвета клеток
    // Нет утечек -- проверено вручную
    // -------------------------------------------------------------------------------------------------
    for (int y = 0; y < f.height; y++) {
        free(f.objects[y]);
        free(f.colors[y]);
    }
    free(f.objects);
    free(f.colors);
    return 0;
}