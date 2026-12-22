#include <iostream>
#include <iomanip>
#include <clocale>
#include <random>
#include <string>
using namespace std;

// Генератор случайных чисел — один на всю программу
mt19937 rng(12345);
uniform_real_distribution<double> urd(0.0, 1.0);

const int MINUT_V_DAY = 1440; //
const int DAY_ZARAD = 5000; //
const int RASXOD_V_MINUT = 2; //
const int RASXOD_PERED = 4; //
const int DAYS = 1000; // 

void simulate_day(int N, double p, int * time, int * coob);
void simulate_interval(int N, double p, double * mid_time, double * mid_coob, double * full_work);
void check_first_10_minutes(int N);
void print_table();

int main()
{
    setlocale(LC_ALL, "RUSSIAN"); // подключение русского языка
    int intervals[3] = { 1, 3, 10 };
    double loses[3] = { 0.05, 0.15, 0.30 };
    int N = 0;
    double p;
    double mid_t, mid_c, finish_chet_days;
    double table[9][5];
    
    print_table();
    cout << "| " << left  << setw(6) << "N" << " |" << setw(4) << "P потери" 
        << " | " << right << setw(14) << "Ср.время"
        << " | " << setw(16) << "Ср.доставлено" << " | " << setw(16) << "Сутки 100% |" << endl;
    int row = 0;
    for(int i = 0; i < 3; i++)
    {
        N = intervals[i];
        for(int j = 0; j < 3; j++)
        {
            p = loses[j];
            simulate_interval(N, p, &mid_t, &mid_c, &finish_chet_days);
            table[row][0] = N;
            table[row][1] = p;
            table[row][2] = mid_t;
            table[row][3] = mid_c;
            table[row][4] = finish_chet_days;
            print_table();
            cout << "| " << left << setw(6) << N << " | " << setw(7) << p << right << " | " << setw(14) << mid_t
                << " | " << setw(16) << mid_c << " | " << setw(13) << finish_chet_days << "% |" << endl;
            row ++;
        }
    }
    print_table();
    // Поиск лучшего варианта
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

    check_first_10_minutes(1);
    check_first_10_minutes(3);
    check_first_10_minutes(10);

    return 0;
}

void simulate_day(int N, double p, int * finish_time, int * finish_coob)
{
    int change_zarad = DAY_ZARAD;
    int coob = 0;
    int work_minut = 0;
    int need_zarad = 0;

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
    *finish_time = work_minut;
    *finish_coob = coob;
}

void simulate_interval(int N, double p, double * mid_time, double * mid_coob, double * full_work)
{
    long long sum_time = 0, sum_cood = 0;
    int work = 0;
    int t, co; 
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
    *mid_time = static_cast<double>(sum_time) / DAYS;
    *mid_coob = static_cast<double>(sum_cood) / DAYS;
    *full_work = 100.0 * work / DAYS;
}

void check_first_10_minutes(int N)
{
    int zarad = DAY_ZARAD;
    int need_zarad;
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
void print_table()
{
    cout << "+" + string(8, '-') + "+" + string(9, '-') + "+" + string(16, '-') + "+" 
        + string(18, '-') + "+" + string(16, '-') + "+" << endl;
}