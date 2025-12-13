#include <stdio.h>
#include <ctype.h>
#include <string.h>

void remove_extra_spaces(char* str) {
    char* dst = str;
    char* src = str;
    int space = 0;
    while (*src && isspace((unsigned char)*src)){
	    src++;
    }
    while (*src) {
        if (isspace((unsigned char)*src)) {
            if (!space) {
                *dst++ = ' ';
                space = 1;
            }
        }
       	else {
            *dst++ = *src;
            space = 0;
        }
        src++;
    }
    if (dst > str && *(dst - 1) == ' ') dst--;
    *dst = '\0';
}
int main() {
    char str[1000];
    printf("Введите строку (можно с лишними пробелами): ");
    fgets(str, sizeof(str), stdin);
    str[strcspn(str, "\n")] = '\0';
    printf("До: \"%s\"\n", str);
    remove_extra_spaces(str);
    printf("После: \"%s\"\n", str);
    return 0;
}
