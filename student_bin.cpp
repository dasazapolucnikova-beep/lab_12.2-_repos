#define _CRT_SECURE_NO_WARNINGS
#include "student_bin.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <string>

using namespace std;

// Допоміжна функція отримання назви спеціальності
static const char* GetSpecialtyName(Specialty sp)
{
    switch (sp)
    {
    case KN:  return "Комп. науки";
    case INF: return "Інформатика";
    case ME:  return "Мат. та екон.";
    case FI:  return "Фіз. та інф.";
    case TN:  return "Труд. навч.";
    default:  return "Невідомо";
    }
}

// Допоміжна функція для вирівнювання тексту з кирилицею в UTF-8
static string PadUtf8(const string& str, size_t width, bool alignRight = false)
{
    size_t charCount = 0;
    for (unsigned char c : str)
    {
        if ((c & 0xC0) != 0x80) // рахуємо тільки початкові байти UTF-8 символів
            charCount++;
    }
    if (charCount >= width)
        return str;

    string padding(width - charCount, ' ');
    return alignRight ? (padding + str) : (str + padding);
}

// Допоміжна функція безпечного введення цілого числа у діапазоні [minVal; maxVal]
static int InputIntInRange(const char* prompt, int minVal, int maxVal)
{
    int val;
    while (true)
    {
        cout << prompt;
        if (cin >> val && val >= minVal && val <= maxVal)
            return val;

        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка! Введіть ціле число від " << minVal << " до " << maxVal << ".\n";
    }
}

void CreateStudentsBIN(const char* fname)
{
    ofstream fout(fname, ios::binary);
    if (!fout)
    {
        cerr << "Помилка відкриття файлу \"" << fname << "\" для запису!" << endl;
        return;
    }

    int n = InputIntInRange("Введіть кількість студентів: ", 1, 100);

    for (int i = 0; i < n; i++)
    {
        Student s;
        memset(&s, 0, sizeof(Student));

        cout << "\n--- Студент №" << (i + 1) << " ---" << endl;
        cout << "Прізвище: ";
        cin >> setw(49) >> s.surname;

        s.course = InputIntInRange("Курс (1-6): ", 1, 6);

        cout << "Спеціальність (0 - Комп. науки, 1 - Інформатика, 2 - Мат. та екон., "
            << "3 - Фіз. та інф., 4 - Труд. навч.):\n";
        int spCode = InputIntInRange("Код спеціальності (0-4): ", 0, 4);
        s.specialty = static_cast<Specialty>(spCode);

        s.physics = InputIntInRange("Оцінка з фізики (2-5): ", 2, 5);
        s.math = InputIntInRange("Оцінка з математики (2-5): ", 2, 5);

        if (s.specialty == KN)
            s.third.programming = InputIntInRange("Оцінка з програмування (2-5): ", 2, 5);
        else if (s.specialty == INF)
            s.third.numericalMethods = InputIntInRange("Оцінка з чисельних методів (2-5): ", 2, 5);
        else
            s.third.pedagogy = InputIntInRange("Оцінка з педагогіки (2-5): ", 2, 5);

        fout.write(reinterpret_cast<const char*>(&s), sizeof(Student));
    }

    fout.close();
}

void PrintStudentsBIN(const char* fname)
{
    ifstream fin(fname, ios::binary);
    if (!fin)
    {
        cerr << "Помилка відкриття файлу \"" << fname << "\" для читання!" << endl;
        return;
    }

    cout << "\n=========================================================================================================\n";
    cout << "                                     ВІДОМІСТЬ УСПІШНОСТІ СТУДЕНТІВ                                      \n";
    cout << "=========================================================================================================\n";
    cout << "| " << PadUtf8("№", 3)
        << " | " << PadUtf8("Прізвище", 16)
        << " | " << PadUtf8("Курс", 4)
        << " | " << PadUtf8("Спеціальність", 15)
        << " | " << PadUtf8("Фізика", 6)
        << " | " << PadUtf8("Матем.", 6)
        << " | " << PadUtf8("Програм.", 8)
        << " | " << PadUtf8("Чис. мет.", 9)
        << " | " << PadUtf8("Педагог.", 9) << " |\n";
    cout << "---------------------------------------------------------------------------------------------------------\n";

    Student s;
    int idx = 1;
    while (fin.read(reinterpret_cast<char*>(&s), sizeof(Student)))
    {
        cout << "| " << PadUtf8(to_string(idx++), 3, true)
            << " | " << PadUtf8(s.surname, 16)
            << " | " << PadUtf8(to_string(s.course), 4, true)
            << " | " << PadUtf8(GetSpecialtyName(s.specialty), 15)
            << " | " << PadUtf8(to_string(s.physics), 6, true)
            << " | " << PadUtf8(to_string(s.math), 6, true);

        if (s.specialty == KN)
        {
            cout << " | " << PadUtf8(to_string(s.third.programming), 8, true)
                << " | " << PadUtf8("-", 9, true)
                << " | " << PadUtf8("-", 9, true) << " |\n";
        }
        else if (s.specialty == INF)
        {
            cout << " | " << PadUtf8("-", 8, true)
                << " | " << PadUtf8(to_string(s.third.numericalMethods), 9, true)
                << " | " << PadUtf8("-", 9, true) << " |\n";
        }
        else
        {
            cout << " | " << PadUtf8("-", 8, true)
                << " | " << PadUtf8("-", 9, true)
                << " | " << PadUtf8(to_string(s.third.pedagogy), 9, true) << " |\n";
        }
    }
    cout << "=========================================================================================================\n\n";
    fin.close();
}

GoodGradesCount CountGoodGrades(const char* fname)
{
    GoodGradesCount counts = { 0, 0, 0, 0, 0 };
    ifstream fin(fname, ios::binary);
    if (!fin)
        return counts;

    Student s;
    while (fin.read(reinterpret_cast<char*>(&s), sizeof(Student)))
    {
        if (s.physics == 4)
            counts.physics++;
        if (s.math == 4)
            counts.math++;

        if (s.specialty == KN && s.third.programming == 4)
            counts.programming++;
        else if (s.specialty == INF && s.third.numericalMethods == 4)
            counts.numericalMethods++;
        else if ((s.specialty == ME || s.specialty == FI || s.specialty == TN) && s.third.pedagogy == 4)
            counts.pedagogy++;
    }

    fin.close();
    return counts;
}

double CalcPercentExcellentPhysMath(const char* fname)
{
    ifstream fin(fname, ios::binary);
    if (!fin)
        return 0.0;

    Student s;
    int totalStudents = 0;
    int excellentPhysMathCount = 0;

    while (fin.read(reinterpret_cast<char*>(&s), sizeof(Student)))
    {
        totalStudents++;
        if (s.physics == 5 && s.math == 5)
            excellentPhysMathCount++;
    }

    fin.close();
    if (totalStudents == 0)
        return 0.0;

    return (static_cast<double>(excellentPhysMathCount) / totalStudents) * 100.0;
}