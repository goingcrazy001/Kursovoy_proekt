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
Файл открывается функцией `fopen` и закрывается функцией `fclose`. Одна запись читается функцией `read_record`: значение считывается через `fscanf` с форматом `%lf`, по возвращаемому значению определяется, было ли это число. Остаток строки дочитывает `skip_rest`: если после числа есть лишние символы (например, `3.5abc`), запись считается ошибочной. Пустые строки `fscanf` пропускает сам.
 
### Чтение со стандартного потока ввода
Функции `process_stream` передаётся любой поток: `FILE*` от `fopen` или `stdin`. При вводе с клавиатуры отчёт не ведётся (`out = NULL`). Если строка не читается как число, она считывается как слово и сравнивается с `S` — это конец ввода.

### Блок-схема чтения из потока
<img width="636" height="937" alt="image" src="https://github.com/user-attachments/assets/ac580f34-5032-4d8e-86e7-705c3f364b62" />

[Ссылкка на блок-схему](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&title=JNFjbaf6af6aFAWcaw4wvab.drawio&dark=auto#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)
 
### Порядок обработки измерения
Прочитать строку → проверить, что это число → получить X → проверить диапазон → вычислить Q → определить состояние → вывести результат → перейти к следующей строке. 
 
### Распределение обязанностей между функциями
| Функция | Что делает |
|:--|:--|
| `process_file(name)` | открывает входной файл и отчёт, вызывает `process_stream`, закрывает файлы |
| `process_stream(in, out, stop_on_word)` | цикл по записям потока и итоговая строка |
| `read_record(in, stop_on_word, &X)` | читает одну запись и возвращает результат чтения |
| `handle_record(out, index, status, X)` | проверяет запись, вычисляет Q и состояние |
| `report_record`, `report_error` | выводят результат или ошибку на экран и в отчёт |
| `print_result(stream, index, X, Q, state)` | форматирует строку результата |
| `skip_rest(in)` | дочитывает строку и проверяет, не осталось ли лишних символов |
| `process_manual_input()` | запрос X, проверка, вывод результата |
| `calc_q`, `is_valid_x`, `control_q`, `state_name` | расчёт Q, проверка диапазона, состояние и его название |
| `load_q_array`, `calc_mean`, `calc_stddev`, `print_statistics` | загрузка массива, среднее арифметическое, среднеквадратическое отклонение, вывод статистики |
| `read_menu_choice`, `show_menu` | меню |
| `run_tests` | тестовые значения |
 
### Управление программой
| Пункт меню | Действие |
|:--:|:--|
| 1 | обработать файл |
| 2 | выбрать другой файл |
| 3 | показывать всё / только тревоги |
| 4 | ввести X вручную |
| 5 | запустить тесты |
| 6 | обработать ввод с клавиатуры (стандартный поток ввода) |
| 7 | статистика по Q[1..14] |
| 8 | изменить базовое значение Q |
| 9 | изменить допуск, % |
| 10 | изменить имя файла отчёта |
| 0 | выход |
 
Настройки хранятся в глобальных переменных `file_name`, `report_name`, `only_alarms`, `q_base` и `q_tolerance`. Имена файлов вводятся без пробелов.
 
### Запись результатов в файл
При обработке файла результаты выводятся на экран и одновременно записываются в файл отчёта (по умолчанию `report.txt`). Файл открывается в режиме `"w"`, то есть перезаписывается при каждой обработке. Результаты выводит функция `report_record`, ошибки — `report_error`.
В отчёт всегда попадают все записи, включая ошибки. Режим «только тревоги» влияет только на экран. При вводе с клавиатуры отчёт не ведётся.
 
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
  7) ОШИБКА: вне диапазона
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
| Конец ввода с клавиатуры | выводится итог, программа возвращается в меню |
| Некорректный пункт меню | сообщение «Такого пункта нет» |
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
  Базовое Q: 50.00 | Допуск: 3.0 %
  Показ: все записи
----------------------------------------------------
  1 - обработать файл
  2 - выбрать другой файл
  3 - показывать всё / только тревоги
  4 - ввести X вручную
  5 - тесты
  6 - обработать ввод с клавиатуры
  7 - статистика по Q[1..14]
  8 - изменить базовое значение Q
  9 - изменить допуск, %
  10 - изменить имя файла отчёта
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
 
Ввод с клавиатуры (пункт 6), ввод закончен символом `S`:
```
  Вводите X по одному в строке. Конец ввода: S
1
  1) X = 1.00  Q = 5.00  ТРЕВОГА: Q ниже нормы
4
  2) X = 4.00  Q = 49.00  НОРМА
6
  3) X = 6.00  Q = 53.00  ТРЕВОГА: Q выше нормы
23
  4) ОШИБКА: вне диапазона
xyz
  5) ОШИБКА: это не число
S
  Конец файла. Записей: 5
```
Ручной ввод (пункт 4):
```
  Введите концентрацию кислорода X (%): 5
 
  X = 5.00  Q = 51.00  НОРМА
```
 
## Задание 4 (КТ4). Статистический анализ
 
### Накопление данных
При выборе пункта 7 функция `load_q_array` читает выбранный входной файл и сохраняет значения $Q$ корректных записей в массив `Q[]` объёмом $N=40$ (не более первых 40). Ошибочные записи пропускаются. Ввод с клавиатуры в статистике не участвует.
 
Статистика считается по подмассиву $Q[1..14]$ (константа `STAT_COUNT`) и выводится пунктом меню 7. Если накоплено меньше 14 значений, программа сообщает, что данных недостаточно.
 
### Формулы
Среднее арифметическое:
 
$$\bar Q = \frac{1}{n}\sum_{i=1}^{n} Q_i$$
 
Среднеквадратическое отклонение:
 
$$S = \sqrt{\frac{1}{n-1}\sum_{i=1}^{n}\left(Q_i-\bar Q\right)^2}$$
 
где $n=14$.
 
### Ручной расчёт по data.txt
Все 14 значений лежат на втором участке функции, поэтому $Q = 2\cdot(X-4.5)+50$.
 
| i | X | Q | Q − Q̄ | (Q − Q̄)² |
|:--:|:--:|:--:|:--:|:--:|
| 1 | 3.91 | 48.82 | −1.0843 | 1.1757 |
| 2 | 4.10 | 49.20 | −0.7043 | 0.4960 |
| 3 | 4.22 | 49.44 | −0.4643 | 0.2156 |
| 4 | 5.06 | 51.12 | 1.2157 | 1.4780 |
| 5 | 4.49 | 49.98 | 0.0757 | 0.0057 |
| 6 | 3.25 | 47.50 | −2.4043 | 5.7806 |
| 7 | 3.94 | 48.88 | −1.0243 | 1.0492 |
| 8 | 4.51 | 50.02 | 0.1157 | 0.0134 |
| 9 | 4.98 | 50.96 | 1.0557 | 1.1145 |
| 10 | 4.53 | 50.06 | 0.1557 | 0.0242 |
| 11 | 5.12 | 51.24 | 1.3357 | 1.7841 |
| 12 | 6.10 | 53.20 | 3.2957 | 10.8617 |
| 13 | 4.32 | 49.64 | −0.2643 | 0.0698 |
| 14 | 3.80 | 48.60 | −1.3043 | 1.7012 |
 
$$\sum Q_i = 698.66, \quad \bar Q = \frac{698.66}{14} \approx 49.9043$$
 
$$\sum (Q_i-\bar Q)^2 \approx 25.7697, \quad S = \sqrt{\frac{25.7697}{13}} \approx 1.4079$$
 
### Вывод программы
Выбран файл `data.txt` (пункт 2), затем пункт 7:
```
  Накоплено значений Q: 40 из 40
  Статистика по подмассиву Q[1..14]:
  Среднее арифметическое:          49.9043
  Среднеквадратическое отклонение: 1.4079
```
Результат программы совпадает с ручным расчётом.
 
## Информация о разработчике
```
Имя: Харитонов Дмитрий Олегович
Группа: бИЦТ-261
Вариант: 32
```
 
 
