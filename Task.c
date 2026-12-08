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
*   2) строить таблицу значений на промежутке с шагом h
*      (отрезок, интервал или полуинтервал);
*   3) рисовать график функции в консоли;
*   4) считать значения для набора x, для 10 точек с шагом
*      и для N случайных точек промежутка;
*   5) решать индивидуальное задание - искать подмножество чисел
*      с заданной суммой.
*
* Функции программы:
*   func_y      - считает Y(x), возвращает число
*   func_v      - считает V(x), возвращает число
*   func_read   - читает число с клавиатуры с проверкой
*   func_tabl   - заполняет таблицу значений на промежутке
*   func_minmax - ищет минимум и максимум для графика
*   func_col    - переводит значение функции в номер столбца
*   func_subset - рекурсивно ищет подмножество с заданной суммой
*   func_task   - выполняет индивидуальное задание
*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define N_MAX 100 /* макс число строк в таблице */
#define WIDTH 60 /* ширина графика в символах */
#define EPS 1e-9 /* точность сравнения вещественных чисел */
#define EXP_MAX 700 /* предел для показателя экспоненты */
#define M_MAX 20 /* макс число чисел в индивидуальном задании */

/* признак того, что функцию удалось вычислить */
int g_ok;

/* признак того, что ввод закончился (EOF) */
int g_eof;

/* прототипы функций */
double func_y(double x, double b);
double func_v(double x, double b);
double func_read();
int func_tabl(double (*f)(double x, double b), double xn, double xk,
	double h, int kind, double b, double* px, double* pres, int* pok);
int func_minmax(double* pres, int* pok, int n, double* pmin, double* pmax);
int func_col(double y, double ymin, double ymax);
int func_subset(int* mas, int n, int pos, int sum, int* mask);
void func_task();

/*
 * главная функция: вводит данные, вызывает расчётные функции
 * и печатает таблицы и графики
 */
int main() {
	double b;                          /* коэффициент функции Y */
	double x, res;                     /* аргумент и результат для пунктов 1-2 */
	double xn, xk, h;                  /* начало, конец промежутка и шаг */
	int kind;                          /* вид промежутка 1-4 */
	double xmin, xmax;                 /* границы для случайных точек */
	double mas_x[N_MAX];               /* иксы таблицы */
	double mas_res[N_MAX];             /* значения функции */
	int mas_ok[N_MAX];                 /* 1 - посчитано, 0 - вне ОДЗ */
	double ymin, ymax;                 /* границы значений для графика */
	double (*f)(double x, double b);   /* какая функция считается */
	double (*fs[2])(double x, double b); /* обе функции для графика */
	int n;                             /* число точек в таблице */
	int choice;                        /* выбранный пункт меню */
	int fn;                            /* номер функции */
	int first, last;                   /* какие функции рисуем */
	int i, j, m, col, k;
	double t;                          /* временная переменная для обмена */

	/* русские буквы в консоли; числа остаются с точкой */
	setlocale(LC_CTYPE, ".UTF-8");
	srand((unsigned)time(NULL)); /* случайные точки при каждом запуске разные */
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
	b = func_read();
	do {
		printf("\n------------------- МЕНЮ -------------------\n");
		printf(" 1 - значение Y(x) в точке      5 - график (Y, V или обе)\n");
		printf(" 2 - значение V(x) в точке      6 - набор значений x\n");
		printf(" 3 - таблица Y(x)               7 - 10 значений с шагом\n");
		printf(" 4 - таблица V(x)               8 - случайные x\n");
		printf(" 9 - индивидуальное задание     0 - завершение работы\n");
		printf("--------------------------------------------\n");
		printf("Ваш выбор:");
		if (scanf("%d", &choice) != 1)
			choice = 0;
		switch (choice) {
			/* подзадача 1: пункты 1-5 */
		case 1:                        /* Y в точке */
			printf("Введите x: ");
			x = func_read();
			res = func_y(x, b);
			printf("Y(%.4lf) = %.4lf\n", x, res);
			break;
		case 2:                        /* V в точке */
			printf("Введите x: ");
			x = func_read();
			res = func_v(x, b);
			if (g_ok == 1)
				printf("V(%.4lf) = %.4lf\n", x, res);
			else
				printf("x = %.4lf не входит в ОДЗ\n", x);
			break;
		case 3:                        /* таблица Y */
			printf("Введите начало промежутка: ");
			xn = func_read();
			printf("Введите конец промежутка: ");
			xk = func_read();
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
			kind = (int)func_read();
			if (kind < 1 || kind > 4) {
				printf("Нет такого вида промежутка\n");
				break;
			}
			printf("Введите шаг: ");
			h = func_read();
			while (h <= 0 || h > xk - xn) {
				if (g_eof == 1)
					break;
				printf("Шаг должен быть больше 0 и не больше %.2lf\n", xk - xn);
				printf("Введите шаг: ");
				h = func_read();
			}
			if (g_eof == 1) {
				printf("Ввод завершён\n");
				break;
			}
			n = func_tabl(func_y, xn, xk, h, kind, b, mas_x, mas_res, mas_ok);
			if (n == 0) {
				printf("На промежутке нет точек с таким шагом\n");
			}
			else {
				printf("Таблица Y(x)\n");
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
			printf("Введите начало промежутка: ");
			xn = func_read();
			printf("Введите конец промежутка: ");
			xk = func_read();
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
			kind = (int)func_read();
			if (kind < 1 || kind > 4) {
				printf("Нет такого вида промежутка\n");
				break;
			}
			printf("Введите шаг: ");
			h = func_read();
			while (h <= 0 || h > xk - xn) {
				if (g_eof == 1)
					break;
				printf("Шаг должен быть больше 0 и не больше %.2lf\n", xk - xn);
				printf("Введите шаг: ");
				h = func_read();
			}
			if (g_eof == 1) {
				printf("Ввод завершён\n");
				break;
			}
			n = func_tabl(func_v, xn, xk, h, kind, b, mas_x, mas_res, mas_ok);
			if (n == 0) {
				printf("На промежутке нет точек с таким шагом\n");
			}
			else {
				printf("Таблица V(x)\n");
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
			fn = (int)func_read();
			if (fn < 1 || fn > 3) {
				printf("Нет такого пункта\n");
				break;
			}
			printf("Введите начало промежутка: ");
			xn = func_read();
			printf("Введите конец промежутка: ");
			xk = func_read();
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
			h = func_read();
			while (h <= 0 || h > xk - xn) {
				if (g_eof == 1)
					break;
				printf("Шаг должен быть больше 0 и не больше %.2lf\n", xk - xn);
				printf("Введите шаг: ");
				h = func_read();
			}
			if (g_eof == 1) {
				printf("Ввод завершён\n");
				break;
			}
			fs[0] = func_y;
			fs[1] = func_v;
			if (fn == 1) {
				first = 0;
				last = 0;
			}
			else if (fn == 2) {
				first = 1;
				last = 1;
			}
			else {
				first = 0;
				last = 1;
			}
			for (m = first; m <= last; m++) {
				n = func_tabl(fs[m], xn, xk, h, 1, b,
					mas_x, mas_res, mas_ok);
				k = func_minmax(mas_res, mas_ok, n, &ymin, &ymax);
				if (k == 0) {
					printf("Нет точек для графика\n");
					continue;
				}
				if (m == 0)
					printf("\nГрафик Y(x)\n");
				else
					printf("\nГрафик V(x)\n");
				printf("Значения по оси y: от %.3lf до %.3lf\n", ymin, ymax);
				printf("Ось y направлена вверх: сверху %.3lf, снизу %.3lf\n",
					ymax, ymin);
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
			break;
			/* подзадача 2: пункты 6-8 */
		case 6:                        /* набор значений x */
			printf("Какую функцию считать? 1 - Y, 2 - V: ");
			fn = (int)func_read();
			if (fn != 1 && fn != 2) {
				printf("Нет такой функции\n");
				break;
			}
			printf("Сколько будет x? ");
			n = (int)func_read();
			if (n < 1 || n > N_MAX) {
				printf("Неверное количество\n");
				break;
			}
			for (i = 0; i < n; i++) {
				printf("x%d = ", i + 1);
				mas_x[i] = func_read();
			}
			if (fn == 1)
				f = func_y;
			else
				f = func_v;
			for (i = 0; i < n; i++) {
				mas_res[i] = f(mas_x[i], b);
				mas_ok[i] = g_ok;
			}
			printf(" |    x     |    f(x)   | \n");
			for (i = 0; i < n; i++) {
				if (mas_ok[i] == 1)
					printf(" | %8.3lf | %11.4lf | \n", mas_x[i], mas_res[i]);
				else
					printf(" | %8.3lf | %11s | \n", mas_x[i], "вне ОДЗ");
			}
			break;
		case 7:                        /* 10 значений с шагом */
			printf("Какую функцию считать? 1 - Y, 2 - V: ");
			fn = (int)func_read();
			if (fn != 1 && fn != 2) {
				printf("Нет такой функции\n");
				break;
			}
			printf("Введите начало xn: ");
			xn = func_read();
			printf("Введите шаг h: ");
			h = func_read();
			if (h <= 0) {
				printf("Шаг должен быть больше 0\n");
				break;
			}
			if (fn == 1)
				f = func_y;
			else
				f = func_v;
			xk = xn + 9 * h;
			n = func_tabl(f, xn, xk, h, 1, b, mas_x, mas_res, mas_ok);
			printf(" |    x     |    f(x)   | \n");
			for (i = 0; i < n; i++) {
				if (mas_ok[i] == 1)
					printf(" | %8.3lf | %11.4lf | \n", mas_x[i], mas_res[i]);
				else
					printf(" | %8.3lf | %11s | \n", mas_x[i], "вне ОДЗ");
			}
			break;
		case 8:                        /* случайные x */
			printf("Какую функцию считать? 1 - Y, 2 - V: ");
			fn = (int)func_read();
			if (fn != 1 && fn != 2) {
				printf("Нет такой функции\n");
				break;
			}
			printf("Сколько будет x? ");
			n = (int)func_read();
			if (n < 1 || n > N_MAX) {
				printf("Неверное количество\n");
				break;
			}
			printf("Введите xmin и xmax: ");
			xmin = func_read();
			xmax = func_read();
			if (xmax < xmin) {
				t = xmin;
				xmin = xmax;
				xmax = t;
			}
			if (fn == 1)
				f = func_y;
			else
				f = func_v;
			for (i = 0; i < n; i++) {
				mas_x[i] = xmin + (xmax - xmin) * rand() / RAND_MAX;
				mas_res[i] = f(mas_x[i], b);
				mas_ok[i] = g_ok;
			}
			printf(" |    x     |    f(x)   | \n");
			for (i = 0; i < n; i++) {
				if (mas_ok[i] == 1)
					printf(" | %8.3lf | %11.4lf | \n", mas_x[i], mas_res[i]);
				else
					printf(" | %8.3lf | %11s | \n", mas_x[i], "вне ОДЗ");
			}
			break;
			/* подзадача 3: пункт 9 */
		case 9:                        /* индивидуальное задание */
			func_task();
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
 * возвращает вычисленное значение функции
 */
double func_y(double x, double b) {
	double s; /* синус аргумента */

	s = sin(x);
	g_ok = 1;
	return atan(b * x) / (1 + s * s);
}

/*
 * считает кусочную функцию V(x):
 *   x*x*tg(x),                 если -2 <= x <= 2
 *   exp(x + 1) + sqrt(x*x*x),  если x > 2
 *   sin(x*x) + log|x|,         если x < -2
 * x - аргумент, b не используется, нужен для совпадения типа
 * возвращает вычисленное значение, а в g_ok пишет 0,
 * если точка не входит в ОДЗ
 */
double func_v(double x, double b) {
	g_ok = 1;
	if (x > 2) {
		if (x + 1 > EXP_MAX) {
			g_ok = 0;
			return 0;
		}
		return exp(x + 1) + sqrt(x * x * x);
	}
	if (x >= -2) {
		if (fabs(cos(x)) < EPS) {
			g_ok = 0;
			return 0;
		}
		return x * x * tan(x);
	}
	return sin(x * x) + log(fabs(x));
}

/*
 * читает вещественное число с клавиатуры
 * если введено не число, выбрасывает плохой ввод и спрашивает снова
 * возвращает прочитанное число
 */
double func_read() {
	double v; /* введённое число */
	int c; /* символ для очистки плохого ввода */

	for (;;) {
		if (scanf("%lf", &v) != 1) {
			while ((c = getchar()) != '\n' && c != EOF)
				;
			if (c == EOF) {
				g_eof = 1;
				return 0;
			}
			printf("Нужно ввести число, повторите: ");
			continue;
		}
		c = getchar();
		if (c == ',') {
			while ((c = getchar()) != '\n' && c != EOF)
				;
			if (c == EOF) {
				g_eof = 1;
				return 0;
			}
			printf("Дробную часть отделяйте точкой, повторите: ");
			continue;
		}
		if (c != '\n' && c != EOF)
			ungetc(c, stdin);
		return v;
	}
}

/*
 * заполняет таблицу значений функции f на промежутке от xn до xk с шагом h
 * f - указатель на функцию, которая считает Y или V
 * kind - вид промежутка: 1 [xn;xk], 2 (xn;xk), 3 [xn;xk), 4 (xn;xk]
 * b - коэффициент функции
 * px, pres, pok - массивы иксов, значений и признаков ОДЗ
 * возвращает количество посчитанных точек
 */
int func_tabl(double (*f)(double x, double b), double xn, double xk,
	double h, int kind, double b, double* px, double* pres, int* pok) {
	int n = 0; /* число посчитанных точек */
	double x; /* текущий аргумент */
	double limit; /* граница, до которой идёт цикл */

	if (h <= 0 || kind < 1 || kind > 4)
		return 0;
	if (kind == 2 || kind == 4)
		x = xn + h;
	else
		x = xn;
	if (kind == 1 || kind == 4)
		limit = xk + EPS;
	else
		limit = xk - EPS;
	while (x <= limit && n < N_MAX) {
		px[n] = x;
		pres[n] = f(x, b);
		pok[n] = g_ok;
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
 * ищет подмножество чисел с заданной суммой (рекурсия)
 * mas, n - массив чисел и их количество, pos - текущая позиция
 * sum - остаток суммы, mask - маска выбранных чисел
 * возвращает 1, если подмножество найдено, 0 - если нет
 */
int func_subset(int* mas, int n, int pos, int sum, int* mask) {
	if (sum == 0)
		return 1;
	if (pos == n)
		return 0;
	if (func_subset(mas, n, pos + 1, sum - mas[pos], mask) == 1) {
		mask[pos] = 1;
		return 1;
	}
	return func_subset(mas, n, pos + 1, sum, mask);
}

/*
 * индивидуальное задание: вводит числа и сумму,
 * вызывает поиск подмножества и печатает ответ
 */
void func_task() {
	int mas[M_MAX]; /* введённые числа */
	int mask[M_MAX]; /* маска выбранных чисел */
	int n; /* сколько чисел ввели */
	int sum; /* заданная сумма */
	int i;

	printf("\nИндивидуальное задание: поиск подмножества с заданной суммой\n");
	printf("Сколько чисел (1-%d)? ", M_MAX);
	n = (int)func_read();
	if (n < 1 || n > M_MAX) {
		printf("Неверное количество\n");
		return;
	}
	for (i = 0; i < n; i++) {
		printf("число %d = ", i + 1);
		mas[i] = (int)func_read();
		mask[i] = 0;
	}
	printf("Заданная сумма: ");
	sum = (int)func_read();
	if (sum == 0) {
		printf("Сумма 0: подходит пустое подмножество\n");
		return;
	}
	if (func_subset(mas, n, 0, sum, mask) == 1) {
		printf("Найдено подмножество: ");
		for (i = 0; i < n; i++) {
			if (mask[i] == 1)
				printf("%d ", mas[i]);
		}
		printf("\n");
	}
	else {
		printf("Подмножества с суммой %d нет\n", sum);
	}
}