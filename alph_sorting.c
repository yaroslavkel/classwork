#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int compare_strings(const void* a, const void* b) {
    return strcasecmp(*(const char**)a, *(const char**)b);
}

int main() {
    char input[10000];
    
    printf("Введите строку: ");
    fgets(input, sizeof(input), stdin);
    
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }
   
    int word_count = 0;
    char* temp = strdup(input); 
    char* token = strtok(temp, " \t\n\r\f\v");
    
    while (token != NULL) {
        word_count++;
        token = strtok(NULL, " \t\n\r\f\v");
    }
    
    free(temp);
    
    if (word_count == 0) {
        printf("Нет слов для обработки.\n");
        return 0;
    }
    
    char** words = (char**)malloc(word_count * sizeof(char*));
    if (!words) {
        printf("Ошибка выделения памяти!\n");
        return 1;
    }
    
    int index = 0;
    token = strtok(input, " \t\n\r\f\v");
    
    while (token != NULL && index < word_count) {
        words[index] = strdup(token); 
        if (!words[index]) {
            printf("Ошибка выделения памяти для слова!\n");
            return 1;
        }
        index++;
        token = strtok(NULL, " \t\n\r\f\v");
    }
   
    printf("\nИсходные слова (%d):\n", word_count);
    for (int i = 0; i < word_count; i++) {
        printf("%s ", words[i]);
    }
    printf("\n");
   
    qsort(words, word_count, sizeof(char*), compare_strings);
 
    printf("\nОтсортированные слова:\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s ", words[i]);
    }
    printf("\n");
    
    printf("\nНумерованный список:\n");
    for (int i = 0; i < word_count; i++) {
        printf("%d. %s\n", i + 1, words[i]);
    }
    
    for (int i = 0; i < word_count; i++) {
        free(words[i]);
    }
    free(words);
    
    return 0;
}
