#include <stdio.h>
#include <ctype.h>
#include <string.h>

int count_words(const char *str) {
    int count = 0;
    int in_word = 0;      
    while (*str) {
        if (isalnum((unsigned char)*str)) {
            if (!in_word) {
                in_word = 1;
                count++;
            }
        } 
	else {
            in_word = 0;
        }
        str++; 
    }
    return count;
}
int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Ошибка: Необходимо передать строку в качестве аргументов!\n");
        printf("Пример использования:\n");
        printf("  %s Hello world how are you\n", argv[0]);
        printf("  %s This is a test string with punctuation! And numbers 123.\n", argv[0]);
        return 1;
    }
    
    printf("Исходная строка: ");
    for (int i = 1; i < argc; i++) {
        printf("%s", argv[i]);
        if (i < argc - 1) {
            printf(" ");
        }
    }
    printf("\n");
  
    int total_words = 0;
    for (int i = 1; i < argc; i++) {
        total_words += count_words(argv[i]);
    }
    printf("Количество слов в строке: %d\n", total_words);
    return 0;
}
