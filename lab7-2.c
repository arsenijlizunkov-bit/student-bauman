#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// ==========================================
// ФУНКЦИЯ ЗАПИСИ СЛОВ В ФАЙЛ
// ==========================================
void wwod(char *path, char *regim)
{
    FILE *f;
    char buf[81]; // Буфер для слова (до 80 символов + '\0')

    f = fopen(path, regim);
    if (f == NULL)
    {
        printf("Ошибка открытия файла!\n");
        return;
    }

    printf("\nВведите слова на латинице по одному в строке (пустая строка - конец ввода):\n");
    while (1)
    {
        printf("-> ");
        if (fgets(buf, sizeof(buf), stdin) == NULL) break;

        // Убираем символ переноса строки ('\n')
        size_t len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\n') buf[len - 1] = '\0';

        if (strlen(buf) == 0) break;

        fprintf(f, "%s\n", buf);
    }
    fclose(f);
}

// ==========================================
// ФУНКЦИЯ ВЫВОДА СОДЕРЖИМОГО ФАЙЛА
// ==========================================
void wiwod(char *path, char *regim)
{
    FILE *f;
    char buf[81];

    f = fopen(path, regim);
    if (f == NULL)
    {
        printf("Файл не найден или пуст.\n");
        return;
    }

    printf("\nСодержимое файла %s:\n", path);
    while (fgets(buf, sizeof(buf), f) != NULL)
    {
        printf("%s", buf);
    }
    fclose(f);
}

// ==========================================
// ФУНКЦИЯ ПОДСЧЁТА БУКВ И ГЛАСНЫХ (ТОЛЬКО ЛАТИНИЦА)
// ==========================================
void podschet(char *slovo, int *vsego, int *glasn)
{
    const char *glasnye = "AEIOUYaeiouy";
    *vsego = 0;
    *glasn = 0;

    for (int i = 0; slovo[i] != '\0'; i++)
    {
        unsigned char c = (unsigned char)slovo[i];

        // Считаем только латинские буквы, игнорируя пробелы, цифры и знаки
        if (isalpha(c))
        {
            (*vsego)++;
            if (strchr(glasnye, c) != NULL)
            {
                (*glasn)++;
            }
        }
    }
}

// ==========================================
// ГЛАВНАЯ ФУНКЦИЯ ОБРАБОТКИ ФАЙЛА
// ==========================================
void obrabotka(char *path, char *res_path)
{
    FILE *f, *fr;
    char buf[81];
    int vsego, glasn, kol_podh = 0;
    double dolya;

    f = fopen(path, "r");
    if (f == NULL)
    {
        printf("Исходный файл не найден!\n");
        return;
    }

    fr = fopen(res_path, "w");
    if (fr == NULL)
    {
        printf("Ошибка создания нового файла!\n");
        fclose(f);
        return;
    }

    printf("\nРезультаты анализа слов:\n");

    while (fgets(buf, sizeof(buf), f) != NULL)
    {
        size_t len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\n') buf[len - 1] = '\0';
        if (strlen(buf) == 0) continue;

        podschet(buf, &vsego, &glasn);

        if (vsego > 0)
        {
            dolya = ((double)glasn / vsego) * 100.0;
            printf("Слово: %-15s | Гласных: %d/%d (%.1f%%)\n", buf, glasn, vsego, dolya);

            if (dolya > 40.0)
            {
                fprintf(fr, "%s - %.1f%%\n", buf, dolya);
                kol_podh++;
            }
        }
    }

    fclose(f);
    fclose(fr);

    printf("\nОбработка завершена! В файл %s записано слов: %d\n", res_path, kol_podh);
}

// ==========================================
// ГЛАВНАЯ ФУНКЦИЯ (МЕНЮ)
// ==========================================
int main(void)
{
    char ch;
    char path[80] = "test.txt";
    char res_path[80] = "res.txt";

    do
    {
        printf("\n=== МЕНЮ ===\n");
        printf("0. Задать имя исходного файла (сейчас: %s)\n", path);
        printf("1. Ввод слов в исходный файл\n");
        printf("2. Вывод исходного файла\n");
        printf("3. Сформировать новый файл (доля гласных > 40%%)\n");
        printf("4. Вывод нового файла (%s)\n", res_path);
        printf("5. Выход\n");
        printf("Выбор: ");

        scanf(" %c", &ch);
        while (getchar() != '\n');

        switch (ch)
        {
            case '0':
                printf("Введите имя файла: ");
                scanf("%79s", path);
                while (getchar() != '\n');
                break;
            case '1': wwod(path, "w"); break;
            case '2': wiwod(path, "r"); break;
            case '3': obrabotka(path, res_path); break;
            case '4': wiwod(res_path, "r"); break;
            case '5': printf("Выход...\n"); break;
            default: printf("Неверный выбор!\n");
        }
    } while (ch != '5');

    return 0;
}
