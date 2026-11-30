<div align="center">

<img src="https://capsule-render.vercel.app/api?type=waving&color=00c8ff&height=150&section=header&text=OS%20Lab%20%7C%20Shared%20Libraries&fontSize=45&fontAlignY=35&animation=twinkling" width="100%"/>

<p align="center">
  <img src="https://img.shields.io/badge/C23-%2300599C.svg?style=for-the-badge&logo=c&logoColor=white" alt="C23" />
  <img src="https://img.shields.io/badge/CMake-%23008FBA.svg?style=for-the-badge&logo=cmake&logoColor=white" alt="CMake" />
  <img src="https://img.shields.io/badge/Linux-FCC624?style=for-the-badge&logo=linux&logoColor=black" alt="Linux" />
  <img src="https://img.shields.io/badge/ELF-.so%20%2B%20dlopen-success?style=for-the-badge" alt="ELF .so + dlopen" />
</p>

</div>

---

## 💡 О проекте

Лабораторная работа №4 по курсу **«Операционные системы»**: создание **динамических библиотек** и их использование двумя способами: на этапе линковки и во время выполнения программы через интерфейс загрузчика (`dlopen`).

**Ключевые концепции под капотом:**
* 📦 Разделяемые библиотеки `.so`: `-fPIC`, `-shared`
* 🔗 Связывание при линковке: `NEEDED`, `RUNPATH ($ORIGIN)`, PLT/GOT
* 🔌 Загрузка во время работы: `dlopen`, `dlsym`, `dlclose`, `dlerror`
* 🔍 Анализ: `ldd`, `readelf`, `nm`, `LD_DEBUG`, `strace`

---

## 🎯 Вариант 5: Постановка задачи

Обе библиотеки реализуют одни и те же **контракты** (`contracts.h`):

| Функция | Сигнатура | `libimpl1.so` | `libimpl2.so` |
| :--- | :--- | :--- | :--- |
| Интеграл sin(x) на [A, B] с шагом e | `float sin_integral(float a, float b, float e);` | метод прямоугольников | метод трапеций |
| Число e | `float e(int x);` | (1 + 1/x)^x | Σ 1/n!, n = 0 … x |

🛠 **Команды пользователя (для обеих программ):**
1. `1 A B step` — вызвать `sin_integral(A, B, step)`
2. `2 x` — вызвать `e(x)`
3. `0` — переключить реализацию (только в программе №2)

*Ошибочный ввод (неизвестная команда, лишние или недостающие аргументы, шаг ≤ 0, недопустимый x) обрабатывается, и программа продолжает работу. Выход — `Ctrl+D`.*

---

## 🏗 Архитектура

```mermaid
flowchart LR
    H[contracts.h] -.-> I1[libimpl1.so<br/>прямоугольники, 1+1/x ^ x]
    H -.-> I2[libimpl2.so<br/>трапеции, сумма 1/n!]
    P1[prog1] -- "линковка: -limpl1<br/>NEEDED + RUNPATH" --> I1
    P2[prog2] -- "dlopen ./libimpl1.so" --> I1
    P2 -- "команда 0: dlopen ./libimpl2.so<br/>затем dlclose старой" --> I2
    I1 --> M[libm.so.6]
    I2 --> M
```

### 📂 Файлы

| Файл | Назначение |
| :--- | :--- |
| `contracts.h` | Контракты: имена и сигнатуры функций |
| `impl1.c` / `impl2.c` | Реализации №1 и №2 → `libimpl1.so` / `libimpl2.so` |
| `prog1.c` | Программа №1: `libimpl1.so` подключена при линковке |
| `prog2.c` | Программа №2: загрузка через `dlopen`/`dlsym`, переключение командой `0` |
| `test.c` | Тесты обеих библиотек |
| `отчет_Lab4.docx` | Отчёт: теория, протокол, `strace`, исследование |

---

## 🛠 Сборка

**Требования:** `CMake` (минимум `4.2`), компилятор C с поддержкой **C23**, Linux/WSL.

```bash
mkdir cmake-build-debug && cd cmake-build-debug
cmake ..
make
```

Либо вручную через gcc:

```bash
gcc -fPIC -shared -O2 -Wall -Wextra impl1.c -o libimpl1.so -lm
gcc -fPIC -shared -O2 -Wall -Wextra impl2.c -o libimpl2.so -lm
gcc -O2 -Wall -Wextra prog1.c -L. -limpl1 -Wl,-rpath,'$ORIGIN' -o prog1
gcc -O2 -Wall -Wextra prog2.c -ldl -o prog2
gcc -O2 -Wall -Wextra test.c -ldl -lm -o test
```

> ⚠️ `prog2` ищет библиотеки по относительным путям `./libimpl1.so` и `./libimpl2.so`, поэтому запускать его нужно из папки, где лежат `.so`.

---

## 🚀 Запуск

```bash
./prog1    # всегда libimpl1.so
./prog2    # libimpl1.so, команда 0 переключает на libimpl2.so и обратно
./test     # проверка обеих библиотек
```

---

## 🧪 Интерактивные тесты

<details>
<summary><b>🟢 Программа №1</b> <i>(Нажмите, чтобы развернуть)</i></summary>

```text
1 0 1.5707963 0.01
sin_integral(0, 1.5708, 0.01) = 0.995021
2 1000
e(1000) = 2.716924
0
Switching is not supported: program 1 uses only libimpl1.so
1 0 1 0
Error: step must be > 0 and not too small
```
</details>

<details>
<summary><b>🔵 Программа №2 с переключением</b> <i>(Нажмите, чтобы развернуть)</i></summary>

```text
Current library: ./libimpl1.so (rectangles, (1 + 1/x)^x)
1 0 1.5707963 0.01
sin_integral(0, 1.5708, 0.01) = 0.995021
2 10
e(10) = 2.593742
0
Switched to ./libimpl2.so (trapezoids, sum of 1/n!)
1 0 1.5707963 0.01
sin_integral(0, 1.5708, 0.01) = 0.999992
2 10
e(10) = 2.718282
```
</details>

<details>
<summary><b>🔴 Ошибки загрузки</b> <i>(Нажмите, чтобы развернуть)</i></summary>

```text
$ ./prog1_norpath          # собрана без -rpath
error while loading shared libraries: libimpl1.so: cannot open shared object file
$ cd .. && ./LAB4/prog2    # запуск не из папки с библиотеками
dlopen error: ./libimpl1.so: cannot open shared object file
```
</details>

---

## 🔬 Что видно в strace

| | Программа №1 | Программа №2 |
| :--- | :--- | :--- |
| Когда открывается `libimpl1.so` | загрузчиком до `main` (поиск по `RUNPATH`) | в `main` при `dlopen("./libimpl1.so")` |
| `NEEDED` в ELF | `libimpl1.so`, `libc.so.6` | только `libc.so.6` |
| Переключение | — | `openat ./libimpl2.so` → `mmap` ×4 → `munmap` старой |
| `libm.so.6` | загружается как зависимость при старте | загружается с первой `.so`, при переключении остаётся (счётчик ссылок) |

## 📊 Точность

| Шаг e (∫ sin на [0, π/2]) | Прямоугольники | Трапеции |
| :---: | :---: | :---: |
| 0.1 | 0.9501 (ошибка 5·10⁻²) | 0.99920 (8·10⁻⁴) |
| 0.01 | 0.9950 (5·10⁻³) | 0.9999918 (8·10⁻⁶) |
| 0.001 | 0.9995 (5·10⁻⁴) | 0.9999999 (6·10⁻⁸) |

Ошибка прямоугольников — O(h), трапеций — O(h²). Ряд Σ 1/n! даёт точность float уже при x = 10, а (1 + 1/x)^x — только при x ≈ 10⁶.

Подробности, полный `strace` и анализ — в [`отчет_Lab4.docx`](отчет_Lab4.docx).

<br>
<div align="center">
  <i>Разработано в рамках курса Операционных Систем 💻</i>
</div>
