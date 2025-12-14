#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char* argv[]) {
    if (argc != 3) {
        printf("%s file1 file2\n", argv[0]);
        return 1;
    }
    
    FILE* f2 = fopen(argv[2], "r");
    if (!f2) {
        printf("Can't open %s\n", argv[2]);
        return 1;
    }
    
    fseek(f2, 0, SEEK_END);
    long size2 = ftell(f2);
    rewind(f2);
    
    char* content2 = malloc(size2 + 1);
    fread(content2, 1, size2, f2);
    content2[size2] = '\0';
    fclose(f2);
    
    FILE* f1 = fopen(argv[1], "r");
    if (!f1) {
        printf("Can't open %s\n", argv[1]);
        free(content2);
        return 1;
    }
    
    fseek(f1, 0, SEEK_END);
    long size1 = ftell(f1);
    rewind(f1);
    
    char* content1 = malloc(size1 + 1);
    fread(content1, 1, size1, f1);
    content1[size1] = '\0';
    fclose(f1);
    
    f1 = fopen(argv[1], "w");
    fwrite(content2, 1, size2, f1);
    fwrite(content1, 1, size1, f1);
    
    fclose(f1);
    free(content1);
    free(content2);
    
    printf("Done\n");
    return 0;
}
