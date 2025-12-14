#include <stdio.h>

int main() {
    FILE* f = fopen("newfile.dat", "rb");
    double a, b;
    fread(&a, sizeof(double), 1, f);
    fread(&b, sizeof(double), 1, f);
    fclose(f);
    printf("%lf %lf\n", a, b); // 5.5 1.1
    return 0;
}
