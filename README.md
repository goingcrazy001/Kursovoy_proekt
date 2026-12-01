# Мониторинг реактора: концентрация O₂
> Курсовой проект по дисциплине «Основы программирования и алгоритмизации».  
## Постановка задач
Датчик технологической установки работает непрерывно и формирует последовательность показаний кислорода $(O_2)$ в реакторе:
- $X(1), X(2),...,X(n)$

Для оценки текущего состояния технологического процесса каждое измерение $X(i)$ преобразуется в индикатор $Q(i)$ помощью индивидуальной кусочной функции $F$:
- $Q(i)=F(X(i))$

В процессе поступления новых показаний $Q(i)$ осуществляется оперативный контроль:
$X(i)→Q(i)→Control(Q(i))$.
- Устанавливается базовое значение индикатора $Q_2=50.00$.
- Проводится анализ отклонения текущего значения $Q(i)$ от базового $Q_2$.
- Сигнализация о нарушении технологического режима инициируется при выполнении условия $|Q(i)-Q_2|>0.03*Q_2$.
- Наименования состояний технологического процесса определяются исполнителем.

Формируется массив показаний $Q[]$ объемом $N=40$ элементов. Для целей статистического анализа рассматривается подмассив $Q[1..14]$. Необходимо выполнить расчет следующих статистических показателей для данного подмассива:
- Среднее арифметическое значение.
- Cреднеквадратическое отклонение.

Для подтверждения корректности реализации алгоритма преобразования показаний выполняется проверка на основе контрольного примера:
При входном значении $X=3.25$, ожидаемое значение индикатора $Q$ должно составлять $47.50$.
## Описание входных данных
В качестве входного параметра используется концентрация кислорода в реакторе.
| Параметр | Значение |
|:-----|:-----------:|
| Название | Концентрация O₂ |
| Обозначение | X |
| Единица измерения | % |
| Диапазон датчика | 0-21 | 
| Количество измерений | 40 |

Для вычисления функции необходимо учитывать область её математической определённости. При значениях $X$ от $0$ до $1$ подкоренное выражение отрицательно, поэтому такие значения не могут использоваться для расчёта $Q$.

Таким образом, фактический допустимый диапазон $X$ для вычисления функции составляет $1–21$!
## Математическая модель
Преобразование показания выполняется по индивидуальной кусочной функции:

$$
Q(X) = \begin{cases}
5\cdot\sqrt{X-2+1}+5, &\text{при } 1 \le X < 2 \\
2\cdot(X-4.5)+50, &\text{при } 2 \leq X \leq 7 \\
4\cdot\ln(X-7+2)+60, &\text{при } X > 7
\end{cases}
$$
## Ручная проверка математической модели

Для проверки правильности заданной функции выполним расчёты для трёх значений X, принадлежащих разным участкам определения.

Пример 1: $X = 1.5$
Поскольку $1 ≤ 1.5 < 2$, используется первая ветвь:

$Q(1.5)=5\cdot\sqrt{1.5-1}+5$

$Q(1.5)=5\cdot\sqrt{0.5}+5$

$\boxed{Q(1.5)\approx8.54}$

Пример 2: $X = 3.25$
Поскольку $2 ≤ 3.25 ≤ 7$, используется вторая ветвь:

$Q(3.25)=2\cdot(3.25-4.5)+50$

$Q(3.25)=2\cdot(-1.25)+50$

$\boxed{Q(3.25)\approx 47.50}$
Пример 3: $X = 10$
Поскольку $10 > 7$, используется третья ветвь:

$Q(10)=4\cdot\ln(10-5)+60$

$Q(10)=4\cdot\ln(5)+60$

$\boxed{Q(10)\approx66.44}$

Полученные результаты подтверждают правильность применения всех трёх ветвей математической модели.

## Задание 1 (КТ1). Модель и каркас программы
## Алгоритм и блок-схема
### Алгоритм
1. Начало
2. Функция Q(X) для вычисления значения индикатора, которая принимает число `X`:
- Если `X<2`, то возвращает значение, вычисленное по формуле : `5*sqrt(X-2+1)+5`.
- Если `2<=X<=7`, то возвращает значение, вычисленное по формуле : `2*(X-4.5)+50`.
- Если `X>7`, то возвращает значение, вычисленное по формуле : `4*log(X-7+2)+60`.

3. Главная программа:
- Объявление переменной `X` типа `double`.
- Просит пользователя ввести число `X` в диапазоне `[0,21]`.
- Cчитывание введенного значения.
- Проверка, входит ли введенное число в допустимый диапазон:
  - Если да: то программа вызывает функцию `Q(X)` и выводит результат на экран.
  - Если нет: то программа выводит сообщение об ошибке.
4. Конец

### Блок-схема
<img width="299" height="867" alt="image" src="https://github.com/user-attachments/assets/1a168c00-6776-4b07-aa06-0486077c2947" />

[Ссылка на блок-схему 1](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&highlight=0000ff&edit=_blank&layers=1&nav=1&dark=auto#R%3Cmxfile%3E%3Cdiagram%20name%3D%22%D0%A1%D1%82%D1%80%D0%B0%D0%BD%D0%B8%D1%86%D0%B0-1%22%20id%3D%22goGTumh30XNIcFfH6rBE%22%3E7VnJcuIwEP0aV2UOSXllOYZtkqpMFiDbUbEb2xPZooQIMF8%2Fst3GNjgUoVgyNeYg1E%2FdQu5%2BPAmhGO1g%2FpOTsfeLOUAVXXXmitFRdF0zm4Z8i5BFgjRVBFzuO%2BiUAQP%2FDyCoIjr1HZgUHAVjVPjjImizMARbFDDCOZsV3UaMFj91TFxYAwY2oevos%2B8IL0Ebej3Dr8B3vfSTtVozGQlI6oxPMvGIw2Y5yOgqRpszJpJeMG8DjZKX5iWJ630yulwYh1BsE3A%2FIw3GO2HfNrW33vOo%2B6pfn2tYDXDW0pDNi9CETbmNXo9X1%2F0FtYMHu%2F%2FkNh57%2FaepONfx0SdikaYvmneAJuPCYy4LCe1maIuzaehAtEZVWpnPDWNjCWoS%2FA1CLJAaZCqYhDwRUByFuS9eovALC63X3EhnjjPHxiI1QsEXuaDIfM2PZWGxlcY5MCJTKm7IG9AWsd%2FdePVtRhmXHgmXWiMWih4JfBpFDf1A0ldXb2Em2z4LSIgu%2BEC6KW0kNuEuiA0JNrQlb%2BQXDlgAcnEykAMlwv8oVpAg892lX0YO2UF%2BlHNlY3nLqJFVXNJ8DHEyOKEUKHM5CeQjjoHLVAjgq2P32UBr5vkCBmMS02wmFaVY6nju63AiJQGRkT%2BHVDUSm9K0HDT6Wp47hL%2BfKbrRi1%2BK3l72f2Ahyv3V%2BJX4J%2F3IXy7Y8SGLCVkYlXwiOHuHr0y0M0k%2BCJ1iqgfDy2EXUeAC5rmarJPEy8lUHTVplkmarloJhrMYGtYWhbumqgfilbFBcnJKQqnUfNiNJP8RKRS9RkUkVf6H7LpRV5Ha1byM2lY3bjtxaykyO41aGiBrl48pmQahN76KrIbuwMhmCSPTnTNlpGpcWAVO1rU9cLJ0X2zuti2WzqX%2FK7vi8Xa30jzVjrS5bSpStbd9Exl7Oda%2BplmH0hBN36OImJWIbHVETg6pp1IRs1KRb6Ui7bvbYf%2Fu5oBasnIiMZsHUxNtj2piVWqy1ZHEPKWYWJWYfCsxeTiejBh161Ayou5RRmqnkJETS4K1xotTakSt0ohvpRG9s5cfx%2FrlsozZO6sae9SIenXU2EpXTioj9c%2FrW93A7usGNrl1VeNb13ral20Lb2aPfJlqFsXk61oizezfy3gs9x%2Bw0f0L%3C%2Fdiagram%3E%3C%2Fmxfile%3E)

<img width="481" height="881" alt="image" src="https://github.com/user-attachments/assets/d4cf3cb5-6f54-4581-9e89-1eaef0077256" />

[Ссылка на блок-схему 2](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&highlight=0000ff&edit=_blank&layers=1&nav=1&dark=auto#R%3Cmxfile%3E%3Cdiagram%20name%3D%22%D0%A1%D1%82%D1%80%D0%B0%D0%BD%D0%B8%D1%86%D0%B0-1%22%20id%3D%22goGTumh30XNIcFfH6rBE%22%3E7VjbctowEP0az7QPYXzBQB5jLgkzaScBkjSPir3YamTLI0SAfn3XtmxjcFJCSclM4UFoj3bX8uroWCPN6obLS0Hi4Bv3gGmm7i01q6eZpmE2DfxLkFWGtG0F%2BIJ6yqkExvQXKFBX6Jx6MKs4Ss6ZpHEVdHkUgSsrGBGCL6puU86qT42JD1vA2CVsG32gngwytGO2S%2FwKqB%2FkTzZa59lISHJn9SazgHh8sQZZfc3qCs5l1guXXWBJ8fK6ZHGDV0aLiQmI5C4Bd1fD0Yq54a07uvc7d4PR%2FVyeWTVpFDSTq7wImAjrjYazCKiEcUzcZGSBS45YIEOGloFdfMcYhtEM10whU8pYlzMu0GZJnc48Ip6%2FaKY1SH%2Ba2S36XxN%2FHsl6fz39Zf5ZP%2FH3BfEolDERj5J5zqTgz%2FCeRMmDBySkLCHqhIZIOlP%2FDgtsRzwkkXJRDDWbaGd1eiFsruqkmS2GRXQ8%2BoJdP%2BlqPV07v0hap5%2B2vbS1NaxOp5UH4Kqtx9SkUdCT2EQ2Q9MpgZCwXFtNxYhL4CFIsUKXYI2054qhi5LgBWtVFktvZrbaxs08hqj95RepSwpiR7GwnpE3C9LhoheN3KbxNHiY9h%2FN4ZnaPuBt7ctthvK5cOGNXOY2kzHtWJlcyID7PCKsX6KO4PPIg2SGOlqlzzXnseL0T5BypYhA5pJX9wAsqfyRhDdsZT2ujfSWKnNqrJThwZTMmbwmT8Ac4j776Sxy%2BmYatT9DJRE%2ByDfq1KrniABGJH2prsPBF9zcRYFSYUlLIQhjwDju%2BxBfMAaBhZAgNsduyoF9RGsJ%2BbfovxOxW812NLu3l5K0a5REt6tKYhgVJTHsj1KS%2FEEHkRL7JCV%2FJREq9IZTrHxBhqbxh89KJl0qaoMPxTT2p4h90p5PpT01J5%2Fx5GIyHE%2BG3fHnOCztJnENu8Jrq21%2FlMjpBxS51jFE7shnH7uGhMc7DLVOgvSpBCk5DBmNBn6m%2Ft2JqIg5OLs6B9SK9ulAtJO%2BHFVO2q%2Bv7%2Bl251C3O9mNjp7e6LTzPraOuvU56kWN%2BX4tQbO8lcxO2uXdrtX%2FDQ%3D%3D%3C%2Fdiagram%3E%3C%2Fmxfile%3E)
## Реализация программы
Программа написана на языке C++
```cpp
#include <stdio.h>
#include <locale.h>
#include <math.h>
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

void welcome();
double calc_q(double X);
void result();

int main(void) {
	setlocale(LC_ALL, "RUS");
	welcome();
	result();
	return 0;
}

void welcome()
{
	printf("\n");
	printf("====================================================\n");
	printf("   Мониторинг реактора: концентрация кислорода (O2)\n");
	printf("----------------------------------------------------\n");
	printf("  Система преобразования показаний реактора\n");
	printf("  Математическая модель: Q = f(X)\n");
	printf("----------------------------------------------------\n");
	printf("  Допустимый диапазон X: %.0f - %.0f %%\n", low_limit, high_limit);
	printf("----------------------------------------------------\n");
	printf("  Введите концентрацию кислорода X (%%): ");
}
double calc_q(double X) {
	if (X < a) {
		X = b * sqrt(X - a + c) + b;
	}
	else if (X >= a && X <= d) {
		X = a * (X - f) + g;
	}
	else if (X > d) {
		X = e * log(X - d + a) + h;
	}
	return X;
}


void result()
{
	double X;
	scanf("%lf", &X);
	if (X>=low_limit && X<=high_limit) {
		printf("\n  Результат Q(X): %.2lf", calc_q(X));
	}
	else {
		printf("\n  Ошибка, введенное число лежит не в заданном диапазоне!");
	}
}
```
## Результат работы программы
```
====================================================
   Мониторинг реактора: концентрация кислорода (O2)
----------------------------------------------------
  Система преобразования показаний реактора
  Математическая модель: Q = f(X)
----------------------------------------------------
  Допустимый диапазон X: 1 - 21 %
----------------------------------------------------
  Введите концентрацию кислорода X (%): 3,25

  Результат Q(X): 47,50
```

## Задание 2 (КТ2). Расчёт Q и базовый контроль
 
### Функция расчёта Q
Расчёт индикатора вынесен в отдельную функцию `calc_q(X)`, реализующую кусочную формулу варианта.
 
### Проверка входного значения X
До вычисления проверяется, что введено число и что $1 ≤ X ≤ 21$. При $X < 1$ подкоренное выражение отрицательно. Аргумент логарифма в третьей ветви при $X > 7$ всегда больше $2$, деления в формуле нет. Проверка диапазона вынесена в функцию `is_valid_x(X)`.
 
### Правило базового контроля
Базовое значение $Q_0 = 50.00$, допуск $3 %$, то есть $1.50$. Сигнал формируется при $|Q - Q_0| > 1.50$. Правило реализовано в функции `control_q(Q)`.
 
### Состояния процесса
| Состояние | Условие по Q | Соответствующие X |
|:--|:--:|:--:|
| НОРМА | 48.50 ≤ Q ≤ 51.50 | 3.75 ≤ X ≤ 5.25 |
| ТРЕВОГА: Q ниже нормы | Q < 48.50 | 1 ≤ X < 3.75 |
| ТРЕВОГА: Q выше нормы | Q > 51.50 | 5.25 < X ≤ 21 |
 
Состояние определяется заново для каждого значения по этим условиям.
 
### Вывод тестовых значений
Функция `run_tests()` для каждого тестового $X$ выводит $X$, вычисленное $Q$, результат ручного расчёта и состояние процесса.
 
### Проверенные случаи
| Случай | X | Ожидаемое Q | Ожидаемое состояние |
|:--|:--:|:--:|:--|
| Нормальное значение | 4.50 | 50.00 | НОРМА |
| Нарушение нижней границы (контрольный пример) | 3.25 | 47.50 | ТРЕВОГА: Q ниже нормы |
| Нарушение верхней границы | 10.00 | 66.44 | ТРЕВОГА: Q выше нормы |
| Нижняя граница | 3.75 | 48.50 | НОРМА |
| Верхняя граница | 5.25 | 51.50 | НОРМА |
| Чуть ниже границы | 3.74 | 48.48 | ТРЕВОГА: Q ниже нормы |
| Чуть выше границы | 5.26 | 51.52 | ТРЕВОГА: Q выше нормы |
| Первая ветвь формулы | 1.50 | 8.54 | ТРЕВОГА: Q ниже нормы |
| Недопустимое значение | 0.50 | не вычисляется | ошибка ввода |
 
### Сравнение с ручным расчётом
- $X = 4.50: Q = 2·(4.50 − 4.5) + 50 = 50.00$
- $X = 3.25: Q = 2·(3.25 − 4.5) + 50 = 47.50; 
- $X = 3.75: Q = 2·(3.75 − 4.5) + 50 = 48.50; 
- $X = 5.25: Q = 2·(5.25 − 4.5) + 50 = 51.50; 
- $X = 3.74: Q = 2·(3.74 − 4.5) + 50 = 48.48$
- $X = 5.26: Q = 2·(5.26 − 4.5) + 50 = 51.52$
- $X = 10.00: Q = 4·ln(5) + 60 ≈ 66.44$
- $X = 1.50: Q = 5·√0.5 + 5 ≈ 8.54$

### Реализация программы
```cpp
#include <stdio.h>
#include <locale.h>
#include <math.h>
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

int main(void) {
	setlocale(LC_ALL, "RUS");
	welcome();
	result();
	run_tests();
	return 0;
}

void welcome()
{
	printf("\n");
	printf("====================================================\n");
	printf("   Мониторинг реактора: концентрация кислорода (O2)\n");
	printf("----------------------------------------------------\n");
	printf("  Система преобразования показаний реактора\n");
	printf("  Математическая модель: Q = f(X)\n");
	printf("----------------------------------------------------\n");
	printf("  Допустимый диапазон X: %.0f - %.0f %%\n", low_limit, high_limit);
	printf("----------------------------------------------------\n");
	printf("  Введите концентрацию кислорода X (%%): ");
}
double calc_q(double X) {
	if (X < a) {
		X = b * sqrt(X - a + c)+b;
	}
	else if (X >= a && X <= d) {
		X = a * (X - f) + g;
	}
	else if (X > d) {
		X = e * log(X - d + a) + h;
	}
	return X;
}


void result()
{
	double X;
	if (scanf("%lf", &X) != 1) {
		printf("\n  Ошибка, введено не число!\n");
		return;
	}
	if (X >= low_limit && X <= high_limit) {
		double Q = calc_q(X);
		printf("\n  Результат Q(X): %.2lf", Q);
		printf("\n  Состояние процесса: %s\n", state_name(control_q(Q)));
	}
	else {
		printf("\n  Ошибка, введенное число лежит не в заданном диапазоне\n");
	}
}

int is_valid_x(double X)
{
	return X >= low_limit && X <= high_limit;
}

int control_q(double Q)
{
	double diff = Q - q_base;                 // отклонение от 50
	double limit = q_tolerance * q_base;      // 1.5

	if (fabs(diff) <= limit) {
		return state_normal;                  // отклонение допустимое: вернуть 0
	}
	if (diff < 0) {
		return state_low;                    // Q меньше 50: вернуть 1 
	}
	return state_high;                       // Q больше 50: вернуть 2
}

const char* state_name(int state)
{
	if (state == state_normal) {
		return "НОРМА";
	}
	if (state == state_low) {
		return "ТРЕВОГА: Q ниже нормы";
	}
	return "ТРЕВОГА: Q выше нормы";
}

void print_test(double X, double manual_q)
{
	if (is_valid_x(X) == 0) {
		printf("  X = %5.2lf | ОШИБКА: X вне диапазона, Q не вычисляется\n", X);
		return;
	}
	double Q = calc_q(X);
	const char* check;
	if (fabs(Q - manual_q) <= 0.005) {    // разница не больше 0.005
		check = "совпадает";
	}
	else {
		check = "РАСХОЖДЕНИЕ";
	}
	printf("  X = %5.2lf | Q = %5.2lf | вручную %5.2lf (%s) | %s\n",
		X, Q, manual_q, check, state_name(control_q(Q)));
}

void run_tests()
{
	double test_x[] = { 4.50,  3.25,  10.00, 3.75,  5.25,  3.74,  5.26,  1.50 };
	double manual_q[] = { 50.00, 47.50, 66.44, 48.50, 51.50, 48.48, 51.52, 8.54 };  // Q вычисленное вручную для соответственных X
	int count = sizeof(test_x) / sizeof(test_x[0]);   // число элементов

	printf("\n----------------------------------------------------\n");
	printf("                 Тестовые значения\n");
	printf("----------------------------------------------------\n");
	for (int i = 0; i < count; i++) {
		print_test(test_x[i], manual_q[i]);
	}
	print_test(0.50, 0.0);   // пример недопустимого значения
}
```
## Результат работы программы
```

====================================================
   Мониторинг реактора: концентрация кислорода (O2)
----------------------------------------------------
  Система преобразования показаний реактора
  Математическая модель: Q = f(X)
----------------------------------------------------
  Допустимый диапазон X: 1 - 21 %
----------------------------------------------------
  Введите концентрацию кислорода X (%): 5

  Результат Q(X): 51,00
  Состояние процесса: НОРМА

----------------------------------------------------
                 Тестовые значения
----------------------------------------------------
  X =  4,50 | Q = 50,00 | вручную 50,00 (совпадает) | НОРМА
  X =  3,25 | Q = 47,50 | вручную 47,50 (совпадает) | ТРЕВОГА: Q ниже нормы
  X = 10,00 | Q = 66,44 | вручную 66,44 (совпадает) | ТРЕВОГА: Q выше нормы
  X =  3,75 | Q = 48,50 | вручную 48,50 (совпадает) | НОРМА
  X =  5,25 | Q = 51,50 | вручную 51,50 (совпадает) | НОРМА
  X =  3,74 | Q = 48,48 | вручную 48,48 (совпадает) | ТРЕВОГА: Q ниже нормы
  X =  5,26 | Q = 51,52 | вручную 51,52 (совпадает) | ТРЕВОГА: Q выше нормы
  X =  1,50 | Q =  8,54 | вручную  8,54 (совпадает) | ТРЕВОГА: Q ниже нормы
  X =  0,50 | ОШИБКА: X вне диапазона, Q не вычисляется
```
## Задание 3 (КТ3). Чтение файла, потоковая обработка и интерфейс
 
### Входной файл
Текстовый файл, на каждой строке одно значение X (%). Дробная часть отделяется точкой. По умолчанию читается `test.txt`, расположенный в папке проекта. Файл `data.txt` содержит 40 измерений, `empty.txt` — пустой.
 
### Чтение файла
Файл открывается функцией `fopen`, читается по одной строке функцией `read_line` и закрывается функцией `fclose`.
 
### Порядок обработки измерения
Прочитать строку → получить X → проверить диапазон → вычислить Q → определить состояние → вывести результат → перейти к следующей строке.
 
### FIFO
Вариант 32 не предусматривает FIFO и скользящее окно, поэтому они не реализованы.
 
### Управление программой
| Пункт меню | Действие |
|:--:|:--|
| 1 | обработать файл |
| 2 | выбрать другой файл |
| 3 | показывать все записи или только тревоги и ошибки |
| 4 | ввести X вручную |
| 5 | запустить тесты |
| 0 | выход |
 
Настройки хранятся в глобальных переменных `file_name` и `only_alarms`.
 
### Обработка ошибок
| Ситуация | Реакция программы |
|:--|:--|
| Файл не открывается | сообщение об ошибке, возврат в меню |
| Запись не является числом | сообщение, переход к следующей строке |
| X вне диапазона 1–21 | сообщение, Q не вычисляется |
| Пустая строка | пропускается |
| Пустой файл | сообщение «Файл пуст» |
| Конец файла | выводится количество записей |
 
### Проверка на малом файле
| Запись | Ожидаемое Q | Ожидаемый результат |
|:--:|:--:|:--|
| 4.50 | 50.00 | НОРМА |
| 3.25 | 47.50 | ТРЕВОГА: Q ниже нормы |
| 10.00 | 66.44 | ТРЕВОГА: Q выше нормы |
| 3.75 | 48.50 | НОРМА |
| 5.25 | 51.50 | НОРМА |
| abc | — | это не число |
| 25 | — | вне диапазона |
 
### Реализация программы
```c
#include <stdio.h>
#include <locale.h>
#include <math.h>
 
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
void show_menu();
 
char file_name[100] = "test.txt";
int only_alarms = 0;
 
 
int main(void) {
	setlocale(LC_ALL, "RUS");
	setlocale(LC_NUMERIC, "C");   // дробные числа пишутся с точкой
 
	char line[100];
	int choice = -1;
 
	while (choice != 0) {         // повторять, пока не выбран выход
		show_menu();
		if (read_line(stdin, line, 100) == 0) {
			break;
		}
		choice = -1;
		sscanf(line, "%d", &choice);
 
		if (choice == 1) {
			open_file(file_name);
		}
		else if (choice == 2) {
			printf("  Имя файла: ");
			read_line(stdin, file_name, 100);
		}
		else if (choice == 3) {
			only_alarms = !only_alarms;      // 0 станет 1, а 1 станет 0
			printf("  Режим изменён\n");
		}
		else if (choice == 4) {
			welcome();
			result();
			read_line(stdin, line, 100);     // убрать Enter после scanf
		}
		else if (choice == 5) {
			run_tests();
		}
		else if (choice != 0) {
			printf("  Нет такого пункта\n");
		}
	}
	return 0;
}
 
 
void welcome()
{
	printf("\n");
	printf("====================================================\n");
	printf("   Мониторинг реактора: концентрация кислорода (O2)\n");
	printf("----------------------------------------------------\n");
	printf("  Система преобразования показаний реактора\n");
	printf("  Математическая модель: Q = f(X)\n");
	printf("----------------------------------------------------\n");
	printf("  Допустимый диапазон X: %.0f - %.0f %%\n", low_limit, high_limit);
	printf("----------------------------------------------------\n");
	printf("  Введите концентрацию кислорода X (%%): ");
}
double calc_q(double X) {
	if (X < a) {
		X = b * sqrt(X - a + c)+b;
	}
	else if (X >= a && X <= d) {
		X = a * (X - f) + g;
	}
	else if (X > d) {
		X = e * log(X - d + a) + h;
	}
	return X;
}
 
 
void result()
{
	double X;
	if (scanf("%lf", &X) != 1) {
		printf("\n  Ошибка, введено не число!\n");
		return;
	}
	if (X >= low_limit && X <= high_limit) {
		double Q = calc_q(X);
		printf("\n  Результат Q(X): %.2lf", Q);
		printf("\n  Состояние процесса: %s\n", state_name(control_q(Q)));
	}
	else {
		printf("\n  Ошибка, введенное число лежит не в заданном диапазоне\n");
	}
}
 
int is_valid_x(double X)
{
	return X >= low_limit && X <= high_limit;
}
 
int control_q(double Q)
{
	double diff = Q - q_base;                 // отклонение от 50
	double limit = q_tolerance * q_base;      // 1.5
 
	if (fabs(diff) <= limit) {
		return state_normal;                  // отклонение допустимое: вернуть 0
	}
	if (diff < 0) {
		return state_low;                    // Q меньше 50: вернуть 1 
	}
	return state_high;                       // Q больше 50: вернуть 2
}
 
const char* state_name(int state)
{
	if (state == state_normal) {
		return "НОРМА";
	}
	if (state == state_low) {
		return "ТРЕВОГА: Q ниже нормы";
	}
	return "ТРЕВОГА: Q выше нормы";
}
 
void print_test(double X, double manual_q)
{
	if (is_valid_x(X) == 0) {
		printf("  X = %5.2lf | ОШИБКА: X вне диапазона, Q не вычисляется\n", X);
		return;
	}
	double Q = calc_q(X);
	const char* check;
	if (fabs(Q - manual_q) <= 0.005) {    // разница не больше 0.005
		check = "совпадает";
	}
	else {
		check = "РАСХОЖДЕНИЕ";
	}
	printf("  X = %5.2lf | Q = %5.2lf | вручную %5.2lf (%s) | %s\n",
		X, Q, manual_q, check, state_name(control_q(Q)));
}
 
void run_tests()
{
	double test_x[] = { 4.50,  3.25,  10.00, 3.75,  5.25,  3.74,  5.26,  1.50 };
	double manual_q[] = { 50.00, 47.50, 66.44, 48.50, 51.50, 48.48, 51.52, 8.54 };  // Q вычисленное вручную для соответственных X
	int count = sizeof(test_x) / sizeof(test_x[0]);   // число элементов
 
	printf("\n----------------------------------------------------\n");
	printf("                 Тестовые значения\n");
	printf("----------------------------------------------------\n");
	for (int i = 0; i < count; i++) {
		print_test(test_x[i], manual_q[i]);
	}
	print_test(0.50, 0.0);   // пример недопустимого значения
}
 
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
 
void open_file(const char* name)
{
	FILE* in = fopen(name, "r");
	if (in == NULL) {
		printf("  Ошибка: не удалось открыть файл %s\n", name);
		return;
	}
	char line[100]; // место для одной строки
	char extra;     // место для лишнего символа если он окажется после числа
	double X;
	int count = 0; // счетчик записей
	while (read_line(in, line, 100) == 1) {
		if (line[0] == '\0') {           // пустая строка
			continue;
		}
		count++;
 
		if (sscanf(line, "%lf %c", &X, &extra) != 1) {
			printf("  %d) ОШИБКА: это не число\n", count);
			continue;
		}
		if (is_valid_x(X) == 0) {
			printf("  %d) X = %.2lf ОШИБКА: вне диапазона\n", count, X);
			continue;
		}
 
		double Q = calc_q(X);
		int state = control_q(Q);
 
		if (only_alarms == 0 || state != state_normal) {
			printf("  %d) X = %.2lf  Q = %.2lf  %s\n", count, X, Q, state_name(state));
		}
	}
 
	if (count == 0) {
		printf("  Файл пуст\n");
	}
	else {
		printf("  Конец файла. Записей: %d\n", count);
	}
	fclose(in);
}
 
void show_menu()
{
	printf("\n  Файл: %s\n", file_name);
	printf("  1 - обработать файл\n");
	printf("  2 - выбрать другой файл\n");
	printf("  3 - показывать всё / только тревоги\n");
	printf("  4 - ввести X вручную\n");
	printf("  5 - тесты\n");
	printf("  0 - выход\n");
	printf("  Ваш выбор: ");
}
```
 
### Результат работы программы (test.txt)
Все записи:
```
  1) X = 4.50  Q = 50.00  НОРМА
  2) X = 3.25  Q = 47.50  ТРЕВОГА: Q ниже нормы
  3) X = 10.00  Q = 66.44  ТРЕВОГА: Q выше нормы
  4) X = 3.75  Q = 48.50  НОРМА
  5) X = 5.25  Q = 51.50  НОРМА
  6) ОШИБКА: это не число
  7) X = 25.00 ОШИБКА: вне диапазона
  Конец файла. Записей: 7
```
Только тревоги и ошибки:
```
  2) X = 3.25  Q = 47.50  ТРЕВОГА: Q ниже нормы
  3) X = 10.00  Q = 66.44  ТРЕВОГА: Q выше нормы
  6) ОШИБКА: это не число
  7) X = 25.00 ОШИБКА: вне диапазона
  Конец файла. Записей: 7
```
 
## Информация о разработчике
```
Имя: Харитонов Дмитрий Олегович
Группа: бИЦТ-261
Вариант: 32
```
## Информация о разработчике
```
Имя: Харитонов Дмитрий Олегович
Группа: бИЦТ-261
Вариант: 32
```
