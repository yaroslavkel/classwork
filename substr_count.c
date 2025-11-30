#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int get_count_substr(const char* str, const char* substr){
	int c = 0;
	size_t substr_len = strlen(substr);
	const char* ptr = str;
	if (substr_len == 0){
		return 0;
	}
	while ((ptr = strstr(ptr, substr)) != NULL){
		c++;
		ptr+=substr_len;
	}
	return c;
}
int main(int argc, char** argv){
	if (argc < 2){
		printf("Missing substr\n");
		return 1;
	}
	char* substr = argv[1];
	char input[1024];
	printf("Put string: ");
	if (fgets(input, sizeof(input), stdin) == NULL){
		printf("String reading error\n");
		return 1;
	}
	size_t len = strlen(input);
	if (len > 0 && input[len - 1] == '\n'){
		input[len - 1] = '\0';
	}
	int count = get_count_substr(input, substr);
	printf("Substring \"%s\" count is %d in string:\n\"%s\"\n", substr, count, input);
	return 0;
}
