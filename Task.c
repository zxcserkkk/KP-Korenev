/*
* Автор: Коренев Сергей Дмитриевич бИД-261
* Основы программирования и алгоритмизация
* Тема КП:"Разработка программы анализа функций"
* Вариант 13
*
* Условие варианта:
*   Y(x) = arctg(b*x) / (1 + sin(x)*sin(x))
*   V(x) = x*x*tg(x),               если -2 <= x <= 2
*          exp(x+1) + sqrt(x*x*x),   если x > 2
*          sin(x*x) + log|x|,        если x < -2
*
* Программа должна:
*   1) считать Y(x) и V(x) в заданной точке;
*   2) строить таблицу значений на интервале с шагом h;
*   3) рисовать график функции в консоли;
*
* Функции программы:
*   func_y      - считает Y(x)
*   func_v      - считает V(x) с проверкой ОДЗ
*   func_tabl   - заполняет таблицу значений на интервале
*   func_minmax - ищет минимум и максимум для графика
*   func_col    - переводит значение функции в номер столбца
*   func_graph  - рисует график одной функции
*   func_bounds - вводит границы интервала
*   func_step   - вводит шаг и проверяет его
*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <math.h>

#define N_MAX 100 /* макс число строк в таблице */
#define WIDTH 60 /* ширина графика в символах */
#define EPS 1e-9 /* точность сравнения вещественных чисел */
#define EXP_MAX 700 /* предел для показателя экспоненты */

/* прототипы функций */
int func_y(double x, double b, double* py);
int func_v(double x, double b, double* pv);
int func_tabl(int (*f)(double x, double b, double* py), double xn, double xk,
	double h, double b, double* px, double* pres, int* pok);
int func_minmax(double* pres, int* pok, int n, double* pmin, double* pmax);
int func_col(double y, double ymin, double ymax);
void func_graph(int (*f)(double x, double b, double* py), double xn, double xk,
	double h, double b);
void func_bounds(double* pxn, double* pxk);
double func_step(double xn, double xk);

/*
 * главная функция: вводит коэффициент b, показывает меню и вызывает
 * нужную функцию по номеру пункта
 */
int main() {
	double b;                          /* коэффициент функции Y */
	double x, res;                     /* аргумент и результат для пунктов 1-2 */
	double xn, xk, h;                  /* начало, конец интервала и шаг */
	double mas_x[N_MAX];               /* иксы таблицы */
	double mas_res[N_MAX];             /* значения функции */
	int mas_ok[N_MAX];                 /* 1 - посчитано, 0 - вне ОДЗ */
	int n;                             /* число точек в таблице */
	int choice;                        /* выбранный пункт меню */
	int i;
	int fn;                            /* какую функцию считать */

	/* русские буквы в консоли; числа остаются с точкой */
	setlocale(LC_CTYPE, ".UTF-8");
	printf(" ****************************************************\n");
	printf(" *                                                  *\n");
	printf(" *        Курсовой проект по дисциплине ОПиА        *\n");
	printf(" *                                                  *\n");
	printf(" * Тема: Разработка программы анализа функций       *\n");
	printf(" * Выполнил: Коренев С.Д., бИД-261                  *\n");
	printf(" * Вариант 13                                       *\n");
	printf(" *                                                  *\n");
	printf(" * Задание:                                         *\n");
	printf(" *   Y(x) = arctg(b*x) / (1 + sin(x)*sin(x))        *\n");
	printf(" *   V(x) = | x*x*tg(x),         если -2 <= x <= 2  *\n");
	printf(" *          | exp(x+1)+sqrt(x*x*x), если x > 2      *\n");
	printf(" *          | sin(x*x)+log|x|,    если x < -2       *\n");
	printf(" *                                                  *\n");
	printf(" ****************************************************\n");
	printf("Дробные числа вводите через точку, например: 0.5 \n");
	printf("Введите коэффициент b функции Y: ");
	scanf("%lf", &b);
	do {
		printf("\n------------------- МЕНЮ -------------------\n");
		printf(" 1 - значение Y(x) в точке      4 - таблица V(x)\n");
		printf(" 2 - значение V(x) в точке      5 - график (Y, V или обе)\n");
		printf(" 3 - таблица Y(x)               0 - завершение работы\n");
		printf("--------------------------------------------\n");
		printf("Ваш выбор:");
		if (scanf("%d", &choice) != 1)
			choice = 0;
		switch (choice) {
		case 1:                        /* Y в точке */
			printf("Введите x: ");
			scanf("%lf", &x);
			func_y(x, b, &res);
			printf("Y(%.4lf) = %.4lf\n", x, res);
			break;
		case 2:                        /* V в точке */
			printf("Введите x: ");
			scanf("%lf", &x);
			if (func_v(x, b, &res) == 1)
				printf("V(%.4lf) = %.4lf\n", x, res);
			else
				printf("x = %.4lf не входит в ОДЗ\n", x);
			break;
		case 3:                        /* таблица Y */
			func_bounds(&xn, &xk);
			h = func_step(xn, xk);
			n = func_tabl(func_y, xn, xk, h, b, mas_x, mas_res, mas_ok);
			if (n == 0) {
				printf("Нет точек: проверьте интервал и шаг\n");
			}
			else {
				printf(" |    x     |    Y(x)   | \n");
				for (i = 0; i < n; i++) {
					if (mas_ok[i] == 1)
						printf(" | %8.3lf | %11.4lf | \n", mas_x[i], mas_res[i]);
					else
						printf(" | %8.3lf | %11s | \n", mas_x[i], "вне ОДЗ");
				}
			}
			break;
		case 4:                        /* таблица V */
			func_bounds(&xn, &xk);
			h = func_step(xn, xk);
			n = func_tabl(func_v, xn, xk, h, b, mas_x, mas_res, mas_ok);
			if (n == 0) {
				printf("Нет точек: проверьте интервал и шаг\n");
			}
			else {
				printf(" |    x     |    V(x)   | \n");
				for (i = 0; i < n; i++) {
					if (mas_ok[i] == 1)
						printf(" | %8.3lf | %11.4lf | \n", mas_x[i], mas_res[i]);
					else
						printf(" | %8.3lf | %11s | \n", mas_x[i], "вне ОДЗ");
				}
			}
			break;
		case 5:                        /* график */
			printf("Какую функцию рисовать?\n");
			printf("1 - Y\n");
			printf("2 - V\n");
			printf("3 - обе\n");
			printf("Ваш выбор: ");
			scanf("%d", &fn);
			if (fn < 1 || fn > 3) {
				printf("Нет такого пункта\n");
				break;
			}
			func_bounds(&xn, &xk);
			h = func_step(xn, xk);
			if (fn == 1 || fn == 3) {
				printf("\nГрафик Y(x)\n");
				func_graph(func_y, xn, xk, h, b);
			}
			if (fn == 2 || fn == 3) {
				printf("\nГрафик V(x)\n");
				func_graph(func_v, xn, xk, h, b);
			}
			break;
		case 0:                        /* выход */
			printf("Работа завершена\n");
			break;
		default:
			printf("Нет такого пункта\n");
			break;
		}
	} while (choice != 0);
	return 0;
}

/*
 * считает Y(x) = arctg(b*x) / (1 + sin(x)*sin(x))
 * x - аргумент, b - коэффициент
 * py - адрес для результата
 * возвращает 1: функция определена при любом x
 */
int func_y(double x, double b, double* py) {
	double s; /* синус аргумента */

	s = sin(x);
	*py = atan(b * x) / (1 + s * s);
	return 1;
}

/*
 * считает кусочную функцию V(x):
 *   x*x*tg(x),                 если -2 <= x <= 2
 *   exp(x + 1) + sqrt(x*x*x),  если x > 2
 *   sin(x*x) + log|x|,         если x < -2
 * x - аргумент, pv - адрес для результата
 * b не используется, нужен для совпадения с типом указателя
 * возвращает 1, если x входит в ОДЗ; 0, если нет
 */
int func_v(double x, double b, double* pv) {
	if (x > 2) {
		if (x + 1 > EXP_MAX)
			return 0;
		*pv = exp(x + 1) + sqrt(x * x * x);
		return 1;
	}
	if (x >= -2) {
		if (fabs(cos(x)) < EPS)
			return 0;
		*pv = x * x * tan(x);
		return 1;
	}
	*pv = sin(x * x) + log(fabs(x));
	return 1;
}

/*
 * заполняет таблицу значений функции f на интервале от xn до xk с шагом h
 * f - указатель на функцию, которая считает Y или V
 * b - коэффициент функции
 * px, pres, pok - массивы иксов, значений и признаков ОДЗ
 * возвращает количество посчитанных точек
 */
int func_tabl(int (*f)(double x, double b, double* py), double xn, double xk,
	double h, double b, double* px, double* pres, int* pok) {
	int n = 0; /* число посчитанных точек */
	double x; /* текущий аргумент */

	if (h <= 0)
		return 0;
	x = xn;
	while (x <= xk + h / 2 && n < N_MAX) {
		px[n] = x;
		pok[n] = f(x, b, &pres[n]);
		n++;
		x = x + h;
	}
	return n;
}

/*
 * ищет наименьшее и наибольшее значение функции в таблице
 * pres, pok - массивы значений и признаков ОДЗ, n - число точек
 * pmin, pmax - адреса для минимума и максимума
 * возвращает число точек, входящих в ОДЗ
 */
int func_minmax(double* pres, int* pok, int n, double* pmin, double* pmax) {
	int k = 0; /* хорошие точки */
	int i = 0; /* счётчик для цикла */

	for (i = 0; i < n; i++) {
		if (pok[i] == 0)
			continue;
		if (k == 0) {
			*pmin = pres[i];
			*pmax = pres[i];
		}
		else {
			if (pres[i] < *pmin)
				*pmin = pres[i];
			if (pres[i] > *pmax)
				*pmax = pres[i];
		}
		k++;
	}
	return k;
}

/*
 * переводит значение функции в номер столбца для графика
 * y - значение, ymin и ymax - границы значений на графике
 * возвращает номер столбца от 0 до WIDTH - 1
 */
int func_col(double y, double ymin, double ymax) {
	if (ymax == ymin)
		return 0;
	return (int)((y - ymin) / (ymax - ymin) * (WIDTH - 1));
}

/*
 * рисует график одной функции: для каждой точки печатает аргумент
 * и звёздочку в столбце, пропорциональном значению функции
 * f - указатель на функцию, xn, xk - границы интервала, h - шаг
 * b - коэффициент функции
 */
void func_graph(int (*f)(double x, double b, double* py), double xn, double xk,
	double h, double b) {
	double mas_x[N_MAX]; /* иксы графика */
	double mas_res[N_MAX]; /* значения функции */
	int mas_ok[N_MAX]; /* признаки ОДЗ */
	double ymin, ymax; /* границы значений */
	int n; /* число точек */
	int i, j, col, k;

	n = func_tabl(f, xn, xk, h, b, mas_x, mas_res, mas_ok);
	k = func_minmax(mas_res, mas_ok, n, &ymin, &ymax);
	if (k == 0) {
		printf("Нет точек для графика\n");
		return;
	}
	for (i = 0; i < n; i++) {
		printf("%8.3lf |", mas_x[i]);
		if (mas_ok[i] == 0) {
			printf("вне ОДЗ\n");
			continue;
		}
		col = func_col(mas_res[i], ymin, ymax);
		for (j = 0; j < col; j++)
			printf(" ");
		printf("*\n");
	}
}

/*
 * вводит начало и конец интервала
 * если границы введены наоборот, меняет их местами
 * pxn, pxk - адреса начала и конца интервала
 */
void func_bounds(double* pxn, double* pxk) {
	double t; /* временная переменная для обмена */

	*pxn = 0;
	*pxk = 10;
	printf("Введите начало интервала: ");
	scanf("%lf", pxn);
	printf("Введите конец интервала: ");
	scanf("%lf", pxk);
	if (*pxn > *pxk) {
		t = *pxn;
		*pxn = *pxk;
		*pxk = t;
	}
	if (*pxn == *pxk) {
		printf("Границы совпали, беру интервал от 0 до 10\n");
		*pxn = 0;
		*pxk = 10;
	}
}

/*
 * вводит шаг таблицы и проверяет, что он больше нуля
 * и не больше длины интервала
 * xn, xk - границы интервала, возвращает правильный шаг
 */
double func_step(double xn, double xk) {
	double h; /* шаг */
	int c; /* символ для очистки плохого ввода */

	printf("Введите шаг: ");
	while (scanf("%lf", &h) != 1 || h <= 0 || h > xk - xn) {
		while ((c = getchar()) != '\n' && c != EOF)
			;
		if (c == EOF)
			return 1.0;
		printf("Шаг должен быть больше 0 и не больше %.2lf\n", xk - xn);
		printf("Введите шаг: ");
	}
	if ((xk - xn) / h > N_MAX - 1)
		printf("Шаг маленький: таблица будет не длиннее %d строк\n", N_MAX);
	return h;
}