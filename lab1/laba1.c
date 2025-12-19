#include <stdio.h> //для работы с вводом-выводом 
#include <stdlib.h> //для стандартных функций 
#include <string.h> //для работы со строками 
#include <ctype.h> //для проверки типов символов 

void colors_in_linux(const char* text, int is_octal) {
/*  
    const char* text - указатель на текст для вывода
    int is_octal - флаг (1 - выделить зеленым, 0 - обычный вывод)
*/
    if (is_octal) {
        printf("\033[92m%s\033[0m", text); // Зеленый цвет для восьмеричных констант
    } else {
        printf("%s", text);
    }
}

int is_octal_constant(const char* str, int start, int length) { 
/*
    const char* str - указатель на всю строку
    int start - начальный индекс в строке, с кот. нач. потенц. константа
    int lenght - длина проверяемого участка строки
*/  
    if (length < 2) return 0;         
    if (str[start] != '0') return 0;                         
    
    // Проверяем, что после 0 идут только цифры 0-7
    for (int i = start + 1; i < start + length; i++) {
        if (str[i] < '0' || str[i] > '7') {
            return 0;
        }
    }
    return 1;
}

void process_file(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        perror("Ошибка открытия файла");
        return;
    }

    char line[1024]; //буфер для хранения одной строки
    int in_comment = 0; //флаг: находимся ли в многострочном комментарии /* */
    int in_string = 0; //флаг: находимся ли внутри строки
    char string_delimiter = '\0'; //тип кавычек: ' или "

    while (fgets(line, sizeof(line), file)) {
        int i = 0; //текущаяя позиция 
        int line_length = strlen(line); //длина теущей строки

        while (i < line_length) {
            // Обработка комментариев
            if (!in_string && !in_comment && line[i] == '/' && i + 1 < line_length) {
                if (line[i + 1] == '/') {
                    // Однострочный комментарий
                    colors_in_linux(&line[i], 0); //выводим весь комментарий
                    //&line[i] - адрес хранения i в line
                    i = line_length; //переходим к следующей строке
                    continue;
                } else if (line[i + 1] == '*') {
                    // Начало многострочного комментария
                    in_comment = 1;
                    printf("%c%c", line[i], line[i + 1]);
                    i += 2;
                    continue;
                }
            }

            if (in_comment) {
                if (line[i] == '*' && i + 1 < line_length && line[i + 1] == '/') {
                    // Конец многострочного комментария
                    in_comment = 0;
                    printf("%c%c", line[i], line[i + 1]);
                    i += 2;
                    continue;
                }
                putchar(line[i]); //просто выводим символ
                i++;
                continue;
            }

            // Обработка строк
            if (!in_string && (line[i] == '"' || line[i] == '\'')) {
                in_string = 1;
                string_delimiter = line[i];
                putchar(line[i]);
                i++;
                continue;
            }

            if (in_string) {
                if (line[i] == string_delimiter && (i == 0 || line[i - 1] != '\\')) {
                    in_string = 0;
                }
                putchar(line[i]);
                i++;
                continue;
            }

            // Поиск восьмеричных констант
            if (isdigit(line[i]) && line[i] == '0') {
                int start = i; //сохранение начальной позиции
                int length = 1; //введение длины 
                
                // Определяем длину потенциальной восьмеричной константы
                while (i + length < line_length && isdigit(line[i + length])) {
                    length++;
                }
                
                if (is_octal_constant(line, start, length)) {
                    char octal[length + 1]; //временный буфер для константы
                    strncpy(octal, &line[start], length);
                    /*копируем во временный буфер нашу конставнту из массива line
                    из положения нуля - [start] до конца константы 
                    */
                    octal[length] = '\0'; 
                    /*надо сделать, а то функции для работы со строками
                    будут читать память до того, пока случайне не встретят байт 0х00
                    */
                    colors_in_linux(octal, 1);
                    i += length; //пропуск всей константы
                } else {
                    putchar(line[i]);
                    i++;
                }
            } else {
                putchar(line[i]);
                i++;
            }
        }
    }

    fclose(file);
}

int main(int argc, char* argv[]) {
    //int argc - кол-во аргументов командной строки
    //char* argv[] - массив строк аргументов
    if (argc != 2) {
        printf("Использование: %s <имя_файла>\n", argv[0]);
        return 1; //возврат кода ошибки
    }

    process_file(argv[1]);
    return 0;
}