#include "calculations.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

// Вычисляет индикатор Q по кусочной функции варианта.
// Параметры: X - концентрация кислорода, % (от X_MIN до X_MAX).
// Возвращает: значение индикатора Q.
double calc_q(double X) {
	if (X < X_BRANCH1) {
		return SQRT_CH * sqrt(X - X_BRANCH1 + SQRT_SHIFT) + SQRT_CH;
	}
	if (X <= X_BRANCH2) {
		return X_BRANCH1 * (X - LINEAR_CENTER) + LINEAR_OFFSET;
	}
	return LOG_SCALE * log(X - X_BRANCH2 + X_BRANCH1) + LOG_OFFSET;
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

// Читает одну строку из потока функцией fgets и убирает символ конца строки.
// Параметры: in - поток (файл или stdin); line - буфер для строки; size - размер буфера.
// Возвращает: 1, если строка прочитана (возможно, пустая), 0 при конце потока.
int read_line(FILE* in, char* line, int size)
{
	if (fgets(line, size, in) == NULL) {
		return 0;
	}
	line[strcspn(line, "\r\n")] = '\0';
	return 1;
}

// Переводит строку в число функцией strtod. Строка должна быть числом целиком.
// Параметры: text - строка; value - куда записать число.
// Возвращает: 1, если строка - число, иначе 0.
int parse_number(const char* text, double* value)
{
	char* end;
	*value = strtod(text, &end);
	return end != text && *end == '\0';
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
// Параметры: stream - поток вывода; index - номер записи (-1 - без номера);
// X - измерение; Q - индикатор; state - состояние процесса.
// Возвращает: ничего.
void print_result(FILE* stream, int index, double X, double Q, ProcessState state)
{
	if (index != -1) {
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
// Корректные значения Q накапливаются в массиве q (не более N_MEASUREMENTS).
// Параметры: in - входной поток (файл или stdin);
// out - файл отчёта или NULL, если отчёт не нужен;
// stop_on_word - 1, если символ STOP_WORD завершает ввод;
// q - массив показаний; q_count - число элементов в нём.
// Возвращает: число записей (пустые строки не считаются).
int process_stream(FILE* in, FILE* out, int stop_on_word, double* q, int* q_count)
{
	char line[LINE_SIZE];
	int count = 0;                // счётчик записей

	*q_count = 0;                 // массив Q[] заполняется заново

	while (read_line(in, line, LINE_SIZE) == 1) {
		if (line[0] == '\0') {    // пустая строка
			continue;
		}
		if (stop_on_word && strcmp(line, STOP_WORD) == 0) {
			break;                // конец ввода
		}
		count++;

		const char* error = NULL;     // причина ошибки, NULL - ошибки нет
		double X = 0.0;
		if (parse_number(line, &X) == 0) {
			error = "это не число";
		}
		else if (is_valid_x(X) == 0) {
			error = "вне диапазона";
		}
		if (error != NULL) {
			print_error(stdout, count, error);
			if (out != NULL) {
				print_error(out, count, error);
			}
			continue;
		}

		double Q = calc_q(X);
		accumulate_q(q, q_count, Q);
		ProcessState state = control_q(Q);
		if (only_alarms == 0 || state != STATE_NORMAL) {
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
// Параметры: name - имя входного файла; q, q_count - массив показаний и его размер.
// Возвращает: ничего.
void process_file(const char* name, double* q, int* q_count)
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

	int count = process_stream(in, out, 0, q, q_count);
	print_summary(stdout, count);
	print_summary(out, count);
	fclose(in);
	fclose(out);
	printf("  Отчёт записан в файл %s\n", REPORT_NAME);
}

// Обрабатывает значения, введённые с клавиатуры (стандартный поток ввода).
// Отчёт не ведётся. Конец ввода: строка STOP_WORD
// Параметры: q, q_count - массив показаний и его размер.
// Возвращает: ничего.
void process_stdin(double* q, int* q_count)
{
	printf("  Вводите X по одному в строке. Конец ввода: %s \n", STOP_WORD);
	print_summary(stdout, process_stream(stdin, NULL, 1, q, q_count));
}

// Запрашивает X у пользователя, проверяет его и выводит Q и состояние процесса.
// Параметры: нет.
// Возвращает: ничего.
void process_manual_input(void)
{
	char line[LINE_SIZE];
	printf("  Введите концентрацию кислорода X (%%): ");
	double X;
	if (read_line(stdin, line, LINE_SIZE) == 0 || !parse_number(line, &X)) {
		printf("\n  Ошибка, введено не число!\n");
		return;
	}
	if (!is_valid_x(X)) {
		printf("\n  Ошибка, введенное число лежит не в заданном диапазоне\n");
		return;
	}
	double Q = calc_q(X);
	printf("\n");
	print_result(stdout, -1, X, Q, control_q(Q));
}

// Добавляет значение Q в массив показаний, пока в нём есть место.
// Параметры: q - массив на N_MEASUREMENTS элементов; q_count - число элементов;
// value - добавляемое значение.
// Возвращает: ничего.
void accumulate_q(double* q, int* q_count, double value)
{
	if (*q_count < N_MEASUREMENTS) {
		q[*q_count] = value;
		(*q_count)++;
	}
}

// Вычисляет среднее арифметическое.
// Параметры: q - массив значений; n - число элементов (больше 0).
// Возвращает: среднее значение.
double calc_mean(const double* q, int n)
{
	double sum = 0.0;
	for (int i = 0; i < n; i++) {
		sum += q[i];
	}
	return sum / n;
}

// Вычисляет среднеквадратическое отклонение (выборочное, делитель n - 1).
// Параметры: q - массив значений; n - число элементов (больше 1).
// Возвращает: среднеквадратическое отклонение.
double calc_stddev(const double* q, int n)
{
	double mean = calc_mean(q, n);
	double sum = 0.0;   // сумма квадратов отклонений
	for (int i = 0; i < n; i++) {
		double diff = q[i] - mean;
		sum += diff * diff;
	}
	return sqrt(sum / (n - 1));
}

// Выводит среднее и СКО по подмассиву Q[1..14] (индексы 0..13).
// Параметры: q - массив показаний; q_count - число элементов в нём.
// Возвращает: ничего.
void print_statistics(const double* q, int q_count)
{
	if (q_count < STAT_COUNT) {
		printf("  Недостаточно данных: накоплено %d, нужно не менее %d.\n", q_count, STAT_COUNT);
		printf("  Сначала обработайте файл (пункт 1) или ввод с клавиатуры (пункт 6).\n");
		return;
	}
	printf("  Накоплено значений Q: %d из %d\n", q_count, N_MEASUREMENTS);
	printf("  Статистика по подмассиву Q[1..%d]:\n", STAT_COUNT);
	printf("  Среднее арифметическое:          %.4f\n", calc_mean(q, STAT_COUNT));
	printf("  Среднеквадратическое отклонение: %.4f\n", calc_stddev(q, STAT_COUNT));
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
	printf("  7 - статистика по Q[1..%d]\n", STAT_COUNT);
	printf("  0 - выход\n\n");
	printf("  Ваш выбор: ");
}