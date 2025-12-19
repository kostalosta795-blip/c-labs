#include <stdio.h>
#include <ctype.h>
#define COLOR_LOOP "\033[33m"  // желтый цвет
#define COLOR_RESET "\033[0m"

int main() {
    char filename[100];
    printf("Введите имя файла: ");
    scanf("%99s", filename);
    
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Ошибка открытия файла\n");
        return 1;
    }
    int current_char;
    int in_str = 0;
    int in_multi_comment = 0;  // для /* */
    int in_single_comment = 0; // для //
    char prev_char = 0;
    
    printf("Содержимое файла (циклы желтые):\n\n");
    
    while ((current_char = fgetc(file)) != EOF) {
        // Проверка начала многострочного комментария /*
        if (!in_str && !in_multi_comment && !in_single_comment && 
            current_char == '*' && prev_char == '/') {
            in_multi_comment = 1;
        }
        
        // Проверка конца многострочного комментария */
        if (in_multi_comment && current_char == '/' && prev_char == '*') {
            in_multi_comment = 0;
        }
        
        // Проверка начала однострочного комментария //
        if (!in_str && !in_multi_comment && !in_single_comment && 
            current_char == '/' && prev_char == '/') {
            in_single_comment = 1;
        }
        
        // Конец однострочного комментария (перевод строки)
        if (in_single_comment && current_char == '\n') {
            in_single_comment = 0;
        }
        
        // Проверка строк
        if (!in_multi_comment && !in_single_comment && 
            current_char == '"' && prev_char != '\\') {
            in_str = !in_str;
        }
        
        // Если внутри строки или комментария - просто выводим
        if (in_str || in_multi_comment || in_single_comment) {
            putchar(current_char);
        } else {
            // Если это буква - возможно, это начало слова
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
                
                // Проверяем, является ли слово циклом
                int is_loop = 0;
                if (word[0] == 'f' && word[1] == 'o' && word[2] == 'r' && word[3] == '\0') is_loop = 1;
                if (word[0] == 'w' && word[1] == 'h' && word[2] == 'i' && word[3] == 'l' && word[4] == 'e' && word[5] == '\0') is_loop = 1;
                if (word[0] == 'd' && word[1] == 'o' && word[2] == '\0') is_loop = 1;
    
                if (is_loop) {
                    printf("%s%s%s", COLOR_LOOP, word, COLOR_RESET);
                } else {
                    printf("%s", word);
                }
                
                // Выводим символ, который прервал слово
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
    return 0;
}