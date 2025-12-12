#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
char* change_registr(char* str){
	int len = strlen(str);
	char* new_str = malloc((len + 1) * sizeof(char));
	for (int i = 0; i < len; i++){
	       if (isupper(str[i])){
		       new_str[i] = tolower(str[i]);
		}
		else if (islower(str[i])){
			new_str[i] = toupper(str[i]);
		}
	       else{
		       new_str[i] = str[i];
		}
	}
	new_str[len] = '\0';
	return new_str;
}
int main(){
	char input[513];
	printf("Put string with length less then 512 symbols: ");
	fgets(input, sizeof(input), stdin);
	input[strcspn(input, "\n")] = '\0';
	char* result = change_registr(input);
	printf("Your result: %s\n", result);
	free( result);
	return 0;
}
	
