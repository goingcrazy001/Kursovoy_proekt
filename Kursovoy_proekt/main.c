#include <stdio.h>
#include <locale.h>
#include <math.h>

#define a 2.0
#define b 5.0
#define c 1.0
#define d 7.0
#define e 4.0
#define f 4.5
#define g 50.0
#define h 60.0
#define low_limit 1.0
#define high_limit 21.0
#define q_base 50.0       // Q0
#define q_tolerance 0.03  // 3 %
#define state_normal 0   // норма
#define state_low 1      // Q ниже нормы
#define state_high 2     // Q выше нормы


void welcome();
double calc_q(double X);
void result();
int is_valid_x(double X);
int control_q(double Q);
const char* state_name(int state);
void print_test(double X, double manual_q);
void run_tests();
int read_line(FILE* in, char* line, int size);
void open_file(const char* name);
void show_menu();

char file_name[100] = "test.txt";
int only_alarms = 0;  //показывать все, если 1, то показывать только тревоги


int main(void) {
	setlocale(LC_ALL, "RUS");
	setlocale(LC_NUMERIC, "C");   // дробные числа пишутся с точкой

	char line[100];
	int choice = -1;

	while (choice != 0) {         // повторять, пока не выбран выход
		show_menu();
		if (read_line(stdin, line, 100) == 0) {
			break;
		}
		choice = -1;
		sscanf(line, "%d", &choice);

		if (choice == 1) {
			open_file(file_name);
		}
		else if (choice == 2) {
			printf("  Имя файла: ");
			read_line(stdin, file_name, 100);
		}
		else if (choice == 3) {
			only_alarms = !only_alarms;      // 0 станет 1, а 1 станет 0
			printf("  Режим изменён\n");
		}
		else if (choice == 4) {
			welcome();
			result();
			read_line(stdin, line, 100);     // убрать Enter после scanf
		}
		else if (choice == 5) {
			run_tests();
		}
		else if (choice != 0) {
			printf("  Нет такого пункта\n");
		}
	}
	return 0;
}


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
		X = b * sqrt(X - a + c)+b;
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

void open_file(const char* name)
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

void show_menu()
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