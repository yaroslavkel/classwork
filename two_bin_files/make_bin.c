#include <stdio.h>

int main() {
    FILE* f = fopen("data.dat", "wb");
    double nums[] = {1.1, 2.2, 3.3, 4.4, 5.5};
    fwrite(nums, sizeof(double), 5, f);
    fclose(f);
    return 0;
}
