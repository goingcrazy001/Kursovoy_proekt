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

// Читает одну строку из потока посимвольно (getc) до '\n' или конца потока.
// Указатель на буфер нужен, чтобы вернуть прочитанную строку.
// Параметры: in - поток (файл или stdin); line - буфер для строки; size - размер буфера.
// Возвращает: 1, если строка прочитана (возможно, пустая), 0 при конце потока.
int read_line(FILE* in, char* line, int size)
{
	int c = getc(in);
	if (c == EOF) {
		return 0;
	}
	int length = 0;
	while (c != EOF && c != '\n') {
		if (length < size - 1) {
			line[length] = (char)c;
			length++;
		}
		c = getc(in);
	}
	line[length] = '\0';
	return 1;
}

// Проверяет, что строка - неотрицательное десятичное число: цифры и не более одной точки.
// Параметры: text - проверяемая строка.
// Возвращает: 1, если строка - число, иначе 0.
int is_number(const char* text)
{
	int digits = 0;   // сколько цифр
	int dots = 0;     // сколько точек

	for (int i = 0; text[i] != '\0'; i++) {
		if (text[i] >= '0' && text[i] <= '9') {
			digits++;
		}
		else if (text[i] == '.') {
			dots++;
		}
		else {
			return 0;   // любой другой символ - это не число
		}
	}
	return digits > 0 && dots <= 1;
}

// Переводит строку в число. Строка должна пройти проверку is_number.
// Все цифры собираются в одно число, затем оно делится на 10 столько раз,
// сколько цифр стоит после точки: "3.25" -> 325 / 100.
// Параметры: text - строка с числом.
// Возвращает: значение числа.
double parse_double(const char* text)
{
	double value = 0.0;
	double divisor = 1.0;   // 1, 10, 100, ... по числу знаков после точки
	int after_dot = 0;      // 1, когда точка уже встретилась

	for (int i = 0; text[i] != '\0'; i++) {
		if (text[i] == '.') {
			after_dot = 1;
		}
		else {
			value = value * 10.0 + (text[i] - '0');
			if (after_dot != 0) {
				divisor *= 10.0;
			}
		}
	}
	return value / divisor;
}

// Читает из stdin номер пункта меню.
// Параметры: нет.
// Возвращает: цифру 0-9; -1, если введено что-то другое; 0 (выход), если ввод закончился.
int read_menu_choice(void)
{
	char line[LINE_SIZE];
	if (read_line(stdin, line, LINE_SIZE) == 0) {
		return 0;
	}
	if (line[0] >= '0' && line[0] <= '9' && line[1] == '\0') {
		return line[0] - '0';
	}
	return -1;
}

// Выводит результат одного измерения в поток (на экран или в файл отчёта).
// Параметры: stream - поток вывода; index - номер записи (0 - без номера);
// X - измерение; Q - индикатор; state - состояние процесса.
// Возвращает: ничего.
void print_result(FILE* stream, int index, double X, double Q, ProcessState state)
{
	if (index > 0) {
		fprintf(stream, "  %d) ", index);
	}
	else {
		fprintf(stream, "  ");
	}
	fprintf(stream, "X = %.2lf  Q = %.2lf  %s\n", X, Q, state_name(state));
}

// Выводит сообщение об ошибочной записи в поток (на экран или в файл отчёта).
// Параметры: stream - поток вывода; index - номер записи; reason - причина ошибки.
// Возвращает: ничего.
void print_error(FILE* stream, int index, const char* reason)
{
	fprintf(stream, "  %d) ОШИБКА: %s\n", index, reason);
}

// Выводит итог обработки: число записей или сообщение о пустом файле.
// Параметры: stream - поток вывода; count - число обработанных записей.
// Возвращает: ничего.
void print_summary(FILE* stream, int count)
{
	if (count == 0) {
		fprintf(stream, "  Файл пуст\n");
	}
	else {
		fprintf(stream, "  Конец файла. Записей: %d\n", count);
	}
}

// Построчно обрабатывает поток: для каждой записи читает X, проверяет его,
// вычисляет Q, определяет состояние и выводит результат.
// На экран записи выводятся с учётом only_alarms, ошибки - всегда.
// Для stdin цикл заканчивается строкой STOP_WORD.
// Параметры: in - входной поток (файл или stdin);
// out - файл отчёта или NULL, если отчёт не нужен.
// Возвращает: число записей (пустые строки не считаются).
int process_stream(FILE* in, FILE* out)
{
	char line[LINE_SIZE];
	int count = 0;                // счётчик записей

	while (read_line(in, line, LINE_SIZE) == 1) {
		if (line[0] == '\0') {    // пустая строка
			continue;
		}
		if (in == stdin && strcmp(line, STOP_WORD) == 0) {
			break;                // с клавиатуры: конец ввода
		}
		count++;

		const char* error = NULL;     // причина ошибки, NULL - ошибки нет
		double X = 0.0;
		if (is_number(line)==0) {
			error = "это не число";
		}
		else {
			X = parse_double(line);
			if (is_valid_x(X)==0) {
				error = "вне диапазона";
			}
		}
		if (error != NULL) {
			print_error(stdout, count, error);
			if (out != NULL) {
				print_error(out, count, error);
			}
			continue;
		}

		double Q = calc_q(X);
		ProcessState state = control_q(Q);
		if (only_alarms==0 || state != STATE_NORMAL) {
			print_result(stdout, count, X, Q, state);
		}
		if (out != NULL) {
			print_result(out, count, X, Q, state);   // в отчёт попадают все записи
		}
	}
	return count;
}

// Обрабатывает файл с измерениями и записывает отчёт в REPORT_NAME.
// Эта функция только открывает и закрывает файлы, обработку делает process_stream.
// Параметры: name - имя входного файла.
// Возвращает: ничего.
void process_file(const char* name)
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

	int count = process_stream(in, out);
	print_summary(stdout, count);
	print_summary(out, count);
	fclose(in);
	fclose(out);
	printf("  Отчёт записан в файл %s\n", REPORT_NAME);
}

// Обрабатывает значения, введённые с клавиатуры (стандартный поток ввода).
// Отчёт не ведётся. Конец ввода: строка STOP_WORD
// Параметры: нет.
// Возвращает: ничего.
void process_stdin(void)
{
	printf("  Вводите X по одному в строке. Конец ввода: %s \n", STOP_WORD);
	print_summary(stdout, process_stream(stdin, NULL));
}

// Запрашивает X у пользователя, проверяет его и выводит Q и состояние процесса.
// Параметры: нет.
// Возвращает: ничего.
void process_manual_input(void)
{
	char line[LINE_SIZE];
	printf("  Введите концентрацию кислорода X (%%): ");
	if (read_line(stdin, line, LINE_SIZE) == 0 || !is_number(line)) {
		printf("\n  Ошибка, введено не число!\n");
		return;
	}
	double X = parse_double(line);
	if (!is_valid_x(X)) {
		printf("\n  Ошибка, введенное число лежит не в заданном диапазоне\n");
		return;
	}
	double Q = calc_q(X);
	printf("\n");
	print_result(stdout, 0, X, Q, control_q(Q));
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

// Выводит заголовок программы, текущие настройки и пункты меню.
// Параметры: current_file - имя выбранного входного файла.
// Возвращает: ничего.
void show_menu(const char* current_file)
{
	printf("\n\n====================================================\n");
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
	printf("  6 - обработать ввод с клавиатуры\n");
	printf("  0 - выход\n\n");
	printf("  Ваш выбор: ");
}