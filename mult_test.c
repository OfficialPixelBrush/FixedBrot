#include <stdio.h>
#include <stdint.h>

uint16_t mult(uint8_t a, uint8_t b) {
    uint8_t rH = 0;
    uint8_t rL = 0;
    if (a == 0) return 0;
    if (b == 0) return 0;
    while (a > 0) {
        a--;
        if (rL + b > 0xFF) rH++;
        rL += b;
    }
    return (rH << 8) | rL;
}

int main() {
    uint8_t a = 12;
    uint8_t b = 253;
    printf("%d * %d = %d\n", (int)a, (int)b, (int)(mult(a,b)));
    printf("%d * %d = %d\n", (int)a, (int)b, (int)(a*b));
    return 0;
}