#ifndef CALCULATIONS_H
#define CALCULATIONS_H

#include <stdio.h>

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
void show_menu(const char* file_name);

#endif