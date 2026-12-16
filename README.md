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

## Структура проекта
Программа написана на языке C и разбита на модули. Все файлы лежат в папке `Kursovoy_proekt/`.
 
| Файл | Назначение |
|:--|:--|
| `main.c` | точка входа, настройки программы, цикл меню |
| `calculations.h` | константы, перечисление `ProcessState`, объявления функций |
| `calculations.c` | расчёт Q, контроль, чтение из потока, запись отчёта, вывод меню |
| `test.txt` | малый тестовый файл (7 записей, в том числе ошибочные) |
| `data.txt` | 40 измерений |
| `empty.txt` | пустой файл для проверки обработки пустого ввода |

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

### Блок-схема расчета Q
<img width="786" height="881" alt="image" src="https://github.com/user-attachments/assets/f89b4799-3eba-4f1e-a903-e41f68be38c8" />

[Ссылка на блок-схему](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&title=%D1%81alc_q.drawio&dark=auto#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)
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

### Блок-схема базового контроля
<img width="792" height="788" alt="image" src="https://github.com/user-attachments/assets/9d53a5c1-a5ac-4a4f-a8f7-b2e3a2b22e9c" />

[Ссылка на блок-схему](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&title=control_q.drawio&dark=auto#R7ZrdkuIoFICfJlW7F91FiPnx0mj37Fxs7UxZWzt9ZaHBJNUkpAmO9jz9EgIm0eiora1ta1kUHOBAOB8HCDGsfrKYxgQb1oMBegYExd/qBzEKGUpEIkWJyBwYEJqjCU05o2T0IlIiKw7KDFAk6/W1lmTxhaEs+psGmAhJsFCKOl2r1BC8KokFlCRkWqtZCYbxL90HoKSzOMB5oyCnlPA4awpFj1M84Q0ZYozOm8WmlDRbzVCIaw9XCoYTRPBasf/igEel1INuJf8Lx2GkWzadbpkzRpPnkNFZqtozoDWVvzI7QVqXajePUEDnW8dZjzajlG/MrkzSx4SsGq8IH/evuxwFhlP+dnXZujrVQs5f9cjLscNFDaHDn0cxx8MMTYrcuYBNyCKeEJEyRVSQTfqUUCbrWo/yJ+S5wPgZ13KA/BU1BOKb5ApD0xbpsl8/EZmpfgVxYUMgE+B7EXuAhucZ3aLcy2iMcmxAh4jn8sdMxMIiRuIk5staLyNOCWYoFU8jZH1o+G6tsmwQM44XtbHZPsi1iYhpgjl7FemoBqZjl3rnFcSwq2yomoG2KqPmqs5GagqFS827Gl6UUbbfG5GgBbkWRiKajGf5RfFhuH2JiNvXbHSNXkfEKwYeT2NjE4B1IzsrRnZBw8hm1z6nleFHtbL2AtBBSdELOd+FAFyagS37nAZmYBcDi7UvK6KiFCIEEyq3JJafYRaLvmK2mvetyvDz0kzgviRggfUu4rKWDYb5jKXyuRHHo5SyBJH1heIPQ/S7O5DhQxH2gIz3ZQj+PNHq0MKV2+TKgc3VAZpn5Wqn5eETckXEHrIdqh6s4WTLEFaYiY26BMywCjvIbY1I+xJE35OhI0O7mSUqm4ZXSvoy7l8Oo5Z7VkZ3Wtw+IaORMOoxIYUldzL0Lh7S5VZcQWqf1ZFi1Tkc6HPwTp61KD5UScp4REOaIvJQSf3m8a3GHU6DXnEwF8kxoZPnUvQYE11gfwAJGmPiLw/cbVSvMooXMf8hp45OPS37J8a+llUkn9RjlOPAEQsxbxxl6/v/wyhimCAe/2waQSFzB+69LZDs0lrV5jcap7zS3dF7So0jaDaU0xmbYFVpNyAbWC4f8ZQQm3tALJ+nYbwb1+tc6/P3WcE+vfeDh4ETXLFHNGvc1FD5ofpdcXNvt5LDwDo5xardkcsvOA1FYuvnHttBak10Os3xBTs/68bw0b0fbGd4oHaXxRbyRP7QdJxPS3LnQJLh9ZL8Zm/cso7fvPEJGbZvDB/bG7ObNz4Hyc5hJLNPRfI6rXeLJwdGwy///sogHnwPh1/jf+5aCD4Jr13TOjauG94TONbKwa0cgwt/UeAeyDS4Xqa37DBMY22HIZODRX37MXjd6LnPOhc8GxzJdwtrodeanqyAPN9Py8aJ1dVv3PTFWsfeb/7sqd/R76j30y/nXTkQb/Mj3Q3d+VB+xDvQj1zxmfua/Yj3Af1IB9z8yKX7kVaud7uAIyTOcvz7a155v/w1zeMAK8nvv2CrDldAHq5cHRehr25U4SmuTz1lw9r1qblyfWqZzevTO2vF7u96gbDNMZ3ZgD199b28Bi9Pys77mU7fdC9N5943jefAdzCeLLPhm2k916uv15ufx4tc/YV8maEqVF/S/w8=)
 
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
- $X = 3.25: Q = 2·(3.25 − 4.5) + 50 = 47.50$; 
- $X = 3.75: Q = 2·(3.75 − 4.5) + 50 = 48.50$; 
- $X = 5.25: Q = 2·(5.25 − 4.5) + 50 = 51.50$; 
- $X = 3.74: Q = 2·(3.74 − 4.5) + 50 = 48.48$
- $X = 5.26: Q = 2·(5.26 − 4.5) + 50 = 51.52$
- $X = 10.00: Q = 4·ln(5) + 60 ≈ 66.44$
- $X = 1.50: Q = 5·√0.5 + 5 ≈ 8.54$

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

### Блок-схема чтения из потока
<img width="497" height="977" alt="image" src="https://github.com/user-attachments/assets/6b0b6a12-453a-4c09-b146-00327536af11" />

[Ссылка на блок-схему](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&title=open_file_flowchart_fixed%20(1).drawio&dark=auto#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)
### Порядок обработки измерения
Прочитать строку → получить X → проверить диапазон → вычислить Q → определить состояние → вывести результат → перейти к следующей строке.
 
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

### Запись результатов в файл
При обработке файла результаты выводятся на экран и одновременно записываются в файл отчёта `report.txt`. Файл открывается в режиме `"w"`, то есть перезаписывается при каждой обработке. Строка с результатом измерения записывается функцией `log_result`.
 
В отчёт всегда попадают все записи, включая ошибки. Режим «только тревоги» влияет только на экран.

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
 
Содержимое `report.txt` после обработки `test.txt`:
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
### Обработка ошибок
| Ситуация | Реакция программы |
|:--|:--|
| Файл не открывается | сообщение об ошибке, возврат в меню |
| Файл отчёта не открывается | сообщение об ошибке, возврат в меню |
| Имя отчёта совпадает с именем входного файла | сообщение об ошибке, входной файл не затирается |
| Запись не является числом | сообщение, переход к следующей строке |
| X вне диапазона 1–21 | сообщение, Q не вычисляется |
| Пустая строка | пропускается |
| Пустой файл | сообщение «Файл пуст» |
| Конец файла | выводится количество записей |
 
### Результат работы программы (data.txt)
Все записи:
```
====================================================
   Мониторинг реактора: концентрация кислорода (O2)
   Допустимый диапазон X: 1 - 21 %
----------------------------------------------------
  Входной файл: data.txt | Отчёт: report.txt
  Показ: все записи
----------------------------------------------------
  1 - обработать файл
  2 - выбрать другой файл
  3 - показывать всё / только тревоги
  4 - ввести X вручную
  5 - тесты
  0 - выход
  Ваш выбор: 1
  1) X = 3.91  Q = 48.82  НОРМА
  2) X = 4.10  Q = 49.20  НОРМА
  3) X = 4.22  Q = 49.44  НОРМА
  4) X = 5.06  Q = 51.12  НОРМА
  5) X = 4.49  Q = 49.98  НОРМА
  6) X = 3.25  Q = 47.50  ТРЕВОГА: Q ниже нормы
  7) X = 3.94  Q = 48.88  НОРМА
  8) X = 4.51  Q = 50.02  НОРМА
  9) X = 4.98  Q = 50.96  НОРМА
  10) X = 4.53  Q = 50.06  НОРМА
  11) X = 5.12  Q = 51.24  НОРМА
  12) X = 6.10  Q = 53.20  ТРЕВОГА: Q выше нормы
  13) X = 4.32  Q = 49.64  НОРМА
  14) X = 3.80  Q = 48.60  НОРМА
  15) X = 4.86  Q = 50.72  НОРМА
  16) X = 3.98  Q = 48.96  НОРМА
  17) X = 3.81  Q = 48.62  НОРМА
  18) X = 1.50  Q = 8.54  ТРЕВОГА: Q ниже нормы
  19) X = 4.98  Q = 50.96  НОРМА
  20) X = 4.97  Q = 50.94  НОРМА
  21) X = 5.13  Q = 51.26  НОРМА
  22) X = 4.08  Q = 49.16  НОРМА
  23) X = 3.91  Q = 48.82  НОРМА
  24) X = 7.80  Q = 64.12  ТРЕВОГА: Q выше нормы
  25) X = 5.17  Q = 51.34  НОРМА
  26) X = 3.96  Q = 48.92  НОРМА
  27) X = 4.02  Q = 49.04  НОРМА
  28) X = 3.83  Q = 48.66  НОРМА
  29) X = 3.87  Q = 48.74  НОРМА
  30) X = 2.40  Q = 45.80  ТРЕВОГА: Q ниже нормы
  31) X = 4.29  Q = 49.58  НОРМА
  32) X = 4.03  Q = 49.06  НОРМА
  33) X = 4.23  Q = 49.46  НОРМА
  34) X = 5.10  Q = 51.20  НОРМА
  35) X = 4.03  Q = 49.06  НОРМА
  36) X = 10.00  Q = 66.44  ТРЕВОГА: Q выше нормы
  37) X = 4.83  Q = 50.66  НОРМА
  38) X = 4.60  Q = 50.20  НОРМА
  39) X = 4.61  Q = 50.22  НОРМА
  40) X = 4.88  Q = 50.76  НОРМА
  Конец файла. Записей: 40
  Отчёт записан в файл report.txt
```
Только тревоги и ошибки:
```
  6) X = 3.25  Q = 47.50  ТРЕВОГА: Q ниже нормы
  12) X = 6.10  Q = 53.20  ТРЕВОГА: Q выше нормы
  18) X = 1.50  Q = 8.54  ТРЕВОГА: Q ниже нормы
  24) X = 7.80  Q = 64.12  ТРЕВОГА: Q выше нормы
  30) X = 2.40  Q = 45.80  ТРЕВОГА: Q ниже нормы
  36) X = 10.00  Q = 66.44  ТРЕВОГА: Q выше нормы
  Конец файла. Записей: 40
  Отчёт записан в файл report.txt
```
 
## Информация о разработчике
```
Имя: Харитонов Дмитрий Олегович
Группа: бИЦТ-261
Вариант: 32
```
