#ifndef CONTRACTS_H
#define CONTRACTS_H

/*Контракты варианта 5. Обе библиотеки (libimpl1.so и libimpl2.so)
 *экспортируют функции именно с такими именами и сигнатурами.*/

/*Интеграл sin(x) на отрезке [a, b] с шагом e */
float sin_integral(float a, float b, float e);

/*Приближённое значение числа e*/
float e(int x);

#endif
