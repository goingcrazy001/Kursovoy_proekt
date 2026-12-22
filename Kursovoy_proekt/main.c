#include <stdio.h>
#include <locale.h>
#include "calculations.h"

char file_name[LINE_SIZE] = "test.txt";
int only_alarms = 0;  // 0 - показывать все записи, 1 - только тревоги

int main(void) {
	setlocale(LC_ALL, "RUS");
	setlocale(LC_NUMERIC, "C");   // дробные числа пишутся с точкой

	int choice = -1;
	double Q[N_MEASUREMENTS];     // массив показаний Q[]
	int q_count = 0;              // сколько значений накоплено

	while (choice != 0) {         // повторять, пока не выбран выход
		show_menu(file_name);
		choice = read_menu_choice();
		printf("\n");

		if (choice == 1) {
			process_file(file_name, Q, &q_count);
			printf("\n");
		}
		else if (choice == 2) {
			printf("  Имя файла: ");
			read_line(stdin, file_name, LINE_SIZE);
			printf("\n");
		}
		else if (choice == 3) {
			only_alarms = !only_alarms;    // 0 станет 1, а 1 станет 0
			printf("  Режим изменён\n");
			printf("\n");
		}
		else if (choice == 4) {
			process_manual_input();
			printf("\n");
		}
		else if (choice == 5) {
			run_tests();
			printf("\n");
		}
		else if (choice == 6) {
			process_stdin(Q, &q_count);
			printf("\n");
		}
		else if (choice == 7) {
			print_statistics(Q, q_count);
			printf("\n");
		}
		else if (choice != 0) {
			printf("  Такого пункта нет\n");
			printf("\n");
		}
	}

	return 0;
}
