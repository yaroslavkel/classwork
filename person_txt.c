#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char last_name[128];
    char first_name[128];
    int birth_year;
    char birth_place[128];
} Person;

void write_mode(const char* filename) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        printf("Can't create file\n");
        return;
    }
    
    printf("Enter data (quit to exit):\n");
    
    while (1) {
        Person p;
        
        printf("\nLast name: ");
        scanf("%127s", p.last_name);
        if (strcmp(p.last_name, "quit") == 0){
		 break;
        }
        printf("First name: ");
        scanf("%127s", p.first_name);
        
        printf("Birth year: ");
        scanf("%d", &p.birth_year);
        
        printf("Birth place: ");
        scanf("%127s", p.birth_place);
        
        fprintf(file, "%s\n%s\n%d\n%s\n", 
                p.last_name, p.first_name, p.birth_year, p.birth_place);
    }
    
    fclose(file);
}

void read_mode(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("File not found\n");
        return;
    }
    
    Person* people = NULL;
    int capacity = 10;
    int count = 0;
    
    people = malloc(capacity * sizeof(Person));
    
    while (!feof(file)) {
        if (count >= capacity) {
            capacity *= 2;
            people = realloc(people, capacity * sizeof(Person));
        }
        
        if (fscanf(file, "%127s", people[count].last_name) != 1){
		 break;
	}
        if (fscanf(file, "%127s", people[count].first_name) != 1){
		 break;
	}
        if (fscanf(file, "%d", &people[count].birth_year) != 1){
		 break;
	}
        if (fscanf(file, "%127s", people[count].birth_place) != 1){
		 break;
        }
        count++;
    }
    
    fclose(file);
    
    for (int i = 0; i < count; i++) {
        printf("%s %s\n", people[i].last_name, people[i].first_name);
        printf("%d %s\n\n", people[i].birth_year, people[i].birth_place);
    }
    
    free(people);
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        printf("Usage:\n");
        printf("  Write: %s -w filename.txt\n", argv[0]);
        printf("  Read:  %s -r filename.txt\n", argv[0]);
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
        printf("Wrong mode\n");
    }
    
    return 0;
}
