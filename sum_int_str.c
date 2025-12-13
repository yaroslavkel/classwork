#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

int is_number(const char* s) {
    if (s == NULL || *s == '\0'){
	    return 0;
    }
    if (*s == '-' || *s == '+'){
	    s++;
    }
    if (*s == '\0'){
	    return 0;
    }
    while (*s) {
        if (!isdigit((unsigned char)*s)){
	       	return 0;
	}
        s++;
    }
    return 1;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("%s arg1 arg2 ...\n", argv[0]);
        return 1;
    }
    
    int sum = 0;
    
    printf("Strings:\n");
    for (int i = 1; i < argc; i++) {
        if (is_number(argv[i])) {
            sum += atoi(argv[i]);
        }
    else {
            printf("%s\n", argv[i]);
        }
    }
    
    printf("\nSum: %d\n", sum);
    
    return 0;
}
