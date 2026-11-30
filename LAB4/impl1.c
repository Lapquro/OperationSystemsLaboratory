#include <math.h>
#include "contracts.h"

#define MAX_STEPS 100000000LL

/*Реализация №1: метод (левых) прямоугольников.
 *Отрезок делится на n частей шириной h <= step,
 *площадь под графиком на каждой части = sin(левый край) * h.*/
float sin_integral(float a, float b, float step) {
    if (!(step > 0.0f) || !isfinite(a) || !isfinite(b)) return NAN;
    if (a == b) return 0.0f;

    double len = (double)b - (double)a;
    double steps = ceil(fabs(len) / step);
    if (steps > MAX_STEPS) return NAN;

    long long n = (long long)steps;
    double h = len / n;
    double sum = 0.0;
    for (long long i = 0; i < n; i++) {
        sum += sin(a + i * h);
    }
    return (float)(sum * h);
}

/* Реализация №1: e = (1 + 1/x)^x */
float e(int x) {
    if (x < 1) return NAN;
    return (float)pow(1.0 + 1.0 / x, x);
}
