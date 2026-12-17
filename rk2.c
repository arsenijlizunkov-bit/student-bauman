#include <stdio.h>
#include <stdlib.h>

#include "vec2.h"

#define POLYGON_DAT "polygon.dat"

// ввод точки
void add_point(); // декларация функции
// удаление точек
void remove_points();
// показ точки
void show_points();

// меню
void menu() {
    int o = 0; // выбор пользователя
    do {
        fprintf(stdout, "Доступные действия\n"
                        "0 - выход\n"
                        "1 - добавить точку\n"
                        "2 - удалить все точки\n"
                        "3 - показать все точки\n"
                        "Ваш выбор: ");
        if (fscanf(stdin, "%d", &o) != 1) {
            fprintf(stderr, "Ошибка выбора действия!");
            exit(1);
        }
        switch (o) {
            case 1: add_point(); break;
            case 2: remove_points(); break;
            case 3: show_points(); break;
        }
    } while (o != 0);
}

// Реализация

void add_point() {
    FILE *out = fopen(POLYGON_DAT, "ab");
    if (out == NULL) {
        fprintf(stderr, "Ошибка открытия файла на дозапись!");
        exit(2);
    }
    fprintf(stdout, "Ввод координат точки:\n");
    vec2 v;
    fprintf(stdout, "  x: ");
    if (fscanf(stdin, "%lf", &v.x) != 1) {
        fprintf(stderr, "Ошибка ввода координаты x!");
        exit(3);
    }
    fprintf(stdout, "  y: ");
    if (fscanf(stdin, "%lf", &v.y) != 1) {
        fprintf(stderr, "Ошибка ввода координаты y!");
        exit(4);
    }
    if (fwrite(&v, sizeof(vec2), 1, out) != 1) {
        fprintf(stderr, "Ошибка записи точки в файл!");
        exit(5);
    }
    fclose(out); out = NULL;
}

void remove_points() {
    if (remove(POLYGON_DAT) != 0) {
        fprintf(stderr, "Ошибка удаления файла!");
        exit(6);
    }
}

void show_points() {
    FILE *in = fopen(POLYGON_DAT, "rb");
    if (in == NULL) {
        fprintf(stderr, "Ошибка открытия файла на чтение!");
        exit(7);
    }
    fprintf(stdout, "Координаты точек: ");
    vec2 v;
    while (fread(&v, sizeof(vec2), 1, in) == 1) {
        fprintf(stdout, "(%.2lf;%.2lf)", v.x, v.y);
    }
    fprintf(stdout, "\n");
    fclose(in); in = NULL;
}

int main() {
    menu();
    return 0;
}
