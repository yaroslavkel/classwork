#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
char* all_low(const char* str, size_t len){
        char* new_str = malloc((len + 1) * sizeof(char));
        for ( int i = 0; i < len; i++){
                new_str[i] = tolower(str[i]);
        }
	new_str[len] = '\0';
	return new_str;
}
int main(){
	printf("Put string length:");
	size_t len;
	scanf("%ld", &len);
	while (getchar() != '\n');
	char* str = malloc((len + 1) * sizeof(char));
	printf("Put string(with given length):\n");
	fgets(str, len + 1, stdin);
	str[strcspn(str, "\n")] = '\0';
	char* new_str = all_low(str, len);
	printf("New string: %s\n",new_str);
	printf("Old strinhg: %s\n", str);
        free(new_str);
	free(str);
	return 0;
}	


	 
