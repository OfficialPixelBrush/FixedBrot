#include <stdio.h>
#include <stdint.h>

// Maximum decimal bits
const int8_t decimals = 5;
// All decimal bits
const int8_t maxDec = (0x1 << decimals);

// Complex number struct
struct complex {
	int8_t r,i;
};
typedef struct complex cplx;

// Add two complex numbers
static inline cplx ComplexAdd(cplx x, cplx y) {
	cplx result;
	result.r = x.r + y.r;
	result.i = x.i + y.i;
	return result;
}

// Take a complex number to the power of 2
static inline cplx ComplexPower(cplx a) {
	cplx result;
	result.r = (a.r * a.r - a.i * a.i) >> decimals;
	result.i = (a.r * a.i) >> (decimals - 1);
	return result;
}

// Maximum number of iterations
const uint8_t iterations = 0xFF;

// Test if a given position is part of the mandelbrot set
static inline int Mandeltest(int8_t x, int8_t y) {
	cplx c;
	c.r = x;
	c.i = y;

	cplx z;
	z.r = 0;
	z.i = 0;

	for (uint8_t i = 0; i < iterations; i++) {
		z = ComplexPower(z);
		z = ComplexAdd(z,c);
		// Calculate distance
		int16_t mag = (z.r*z.r + z.i*z.i);
		if (mag > (2*2)*(maxDec*maxDec)) {
			return 0;
		}
	}
	return 1;
}

int main() {
	for (int8_t y = 127; ; y--) {
		for (int8_t x = -128; ; x++) {
			if (Mandeltest(x,y)) {
				printf("*");
			} else {
				printf(".");
			}
			if (x == 127) break;
		}
		printf("\n");
		if (y == -128) break;
	}
	return 0;
}
