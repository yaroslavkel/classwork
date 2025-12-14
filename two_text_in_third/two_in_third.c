#include <stdio.h>
#include <stdlib.h>

int main(int argc, char* argv[]) {
    if (argc != 4) {
        printf("%s file1 file2 output\n", argv[0]);
        return 1;
    }
    
    FILE* f1 = fopen(argv[1], "rb");
    FILE* f2 = fopen(argv[2], "rb");
    
    if (!f1 || !f2) {
        printf("Can't open input files\n");
        if (f1) fclose(f1);
        if (f2) fclose(f2);
        return 1;
    }
    
    fseek(f1, 0, SEEK_END);
    long size1 = ftell(f1);
    rewind(f1);
    
    fseek(f2, 0, SEEK_END);
    long size2 = ftell(f2);
    rewind(f2);
    
    FILE* out = fopen(argv[3], "wb");
    if (!out) {
        printf("Can't create output file\n");
        fclose(f1);
        fclose(f2);
        return 1;
    }
    
    char* buf1 = malloc(size1);
    char* buf2 = malloc(size2);
    
    fread(buf1, 1, size1, f1);
    fread(buf2, 1, size2, f2);
    
    if (size1 >= size2) {
        fwrite(buf1, 1, size1, out);
        fwrite(buf2, 1, size2, out);
    } else {
        fwrite(buf2, 1, size2, out);
        fwrite(buf1, 1, size1, out);
    }
    
    fclose(f1);
    fclose(f2);
    fclose(out);
    free(buf1);
    free(buf2);
    
    printf("Done\n");
    return 0;
}
