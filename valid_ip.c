#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>

bool isValidIP(const char* ip) {
    if (ip == NULL || *ip == '\0') {
        return false;
    }
    
    int num = 0;
    int dotCount = 0;
    int digitCount = 0;
    const char* ptr = ip;
    
    while (*ptr) {
        if (*ptr != '.' && (*ptr < '0' || *ptr > '9')) {
            return false;
        }
        
        if (*ptr >= '0' && *ptr <= '9') {
            digitCount++;
            num = num * 10 + (*ptr - '0');
            if (num > 255) {
                return false;
            }
            if (digitCount > 1 && num == 0) {
                return false;
            }
        }
        if (*ptr == '.') {
            if (ptr == ip || *(ptr + 1) == '\0' || *(ptr + 1) == '.') {
                return false;
            }
            if (digitCount == 0) {
                return false;
            }
            
            dotCount++;
            num = 0;
            digitCount = 0;
        }
        
        ptr++;
    }
    if (dotCount != 3) {
        return false;
    }
    if (digitCount == 0) {
        return false;
    }
    
    return true;
}
/* void testIsValidIP() {
    assert(isValidIP("192.168.0.1") == true);
    assert(isValidIP("127.0.0.0") == true);
    assert(isValidIP("255.0.255.255") == true);
    assert(isValidIP("0.0.0.0") == true);
    assert(isValidIP("1.2.3.4") == true);
    assert(isValidIP("192.0.1") == false);        // только 3 октета
    assert(isValidIP("192.168.0.1.2") == false);  // 5 октетов
    assert(isValidIP("192.168.0.") == false);     // пустой последний октет
    assert(isValidIP(".192.168.0.1") == false);   // пустой первый октет
    assert(isValidIP("192.168.0.256") == false);  // октет > 255
    assert(isValidIP("192.168.0.-1") == false);   // отрицательный октет
    assert(isValidIP("192.168.0.01") == false);   // ведущий ноль
    assert(isValidIP("192.168.0.1a") == false);   // нечисловые символы
    assert(isValidIP("") == false);               // пустая строка
    assert(isValidIP("...") == false);            // только точки
    
    printf("Все тесты пройдены успешно!\n");
}*/

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Использование: %s <IP-адрес>\n", argv[0]);
        printf("Пример: %s 192.168.0.1\n", argv[0]);
        return 1;
    }
    
    const char* ip = argv[1];
    
    if (isValidIP(ip)) {
        printf("YES\n");
    } else {
        printf("NO\n");
    }
    return 0;
}
