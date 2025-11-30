#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
int get_count_symbol(const char* str, const char symbol){
	int c = 0;
	const char* ptr = str;
	while ((ptr = strchr(ptr, symbol)) != NULL){
		c++;
		ptr++;
	}
	return c;
}
int main() {
    char str[100];
    char symbol;
    
    printf("Введите строку: ");
    fgets(str, sizeof(str), stdin);
    
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
    
    printf("Введите символ для поиска: ");
    scanf("%c", &symbol);
    
    int count = get_count_symbol(str, symbol);
    printf("Символ '%c' встречается %d раз(а) в строке\n", symbol, count);
    
    return 0;
}
