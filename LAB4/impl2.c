#include <math.h>
#include "contracts.h"

#define MAX_STEPS 100000000LL

/*Реализация №2: метод трапеций.
 *На каждой части площадь = (sin(левый край) + sin(правый край)) / 2 * h.*/
float sin_integral(float a, float b, float step) {
    if (!(step > 0.0f) || !isfinite(a) || !isfinite(b)) return NAN;
    if (a == b) return 0.0f;

    double len = (double)b - (double)a;
    double steps = ceil(fabs(len) / step);
    if (steps > MAX_STEPS) return NAN;

    long long n = (long long)steps;
    double h = len / n;
    double sum = (sin(a) + sin(b)) / 2.0;
    for (long long i = 1; i < n; i++) {
        sum += sin(a + i * h);
    }
    return (float)(sum * h);
}

/*Реализация №2: e = сумма 1/n! для n от 0 до x*/
float e(int x) {
    if (x < 0) return NAN;
    double sum = 1.0;   /*слагаемое при n = 0*/
    double term = 1.0;  /*текущее 1/n!*/
    for (int n = 1; n <= x; n++) {
        term /= n;      /* 1/n! = 1/(n-1)! / n */
        if (term == 0.0) break;/* дальше слагаемые уже не меняют сумму */
        sum += term;
    }
    return (float)sum;
}
