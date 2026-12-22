/****************************************************************
*                     КАФЕДРА № 304 1 КУРС                      *
*---------------------------------------------------------------*
* Project Type  : Win32 Console Application                     *
* Project Name  : Project                                       *
* File Name     : code.cpp                                      *
* Language      : C/C++                                         *
* Programmer(s) : Васюхина А. О. Прокофьева А. В., Смагина И.А. *
* Modifyed By   :                                               *
* Lit source    :                                               *
* Created       : 20/12/26                                      *
* Last Revision : 22/12/26                                      *
* Comment(s)    : исследование влияния частоты измерений на     *
*                 работу автономного датчика                    *                            
****************************************************************/
#include <iostream>
#include <iomanip> // манипуляторы форматирования вывода (setw, setprecision, fixed)
#include <clocale> // для русского языка в консоли (setlocale)
#include <random> // генератор случайных чисел (mt19937, uniform_real_distribution)
#include <string> // работа со строками string (для линии таблицы)
using namespace std;

// Генератор случайных чисел — один на всю программу
mt19937 rng(12345);
uniform_real_distribution<double> urd(0.0, 1.0);

const int MINUT_V_DAY = 1440; // длительность рабочего дня
const int DAY_ZARAD = 5000; // заряд батареи на день
const int RASXOD_V_MINUT = 2; // расход заряда за 1 минуту
const int RASXOD_PERED = 4; // расход заряда за попытку передачи данных
const int DAYS = 1000; // общее количество моделируемых суток

void simulate_day(int N, double p, int * finish_time, int * finish_coob);// прототип функции симуляции работы датчика в течение 1 суток
void simulate_interval(int N, double p, double * mid_time, double * mid_coob, double * full_work); // прототип функции усреднения результатов
void check_first_10_minutes(int N); // прототип функции расчета расхода батареи за первые 10 минут без потерь сообщений
void print_table(); // прототип функции печати разделительной линии в таблице

int main()
{
    setlocale(LC_ALL, "RUSSIAN"); // подключение русского языка

    int intervals[3] = { 1, 3, 10 }; // массив интервалов отправки данных
    double loses[3] = { 0.05, 0.15, 0.30 }; // массив вероятностей потери данных
    int N = 0; // текущий инторвал отправки
    double p; // текущая вероятность потери
    double mid_t, mid_c, finish_chet_days; // среднее отработанное время за сутки, среднее число доставленных измерений, процент отработанных суток полностью
    double table[9][5]; // таблица 9 строк 5 столбцов

    print_table(); // верхняя разделительная линия таблицы
    // заполнение данными шапку таблицы
    cout << "| " << left << setw(6) << "N" << " |" << setw(4) << "P потери" 
        << " | " << right << setw(14) << "Ср.время"
        << " | " << setw(16) << "Ср.доставлено" << " | " << setw(16) << "Сутки 100% |" << endl;
    int row = 0; // индекс текущей строки таблицы
    for(int i = 0; i < 3; i++) // перебор интервалов отправки
    {
        N = intervals[i];
        for(int j = 0; j < 3; j++) // перебор вероятностей потери
        {
            p = loses[j];
            simulate_interval(N, p, &mid_t, &mid_c, &finish_chet_days); // моделирование 1000 суток для текущей комбинации
            // занесение результатов в таблицу
            table[row][0] = N;
            table[row][1] = p;
            table[row][2] = mid_t;
            table[row][3] = mid_c;
            table[row][4] = finish_chet_days;
            print_table(); // разделитель
            cout << "| " << left << setw(6) << N << " | " << setw(7) << p << right << " | " << setw(14) << mid_t
                << " | " << setw(16) << mid_c << " | " << setw(13) << finish_chet_days << "% |" << endl;
            row ++;
        }
    }
    print_table();
    // Поиск лучшего варианта интервала
    double best = -1.0; // лучшее среднее число доставленных измерений
    int bestIdx = -1; // номер строки лучшего варианта в таблице

    for (int i = 0; i < 9; i++) 
    {
        if ((table[i][2] >= 1200.0) && (table[i][3] > best)) 
        {
            best = table[i][3];
            bestIdx = i;
        }
    }

    if (bestIdx >= 0) 
    {
        cout << "\nЛучший интервал: отправка каждые " << table[bestIdx][0] << " мин (потери " << table[bestIdx][1] 
            << "%): время " << table[bestIdx][2] << " мин, доставлено " << table[bestIdx][3]<< " измерений.\n";
    } 
    else 
    {
        cout << "\nПодходящих интервалов не найдено.\n";
    }

    check_first_10_minutes(1); // расчет расхода за первые 10 минут работы батареи без потерь сообщений с интервалом отправки сообщений в 1 минуту
    check_first_10_minutes(3); // расчет расхода за первые 10 минут работы батареи без потерь сообщений с интервалом отправки сообщений в 3 минуты
    check_first_10_minutes(10); // расчет расхода за первые 10 минут работы батареи без потерь сообщений с интервалом отправки сообщений в 10 минут

    return 0;
}

// функция симуляции работы датчика в течение 1 суток
void simulate_day(int N, double p, int * finish_time, int * finish_coob) 
{
    int change_zarad = DAY_ZARAD; // остаток заряда
    int coob = 0; // счетчик доставленныч сообщений
    int work_minut = 0; // работа датчика в минутах
    int need_zarad = 0; // расход батареи за текущую минуту

    for(int i = 0; i < MINUT_V_DAY; i++)
    {
        need_zarad = RASXOD_V_MINUT; // базовый расход за минуту работы
        if (i % N == 0)
        {
            need_zarad += RASXOD_PERED;
        }
        if (change_zarad < need_zarad) // заряда не хватает — датчик прекращает работу
        {
            break;
        }
        change_zarad -= need_zarad; // списание расхода за минуту
        work_minut ++; // минута отработана

        // в минуту передачи сообщение доставляется с вероятностью (1 - p)
        if ((i % N == 0) && (urd(rng) >= p))
        {
            coob ++;
        }
    }
    *finish_time = work_minut; // возврат отработанного времени
    *finish_coob = coob; // возврат числа доставленных сообщений за сутки
}

// функция усреднения результатов
void simulate_interval(int N, double p, double * mid_time, double * mid_coob, double * full_work) 
{
    long long sum_time = 0, sum_cood = 0; // суммарное время работы, суммарное число доставленных сообщений
    int work = 0; // счетчик полностью отработанных суток
    int t, co; //  отработанные минуты за сутки, сообщения доставленные за сутки
    for (int i = 0; i < DAYS; i++)
    {
        simulate_day(N, p, &t, &co); // симуляция одних суток
        sum_time += t; // накопление времени
        sum_cood += co; // накопление доставленных сообщений
        if (t == MINUT_V_DAY) // сутки отработаны полностью
        {
             work ++;
        }
    }
    *mid_time = static_cast<double>(sum_time) / DAYS; // среднее время работы за сутки
    *mid_coob = static_cast<double>(sum_cood) / DAYS; // среднее число доставленных сообщений за сутки
    *full_work = 100.0 * work / DAYS; // доля полных суток в процентах
}

// расчет расхода за первые 10 минут работы батареи без потерь сообщений
void check_first_10_minutes(int N) 
{
    int zarad = DAY_ZARAD; //  остаток заряда
    int need_zarad; // расход заряда батареи
    cout << "\nПроверка расхода за первые 10 минут, N = " << N << endl;
    for(int i = 0; i < 10; i++)
    {
        need_zarad = RASXOD_V_MINUT;
        if (i % N == 0)
        {
            need_zarad += RASXOD_PERED;
        }
        zarad -= need_zarad;
        cout << "минута " << setw(2) << i;
        if (i % N == 0) 
        {
            cout << " (передача)";
        } 
        else 
        {
            cout << "            ";
        }
        cout << ": расход " << need_zarad << " остаток заряда " << zarad << endl;
    }
    cout << "Итог: за первые 10 минут израсходовано " << DAY_ZARAD - zarad << " ед. заряда\n";
}

// функция печати разделительной строки в таблице 
void print_table() 
{
    cout << "+" + string(8, '-') + "+" + string(9, '-') + "+" + string(16, '-') + "+" 
        + string(18, '-') + "+" + string(16, '-') + "+" << endl;
}
