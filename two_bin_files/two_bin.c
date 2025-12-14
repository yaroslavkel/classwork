#include <stdio.h>
#include <stdlib.h>

void process_files(const char* file1, const char* file2) {
    FILE* f1 = fopen(file1, "rb");
    FILE* f2 = fopen(file2, "rb");
    
    const char* existing_file = NULL;
    const char* new_file = NULL;
    FILE* f = NULL;
    
    if (f1 && !f2) {
        existing_file = file1;
        new_file = file2;
        f = f1;
        // f2 уже NULL, не закрываем
    } else if (!f1 && f2) {
        existing_file = file2;
        new_file = file1;
        f = f2;
        if (f1) fclose(f1); // но f1 уже NULL
    } else {
        if (f1) fclose(f1);
        if (f2) fclose(f2);
        printf("Error: both files exist or both don't exist\n");
        return;
    }
    
    // Проверяем, что файл не пустой
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    if (size == 0) {
        printf("File %s is empty\n", existing_file);
        fclose(f);
        return;
    }
    
    // Читаем первый и последний элементы
    double first, last;
    
    rewind(f);
    if (fread(&first, sizeof(double), 1, f) != 1) {
        printf("Error reading first element\n");
        fclose(f);
        return;
    }
    
    fseek(f, -sizeof(double), SEEK_END);
    if (fread(&last, sizeof(double), 1, f) != 1) {
        printf("Error reading last element\n");
        fclose(f);
        return;
    }
    
    fclose(f);
    
    // Создаем новый файл
    FILE* out = fopen(new_file, "wb");
    if (!out) {
        printf("Cannot create %s\n", new_file);
        return;
    }
    
    if (fwrite(&last, sizeof(double), 1, out) != 1) {
        printf("Error writing to file\n");
        fclose(out);
        return;
    }
    
    if (fwrite(&first, sizeof(double), 1, out) != 1) {
        printf("Error writing to file\n");
        fclose(out);
        return;
    }
    
    fclose(out);
    
    printf("Successfully created %s\n", new_file);
    printf("Values: %lf (last), %lf (first)\n", last, first);
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        printf("Usage: %s file1.dat file2.dat\n", argv[0]);
        return 1;
    }
    
    process_files(argv[1], argv[2]);
    return 0;
}
