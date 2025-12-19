/* laba_1.c */
#include <stdio.h>
#include <ctype.h>
#include "laba_1.h"

#define COLOR_LOOP  "\033[33m"
#define COLOR_RESET "\033[0m"

void laba_1(void) {
    char filename[100];
    printf("Введите имя файла: ");
    scanf("%99s", filename);

    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Ошибка открытия файла\n");
        return;
    }

    int current_char;
    int in_str = 0;
    int in_multi_comment = 0;
    int in_single_comment = 0;
    char prev_char = 0;

    printf("Содержимое файла (циклы желтые):\n\n");

    while ((current_char = fgetc(file)) != EOF) {
        if (!in_str && !in_multi_comment && !in_single_comment &&
            current_char == '*' && prev_char == '/') {
            in_multi_comment = 1;
        }
        if (in_multi_comment && current_char == '/' && prev_char == '*') {
            in_multi_comment = 0;
        }
        if (!in_str && !in_multi_comment && !in_single_comment &&
            current_char == '/' && prev_char == '/') {
            in_single_comment = 1;
        }
        if (in_single_comment && current_char == '\n') {
            in_single_comment = 0;
        }
        if (!in_multi_comment && !in_single_comment &&
            current_char == '"' && prev_char != '\\') {
            in_str = !in_str;
        }

        if (in_str || in_multi_comment || in_single_comment) {
            putchar(current_char);
        } else {
            if (isalpha(current_char)) {
                char word[100] = {0};
                int i = 0;
                word[i++] = current_char;

                int next_char;
                while ((next_char = fgetc(file)) != EOF) {
                    if (isalpha(next_char)) {
                        if (i < 99) {
                            word[i++] = next_char;
                        }
                    } else {
                        break;
                    }
                }
                word[i] = '\0';

                int is_loop = 0;
                if (word[0] == 'f' && word[1] == 'o' && word[2] == 'r' && word[3] == '\0') is_loop = 1;
                if (word[0] == 'w' && word[1] == 'h' && word[2] == 'i' && word[3] == 'l' && word[4] == 'e' && word[5] == '\0') is_loop = 1;
                if (word[0] == 'd' && word[1] == 'o' && word[2] == '\0') is_loop = 1;

                if (is_loop) {
                    printf("%s%s%s", COLOR_LOOP, word, COLOR_RESET);
                } else {
                    printf("%s", word);
                }

                if (next_char != EOF) {
                    putchar(next_char);
                }
            } else {
                putchar(current_char);
            }
        }
        prev_char = current_char;
    }

    fclose(file);
    printf("\n\nЦиклы подсвечены желтым.\n");
}
