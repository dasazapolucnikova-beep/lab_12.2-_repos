#include <iostream>
#include <iomanip>
#include <Windows.h>
#include "student_bin.h"

using namespace std;

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    char fname[100];
    cout << "Введіть ім'я бінарного файлу: ";
    cin >> setw(99) >> fname;

    CreateStudentsBIN(fname);
    PrintStudentsBIN(fname);

    // 1. Кількість оцінок "добре" (4) з кожного предмета
    GoodGradesCount goodCounts = CountGoodGrades(fname);
    cout << "Кількість оцінок \"добре\" (4) з кожного предмета:\n";
    cout << " - Фізика:            " << goodCounts.physics << endl;
    cout << " - Математика:        " << goodCounts.math << endl;
    cout << " - Програмування:     " << goodCounts.programming << endl;
    cout << " - Чисельні методи:   " << goodCounts.numericalMethods << endl;
    cout << " - Педагогіка:        " << goodCounts.pedagogy << endl;

    // 2. Процент студентів з оцінкою "5" і з фізики, і з математики
    double percent = CalcPercentExcellentPhysMath(fname);
    cout << fixed << setprecision(2);
    cout << "\nПроцент студентів, які отримали \"5\" і з фізики, і з математики: "
        << percent << "%" << endl;

    return 0;
}