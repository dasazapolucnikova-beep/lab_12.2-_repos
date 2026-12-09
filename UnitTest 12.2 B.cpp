#include "pch.h"
#pragma warning(disable : 4996)
#include "CppUnitTest.h"
#include <fstream>
#include <cstring>
#include <cstdio>
#include "../Project 12.2 B/student_bin.h"
#include "../Project 12.2 B/student_bin.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest122
{
    TEST_CLASS(StudentBinTests)
    {
    public:
        TEST_METHOD(TestCountGoodGradesAndExcellentPercent)
        {
            const char* testFile = "test_students_12_2.dat";

            Student group[4];
            memset(group, 0, sizeof(group));

            // Студент 1: KN, фізика=5, матем=5 (підпадає під 5+5), прогр=4 (добре)
            strcpy(group[0].surname, "Іваненко");
            group[0].course = 1;
            group[0].specialty = KN;
            group[0].physics = 5;
            group[0].math = 5;
            group[0].third.programming = 4;

            // Студент 2: INF, фізика=4 (добре), матем=4 (добре), чис.мет=4 (добре)
            strcpy(group[1].surname, "Петренко");
            group[1].course = 2;
            group[1].specialty = INF;
            group[1].physics = 4;
            group[1].math = 4;
            group[1].third.numericalMethods = 4;

            // Студент 3: ME, фізика=5, матем=5 (підпадає під 5+5), педагогіка=4 (добре)
            strcpy(group[2].surname, "Сидоренко");
            group[2].course = 3;
            group[2].specialty = ME;
            group[2].physics = 5;
            group[2].math = 5;
            group[2].third.pedagogy = 4;

            // Студент 4: TN, фізика=4 (добре), матем=3, педагогіка=5
            strcpy(group[3].surname, "Коваленко");
            group[3].course = 1;
            group[3].specialty = TN;
            group[3].physics = 4;
            group[3].math = 3;
            group[3].third.pedagogy = 5;

            ofstream fout(testFile, ios::binary);
            fout.write(reinterpret_cast<const char*>(group), sizeof(group));
            fout.close();

            // Перевірка 1: підрахунок четвірок по предметах
            GoodGradesCount res = CountGoodGrades(testFile);
            Assert::AreEqual(2, res.physics);          // Петренко, Коваленко
            Assert::AreEqual(1, res.math);             // Петренко
            Assert::AreEqual(1, res.programming);      // Іваненко
            Assert::AreEqual(1, res.numericalMethods); // Петренко
            Assert::AreEqual(1, res.pedagogy);         // Сидоренко

            // Перевірка 2: 2 з 4 студентів мають "5" з фізики та математики -> 50.0%
            double percent = CalcPercentExcellentPhysMath(testFile);
            Assert::AreEqual(50.0, percent, 1e-6);

            remove(testFile);
        }

        TEST_METHOD(TestEmptyOrMissingFile)
        {
            GoodGradesCount res = CountGoodGrades("non_existent_file.dat");
            Assert::AreEqual(0, res.physics);
            Assert::AreEqual(0, res.math);
            Assert::AreEqual(0, res.programming);
            Assert::AreEqual(0, res.numericalMethods);
            Assert::AreEqual(0, res.pedagogy);

            double percent = CalcPercentExcellentPhysMath("non_existent_file.dat");
            Assert::AreEqual(0.0, percent, 1e-6);
        }
    };
}