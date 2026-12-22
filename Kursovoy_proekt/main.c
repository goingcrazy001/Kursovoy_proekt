#include <stdio.h>
#include <locale.h>
#include "calculations.h"

char file_name[LINE_SIZE] = "test.txt";
char report_name[LINE_SIZE] = REPORT_NAME;
int only_alarms = 0;  // 0 - показывать все записи, 1 - только тревоги
double q_base = Q_BASE;
double q_tolerance = Q_TOLERANCE;


int main(void) {
	setlocale(LC_ALL, "RUS");
	setlocale(LC_NUMERIC, "C");   // дробные числа пишутся с точкой

	int choice = -1;
	double value = 0.0;           // новое значение настройки

	while (choice != 0) {         // повторять, пока не выбран выход
		show_menu(file_name);
		choice = read_menu_choice();
		printf("\n");

		switch (choice) {
		case 0:
			break;
		case 1:
			if (process_file(file_name)) {
				printf("  Отчёт записан в файл %s\n", report_name);
			}
			break;
		case 2:
			printf("  Имя файла: ");
			if (scanf("%99s", file_name) == 1) {
				skip_rest(stdin);
			}
			break;
		case 3:
			only_alarms = !only_alarms;    // 0 станет 1, а 1 станет 0
			printf("  Режим изменён\n");
			break;
		case 4:
			process_manual_input();
			break;
		case 5:
			run_tests();
			break;
		case 6:
			printf("  Вводите X по одному в строке. Конец ввода: %s\n", STOP_WORD);
			process_stream(stdin, NULL, 1);
			break;
		case 7:
			print_statistics(file_name);
			break;
		case 8:
			printf("  Базовое значение Q (больше 0): ");
			if (read_record(stdin, 0, &value) == RECORD_OK && value > 0) {
				q_base = value;
			}
			else {
				printf("  Ошибка: значение не изменено\n");
			}
			break;
		case 9:
			printf("  Допуск в %% (от 0 до 100): ");
			if (read_record(stdin, 0, &value) == RECORD_OK && value >= 0 && value <= 100) {
				q_tolerance = value / 100;
			}
			else {
				printf("  Ошибка: значение не изменено\n");
			}
			break;
		case 10:
			printf("  Имя файла отчёта: ");
			if (scanf("%99s", report_name) == 1) {
				skip_rest(stdin);
			}
			break;
		default:
			printf("  Такого пункта нет\n");
			break;
		}
		printf("\n");
	}
	return 0;
}
