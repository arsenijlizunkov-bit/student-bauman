#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//#include <windows.h> // Для настройки кодировки UTF-8

// ==========================================
// ФУНКЦИЯ ЗАПИСИ СЛОВ В ФАЙЛ
// ==========================================
void wwod(char *path, char *regim)
{
    FILE *f;
    char buf[81]; // Буфер для слова (до 80 символов + '\0')

    f = fopen(path, regim); // regim = "w" (запись)
    if (f == NULL)
    {
        printf("Ошибка открытия файла!\n");
        return;
    }

    printf("\nВведите слова по одному в строке (пустая строка - конец ввода):\n");
    while (1)
    {
        printf("-> ");
        // Безопасное чтение
        if (fgets(buf, sizeof(buf), stdin) == NULL) break;

        // Убираем символ Enter ('\n'), который захватывает fgets
        size_t len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\n') buf[len - 1] = '\0';

        // Если строка пустая - выходим из цикла
        if (strlen(buf) == 0) break;

        // Записываем слово в файл, добавляя '\n' в конец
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

    f = fopen(path, regim); // regim = "r" (чтение)
    if (f == NULL)
    {
        printf("Файл не найден или пуст.\n");
        return;
    }

    printf("\nСодержимое файла %s:\n", path);
    while (fgets(buf, sizeof(buf), f) != NULL)
    {
        printf("%s", buf); // Выводим строку (Enter уже есть в файле)
    }
    fclose(f);
}

// ==========================================
// ФУНКЦИЯ ПОДСЧЁТА БУКВ И ГЛАСНЫХ В СЛОВЕ
// ==========================================
void podschet(char *slovo, int *vsego, int *glasn)
{
    // Список гласных (латиница и кириллица в UTF-8)
    const char *glasnye = "AEIOUYaeiouyАЕЁИОУЫЭЮЯаеёиоуыэюя";
    int i = 0;
    *vsego = 0;
    *glasn = 0;

    while (slovo[i] != '\0')
    {
        unsigned char c = (unsigned char)slovo[i];

        // Игнорируем пробелы и символы переноса строки
        if (c == ' ' || c == '\r' || c == '\n')
        {
            i++;
            continue;
        }

        // Если символ занимает 2 байта (кириллица в UTF-8)
        if ((c & 0xE0) == 0xC0 && slovo[i + 1] != '\0')
        {
            char simvol[3] = { slovo[i], slovo[i + 1], '\0' };
            (*vsego)++;
            if (strstr(glasnye, simvol) != NULL)
            {
                (*glasn)++;
            }
            i += 2;
        }
        else
        {
            // Однобайтовый символ (латиница, цифры, знаки)
            char simvol[2] = { slovo[i], '\0' };
            (*vsego)++;
            if (strstr(glasnye, simvol) != NULL)
            {
                (*glasn)++;
            }
            i++;
        }
    }
}

// ==========================================
// ГЛАВНАЯ ФУНКЦИЯ ОБРАБОТКИ ФАЙЛА
// ==========================================
void obrabotka(char *path, char *res_path)
{
    FILE *f, *fr; // f - исходный файл, fr - новый результирующий файл
    char buf[81];
    int vsego, glasn, kol_podh = 0;
    double dolya;

    // 1. ОТКРЫВАЕМ ИСХОДНЫЙ И РЕЗУЛЬТИРУЮЩИЙ ФАЙЛЫ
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

    // 2. ЧИТАЕМ СЛОВА ИЗ ИСХОДНОГО ФАЙЛА И СЧИТАЕМ ДОЛЮ ГЛАСНЫХ
    while (fgets(buf, sizeof(buf), f) != NULL)
    {
        // Убираем символ переноса строки
        size_t len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\n') buf[len - 1] = '\0';
        if (strlen(buf) == 0) continue;

        // Считаем общее количество символов и гласных
        podschet(buf, &vsego, &glasn);

        if (vsego > 0)
        {
            dolya = ((double)glasn / vsego) * 100.0;
            printf("Слово: %-15s | Гласных: %d/%d (%.1f%%)\n", buf, glasn, vsego, dolya);

            // 3. ЕСЛИ ДОЛЯ ГЛАСНЫХ БОЛЕЕ 40%, ЗАПИСЫВАЕМ В НОВЫЙ ФАЙЛ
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
    //SetConsoleOutputCP(CP_UTF8);
    //SetConsoleCP(CP_UTF8);

    char ch;
    char path[80] = "test.txt";    // Имя исходного файла по умолчанию
    char res_path[80] = "res.txt"; // Имя нового результирующего файла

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

        // Считываем символ и очищаем буфер от Enter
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
