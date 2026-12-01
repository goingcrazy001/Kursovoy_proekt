
#include "calculations.h"
#include <math.h>

void welcome()
{
	printf("\n");
	printf("====================================================\n");
	printf("   Мониторинг реактора: концентрация кислорода (O2)\n");
	printf("----------------------------------------------------\n");
	printf("  Система преобразования показаний реактора\n");
	printf("  Математическая модель: Q = f(X)\n");
	printf("----------------------------------------------------\n");
	printf("  Допустимый диапазон X: %.0f - %.0f %%\n", low_limit, high_limit);
	printf("----------------------------------------------------\n");
	printf("  Введите концентрацию кислорода X (%%): ");
}
double calc_q(double X) {
	if (X < a) {
		X = b * sqrt(X - a + c) + b;
	}
	else if (X >= a && X <= d) {
		X = a * (X - f) + g;
	}
	else if (X > d) {
		X = e * log(X - d + a) + h;
	}
	return X;
}


void result()
{
	double X;
	if (scanf("%lf", &X) != 1) {
		printf("\n  Ошибка, введено не число!\n");
		return;
	}
	if (X >= low_limit && X <= high_limit) {
		double Q = calc_q(X);
		printf("\n  Результат Q(X): %.2lf", Q);
		printf("\n  Состояние процесса: %s\n", state_name(control_q(Q)));
	}
	else {
		printf("\n  Ошибка, введенное число лежит не в заданном диапазоне\n");
	}
}

int is_valid_x(double X)
{
	return X >= low_limit && X <= high_limit;
}

int control_q(double Q)
{
	double diff = Q - q_base;                 // отклонение от 50
	double limit = q_tolerance * q_base;      // 1.5

	if (fabs(diff) <= limit) {
		return state_normal;                  // отклонение допустимое: вернуть 0
	}
	if (diff < 0) {
		return state_low;                    // Q меньше 50: вернуть 1 
	}
	return state_high;                       // Q больше 50: вернуть 2
}

const char* state_name(int state)
{
	if (state == state_normal) {
		return "НОРМА";
	}
	if (state == state_low) {
		return "ТРЕВОГА: Q ниже нормы";
	}
	return "ТРЕВОГА: Q выше нормы";
}

void print_test(double X, double manual_q)
{
	if (is_valid_x(X) == 0) {
		printf("  X = %5.2lf | ОШИБКА: X вне диапазона, Q не вычисляется\n", X);
		return;
	}
	double Q = calc_q(X);
	const char* check;
	if (fabs(Q - manual_q) <= 0.005) {    // разница не больше 0.005
		check = "совпадает";
	}
	else {
		check = "РАСХОЖДЕНИЕ";
	}
	printf("  X = %5.2lf | Q = %5.2lf | вручную %5.2lf (%s) | %s\n",
		X, Q, manual_q, check, state_name(control_q(Q)));
}

void run_tests()
{
	double test_x[] = { 4.50,  3.25,  10.00, 3.75,  5.25,  3.74,  5.26,  1.50 };
	double manual_q[] = { 50.00, 47.50, 66.44, 48.50, 51.50, 48.48, 51.52, 8.54 };  // Q вычисленное вручную для соответственных X
	int count = sizeof(test_x) / sizeof(test_x[0]);   // число элементов

	printf("\n----------------------------------------------------\n");
	printf("                 Тестовые значения\n");
	printf("----------------------------------------------------\n");
	for (int i = 0; i < count; i++) {
		print_test(test_x[i], manual_q[i]);
	}
	print_test(0.50, 0.0);   // пример недопустимого значения
}

int read_line(FILE* in, char* line, int size)
{
	if (fgets(line, size, in) == NULL) {
		return 0;
	}
	for (int i = 0; line[i] != '\0'; i++) {
		if (line[i] == '\n') {
			line[i] = '\0';
		}
	}
	return 1;
}

void open_file(const char* name, int only_alarms)
{
	FILE* in = fopen(name, "r");
	if (in == NULL) {
		printf("  Ошибка: не удалось открыть файл %s\n", name);
		return;
	}
	char line[100]; // место для одной строки
	char extra;     // место для лишнего символа если он окажется после числа
	double X;
	int count = 0; // счетчик записей
	while (read_line(in, line, 100) == 1) {
		if (line[0] == '\0') {           // пустая строка
			continue;
		}
		count++;

		if (sscanf(line, "%lf %c", &X, &extra) != 1) {
			printf("  %d) ОШИБКА: это не число\n", count);
			continue;
		}
		if (is_valid_x(X) == 0) {
			printf("  %d) X = %.2lf ОШИБКА: вне диапазона\n", count, X);
			continue;
		}

		double Q = calc_q(X);
		int state = control_q(Q);

		if (only_alarms == 0 || state != state_normal) {
			printf("  %d) X = %.2lf  Q = %.2lf  %s\n", count, X, Q, state_name(state));
		}
	}

	if (count == 0) {
		printf("  Файл пуст\n");
	}
	else {
		printf("  Конец файла. Записей: %d\n", count);
	}
	fclose(in);
}

void show_menu(const char* file_name)
{
	printf("\n  Файл: %s\n", file_name);
	printf("  1 - обработать файл\n");
	printf("  2 - выбрать другой файл\n");
	printf("  3 - показывать всё / только тревоги\n");
	printf("  4 - ввести X вручную\n");
	printf("  5 - тесты\n");
	printf("  0 - выход\n");
	printf("  Ваш выбор: ");
}