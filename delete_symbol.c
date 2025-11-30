#include <stdio.h>
#include <string.h>

void removeChar(char* str, char ch) {
    if (str == NULL) return;
    
    char* read_ptr = str;
    char* write_ptr = str;
    
    while (*read_ptr) {
        if (*read_ptr != ch) {
            *write_ptr = *read_ptr;
            write_ptr++;
        }
        read_ptr++;
    }
    *write_ptr = '\0';
}

int main(int argc, char** argv) {
    if (argc != 2) {
        printf("Использование: %s <символ_для_удаления>\n", argv[0]);
        return 1;
    }
    
    char target_char = argv[1][0];
    
    char input_string[1000];
    printf("Введите строку: ");
    if (fgets(input_string, sizeof(input_string), stdin) == NULL) {
        printf("Ошибка чтения строки\n");
        return 1;
    }
    
    size_t len = strlen(input_string);
    if (len > 0 && input_string[len - 1] == '\n') {
        input_string[len - 1] = '\0';
    }
    
    printf("Исходная строка: '%s'\n", input_string);
    printf("Удаляем символ: '%c'\n", target_char);
    
    removeChar(input_string, target_char);
    
    printf("Результат: '%s'\n", input_string);
    
    return 0;
}
