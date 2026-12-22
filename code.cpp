#include <iostream>
#include <iomanip>
#include <clocale>
#include <random>
#include <string>
using namespace std;

// Генератор случайных чисел — один на всю программу
mt19937 rng(12345);
uniform_real_distribution<double> urd(0.0, 1.0);

const int MINUT_V_DAY = 1440; // длительность рабочего дня
const int DAY_ZARAD = 5000; // заряд батареи на день
const int RASXOD_V_MINUT = 2; // расход заряда за 1 минуту
const int RASXOD_PERED = 4; // расход заряда за попытку передачи данных
const int DAYS = 1000; // общее количество моделируемых суток

void simulate_day(int N, double p, int * time, int * coob); // // функция симуляции работы датчика в течение 1 суток
void simulate_interval(int N, double p, double * mid_time, double * mid_coob, double * full_work); // функция усреднения результатов
void check_first_10_minutes(int N); // функция расчета расхода батареи за первые 10 минут без потерь сообщений
void print_table(); // функция печати разделительной линии в таблице

int main()
{
    setlocale(LC_ALL, "RUSSIAN"); // подключение русского языка
    
    int intervals[3] = { 1, 3, 10 }; // массив содержащий интервалы отправки данных
    double loses[3] = { 0.05, 0.15, 0.30 }; // массив содержащий вероятности потере данных
    int N = 0; // текущий инторвал отправки
    double p; // текущая вероятность потери
    double mid_t, mid_c, finish_chet_days; // среднее отработанное время за сутки, среднее число доставленных измерений, процент отработанных суток полностью
    double table[9][5]; // таблица 9 строк 5 столбцов
    
    print_table(); 
    // заполнение данными шапку таблицы
    cout << "| " << left  << setw(6) << "N" << " |" << setw(4) << "P потери" 
        << " | " << right << setw(14) << "Ср.время"
        << " | " << setw(16) << "Ср.доставлено" << " | " << setw(16) << "Сутки 100% |" << endl;
    int row = 0; // индекс строки таблицы
    for(int i = 0; i < 3; i++) // автовыбор интервала
    {
        N = intervals[i];
        for(int j = 0; j < 3; j++) // заполнение таблицы
        {
            p = loses[j];
            simulate_interval(N, p, &mid_t, &mid_c, &finish_chet_days);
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
    double best = -1.0;
    int bestIdx = -1;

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

void simulate_day(int N, double p, int * finish_time, int * finish_coob) // функция симуляции работы датчика в течение 1 суток
{
    int change_zarad = DAY_ZARAD; // остаток заряда
    int coob = 0; // счетчик доставленныч сообщений
    int work_minut = 0; // работа датчика в минутах
    int need_zarad = 0; // расход батареи нужный сейчас

    for(int i = 0; i < MINUT_V_DAY; i++)
    {
        need_zarad = RASXOD_V_MINUT;
        if (i % N == 0)
        {
            need_zarad += RASXOD_PERED;
        }
        if (change_zarad < need_zarad)
        {
            break;
        }
        change_zarad -= need_zarad;
        work_minut ++;

        if ((i % N == 0) && (urd(rng) >= p))
        {
            coob ++;
        }
    }
    *finish_time = work_minut; // отработанное время в итоге 
    *finish_coob = coob; // доставленные сообщения за день
}

void simulate_interval(int N, double p, double * mid_time, double * mid_coob, double * full_work) // функция усреднения результатов
{
    long long sum_time = 0, sum_cood = 0; // суммарное время, суммарный заряд 
    int work = 0; // счетчик отработанных суток
    int t, co;  //  отработанные минуты за сутки, сообщения доставленные за сутки
    for (int i = 0; i < DAYS; i++)
    {
        simulate_day(N, p, &t, &co);
        sum_time += t;
        sum_cood += co;
        if (t == MINUT_V_DAY)
        {
            work ++;
        }
    }
    *mid_time = static_cast<double>(sum_time) / DAYS; // среднее время отработанное за сутки
    *mid_coob = static_cast<double>(sum_cood) / DAYS; // среднее число доставленных сообщений за сутки
    *full_work = 100.0 * work / DAYS;
}

void check_first_10_minutes(int N) // расчет расхода за первые 10 минут работы батареи без потерь сообщений
{
    int zarad = DAY_ZARAD; //  остаток заряда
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
            cout << "             ";
        }
        cout << ": расход " << need_zarad << " остаток заряда " << zarad << endl;
    }
    cout << "Итог: за первые 10 минут израсходовано " << DAY_ZARAD - zarad << " ед. заряда\n";
}
void print_table() // функция печати разделительной строки в таблице 
{
    cout << "+" + string(8, '-') + "+" + string(9, '-') + "+" + string(16, '-') + "+" 
        + string(18, '-') + "+" + string(16, '-') + "+" << endl;
}
