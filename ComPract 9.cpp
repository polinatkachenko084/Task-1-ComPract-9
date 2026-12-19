#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <conio.h>
#include <string.h>
#include <stdlib.h>
#include <windows.h>
#include <iostream>
using namespace std;

FILE* fin = nullptr;
FILE* fout = nullptr;
char name[2][20] = { "", "" };   // name[0] - вхідний, name[1] - вихідний файл

void Out(FILE* f);

static void TrimNewline(char* s)
{
    size_t len = strlen(s);
    if (len > 0 && s[len - 1] == '\n')
    {
        s[len - 1] = '\0';
    }
}


void ChooseName()
{
    puts("Введіть ім'я вхідного файлу (для запису даних):");
    fgets(name[0], 20, stdin);
    TrimNewline(name[0]);

    puts("Введіть ім'я вихідного файлу (результат):");
    fgets(name[1], 20, stdin);
    TrimNewline(name[1]);
}

// створення текстового файла 
void CreateFile()
{
    char answer;        // ознака завершення введення даних
    char s[100];        // рядок, у який вводять дані

    if (strcmp(name[0], "") == 0)
    {
        ChooseName();
    }

    fout = fopen(name[0], "w");     // відкрити файл для запису
    if (fout == nullptr)
    {
        perror("Помилка відкриття вхідного файлу");
        (void)_getch();
        return;
    }

    do
    {
        puts("Введіть рядок:");      // вивести запит користувачеві
        fgets(s, 100, stdin);       // ввести з клавіатури рядок
        TrimNewline(s);             // прибрати символ кінця рядка
        fputs(s, fout);             // записати рядок у файл
        fputc('\n', fout);          // записати символ переведення курсору
        puts("Продовжити? [y/n]");
        answer = (char)_getch();    // задати ознаку продовження введення
        putchar('\n');
    } while ((answer != 'n') && (answer != 'N'));

    fclose(fout);                   // закрити файл для запису
    fout = nullptr;
}

//додавання до рядка довжини найбільшої послідовності цифр 
void AddLength()
{
    int max;            // довжина найбільшої послідовності цифр
    int cur;            // довжина поточної послідовності цифр
    int i;              // номер поточного символу
    char sa[100], sb[120];   // зчитаний і записаний рядки

    if (strcmp(name[0], "") == 0 || strcmp(name[1], "") == 0)
    {
        ChooseName();
    }

    fin = fopen(name[0], "r");      // відкрити файл для читання
    if (fin == nullptr)
    {
        perror("Не вдалося відкрити вхідний файл");
        (void)_getch();
        return;
    }

    fout = fopen(name[1], "w");     // відкрити файл для запису
    if (fout == nullptr)
    {
        perror("Не вдалося відкрити вихідний файл");
        fclose(fin);
        fin = nullptr;
        (void)_getch();
        return;
    }

    while (fgets(sa, 100, fin) != nullptr)
    {
        TrimNewline(sa);            // видалити символ кінця рядка
        max = 0;
        cur = 0;
        for (i = 0; i < (int)strlen(sa); i++)
        {
            if (sa[i] >= '0' && sa[i] <= '9')   // якщо символ - цифра
            {
                cur++;                          // збільшити поточну послідовність
                if (cur > max)
                    max = cur;                  // запам'ятати найбільшу
            }
            else
            {
                cur = 0;                        // послідовність перервалась
            }
        }
        sprintf(sb, "%d", max);     // перетворити довжину на символи
        strcat(sb, sa);             // дописати рядок після довжини
        fputs(sb, fout);            // записати рядок у новий файл
        fputc('\n', fout);          // записати символ нового рядка у файл
    }

    fclose(fin);
    fclose(fout);
    fin = nullptr;
    fout = nullptr;

    FILE* fcheck = fopen(name[1], "r");
    if (fcheck != nullptr)
    {
        cout << "Результат у файлі '" << name[1] << "':" << endl;
        Out(fcheck);                // Out() сама закриває файл
    }
    (void)_getch();
}

//виведення файла на екран 
void Out(FILE* f)
{                                   // параметр f - покажчик на файл, що виводиться
    char s[100];                    // рядок, зчитаний із файла
    while (fgets(s, 100, f) != nullptr)
    {
        TrimNewline(s);
        puts(s);                    // вивести рядок на екран
    }
    fclose(f);
}

// головна програма
int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    puts("Пошук найбільшої послідовності цифр у рядках файлу");
    system("pause");

    while (1)
    {
        system("cls");
        cout << "          МЕНЮ  \n" << endl;
        cout << "1. Вибрати ім'я файлу" << endl;
        cout << "2. Створити файл" << endl;
        cout << "3. Прочитати дані з файлу" << endl;
        cout << "4. Додати довжину послідовності цифр до рядків" << endl;
        cout << "5. Вихід" << endl;
        cout << endl;

        int key;                    // номер пункту меню
        cout << "Оберіть пункт меню: ";
        if (!(cin >> key))
        {
            cin.clear();
            cin.ignore(10000, '\n');
            key = -1;
        }
        else
        {
            cin.ignore(10000, '\n'); // прибрати '\n' після введення числа
        }

        system("cls");
        switch (key)                // вибір ф-ції реалізації меню
        {
        case 1:
        {
            ChooseName();
            break;
        }
        case 2:
        {
            CreateFile();
            break;
        }
        case 3:
        {
            char target[20];
            puts("Введіть ім'я файлу для читання:");
            fgets(target, 20, stdin);
            TrimNewline(target);

            fin = fopen(target, "r");
            if (fin == nullptr)
            {
                puts("Файл не знайдено або не створено. Повернення до меню.");
            }
            else
            {
                cout << "Текст з файлу '" << target << "':" << endl;
                Out(fin);
                fin = nullptr;
            }
            (void)_getch();
            break;
        }
        case 4:
        {
            AddLength();
            break;
        }
        case 5:
        {
            return 0;
        }
        default:
        {
            cout << "Спробуйте ще раз...";
            (void)_getch();
            break;
        }
        }
    }
}