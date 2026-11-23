#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
//#include <windows.h>

#define nn 20  // Максимальное количество хоккеистов

// Исходная структура
struct hockey {
    char fam[30];     // Фамилия
    int nom;          // Игровой номер
    char amplua[30];  // Амплуа (вратарь, защитник, нападающий)
    int god;          // Год рождения
    float rost;       // Рост
    float ves;        // Вес
};

// Прототипы функций
void wwod(int *n, struct hockey a[]);
void wiwod(int n, struct hockey a[]);
int get_prioritet(char amplua[]);
void upor(int n, struct hockey a[]);
void poisk(int n, struct hockey a[]);

int main(void) {
    // Включаем UTF-8 для корректного отображения кириллицы
    // SetConsoleOutputCP(CP_UTF8);
    // SetConsoleCP(CP_UTF8);

    int n;
    struct hockey a[nn];

    wwod(&n, a);        // 1. Ввод данных
    // wiwod(n, a);     // Контрольный вывод

    upor(n, a);         // 2. Сортировка

    printf("\nУпорядоченные структуры:\n");
    wiwod(n, a);        // 3. Вывод после сортировки

    poisk(n, a);        // 4. Поиск рекордсменов

    // Ожидание Enter перед выходом
    printf("\nНажмите Enter для выхода...");
    while (getchar() != '\n'); // Очистка буфера после ввода
    getchar();                 // Ожидание Enter
    return 0;
}

// ФУНКЦИЯ ВВОДА
void wwod(int *n, struct hockey a[]) {
    printf("Введите количество хоккеистов: ");
    scanf("%d", n);

    // Очищаем буфер после ввода числа
    while (getchar() != '\n');

    printf("\nВведите данные в структуры\n");
    for (int i = 0; i < *n; i++) {
        printf("\n--- Хоккеист %d ---\n", i + 1);
        printf("Введите фамилию: ");
        scanf("%s", a[i].fam);

        printf("Введите номер: ");
        scanf("%d", &a[i].nom);

        printf("Введите амплуа (вратарь, защитник, нападающий): ");
        scanf("%s", a[i].amplua);

        printf("Введите год рождения: ");
        scanf("%d", &a[i].god);

        printf("Введите рост: ");
        scanf("%f", &a[i].rost);

        printf("Введите вес: ");
        scanf("%f", &a[i].ves);
    }
}

// ФУНКЦИЯ ВЫВОДА
void wiwod(int n, struct hockey a[]) {
    for (int i = 0; i < n; i++) {
        printf("Фамилия: %s\n", a[i].fam);
        printf("Номер: %d\n", a[i].nom);
        printf("Амплуа: %s\n", a[i].amplua);
        printf("Год рождения: %d\n", a[i].god);
        printf("Рост: %.2f\n", a[i].rost);
        printf("Вес: %.2f\n", a[i].ves);
        printf("----------------------------------\n");
    }
}

// ВСПОМОГАТЕЛЬНАЯ ФУНКЦИЯ ДЛЯ ОПРЕДЕЛЕНИЯ ПОРЯДКА АМПЛУА
int get_prioritet(char amplua[]) {
    if (strcmp(amplua, "вратарь") == 0 || strcmp(amplua, "Вратарь") == 0) {
        return 1;
    }
    if (strcmp(amplua, "защитник") == 0 || strcmp(amplua, "Защитник") == 0) {
        return 2;
    }
    if (strcmp(amplua, "нападающий") == 0 || strcmp(amplua, "Нападающий") == 0) {
        return 3;
    }
    return 4; // На случай опечатки при вводе
}

// ФУНКЦИЯ СОРТИРОВКИ (Пузырьком по амплуа и возрастанию номера)
void upor(int n, struct hockey a[]) {
    int k = 0;
    bool flag;
    struct hockey b; // Временная структура для обмена

    do {
        flag = false;
        k++;
        for (int i = 0; i < n - k; i++) {
            int p1 = get_prioritet(a[i].amplua);
            int p2 = get_prioritet(a[i + 1].amplua);

            // Меняем местами, если приоритет амплуа больше ИЛИ амплуа одинаковые, но номер больше
            if ((p1 > p2) || (p1 == p2 && a[i].nom > a[i + 1].nom)) {
                b = a[i];
                a[i] = a[i + 1];
                a[i + 1] = b;
                flag = true;
            }
        }
    } while (flag);
}

// ФУНКЦИЯ ПОИСКА РЕКОРДСМЕНОВ
void poisk(int n, struct hockey a[]) {
    if (n <= 0) return;

    // Изначально считаем первым хоккеиста с индексом 0
    struct hockey molodoy = a[0];   // Самый молодой (максимальный год рождения)
    struct hockey vozrast = a[0];   // Самый возрастной (минимальный год рождения)
    struct hockey tyazhely = a[0];  // Самый тяжелый (максимальный вес)
    struct hockey vysoky = a[0];    // Самый высокий (максимальный рост)

    for (int i = 1; i < n; i++) {
        if (a[i].god > molodoy.god) {
            molodoy = a[i];
        }
        if (a[i].god < vozrast.god) {
            vozrast = a[i];
        }
        if (a[i].ves > tyazhely.ves) {
            tyazhely = a[i];
        }
        if (a[i].rost > vysoky.rost) {
            vysoky = a[i];
        }
    }

    printf("\nРЕЗУЛЬТАТЫ ПОИСКА:\n");
    printf("Самый молодой: %s (год рождения: %d)\n", molodoy.fam, molodoy.god);
    printf("Самый возрастной: %s (год рождения: %d)\n", vozrast.fam, vozrast.god);
    printf("Самый тяжелый: %s (вес: %.2f)\n", tyazhely.fam, tyazhely.ves);
    printf("Самый высокий: %s (рост: %.2f)\n", vysoky.fam, vysoky.rost);
}
