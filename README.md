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
- $X = 3.25: Q = 2·(3.25 − 4.5) + 50 = 47.50; 
- $X = 3.75: Q = 2·(3.75 − 4.5) + 50 = 48.50; 
- $X = 5.25: Q = 2·(5.25 − 4.5) + 50 = 51.50; 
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
<img width="553" height="977" alt="image" src="https://github.com/user-attachments/assets/26c257cc-d676-4ecf-964b-38238a6d6b4c" />

[Ссылка на блок-схему](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&title=3_chtenie_iz_potoka.drawio&dark=auto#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)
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
