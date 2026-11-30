#include <stdio.h>
#include <math.h>
#include "contracts.h"

/*Программа №1: библиотека libimpl1.so подключается на этапе линковки.
 *Адреса функций sin_integral и e разрешает динамический загрузчик
 *при запуске программы, переключить реализацию нельзя.*/

static void print_help(void) {
    printf("Commands:\n");
    printf("  1 A B step  - integral of sin(x) on [A, B]\n");
    printf("  2 x         - number e\n");
    printf("  0           - switch implementation (program 2 only)\n");
}

int main(void) {
    char line[256];
    printf("Program 1: libimpl1.so is linked at compile time\n");
    print_help();

    while (fgets(line, sizeof(line), stdin) != NULL) {
        int cmd;
        char extra;
        if (sscanf(line, "%d", &cmd) != 1) {
            if (sscanf(line, " %c", &extra) == 1) printf("Unknown command\n");
            continue;
        }

        if (cmd == 0) {
            printf("Switching is not supported: program 1 uses only libimpl1.so\n");
        } else if (cmd == 1) {
            float a, b, step;
            if (sscanf(line, "%d %f %f %f %c", &cmd, &a, &b, &step, &extra) != 4) {
                printf("Usage: 1 A B step\n");
                continue;
            }
            float res = sin_integral(a, b, step);
            if (isnan(res)) printf("Error: step must be > 0 and not too small\n");
            else printf("sin_integral(%g, %g, %g) = %f\n", a, b, step, res);
        } else if (cmd == 2) {
            int x;
            if (sscanf(line, "%d %d %c", &cmd, &x, &extra) != 2) {
                printf("Usage: 2 x\n");
                continue;
            }
            float res = e(x);
            if (isnan(res)) printf("Error: invalid x for this implementation\n");
            else printf("e(%d) = %f\n", x, res);
        } else {
            printf("Unknown command\n");
        }
    }
    return 0;
}
