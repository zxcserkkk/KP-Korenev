/*
 * Автор: Коренев Сергей Дмитриевич бИД-261
 * Основы программирования и алгоритмизация
 * Тема КП: "Разработка программы анализа функций"
 * Вариант 13
 *
 * Условие варианта:
 *   Y(x) = arctg(b*x) / (1 + sin(x)*sin(x))
 *   V(x) = x*x*tg(x),               если -2 <= x <= 2
 *          exp(x+1) + sqrt(x*x*x),   если x > 2
 *          sin(x*x) + log|x|,        если x < -2
 *
 * Программа должна:
 *  1) считать Y(x) и V(x) в заданной точке;
 *  2) строить таблицу значений на промежутке с шагом h
 *     (отрезок, интервал или полуинтервал);
 *  3) рисовать график функции в консоли;
 *  4) считать значения для набора x, для 10 точек с шагом
 *     и для N случайных точек промежутка;
 *  5) решать индивидуальное задание - искать подмножество чисел
 *     с заданной суммой.
 *
 * Функции программы:
 *  func_y      - считает Y(x)
 *  func_v      - считает V(x), признак ОДЗ записывает в g_ok
 *  func_count  - считает число точек таблицы
 *  func_tabl   - заполняет таблицу значений, возвращает число точек
 *  func_minmax - ищет минимум и максимум среди точек в ОДЗ,
 *               возвращает 1, если такие точки есть, и 0, если нет
 *  func_subset - ищет подмножество с заданной суммой
 *
 * Ввод и вывод делает main, память выделяет main,
 * функции только считают.
 */

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define EPS 1e-9 /* допуск для сравнения вещественных чисел */

int g_ok;      /* 1 - точка попала в ОДЗ, 0 - нет */

double func_y(double x, double b);
double func_v(double x, double b);
int func_count(double xn, double xk, double h, int kind);
int func_tabl(double (*f)(double, double), double b, double xn,
	double h, int kind, int n, double* px, double* pres, int* pok);
int func_minmax(double* pres, int* pok, int n, double* pmin, double* pmax);
int func_subset(int* mas, int n, int sum, int* mask);

int main() {
	double b, x, y, xn, xk, h, t;
	double ymin, ymax, xmin, xmax;
	double* px, * pres;
	int* pok, * pmas, * pmask;
	int n, i, j, k, col, kind, choice, fn, sum;

	setlocale(LC_CTYPE, ".UTF-8");
	srand((unsigned)time(NULL));
	g_ok = 1;

	printf(" +----------------------------------------------------+\n");
	printf(" |                                                    |\n");
	printf(" |        Курсовой проект по дисциплине ОПиА          |\n");
	printf(" |                                                    |\n");
	printf(" |  Тема: Разработка программы анализа функций        |\n");
	printf(" |  Выполнил: Коренев С.Д., бИД-261                   |\n");
	printf(" |  Вариант 13                                        |\n");
	printf(" |                                                    |\n");
	printf(" |  Задание:                                          |\n");
	printf(" |    Y(x) = arctg(b*x) / (1 + sin(x)*sin(x))         |\n");
	printf(" |    V(x) = | x*x*tg(x),           если -2 <= x <= 2 |\n");
	printf(" |           | exp(x+1)+sqrt(x*x*x), если x > 2       |\n");
	printf(" |           | sin(x*x)+log|x|,      если x < -2      |\n");
	printf(" |                                                    |\n");
	printf(" +----------------------------------------------------+\n");
	printf("(Дробные числа вводите через точку)\n");
	printf("Введите коэффициент b функции Y: ");
	scanf("%lf", &b);

	for (;;) {
		printf("\n---------------------- МЕНЮ ----------------------\n");
		printf(" Значения в точке:  1 - Y(x)         2 - V(x)\n");
		printf(" Таблицы значений:  3 - Y(x)         4 - V(x)\n");
		printf(" График:            5 - Y, V или обе\n");
		printf(" Наборы значений:   6 - набор x      7 - 10 значений    8 - случайные x\n");
		printf(" Индивидуальное задание: 9\n");
		printf(" Завершение работы: 0\n");
		printf("-------------------------------------------------\n");
		printf("Ваш выбор: ");
		scanf("%d", &choice);

		switch (choice) {
		case 1: /* Y(x) в точке */
			printf("Введите x: ");
			scanf("%lf", &x);
			printf("Y(%.4lf) = %.4lf\n", x, func_y(x, b));
			break;

		case 2: /* V(x) в точке */
			printf("Введите x: ");
			scanf("%lf", &x);
			y = func_v(x, b);
			if (g_ok == 1)
				printf("V(%.4lf) = %.4lf\n", x, y);
			else
				printf("x = %.4lf не входит в ОДЗ\n", x);
			break;

		case 3: /* таблица Y(x) */
		case 4: /* таблица V(x) */
			printf("Введите начало промежутка: ");
			scanf("%lf", &xn);
			printf("Введите конец промежутка: ");
			scanf("%lf", &xk);
			if (xn > xk) {
				t = xn;
				xn = xk;
				xk = t;
			}
			if (xk - xn <= 0) {
				printf("Промежуток пустой\n");
				break;
			}
			printf("Вид промежутка:\n");
			printf("1 - отрезок [xn; xk]\n");
			printf("2 - интервал (xn; xk)\n");
			printf("3 - полуинтервал [xn; xk)\n");
			printf("4 - полуинтервал (xn; xk]\n");
			printf("Ваш выбор: ");
			scanf("%d", &kind);
			if (kind < 1 || kind > 4) {
				printf("Нет такого вида промежутка\n");
				break;
			}
			printf("Введите шаг: ");
			scanf("%lf", &h);
			if (h <= 0) {
				printf("Шаг должен быть больше 0\n");
				break;
			}
			n = func_count(xn, xk, h, kind);
			if (n <= 0) {
				printf("Нет точек с таким шагом\n");
				break;
			}
			px = (double*)malloc(n * sizeof(double));
			pres = (double*)malloc(n * sizeof(double));
			pok = (int*)malloc(n * sizeof(int));
			if (px == NULL || pres == NULL || pok == NULL) {
				printf("Не хватило памяти\n");
				free(px);
				free(pres);
				free(pok);
				break;
			}
			if (choice == 3)
				func_tabl(func_y, b, xn, h, kind, n, px, pres, pok);
			else
				func_tabl(func_v, b, xn, h, kind, n, px, pres, pok);
			if (choice == 3)
				printf("Таблица Y(x)\n");
			else
				printf("Таблица V(x)\n");
			printf(" |    x     |   f(x)    | \n");
			for (i = 0; i < n; i++) {
				if (pok[i] == 1)
					printf(" | %8.3lf | %9.4lf | \n", px[i], pres[i]);
				else
					printf(" | %8.3lf | %9s | \n", px[i], "вне ОДЗ");
			}
			free(px);
			free(pres);
			free(pok);
			break;

		case 5: /* график */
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
			printf("Введите начало промежутка: ");
			scanf("%lf", &xn);
			printf("Введите конец промежутка: ");
			scanf("%lf", &xk);
			if (xn > xk) {
				t = xn;
				xn = xk;
				xk = t;
			}
			if (xk - xn <= 0) {
				printf("Промежуток пустой\n");
				break;
			}
			printf("Введите шаг: ");
			scanf("%lf", &h);
			if (h <= 0) {
				printf("Шаг должен быть больше 0\n");
				break;
			}
			for (k = 0; k < 2; k++) {
				if (k == 0 && fn != 1 && fn != 3)
					continue;
				if (k == 1 && fn != 2 && fn != 3)
					continue;
				n = func_count(xn, xk, h, 1);
				if (n <= 0) {
					printf("Нет точек с таким шагом\n");
					break;
				}
				px = (double*)malloc(n * sizeof(double));
				pres = (double*)malloc(n * sizeof(double));
				pok = (int*)malloc(n * sizeof(int));
				if (px == NULL || pres == NULL || pok == NULL) {
					printf("Не хватило памяти\n");
					free(px);
					free(pres);
					free(pok);
					break;
				}
				if (k == 0)
					func_tabl(func_y, b, xn, h, 1, n, px, pres, pok);
				else
					func_tabl(func_v, b, xn, h, 1, n, px, pres, pok);
				if (func_minmax(pres, pok, n, &ymin, &ymax) == 0) {
					printf("Нет точек в ОДЗ\n");
					free(px);
					free(pres);
					free(pok);
					continue;
				}
				if (k == 0)
					printf("\nГрафик Y(x)\n");
				else
					printf("\nГрафик V(x)\n");
				printf("Значения по оси y: от %.3lf до %.3lf\n", ymin, ymax);
				printf("Ось y направлена вправо: слева %.3lf, справа %.3lf\n",
					ymin, ymax);
				printf("Ось x направлена вниз\n");
				for (i = 0; i < n; i++) {
					printf("%8.3lf |", px[i]);
					if (pok[i] == 0) {
						printf("вне ОДЗ\n");
						continue;
					}
					col = 0;
					if (ymax != ymin)
						col = (int)((pres[i] - ymin) / (ymax - ymin) * 59); /* 59 - последняя из 60 колонок */
					for (j = 0; j < col; j++)
						printf(" ");
					printf("*\n");
				}
				free(px);
				free(pres);
				free(pok);
			}
			break;

		case 6: /* набор значений */
			printf("Какую функцию считать? 1 - Y, 2 - V: ");
			scanf("%d", &fn);
			if (fn != 1 && fn != 2) {
				printf("Нет такой функции\n");
				break;
			}
			printf("Сколько будет x? ");
			scanf("%d", &n);
			if (n <= 0) {
				printf("Число значений должно быть больше 0\n");
				break;
			}
			printf(" |    x     |   f(x)    | \n");
			for (i = 0; i < n; i++) {
				printf("x%d = ", i + 1);
				scanf("%lf", &x);
				if (fn == 1)
					y = func_y(x, b);
				else
					y = func_v(x, b);
				if (g_ok == 1)
					printf(" | %8.3lf | %9.4lf | \n", x, y);
				else
					printf(" | %8.3lf | %9s | \n", x, "вне ОДЗ");
			}
			break;

		case 7: /* 10 значений с шагом */
			printf("Какую функцию считать? 1 - Y, 2 - V: ");
			scanf("%d", &fn);
			if (fn != 1 && fn != 2) {
				printf("Нет такой функции\n");
				break;
			}
			printf("Введите начало xn: ");
			scanf("%lf", &xn);
			printf("Введите шаг h: ");
			scanf("%lf", &h);
			if (h <= 0) {
				printf("Шаг должен быть больше 0\n");
				break;
			}
			n = func_count(xn, xn + 9 * h, h, 1); /* 10 точек - это 9 шагов */
			px = (double*)malloc(n * sizeof(double));
			pres = (double*)malloc(n * sizeof(double));
			pok = (int*)malloc(n * sizeof(int));
			if (px == NULL || pres == NULL || pok == NULL) {
				printf("Не хватило памяти\n");
				free(px);
				free(pres);
				free(pok);
				break;
			}
			if (fn == 1)
				func_tabl(func_y, b, xn, h, 1, n, px, pres, pok);
			else
				func_tabl(func_v, b, xn, h, 1, n, px, pres, pok);
			printf(" |    x     |   f(x)    | \n");
			for (i = 0; i < n; i++) {
				if (pok[i] == 1)
					printf(" | %8.3lf | %9.4lf | \n", px[i], pres[i]);
				else
					printf(" | %8.3lf | %9s | \n", px[i], "вне ОДЗ");
			}
			free(px);
			free(pres);
			free(pok);
			break;

		case 8: /* случайные x */
			printf("Какую функцию считать? 1 - Y, 2 - V: ");
			scanf("%d", &fn);
			if (fn != 1 && fn != 2) {
				printf("Нет такой функции\n");
				break;
			}
			printf("Сколько будет x? ");
			scanf("%d", &n);
			if (n <= 0) {
				printf("Число значений должно быть больше 0\n");
				break;
			}
			printf("Введите xmin и xmax: ");
			scanf("%lf", &xmin);
			scanf("%lf", &xmax);
			if (xmax < xmin) {
				t = xmin;
				xmin = xmax;
				xmax = t;
			}
			printf(" |    x     |   f(x)    | \n");
			for (i = 0; i < n; i++) {
				x = xmin + (xmax - xmin) * rand() / RAND_MAX;
				if (fn == 1)
					y = func_y(x, b);
				else
					y = func_v(x, b);
				if (g_ok == 1)
					printf(" | %8.3lf | %9.4lf | \n", x, y);
				else
					printf(" | %8.3lf | %9s | \n", x, "вне ОДЗ");
			}
			break;

		case 9: /* индивидуальное задание */
			printf("\nИндивидуальное задание: поиск подмножества с заданной суммой\n");
			printf("Сколько чисел? ");
			scanf("%d", &n);
			if (n <= 0) {
				printf("Число элементов должно быть больше 0\n");
				break;
			}
			pmas = (int*)malloc(n * sizeof(int));
			pmask = (int*)calloc(n, sizeof(int));
			if (pmas == NULL || pmask == NULL) {
				printf("Не хватило памяти\n");
				free(pmas);
				free(pmask);
				break;
			}
			for (i = 0; i < n; i++) {
				printf("число %d = ", i + 1);
				scanf("%d", &pmas[i]);
			}
			printf("Заданная сумма: ");
			scanf("%d", &sum);
			if (func_subset(pmas, n, sum, pmask) == 1) {
				printf("Найдено подмножество: ");
				for (i = 0; i < n; i++) {
					if (pmask[i] == 1)
						printf("%d ", pmas[i]);
				}
				printf("\n");
			}
			else {
				printf("Подмножества с суммой %d нет\n", sum);
			}
			free(pmas);
			free(pmask);
			break;

		case 0: /* выход */
			printf("Работа завершена\n");
			return 0;

		default:
			printf("Нет такого пункта\n");
			break;
		}
	}
	return 0;
}

/* ---------- математические функции ---------- */

/* Считает Y(x) = arctg(b*x) / (1 + sin(x)*sin(x)).
   x - аргумент, b - коэффициент из варианта.
   Записывает в g_ok 1 (Y определена всегда).
   Возвращает значение функции. */
double func_y(double x, double b) {
	double s = sin(x);

	g_ok = 1;
	return atan(b * x) / (1 + s * s);
}

/* Считает V(x) по варианту 13. x - аргумент, b не используется
   (нужен, чтобы тип совпадал с func_y для указателя на функцию).
   Если точка не входит в ОДЗ, записывает в g_ok 0 и возвращает 0,
   иначе в g_ok 1 и возвращает значение функции.
   Границы x = 2 и x = -2 сравниваются с допуском EPS: из-за
   погрешности вычислений точка таблицы может получиться,
   например, 2.000000000000001. ОДЗ тангенса проверяется по
   |cos(x)| < EPS, потому что cos(pi/2) в double не равен нулю. */
double func_v(double x, double b) {
	g_ok = 1;
	if (x > 2 + EPS)
		return exp(x + 1) + sqrt(x * x * x);
	if (x >= -2 - EPS) {
		if (fabs(cos(x)) < EPS) {
			g_ok = 0;
			return 0;
		}
		return x * x * tan(x);
	}
	return sin(x * x) + log(fabs(x));
}

/* ---------- таблица значений ---------- */

/* Считает, сколько точек попадёт в таблицу на промежутке
   с заданным шагом. xn, xk - границы, h - шаг, kind - вид
   промежутка (1 - отрезок, 2 - интервал, 3 - [xn; xk),
   4 - (xn; xk]). Возвращает число точек или 0, если шаг неверный. */
int func_count(double xn, double xk, double h, int kind) {
	double x, limit;
	int n;

	if (h <= 0 || kind < 1 || kind > 4)
		return 0;
	x = (kind == 2 || kind == 4) ? xn + h : xn;
	limit = (kind == 1 || kind == 4) ? xk + 1e-9 : xk - 1e-9; /* 1e-9 - чтобы последняя точка не потерялась */
	n = 0;
	while (x + n * h <= limit)
		n++;
	return n;
}

/* Заполняет таблицу значений функции f на промежутке.
   f - указатель на функцию, b - коэффициент, xn - начало,
   h - шаг, kind - вид промежутка, n - число точек.
   px, pres, pok - массивы, выделенные в main:
   px - точки x, pres - значения f(x), pok - признак ОДЗ.
   Возвращает число заполненных точек. */
int func_tabl(double (*f)(double, double), double b, double xn,
	double h, int kind, int n, double* px, double* pres, int* pok) {
	double x;
	int i;

	x = (kind == 2 || kind == 4) ? xn + h : xn;
	for (i = 0; i < n; i++) {
		px[i] = x + i * h;
		pres[i] = f(px[i], b);
		pok[i] = g_ok;
	}
	return n;
}

/* Ищет минимум и максимум среди точек, попавших в ОДЗ.
   pres - значения, pok - признаки ОДЗ, n - число точек.
   Найденные минимум и максимум записывает в pmin и pmax.
   Возвращает 1, если в ОДЗ есть хотя бы одна точка, и 0 иначе. */
int func_minmax(double* pres, int* pok, int n,
	double* pmin, double* pmax) {
	int i, found = 0;

	for (i = 0; i < n; i++) {
		if (pok[i] == 0)
			continue;
		if (found == 0 || pres[i] < *pmin)
			*pmin = pres[i];
		if (found == 0 || pres[i] > *pmax)
			*pmax = pres[i];
		found = 1;
	}
	return found;
}

/* ---------- поиск подмножества с заданной суммой ---------- */

/* Перебирает все наборы из чисел mas (их n) и ищет набор,
   сумма которого равна sum. mask[i] == 1 - число mas[i] взято.
   Пустой набор не рассматривается. Если набор найден, он остаётся
   в mask и функция возвращает 1, иначе возвращает 0. */
int func_subset(int* mas, int n, int sum, int* mask) {
	int i, s;

	for (i = 0; i < n; i++)
		mask[i] = 0;
	if (n <= 0)
		return 0;
	mask[0] = 1; /* пустой набор пропускаем */

	do {
		s = 0;
		for (i = 0; i < n; i++)
			if (mask[i] == 1)
				s = s + mas[i];
		if (s == sum)
			return 1;
		for (i = 0; i < n && mask[i] == 1; i++)
			mask[i] = 0; /* перенос в следующий разряд */
		if (i < n)
			mask[i] = 1;
	} while (i < n); /* i == n - все наборы перебраны */

	return 0;
}