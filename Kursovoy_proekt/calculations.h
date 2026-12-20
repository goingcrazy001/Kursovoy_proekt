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
#define Q_BASE      50.0   // базовое значение Q
#define Q_TOLERANCE 0.03   // допуск: 3 %

#define REPORT_NAME "report.txt"   // файл, в который записываются результаты
#define STOP_WORD   "S"            // символ, которой заканчивается ввод с клавиатуры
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

// Настройки программы (определены в main.c, меняются через меню)
extern char file_name[LINE_SIZE];
extern int only_alarms;

// Расчёт и контроль
double calc_q(double X);
int is_valid_x(double X);
ProcessState control_q(double Q);
const char* state_name(ProcessState state);

// Ввод
int read_line(FILE* in, char* line, int size);
int parse_number(const char* text, double* value);
int read_menu_choice(void);

// Вывод
void print_result(FILE* stream, int index, double X, double Q, ProcessState state);
void print_error(FILE* stream, int index, const char* reason);
void print_summary(FILE* stream, int count);
void show_menu(const char* current_file);

// Статистика
void accumulate_q(double* q, int* q_count, double value);
double calc_mean(const double* q, int n);
double calc_stddev(const double* q, int n);
void print_statistics(const double* q, int q_count);

// Обработка данных
int process_stream(FILE* in, FILE* out, int stop_on_word, double* q, int* q_count);
void process_file(const char* name, double* q, int* q_count);
void process_stdin(double* q, int* q_count);
void process_manual_input(void);
void run_tests(void);

#endif
