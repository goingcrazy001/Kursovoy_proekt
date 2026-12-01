#include <stdio.h>
#include <locale.h>
#include "calculations.h"

char file_name[LINE_SIZE] = "test.txt";
int only_alarms = 0;  //показывать все, если 1, то показывать только тревоги

int main(void) {
	setlocale(LC_ALL, "RUS");
	setlocale(LC_NUMERIC, "C");   // дробные числа пишутся с точкой

	char line[100];
	int choice = -1;
	double value;

	while (choice != 0) {         // повторять, пока не выбран выход
		show_menu(file_name);
		if (read_line(stdin, line, LINE_SIZE) == 0) {
			break;
		}
		choice = -1;
		sscanf(line, "%d", &choice);

		if (choice == 1) {
			open_file(file_name);
		}
		else if (choice == 2) {
			printf("  Имя файла: ");
			read_line(stdin, file_name, LINE_SIZE);
		}
		else if (choice == 3) {
			only_alarms = !only_alarms;    // 0 станет 1, а 1 станет 0
			printf("  Режим изменён\n");
		}
		else if (choice == 4) {
			printf("  Введите концентрацию кислорода X (%%): ");
			if (read_x_from_stdin(&value)) {
				report_measurement(value);
			}
			else {
				printf("\n  Ошибка, введено не число!\n");
			}
		}
		else if (choice == 5) {
			run_tests();
		}
		else if (choice != 0) {
			printf("  Такого пункта нет\n");
		}
	}
	return 0;
}
