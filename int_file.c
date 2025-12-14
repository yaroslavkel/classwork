#include <stdio.h>
#include <stdlib.h>
int max(const int* numbers,int count){
	int max = numbers[0];
	for (int i = 0; i < count; i++){
		if (numbers[i] > max){
			max = numbers[i];
		}
	}
	return max;
}
int count_even(const int* numbers, int count){
	int even_count = 0;
	for (int i = 0; i < count; i++){
		if (abs(numbers[i]) % 2 == 0){
			even_count++;
		}
	}
	return even_count;
}
int is_prog(const int* numbers, int count){
	if (count <=2){
		return 1;
	}
	int diff = numbers[1] - numbers[0];
	for (int i = 2; i < count; i++){
		if (numbers[i] - numbers[i - 1] != diff){
			return 0;
		}
	}
	return 1;
}
int is_up(const int* numbers, int count){
	for (int i = 0; i < count - 1; i++){
		if (numbers[i] > numbers[i + 1]){
			return 0;
		}
	}
	return 1;
}
int is_perfect_square(int n){
	if (n < 0){
		return 0;
	}
	if (n == 0 || n == 1){
		return 1;
	}
	int left = 1;
	int right = n;
	while (left <= right){
		int mid = left + (right - left) / 2;
		long square = (long)mid * mid;
		if (square == n){
			return 1;
		}
		if (square < n){
			left = mid + 1;
		}
		else {
			right = mid - 1;
		}
	}
	return 0;
}
int perf_sq(const int* numbers, int count){
	int sq_c = 0;
	for (int i = 0; i < count; i++){
		if (is_perfect_square(numbers[i])){
			sq_c++;
		}
	}
	return sq_c;
}
void write_results_to_file(const char* filename, const int* numbers, int count, const char* input_filename) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        printf("Can't create output file\n");
        return;
    }

    fprintf(file, "Analysis of file: %s\n", input_filename);
    fprintf(file, "===============================\n\n");

    int max_val = max(numbers, count);
    fprintf(file, "1. Maximum number: %d\n", max_val);

    int even_count = count_even(numbers, count);
    fprintf(file, "2. Even numbers count: %d\n", even_count);
    int is_ap = is_prog(numbers, count);
    if (is_ap){
        fprintf(file, "3. Is a progression\n");
    }
    else {
        fprintf(file, "3. Not a progression\n");
    }

    int is_inc = is_up(numbers, count);
    fprintf(file, "4. Increasing sequence: %s\n",
            is_inc ? "YES" : "NO");

    int squares_count = perf_sq(numbers, count);
    fprintf(file, "5. Perfect squares count: %d\n", squares_count);

    fprintf(file, "\nAll numbers (%d total):\n", count);
    for (int i = 0; i < count; i++) {
        fprintf(file, "%d ", numbers[i]);
    }
    fprintf(file, "\n");

    fclose(file);
    printf("Results saved to: %s\n", filename);
}
int* read_mode(const char* filename, int* count) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("File not found\n");
        return NULL;
    }
    int capacity = 10;
    *count = 0;
    int* arr = NULL;
    arr = malloc(capacity * sizeof(int));
    int num;
    while (fscanf(file, "%d", &num) == 1){
	    if (*count >= capacity){
		    capacity *= 2;
		    arr = realloc(arr, capacity * sizeof(int));
	    }
	    arr[(*count)++] = num;
    }
    arr = realloc(arr, *count * sizeof(int));
    return arr;
    fclose(file);
}
int main(){
	int count;
	int* numbers = read_mode("numbers.txt", &count);
	write_results_to_file("result.txt", numbers, count, "numbers.txt");
	return 0;
}
