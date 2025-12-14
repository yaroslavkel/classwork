#include <stdio.h>
#include <stdlib.h>

int main(int argc, char* argv[]) {
    if (argc != 2) return 1;
    
    FILE* f = fopen(argv[1], "r");
    if (!f) return 1;
    
    int lines = 0;
    int chars = 0;
    int spaces = 0;
    int tabs = 0;
    int newlines = 0;
    int c;
    
    while ((c = fgetc(f)) != EOF) {
        chars++;
        
        if (c == ' ') spaces++;
        else if (c == '\t') tabs++;
        else if (c == '\n') {
            newlines++;
            lines++;
        }
    }
    
    fclose(f);
    
    int total_whitespace = spaces + tabs + newlines;
    
    printf("File: %s\n", argv[1]);
    printf("Lines: %d\n", lines);
    printf("Characters: %d\n", chars);
    printf("Spaces: %d\n", spaces);
    printf("Tabs: %d\n", tabs);
    printf("Newlines: %d\n", newlines);
    printf("Total whitespace: %d\n", total_whitespace);
    
    if (chars > 0) {
        float percent = (float)total_whitespace * 100 / chars;
        printf("Whitespace percentage: %.2f%%\n", percent);
    }
    
    return 0;
}
