/*
 * Лабораторная работа 20. Чтение из файла
 * Задание 1: среднее арифметическое целых чисел из temp.txt (файл лабы 19, зад.2)
 * Задание 2: файл с выборкой рациональных чисел (по одному в строке),
 *            12 преобразований на выбор, результат в новый файл
 * Задание 3, вариант 7: winter.txt -> удалить все пробелы, чтение через fgets
 */
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <locale.h>
#include <windows.h>

#define MAXN 1000   /* максимум чисел в выборке для задания 2 */

/* ================= ЗАДАНИЕ 1. Среднее арифметическое ================= */
void z1(void)
{
    FILE *in;
    int a;
    long sum = 0;
    int n = 0;

    in = fopen("temp.txt", "r");
    if (in == NULL)
    {
        printf("Файл temp.txt не найден - сначала выполните задание 2 лабы 19\n");
        return;
    }

    /* Шаги из методички: чтение -> накопление -> до конца файла */
    while (!feof(in))
    {
        if (fscanf(in, "%d", &a) != 1)   /* шаг 1: чтение числа */
            break;
        sum += a;                        /* шаг 2: сумма и счётчик */
        n++;
        fscanf(in, "%*[^\n]%*c");        /* пропускаем остаток строки (y) */
    }
    fclose(in);

    if (n == 0)
        printf("В файле нет чисел\n");
    else
        printf("Чисел: %d, сумма: %ld, среднее арифметическое: %.4f\n",
               n, sum, (double)sum / n);
}

/* ================= ЗАДАНИЕ 2. 12 преобразований ================= */

/* 1) заменить каждое второе число на 0 */
void t1(double v[], int n)
{
    int i;
    for (i = 1; i < n; i += 2)
        v[i] = 0.0;
}

/* 2) уменьшить все значения большие 100 в два раза */
void t2(double v[], int n)
{
    int i;
    for (i = 0; i < n; i++)
        if (v[i] > 100)
            v[i] /= 2.0;
}

/* 3) уменьшить все положительные числа в 4 раза */
void t3(double v[], int n)
{
    int i;
    for (i = 0; i < n; i++)
        if (v[i] > 0)
            v[i] /= 4.0;
}

/* 4) умножить на 0,3 и округлить до ближайшего целого */
void t4(double v[], int n)
{
    int i;
    for (i = 0; i < n; i++)
        v[i] = floor(v[i] * 0.3 + 0.5);   /* математическое округление */
}

/* 5) вместо каждого числа записать его разность с 1000 */
void t5(double v[], int n)
{
    int i;
    for (i = 0; i < n; i++)
        v[i] = v[i] - 1000;
}

/* 6) записать среднее арифметическое двух соседних чисел */
/* результат: n-1 чисел, каждое - среднее пары (v[i], v[i+1]) */
int t6(double v[], int n)
{
    int i;
    for (i = 0; i < n - 1; i++)
        v[i] = (v[i] + v[i + 1]) / 2.0;
    return n - 1;
}

/* 7) к каждому значению добавить его порядковый номер:
   в файл пишется строка "номер число" */
void t7(double v[], int n, FILE *out)
{
    int i;
    for (i = 0; i < n; i++)
        fprintf(out, "%d %g\n", i + 1, v[i]);
}

/* 8) каждое третье значение увеличить вдвое */
void t8(double v[], int n)
{
    int i;
    for (i = 2; i < n; i += 3)
        v[i] *= 2.0;
}

/* 9) каждое четвёртое уменьшить в два раза */
void t9(double v[], int n)
{
    int i;
    for (i = 3; i < n; i += 4)
        v[i] /= 2.0;
}

/* 10) умножить на 1,66 и округлить в большую сторону */
void t10(double v[], int n)
{
    int i;
    for (i = 0; i < n; i++)
        v[i] = ceil(v[i] * 1.66);
}

/* 11) все значения заменить их квадратами */
void t11(double v[], int n)
{
    int i;
    for (i = 0; i < n; i++)
        v[i] = v[i] * v[i];
}

/* 12) вместо числа - текст "положит" или "отриц" */
void t12(double v[], int n, FILE *out)
{
    int i;
    for (i = 0; i < n; i++)
        fprintf(out, "%s\n", v[i] >= 0 ? "положит" : "отриц");
}

/* Суффикс имени выходного файла для каждого преобразования */
const char *suffixes[13] = { "", "parity1", "gt100", "posdiv4", "mul03",
    "minus1000", "avg2", "plusnum", "third2", "fourth2",
    "mul166", "square", "sign" };

void z2(void)
{
    FILE *in, *out;
    char name_in[80], name_out[96];
    char *dot;                 /* последняя точка в имени файла */
    int base_len;              /* длина имени без расширения */
    double v[MAXN];
    int n = 0, i, t;
    int c;                     /* для побайтового показа файла */

    printf("Введите имя входного файла (например input.dat): ");
    scanf("%79s", name_in);

    in = fopen(name_in, "r");
    if (in == NULL)
    {
        printf("Файl %s не найден\n", name_in);
        return;
    }

    /* Числа в файле - по одному в строке (по условию задания) */
    while (n < MAXN && fscanf(in, "%lf", &v[n]) == 1)
        n++;
    fclose(in);

    if (n == 0)
    {
        printf("В файле нет чисел\n");
        return;
    }
    printf("Считано чисел: %d\n", n);

    printf("\nПреобразования:\n");
    printf(" 1) каждое второе число -> 0\n");
    printf(" 2) значения > 100 уменьшить вдвое\n");
    printf(" 3) положительные уменьшить в 4 раза\n");
    printf(" 4) умножить на 0,3 и округлить до ближайшего целого\n");
    printf(" 5) разность каждого числа с 1000\n");
    printf(" 6) среднее арифметическое двух соседних чисел\n");
    printf(" 7) добавить порядковый номер\n");
    printf(" 8) каждое третье увеличить вдвое\n");
    printf(" 9) каждое четвёртое уменьшить вдвое\n");
    printf("10) умножить на 1,66 и округлить в большую сторону\n");
    printf("11) заменить квадратами\n");
    printf("12) \"положит\"/\"отриц\" по знаку\n");
    printf("Ваш выбор: ");
    scanf("%d", &t);
    if (t < 1 || t > 12)
    {
        printf("Нет такого преобразования\n");
        return;
    }


    dot = strrchr(name_in, '.');
    if (dot != NULL)
        base_len = (int)(dot - name_in);
    else
        base_len = (int)strlen(name_in);

    strncpy(name_out, name_in, base_len);
    name_out[base_len] = '\0';
    strcat(name_out, suffixes[t]);
    if (dot != NULL)
        strcat(name_out, dot);

    out = fopen(name_out, "w");
    if (out == NULL)
    {
        printf("Не удалось создать файл %s\n", name_out);
        return;
    }

    if (t == 6)
        n = t6(v, n);          /* меняет длину выборки */
    else if (t == 7)
        t7(v, n, out);         /* пишет в файл "номер число" */
    else if (t == 12)
        t12(v, n, out);        /* пишет в файл текст вместо чисел */
    else
    {
        switch (t)
        {
            case 1:  t1(v, n);  break;
            case 2:  t2(v, n);  break;
            case 3:  t3(v, n);  break;
            case 4:  t4(v, n);  break;
            case 5:  t5(v, n);  break;
            case 8:  t8(v, n);  break;
            case 9:  t9(v, n);  break;
            case 10: t10(v, n); break;
            case 11: t11(v, n); break;
        }
        for (i = 0; i < n; i++)
            fprintf(out, "%g\n", v[i]);   /* каждое число с новой строки */
    }

    fclose(out);

    /* Контрольный показ результата */
    printf("\n--- %s ---\n", name_out);
    out = fopen(name_out, "r");
    if (out != NULL)
    {
        while ((c = fgetc(out)) != EOF)
            putchar(c);
        fclose(out);
    }
    printf("--- конец файла ---\n");
}

/* ================= ЗАДАНИЕ 3, вариант 7. Удалить все пробелы ================= */

/* Перекодировка строки из UTF-8 в CP1251 (в буфер dst).
   Русские буквы в UTF-8 занимают 2 байта: D0/D1 + второй байт.
   Кавычки и длинное тире - 3 байта (E2 ...). Латиница и цифры
   в обеих кодировках совпадают - копируются как есть. */
void utf8_to_cp1251(const char *src, char *dst)
{
    unsigned char c1, c2;
    int i = 0, j = 0;

    while (src[i] != '\0')
    {
        c1 = (unsigned char)src[i];

        if (c1 == 0xD0 && (src[i+1] & 0xC0) == 0x80)   /* двухбайтовая D0 xx */
        {
            c2 = (unsigned char)src[i+1];
            if (c2 == 0x81)
                dst[j++] = (char)0xA8;                 /* Ё */
            else if (c2 >= 0x90 && c2 <= 0xBF)
                dst[j++] = (char)(c2 + 0x30);          /* А..п: 0xC0..0xEF */
            i += 2;
        }
        else if (c1 == 0xD1 && (src[i+1] & 0xC0) == 0x80)  /* двухбайтовая D1 xx */
        {
            c2 = (unsigned char)src[i+1];
            if (c2 == 0x91)
                dst[j++] = (char)0xB8;                 /* ё */
            else if (c2 >= 0x80 && c2 <= 0x8F)
                dst[j++] = (char)(c2 + 0x70);          /* р..я: 0xF0..0xFF */
            i += 2;
        }
        else if (c1 == 0xE2)                           /* трёхбайтовая пунктуация */
        {
            c2 = (unsigned char)src[i+2];
            if (src[i+1] == (char)0x80 && c2 == 0x99)      dst[j++] = '\'';  /* ’ -> ' */
            else if (src[i+1] == (char)0x80 && c2 == 0x9C) dst[j++] = '"';   /* “ -> " */
            else if (src[i+1] == (char)0x80 && c2 == 0x9D) dst[j++] = '"';   /* ” -> " */
            else if (src[i+1] == (char)0x94 && c2 == 0x94) dst[j++] = '-';   /* — -> - */
            i += 3;
        }
        else                                           /* латиница, цифры, пробел, \n */
        {
            dst[j++] = src[i];
            i++;
        }
    }
    dst[j] = '\0';
}

void z3(void)
{
    FILE *in, *out;
    char name_in[] = "winter.txt";
    char name_out[80];
    char line[256];
    char raw[256];
    int i, j;

    in = fopen(name_in, "r");
    if (in == NULL)
    {
        printf("Файл winter.txt не найден - создайте его рядом с программой\n");
        return;
    }

    printf("Введите имя выходного файла: ");
    scanf("%79s", name_out);

    out = fopen(name_out, "w");
    if (out == NULL)
    {
        printf("Не удалось создать файл %s\n", name_out);
        fclose(in);
        return;
    }

    /* Построчно: fgets читает строку как байты UTF-8,
       перекодируем в CP1251, потом удаляем пробелы */
    while (fgets(raw, sizeof(raw), in) != NULL)
    {
        utf8_to_cp1251(raw, line);      /* сначала кодировка */

        for (i = 0, j = 0; line[i] != '\0'; i++)   /* потом пробелы */
            if (line[i] != ' ')
                line[j++] = line[i];
        line[j] = '\0';
        fputs(line, out);
    }

    fclose(in);
    fclose(out);
    printf("Текст без пробелов записан в %s\n", name_out);

    /* Контрольный показ результата */
    out = fopen(name_out, "r");
    if (out != NULL)
    {
        printf("\n--- %s ---\n", name_out);
        while (fgets(line, sizeof(line), out) != NULL)
            printf("%s", line);
        printf("--- конец файла ---\n");
        fclose(out);
    }
}

int main()
{
    int k = 0;
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    setlocale(LC_ALL, "Russian");

    while (k != 4)
    {
        printf("\n1 - Задание 1 (среднее арифметическое из temp.txt)\n");
        printf("2 - Задание 2 (12 преобразований выборки)\n");
        printf("3 - Задание 3 вар.7 (winter.txt: удалить все пробелы)\n");
        printf("4 - Выход\n");
        printf("Ваш выбор: ");
        if (scanf("%d", &k) != 1)
            break;

        switch (k)
        {
            case 1: z1(); break;
            case 2: z2(); break;
            case 3: z3(); break;
            case 4: printf("Выход\n"); break;
            default: printf("Нет такого пункта\n");
        }
    }
    return 0;
}
