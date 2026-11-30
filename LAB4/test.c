#include <stdio.h>
#include <math.h>
#include <dlfcn.h>


typedef float (*sin_integral_t)(float, float, float);
typedef float (*e_t)(int);

static int errors = 0;

static void check(const char *name, float got, double expected, double eps) {
    int ok;
    if (isnan(expected)) ok = isnan(got);
    else ok = !isnan(got) && fabs(got - expected) <= eps;
    printf("%-45s got %-12g expected %-12g %s\n", name, got, expected, ok ? "OK" : "ERROR");
    if (!ok) errors++;
}

int main(void) {
    const char *paths[] = {"./libimpl1.so", "./libimpl2.so"};
    const double half_pi = 1.57079632679489662;
    const double E_EXACT = 2.71828182845904524;

    for (int i = 0; i < 2; i++) {
        void *h = dlopen(paths[i], RTLD_NOW);
        if (h == NULL) {
            printf("dlopen error: %s\n", dlerror());
            return 1;
        }
        sin_integral_t si = (sin_integral_t)dlsym(h, "sin_integral");
        e_t ee = (e_t)dlsym(h, "e");
        if (si == NULL || ee == NULL) {
            printf("dlsym error: %s\n", dlerror());
            return 1;
        }
        printf("== %s ==\n", paths[i]);

        /* интеграл: точные значения считаются аналитически */
        check("integral [0, pi/2], step 0.001", si(0, half_pi, 0.001f), 1.0, 1e-3);
        check("integral [0, pi], step 0.001", si(0, 3.14159265f, 0.001f), 2.0, 1e-3);
        check("integral [pi/2, 0] (a > b)", si(half_pi, 0, 0.001f), -1.0, 1e-3);
        check("integral [-1, 1] (odd function)", si(-1, 1, 0.01f), 0.0, 1e-2);
        check("integral [1, 1] (a = b)", si(1, 1, 0.1f), 0.0, 0);
        check("integral, step = 0 (error)", si(0, 1, 0), NAN, 0);
        check("integral, step < 0 (error)", si(0, 1, -0.1f), NAN, 0);

        /* число e */
        if (i == 0) {
            check("e(1) = (1 + 1)^1", ee(1), 2.0, 1e-6);
            check("e(2) = 1.5^2", ee(2), 2.25, 1e-6);
            check("e(1000000)", ee(1000000), E_EXACT, 1e-5);
            check("e(0) (error)", ee(0), NAN, 0);
        } else {
            check("e(0) = 1/0!", ee(0), 1.0, 1e-6);
            check("e(2) = 1 + 1 + 1/2", ee(2), 2.5, 1e-6);
            check("e(20)", ee(20), E_EXACT, 1e-6);
            check("e(1000000000) (big x)", ee(1000000000), E_EXACT, 1e-6);
            check("e(-1) (error)", ee(-1), NAN, 0);
        }
        dlclose(h);
    }

    if (errors == 0) printf("all tests passed\n");
    else printf("failed tests: %d\n", errors);
    return errors != 0;
}
