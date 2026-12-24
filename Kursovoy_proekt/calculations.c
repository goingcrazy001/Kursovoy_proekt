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
	double diff = Q - q_base;                 // отклонение от базового значения
	double limit = q_tolerance * q_base;      // допустимое отклонение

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
	switch (state) {
	case STATE_NORMAL:
		return "НОРМА";
	case STATE_LOW:
		return "ТРЕВОГА: Q ниже нормы";
	case STATE_HIGH:
		return "ТРЕВОГА: Q выше нормы";
	}
	return "неизвестное состояние";
}

// Дочитывает текущую строку до конца.
// Параметры: in - поток (файл или stdin).
// Возвращает: 1, если в остатке строки были только пробелы, иначе 0.
int skip_rest(FILE* in)
{
	int clean = 1;
	int c = fgetc(in);
	while (c != '\n' && c != EOF) {
		if (c != ' ' && c != '\t' && c != '\r') {
			clean = 0;
		}
		c = fgetc(in);
	}
	return clean;
}

// Читает одну запись из потока функцией fscanf. Пустые строки пропускаются.
// Параметры: in - поток; stop_on_word - 1, если STOP_WORD завершает ввод;
// X - куда записать прочитанное число.
// Возвращает: RECORD_OK, RECORD_NOT_NUMBER или RECORD_END.
RecordStatus read_record(FILE* in, int stop_on_word, double* X)
{
	int result = fscanf(in, "%lf", X);
	if (result == EOF) {
		return RECORD_END;
	}
	if (result == 1) {
		// после числа в строке не должно быть ничего лишнего
		return skip_rest(in) ? RECORD_OK : RECORD_NOT_NUMBER;
	}

	char word[LINE_SIZE] = "";     // то, что не прочиталось как число
	if (fscanf(in, "%99s", word) != 1) {
		return RECORD_END;
	}
	skip_rest(in);
	if (stop_on_word && strcmp(word, STOP_WORD) == 0) {
		return RECORD_END;
	}
	return RECORD_NOT_NUMBER;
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

// Выводит результат обработки одной записи на экран и в файл отчёта
// (сообщение об ошибке или результаты вычисления индикатора Q) с учётом only_alarms.
// Параметры: out - файл отчёта или NULL; index - номер записи;
// X - измерение; Q - индикатор; state - состояние процесса; status - код обработки.
// Возвращает: ничего.
void report_record(FILE* out, int index, double X, double Q, ProcessState state, RecordStatus status)
{
	if (status != RECORD_OK) {
		const char* reason = "это не число";
		if (status == RECORD_RANGE) {
			reason = "вне диапазона";
		}
		printf("  %d) ОШИБКА: %s\n", index, reason);
		if (out != NULL) {
			fprintf(out, "  %d) ОШИБКА: %s\n", index, reason);
		}
		return;
	}
	if (only_alarms == 0 || state != STATE_NORMAL) {
		print_result(stdout, index, X, Q, state);
	}
	if (out != NULL) {
		print_result(out, index, X, Q, state);   // в отчёт попадают все записи
	}
}

// Проверяет запись, вычисляет Q и определяет состояние.
// Параметры: status, X — результат чтения и число; Q, state — результаты расчёта.
// Возвращает: код результата обработки.
// Указатели используются для передачи вычисленного значения Q и состояния процесса в вызывающую функцию,
// поскольку оператор return возвращает статус обработки записи.
RecordStatus handle_record(RecordStatus status, double X, double* Q, ProcessState* state)
{
	if (status != RECORD_OK) {
		return status;
	}
	if (!is_valid_x(X)) {
		return RECORD_RANGE;
	}
	*Q = calc_q(X);
	*state = control_q(*Q);
	return RECORD_OK;
}

// Потоковая обработка: читает записи по одной до конца ввода
// и выводит итог на экран и в отчёт.
// Параметры: in - входной поток (файл или stdin); out - файл отчёта или NULL;
// stop_on_word - 1, если STOP_WORD завершает ввод.
// Возвращает: ничего.
void process_stream(FILE* in, FILE* out, int stop_on_word)
{
	int count = 0;                // счётчик записей
	double X = 0.0;
	RecordStatus status = read_record(in, stop_on_word, &X);

	while (status != RECORD_END) {
		count++;
		double Q = 0.0;
		ProcessState state = STATE_NORMAL;
		status = handle_record(status, X, &Q, &state);
		report_record(out, count, X, Q, state, status);
		status = read_record(in, stop_on_word, &X);
	}

	if (count == 0) {
		printf("  Файл пуст\n");
		if (out != NULL) fprintf(out, "  Файл пуст\n");
	}
	else {
		printf("  Конец файла. Записей: %d\n", count);
		if (out != NULL) fprintf(out, "  Конец файла. Записей: %d\n", count);
	}
}

// Открывает входной файл и отчёт, передаёт их в process_stream и закрывает.
// Параметры: name - имя входного файла.
// Возвращает: 1, если файл обработан, 0 при ошибке открытия.
int process_file(const char* name)
{
	if (strcmp(name, report_name) == 0) {
		printf("  Ошибка: файл отчёта совпадает с входным файлом\n");
		return 0;
	}
	FILE* in = fopen(name, "r");
	if (in == NULL) {
		printf("  Ошибка: не удалось открыть файл %s\n", name);
		return 0;
	}
	FILE* out = fopen(report_name, "w");
	if (out == NULL) {
		printf("  Ошибка: не удалось открыть файл отчёта %s\n", report_name);
		fclose(in);
		return 0;
	}
	process_stream(in, out, 0);
	fclose(in);
	fclose(out);
	return 1;
}

// Читает из stdin номер пункта меню.
// Параметры: нет.
// Возвращает: номер пункта; -1, если введено не число; 0 (выход), если ввод закончился.
int read_menu_choice(void)
{
	int choice = -1;
	int result = scanf("%d", &choice);
	if (result == EOF) {
		return 0;
	}
	if (!skip_rest(stdin) || result != 1) {
		return -1;
	}
	return choice;
}

// Запрашивает X у пользователя, проверяет его и выводит Q и состояние процесса.
// Параметры: нет.
// Возвращает: ничего.
void process_manual_input(void)
{
	printf("  Введите концентрацию кислорода X (%%): ");
	double X = 0.0;
	if (read_record(stdin, 0, &X) != RECORD_OK) {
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

// Читает файл и складывает значения Q для корректных записей в массив.
// Параметры: name - имя файла; q - массив на N_MEASUREMENTS элементов.
// Возвращает: число элементов в массиве или -1, если файл не открылся.
int load_q_array(const char* name, double* q)
{
	FILE* in = fopen(name, "r");
	if (in == NULL) {
		return -1;
	}
	int n = 0;
	double X = 0.0;
	RecordStatus status = read_record(in, 0, &X);

	while (status != RECORD_END && n < N_MEASUREMENTS) {
		if (status == RECORD_OK && is_valid_x(X)) {
			q[n] = calc_q(X);
			n++;
		}
		status = read_record(in, 0, &X);
	}
	fclose(in);
	return n;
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

// Вычисляет среднеквадратическое отклонение.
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

// Формирует массив Q[] из файла и выводит статистику по Q[1..14] (индексы 0..13).
// Параметры: name - имя входного файла.
// Возвращает: ничего.
void print_statistics(const char* name)
{
	double q[N_MEASUREMENTS];     // массив показаний Q[]
	int n = load_q_array(name, q);

	if (n < 0) {
		printf("  Ошибка: не удалось открыть файл %s\n", name);
		return;
	}
	if (n < STAT_COUNT) {
		printf("  Недостаточно данных: накоплено %d, нужно не менее %d.\n", n, STAT_COUNT);
		return;
	}
	printf("  Накоплено значений Q: %d из %d\n", n, N_MEASUREMENTS);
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
	printf("  Входной файл: %s | Отчёт: %s\n", current_file, report_name);
	printf("  Базовое Q: %.2f | Допуск: %.1f %%\n", q_base, q_tolerance * 100);
	printf("  Показ: %s\n", only_alarms ? "только тревоги и ошибки" : "все записи");
	printf("----------------------------------------------------\n");
	printf("  1 - обработать файл\n");
	printf("  2 - выбрать другой файл\n");
	printf("  3 - показывать всё / только тревоги\n");
	printf("  4 - ввести X вручную\n");
	printf("  5 - тесты\n");
	printf("  6 - обработать ввод с клавиатуры\n");
	printf("  7 - статистика по Q[1..%d]\n", STAT_COUNT);
	printf("  8 - изменить базовое значение Q\n");
	printf("  9 - изменить допуск, %%\n");
	printf("  10 - изменить имя файла отчёта\n");
	printf("  0 - выход\n\n");
	printf("  Ваш выбор: ");
}