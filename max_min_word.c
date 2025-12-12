#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
typedef struct {
    const char* start;  // указатель на начало слова
    int length;         // длина слова
    int arg_index;      
    int pos_in_arg;     
} WordInfo;

// Функция для нахождения самого длинного слова
WordInfo find_longest_word(char* argv[], int argc) {
    WordInfo longest = {NULL, 0, -1, -1};
    
    for (int i = 1; i < argc; i++) {
        char* str = argv[i];
        int pos = 0;
        
        while (*str) {
            // Пропускаем пробелы, если они есть внутри аргумента
            while (*str && isspace((unsigned char)*str)) {
                str++;
                pos++;
            }
            
            if (*str) {
                // Нашли начало слова
                const char* start = str;
                int length = 0;
                
                // Измеряем длину слова
                while (*str && !isspace((unsigned char)*str)) {
                    length++;
                    str++;
                    pos++;
                }
                
                // Сравниваем с текущим самым длинным словом
                if (length > longest.length) {
                    longest.start = start;
                    longest.length = length;
                    longest.arg_index = i;
                    longest.pos_in_arg = pos - length;
                }
            }
        }
    }
    
    return longest;
}

// Функция для нахождения самого короткого слова
WordInfo find_shortest_word(char* argv[], int argc) {
    WordInfo shortest = {NULL, 0, -1, -1};
    int first_word_found = 0;
    
    for (int i = 1; i < argc; i++) {
        char* str = argv[i];
        int pos = 0;
        
        while (*str) {
            // Пропускаем пробелы
            while (*str && isspace((unsigned char)*str)) {
                str++;
                pos++;
            }
            
            if (*str) {
                // Нашли начало слова
                const char* start = str;
                int length = 0;
                
                // Измеряем длину слова
                while (*str && !isspace((unsigned char)*str)) {
                    length++;
                    str++;
                    pos++;
                }
                
                // Для первого найденного слова или если нашли короче
                if (!first_word_found || length < shortest.length) {
                    shortest.start = start;
                    shortest.length = length;
                    shortest.arg_index = i;
                    shortest.pos_in_arg = pos - length;
                    first_word_found = 1;
                }
            }
        }
    }
    
    return shortest;
}

// Функция для копирования слова в буфер
void copy_word(char* dest, const char* src, int length) {
    strncpy(dest, src, length);
    dest[length] = '\0';
}

// Функция для вывода всей исходной строки
void print_original_string(char* argv[], int argc) {
    printf("Исходная строка: ");
    for (int i = 1; i < argc; i++) {
        printf("%s", argv[i]);
        if (i < argc - 1) {
            printf(" ");
        }
    }
    printf("\n");
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Использование: %s слово1 слово2 слово3 ...\n", argv[0]);
        printf("Пример: %s Найти самое короткое и самое длинное слово\n", argv[0]);
        return 1;
    }
    
    // Выводим исходную строку
    print_original_string(argv, argc);
    
    // Находим самое длинное слово
    WordInfo longest = find_longest_word(argv, argc);
    
    // Находим самое короткое слово
    WordInfo shortest = find_shortest_word(argv, argc);
    
    // Выводим результаты
    if (longest.start && longest.length > 0) {
        char longest_word[256];
        copy_word(longest_word, longest.start, longest.length);
        printf("Самое длинное слово: \"%s\" (длина: %d символов)\n", 
               longest_word, longest.length);
    } else {
        printf("Не удалось найти самое длинное слово\n");
    }
    
    if (shortest.start && shortest.length > 0) {
        char shortest_word[256];
        copy_word(shortest_word, shortest.start, shortest.length);
        printf("Самое короткое слово: \"%s\" (длина: %d символов)\n", 
               shortest_word, shortest.length);
    } else {
        printf("Не удалось найти самое короткое слово\n");
    }
    
    return 0;
}
