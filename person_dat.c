#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 128

typedef struct {
    char last_name[MAX_LEN];
    char first_name[MAX_LEN];
    int birth_year;
    char birth_place[MAX_LEN];
} Person;

void write_mode(const char* filename) {
    FILE* file = fopen(filename, "wb");
    if (!file) {
        printf("Ошибка создания файла\n");
        return;
    }
    
    printf("Ввод данных (quit для выхода)\n");
    
    while (1) {
        Person p;
        char buffer[MAX_LEN];
        
        printf("\nФамилия: ");
        fgets(buffer, MAX_LEN, stdin);
        buffer[strcspn(buffer, "\n")] = '\0';
        strcpy(p.last_name, buffer);
        
        if (strcmp(p.last_name, "quit") == 0) break;
        
        printf("Имя: ");
        fgets(buffer, MAX_LEN, stdin);
        buffer[strcspn(buffer, "\n")] = '\0';
        strcpy(p.first_name, buffer);
        
        printf("Год рождения: ");
        fgets(buffer, MAX_LEN, stdin);
        p.birth_year = atoi(buffer);
        
        printf("Место рождения: ");
        fgets(buffer, MAX_LEN, stdin);
        buffer[strcspn(buffer, "\n")] = '\0';
        strcpy(p.birth_place, buffer);
        
        fwrite(&p, sizeof(Person), 1, file);
    }
    
    fclose(file);
}

void read_mode(const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        printf("Файл не найден: %s\n", filename);
        return;
    }
    
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    rewind(file);
    
    int count = size / sizeof(Person);
    Person* people = malloc(size);
    
    fread(people, sizeof(Person), count, file);
    
    for (int i = 0; i < count; i++) {
        printf("%s %s\n", people[i].last_name, people[i].first_name);
        printf("%d %s\n\n", people[i].birth_year, people[i].birth_place);
    }
    
    free(people);
    fclose(file);
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        printf("Использование:\n");
        printf("  Запись: %s -w файл.dat\n", argv[0]);
        printf("  Чтение: %s -r файл.dat\n", argv[0]);
        return 1;
    }
    
    char* mode = argv[1];
    char* filename = argv[2];
    
    if (strcmp(mode, "-w") == 0) {
        write_mode(filename);
    } 
    else if (strcmp(mode, "-r") == 0) {
        read_mode(filename);
    }
    else {
        printf("Неверный режим. Используйте -w для записи или -r для чтения\n");
    }
    
    return 0;
}
