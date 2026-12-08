#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>
#include <windows.h>

int main() {
    setlocale(LC_ALL, "rus");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char str[256];
    printf("Введите строку: ");

    // Считываем строку с пробелами
    if (fgets(str, sizeof(str), stdin) == NULL) {
        return 1;
    }

    int len = strlen(str);
    // Удаляем символ переноса строки '\n', если он был считан fgets
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
        len--;
    }

    int letter_count = 0; // Счетчик букв
    int words_found = 0;  // Счетчик найденных слов (нужно 2)
    int in_word = 0;      // Флаг: находимся ли мы сейчас внутри слова

    // Идем по строке с конца к началу
    for (int i = len - 1; i >= 0; i--) {
        // Если текущий символ не пробел и не табуляция — это часть слова
        if (!isspace((unsigned char)str[i])) {
            if (!in_word) {
                in_word = 1;
                words_found++;
                // Если уже обработали 2 слова и началось 3-е — выходим
                if (words_found > 2) {
                    break;
                }
            }
            // Проверяем, является ли символ буквой
            if (isalpha((unsigned char)str[i])) {
                letter_count++;
            }
        }
        else {
            // Встретили пробел — слово закончилось
            in_word = 0;
        }
    }

    printf("Количество букв в двух последних словах: %d\n", letter_count);

    return 0;
}
