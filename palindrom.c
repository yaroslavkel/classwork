#include <stdio.h>
#include <string.h>
#include <stdbool.h>
bool is_palindrome(const char *str) {
    int length = strlen(str);
    
    if (length <= 1) {
        return true;
    }
    
    for (int i = 0; i < length / 2; i++) {
        if (str[i] != str[length - 1 - i]) {
            return false;
        }
    }
    
    return true;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Использование: %s <слово>\n", argv[0]);
        printf("Программа принимает только одно слово без пробелов!\n");
        printf("Пример: %s radar\n", argv[0]);
        printf("Пример: %s level\n", argv[0]);
        return 1;
    }
    
    char *word = argv[1];
    
    printf("Проверяем слово: \"%s\"\n", word);
    
    if (is_palindrome(word)) {
        printf("Результат: ПАЛИНДРОМ!\n");
    } else {
        printf("Результат: не палиндром\n");
    }
    
    return 0;
}
