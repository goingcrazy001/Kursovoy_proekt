#include "calculations.h"
#include <math.h>
#include <string.h>

// Вычисляет индикатор Q по кусочной функции варианта.
// Параметры: X - концентрация кислорода, % (от X_MIN до X_MAX).
// Возвращает: значение индикатора Q.
double calc_q(double X) {
	if (X < X_BRANCH1) {
		X = SQRT_CH * sqrt(X - X_BRANCH1 + SQRT_SHIFT) + SQRT_CH;
	}
	else if (X >= X_BRANCH1 && X <= X_BRANCH2) {
		X = X_BRANCH1 * (X - LINEAR_CENTER) + LINEAR_OFFSET;
	}
	else if (X > X_BRANCH2) {
		X = LOG_SCALE * log(X - X_BRANCH2 + X_BRANCH1) + LOG_OFFSET;
	}
	return X;
}

// Проверяет, входит ли X в допустимый диапазон.
// Параметры: X - проверяемое значение.
// Возвращает: 1, если X_MIN <= X <= X_MAX, иначе 0.
int is_valid_x(double X)
{
	return X >= X_MIN && X <= X_MAX;
}

// Определяет состояние процесса по отклонению Q от базового значения.
// Параметры: Q - значение индикатора.
// Возвращает: STATE_NORMAL, STATE_LOW или STATE_HIGH.
ProcessState control_q(double Q)
{
	double diff = Q - Q_BASE;                 // отклонение от базового значения
	double limit = Q_TOLERANCE * Q_BASE;      // допустимое отклонение

	if (fabs(diff) <= limit) {
		return STATE_NORMAL;
	}
	if (diff < 0) {
		return STATE_LOW;
	}
	return STATE_HIGH;
}

// Возвращает текстовое название состояния процесса.
// Параметры: state - состояние процесса.
// Возвращает: строку с названием состояния для вывода на экран и в файл.
const char* state_name(ProcessState state)
{
	if (state == STATE_NORMAL) {
		return "НОРМА";
	}
	if (state == STATE_LOW) {
		return "ТРЕВОГА: Q ниже нормы";
	}
	return "ТРЕВОГА: Q выше нормы";
}

// Читает одну строку из stdin и преобразует её в число.
// Параметры: out - адрес, куда записать прочитанное значение.
// Возвращает: 1, если прочитано число, 0 при ошибке ввода.
int read_x_from_stdin(double* out)
{
	char line[LINE_SIZE];
	char extra;
	if (read_line(stdin, line, LINE_SIZE) == 0) {
		return 0;
	}
	return sscanf(line, "%lf %c", out, &extra) == 1;
}

// Проверяет одно измерение, вычисляет Q и выводит результат на экран.
// Параметры: X - измеренная концентрация кислорода, %.
// Возвращает: ничего.
void report_measurement(double X)
{
	if (!is_valid_x(X)) {
		printf("\n  Ошибка, введенное число лежит не в заданном диапазоне\n");
		return;
	}
	double Q = calc_q(X);
	ProcessState state = control_q(Q);
	printf("\n  Результат Q(X): %.2lf", Q);
	printf("\n  Состояние процесса: %s\n", state_name(state));
}

// Вычисляет Q для набора тестовых X и сравнивает с ручным расчётом.
// Параметры: нет.
// Возвращает: ничего, результаты выводятся на экран.
void run_tests(void)
{
	double test_x[] = { 4.50,  3.25,  10.00, 3.75,  5.25,  3.74,  5.26,  1.50,  0.50 };
	double manual_q[] = { 50.00, 47.50, 66.44, 48.50, 51.50, 48.48, 51.52, 8.54, 0.0 };  // Q, вычисленное вручную
	int count = sizeof(test_x) / sizeof(test_x[0]);   // число элементов

	printf("\n----------------------------------------------------\n");
	printf("                 Тестовые значения\n");
	printf("----------------------------------------------------\n");
	for (int i = 0; i < count; i++) {
		double X = test_x[i];
		if (!is_valid_x(X)) {
			printf("  X = %5.2lf | ОШИБКА: X вне диапазона, Q не вычисляется\n", X);
			continue;
		}
		double Q = calc_q(X);
		const char* check = fabs(Q - manual_q[i]) <= 0.005 ? "совпадает" : "РАСХОЖДЕНИЕ";
		printf("  X = %5.2lf | Q = %5.2lf | вручную %5.2lf (%s) | %s\n",
			X, Q, manual_q[i], check, state_name(control_q(Q)));
	}
}

// Читает одну строку из потока и убирает символ перевода строки.
// Параметры: in - поток (файл или stdin); line - буфер для строки; size - размер буфера.
// Возвращает: 1, если строка прочитана, 0 при конце потока или ошибке.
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

// Записывает результат обработки одного измерения в файл отчёта.
// Параметры: out - открытый файл отчёта; index - номер записи;
// X - измерение; Q - индикатор; state - состояние процесса.
// Возвращает: ничего.
void log_result(FILE* out, int index, double X, double Q, ProcessState state)
{
	fprintf(out, "%d) X = %.2lf  Q = %.2lf  %s\n", index, X, Q, state_name(state));
}

// Построчно обрабатывает файл с измерениями: выводит результаты на экран
// (с учётом only_alarms) и записывает их в файл REPORT_NAME.
// Параметры: name - имя входного файла.
// Возвращает: ничего.
void open_file(const char* name)
{
	if (strcmp(name, REPORT_NAME) == 0) {
		printf("  Ошибка: файл отчёта совпадает с входным файлом\n");
		return;
	}
	FILE* in = fopen(name, "r");
	if (in == NULL) {
		printf("  Ошибка: не удалось открыть файл %s\n", name);
		return;
	}
	FILE* out = fopen(REPORT_NAME, "w");
	if (out == NULL) {
		printf("  Ошибка: не удалось открыть файл отчёта %s\n", REPORT_NAME);
		fclose(in);
		return;
	}

	char line[LINE_SIZE]; // место для одной строки
	char extra;           // место для лишнего символа, если он окажется после числа
	double X;
	int count = 0;        // счётчик записей
	while (read_line(in, line, LINE_SIZE) == 1) {
		if (line[0] == '\0') {   // пустая строка
			continue;
		}
		count++;

		if (sscanf(line, "%lf %c", &X, &extra) != 1) {
			printf("  %d) ОШИБКА: это не число\n", count);
			fprintf(out, "%d) ОШИБКА: это не число\n", count);
			continue;
		}
		if (is_valid_x(X)==0) {
			printf("  %d) X = %.2lf ОШИБКА: вне диапазона\n", count, X);
			fprintf(out, "%d) X = %.2lf ОШИБКА: вне диапазона\n", count, X);
			continue;
		}

		double Q = calc_q(X);
		ProcessState state = control_q(Q);
		log_result(out, count, X, Q, state);

		if (only_alarms==0 || state != STATE_NORMAL) {
			printf("  %d) X = %.2lf  Q = %.2lf  %s\n", count, X, Q, state_name(state));
		}
	}

	if (count == 0) {
		printf("  Файл пуст\n");
		fprintf(out, "Файл пуст\n");
	}
	else {
		printf("  Конец файла. Записей: %d\n", count);
		fprintf(out, "Конец файла. Записей: %d\n", count);
	}
	fclose(in);
	fclose(out);
	printf("  Отчёт записан в файл %s\n", REPORT_NAME);
}

// Выводит заголовок программы, текущие настройки и пункты меню.
// Параметры: current_file - имя выбранного входного файла.
// Возвращает: ничего.
void show_menu(const char* current_file)
{
	printf("\n====================================================\n");
	printf("   Мониторинг реактора: концентрация кислорода (O2)\n");
	printf("   Допустимый диапазон X: %.0f - %.0f %%\n", X_MIN, X_MAX);
	printf("----------------------------------------------------\n");
	printf("  Входной файл: %s | Отчёт: %s\n", current_file, REPORT_NAME);
	printf("  Показ: %s\n", only_alarms ? "только тревоги и ошибки" : "все записи");
	printf("----------------------------------------------------\n");
	printf("  1 - обработать файл\n");
	printf("  2 - выбрать другой файл\n");
	printf("  3 - показывать всё / только тревоги\n");
	printf("  4 - ввести X вручную\n");
	printf("  5 - тесты\n");
	printf("  0 - выход\n");
	printf("  Ваш выбор: ");
}