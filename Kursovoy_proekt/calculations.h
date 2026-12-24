#ifndef CALCULATIONS_H
#define CALCULATIONS_H

#include <stdio.h>

// Границы допустимого диапазона X
#define X_MIN 1.0
#define X_MAX 21.0

// Границы участков кусочной функции
#define X_BRANCH1 2.0 
#define X_BRANCH2 7.0 

// Первая ветвь: SQRT_CH * sqrt(X - X_BRANCH1 + SQRT_SHIFT) + SQRT_CH
#define SQRT_CH  5.0
#define SQRT_SHIFT  1.0

// Вторая ветвь: X_BRANCH1 * (X - LINEAR_CENTER) + LINEAR_OFFSET
#define LINEAR_CENTER 4.5
#define LINEAR_OFFSET 50.0

// Третья ветвь: LOG_SCALE * log(X - X_BRANCH2 + X_BRANCH1) + LOG_OFFSET
#define LOG_SCALE  4.0
#define LOG_OFFSET 60.0

// Параметры контроля
#define Q_BASE      50.0   // базовое значение Q по умолчанию
#define Q_TOLERANCE 0.03   // допуск по умолчанию: 3 %

#define REPORT_NAME "report.txt"   // имя файла отчёта по умолчанию
#define STOP_WORD   "S"            // слово, которым заканчивается ввод с клавиатуры
#define LINE_SIZE 100      // размер буфера для строки

// Параметры статистики
#define N_MEASUREMENTS 40  // объём массива Q[]
#define STAT_COUNT     14  // объём подмассива Q[1..14]

// Состояния технологического процесса
typedef enum {
	STATE_NORMAL,   // Q в пределах допуска
	STATE_LOW,      // Q ниже нормы
	STATE_HIGH      // Q выше нормы
} ProcessState;

// Результат чтения одной записи
typedef enum {
	RECORD_OK,          // прочитано число
	RECORD_NOT_NUMBER,  // в строке не число
	RECORD_RANGE,       // число вне диапазона
	RECORD_END          // конец ввода
} RecordStatus;

// Настройки программы (определены в main.c, меняются через меню)
extern char file_name[LINE_SIZE];
extern char report_name[LINE_SIZE];
extern int only_alarms;
extern double q_base;
extern double q_tolerance;

// Расчёт и контроль
double calc_q(double X);
int is_valid_x(double X);
ProcessState control_q(double Q);
const char* state_name(ProcessState state);

// Ввод
int skip_rest(FILE* in);
RecordStatus read_record(FILE* in, int stop_on_word, double* X);
int read_menu_choice(void);

// Вывод
void print_result(FILE* stream, int index, double X, double Q, ProcessState state);
void report_record(FILE* out, int index, double X, double Q, ProcessState state, RecordStatus status);
void show_menu(const char* current_file);

// Потоковая обработка
RecordStatus handle_record(RecordStatus status, double X, double* Q, ProcessState* state);
void process_stream(FILE* in, FILE* out, int stop_on_word);
int process_file(const char* name);
void process_manual_input(void);

// Статистика
int load_q_array(const char* name, double* q);
double calc_mean(const double* q, int n);
double calc_stddev(const double* q, int n);
void print_statistics(const char* name);

// Тесты
void run_tests(void);

#endif
