#include <stdio.h>
#include <math.h>
#include <dlfcn.h>

/*Программа №2: библиотеки загружаются во время работы через dlopen.
 *Программа знает только относительные пути к библиотекам и контракты
 *(имена и сигнатуры функций). Команда 0 переключает реализацию.*/

typedef float (*sin_integral_t)(float, float, float);
typedef float (*e_t)(int);

static const char *lib_paths[] = {"./libimpl1.so", "./libimpl2.so"};
static const char *lib_desc[] = {
    "rectangles, (1 + 1/x)^x",
    "trapezoids, sum of 1/n!"
};

static void *handle = NULL;
static sin_integral_t sin_integral_ptr = NULL;
static e_t e_ptr = NULL;
static int current = -1;

/* Загружает библиотеку с номером idx. Старая библиотека выгружается
 * только после успешной загрузки новой, чтобы при ошибке программа
 * продолжила работать со старой. */
static int load_library(int idx) {
    void *new_handle = dlopen(lib_paths[idx], RTLD_LAZY);
    if (new_handle == NULL) {
        fprintf(stderr, "dlopen error: %s\n", dlerror());
        return -1;
    }

    dlerror(); /* сбрасываем старую ошибку */
    sin_integral_t new_sin = (sin_integral_t)dlsym(new_handle, "sin_integral");
    e_t new_e = (e_t)dlsym(new_handle, "e");
    const char *err = dlerror();
    if (err != NULL || new_sin == NULL || new_e == NULL) {
        fprintf(stderr, "dlsym error: %s\n", err ? err : "symbol is NULL");
        dlclose(new_handle);
        return -1;
    }

    if (handle != NULL && dlclose(handle) != 0) {
        fprintf(stderr, "dlclose error: %s\n", dlerror());
    }
    handle = new_handle;
    sin_integral_ptr = new_sin;
    e_ptr = new_e;
    current = idx;
    return 0;
}

static void print_help(void) {
    printf("Commands:\n");
    printf("  1 A B step  - integral of sin(x) on [A, B]\n");
    printf("  2 x         - number e\n");
    printf("  0           - switch implementation\n");
}

int main(void) {
    if (load_library(0) != 0) return 1;
    printf("Program 2: libraries are loaded at runtime (dlopen)\n");
    printf("Current library: %s (%s)\n", lib_paths[current], lib_desc[current]);
    print_help();

    char line[256];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int cmd;
        char extra;
        if (sscanf(line, "%d", &cmd) != 1) {
            if (sscanf(line, " %c", &extra) == 1) printf("Unknown command\n");
            continue;
        }

        if (cmd == 0) {
            if (sscanf(line, "%d %c", &cmd, &extra) != 1) {
                printf("Usage: 0\n");
                continue;
            }
            if (load_library(1 - current) == 0) {
                printf("Switched to %s (%s)\n", lib_paths[current], lib_desc[current]);
            } else {
                printf("Switch failed, still using %s\n", lib_paths[current]);
            }
        } else if (cmd == 1) {
            float a, b, step;
            if (sscanf(line, "%d %f %f %f %c", &cmd, &a, &b, &step, &extra) != 4) {
                printf("Usage: 1 A B step\n");
                continue;
            }
            float res = sin_integral_ptr(a, b, step);
            if (isnan(res)) printf("Error: step must be > 0 and not too small\n");
            else printf("sin_integral(%g, %g, %g) = %f\n", a, b, step, res);
        } else if (cmd == 2) {
            int x;
            if (sscanf(line, "%d %d %c", &cmd, &x, &extra) != 2) {
                printf("Usage: 2 x\n");
                continue;
            }
            float res = e_ptr(x);
            if (isnan(res)) printf("Error: invalid x for this implementation\n");
            else printf("e(%d) = %f\n", x, res);
        } else {
            printf("Unknown command\n");
        }
    }

    if (handle != NULL) dlclose(handle);
    return 0;
}
