#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 1024
void filePrint(FILE* file) {
    if (!file) {
        printf("Error: file is NULL\n");
        return;
    }
    
    rewind(file); 
    
    char buffer[MAX_LINE_LEN];
    int line_number = 1;
    
    printf("File contents:\n");
    while (fgets(buffer, MAX_LINE_LEN, file)) {
        buffer[strcspn(buffer, "\n")] = '\0';
        printf("* %d %s\n", line_number++, buffer);
    }
    
    rewind(file); 
}

void fileAppend(FILE* file, char* str) {
    if (!file || !str) {
        printf("Error: invalid parameters\n");
        return;
    }
    
    fseek(file, 0, SEEK_END); 
    fprintf(file, "%s\n", str);
    fflush(file); 
    rewind(file);
}

void fileSearch(FILE* file, char* needle) {
    if (!file || !needle || strlen(needle) == 0) {
        printf("Error: invalid parameters\n");
        return;
    }
    
    rewind(file);
    
    char buffer[MAX_LINE_LEN];
    int line_number = 1;
    int found = 0;
   
    char needle_upper[MAX_LINE_LEN];
    strcpy(needle_upper, needle);
    for (int i = 0; needle_upper[i]; i++) {
        needle_upper[i] = toupper(needle_upper[i]);
    }
    
    printf("Search results for '%s':\n", needle);
    
    while (fgets(buffer, MAX_LINE_LEN, file)) {
        buffer[strcspn(buffer, "\n")] = '\0';
        
        char* pos = strstr(buffer, needle);
        if (pos != NULL) {
            found = 1;
            printf("* %d ", line_number);
            
            char* current = buffer;
            while (*current) {
                if (current == pos) {
                    printf("%s", needle_upper);
                    current += strlen(needle);
                } else {
                    putchar(*current);
                    current++;
                }
            }
            printf("\n");
        }
        line_number++;
    }
    
    if (!found) {
        printf("No matches found\n");
    }
    
    rewind(file);
}

void fileRemoveString(char* filename, FILE** file, size_t lineno) {
    if (!filename || !file || !*file || lineno < 1) {
        printf("Error: invalid parameters\n");
        return;
    }
    
    FILE* temp = tmpfile();
    if (!temp) {
        printf("Error creating temporary file\n");
        return;
    }
    
    rewind(*file);
    
    char buffer[MAX_LINE_LEN];
    size_t current_line = 1;
    
    while (fgets(buffer, MAX_LINE_LEN, *file)) {
        if (current_line != lineno) {
            fputs(buffer, temp);
        }
        current_line++;
    }
    
    fclose(*file);
    *file = fopen(filename, "w+");
    
    if (!*file) {
        printf("Error reopening file\n");
        fclose(temp);
        return;
    }
   
    rewind(temp);
    while (fgets(buffer, MAX_LINE_LEN, temp)) {
        fputs(buffer, *file);
    }
    
    fclose(temp);
    rewind(*file);
    
    printf("Line %zu removed successfully\n", lineno);
}
void fileInsertString(char* filename, FILE** file, char* insert, size_t lineno) {
    if (!filename || !file || !*file || !insert || lineno < 1) {
        printf("Error: invalid parameters\n");
        return;
    }
    
    FILE* temp = tmpfile();
    if (!temp) {
        printf("Error creating temporary file\n");
        return;
    }
    
    rewind(*file);
    
    char buffer[MAX_LINE_LEN];
    size_t current_line = 1;
    int inserted = 0;
    
    while (current_line < lineno) {
        if (fgets(buffer, MAX_LINE_LEN, *file)) {
            fputs(buffer, temp);
            current_line++;
        } else {
            
            fputs("\n", temp);
            current_line++;
        }
    }
   
    fprintf(temp, "%s\n", insert);
 
    while (fgets(buffer, MAX_LINE_LEN, *file)) {
        fputs(buffer, temp);
    }
    
    fclose(*file);
    *file = fopen(filename, "w+");
    
    if (!*file) {
        printf("Error reopening file\n");
        fclose(temp);
        return;
    }
    
    rewind(temp);
    while (fgets(buffer, MAX_LINE_LEN, temp)) {
        fputs(buffer, *file);
    }
    
    fclose(temp);
    rewind(*file);
    
    printf("String inserted at line %zu successfully\n", lineno);
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    
    char* filename = argv[1];
    FILE* file = fopen(filename, "r+");
    
    if (!file) {
        file = fopen(filename, "w+");
        if (!file) {
            printf("Error creating file %s\n", filename);
            return 1;
        }
        printf("Created new file: %s\n", filename);
    } else {
        printf("Opened existing file: %s\n", filename);
    }
    
    int choice;
    char input[MAX_LINE_LEN];
    size_t line_num;
    
    do {
        printf("\n=== File Operations Menu ===\n");
        printf("1. Print file contents\n");
        printf("2. Append string to file\n");
        printf("3. Search for substring\n");
        printf("4. Remove line\n");
        printf("5. Insert line\n");
        printf("0. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);
        getchar();
        
        switch (choice) {
            case 1:
                filePrint(file);
                break;
                
            case 2:
                printf("Enter string to append: ");
                fgets(input, MAX_LINE_LEN, stdin);
                input[strcspn(input, "\n")] = '\0'; 
                fileAppend(file, input);
                break;
                
            case 3:
                printf("Enter substring to search: ");
                fgets(input, MAX_LINE_LEN, stdin);
                input[strcspn(input, "\n")] = '\0';
                fileSearch(file, input);
                break;
                
            case 4:
                printf("Enter line number to remove: ");
                scanf("%zu", &line_num);
                getchar();
                fileRemoveString(filename, &file, line_num);
                break;
                
            case 5:
                printf("Enter line number to insert at: ");
                scanf("%zu", &line_num);
                getchar();
                printf("Enter string to insert: ");
                fgets(input, MAX_LINE_LEN, stdin);
                input[strcspn(input, "\n")] = '\0';
                fileInsertString(filename, &file, input, line_num);
                break;
                
            case 0:
                printf("Exiting...\n");
                break;
                
            default:
                printf("Invalid choice\n");
        }
    } while (choice != 0);
    
    fclose(file);
    return 0;
}
