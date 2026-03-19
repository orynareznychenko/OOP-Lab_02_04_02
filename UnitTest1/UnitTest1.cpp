#include "pch.h"
#include "CppUnitTest.h"
#include <string>
#include "../ООП_РІ-13_Резниченко_ЛР-2.4.2/Directory.h"
#include "../ООП_РІ-13_Резниченко_ЛР-2.4.2/FileRecord.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTests
{
    TEST_CLASS(UnitTest1)
    {
    public:
        TEST_METHOD(TestMethod1)
        {
            // 1. Тест FileRecord та інкременту
            FileRecord f1("test", "txt", 100);
            Assert::IsTrue(f1.getName() == "test");

            f1++; // 100 -> 101
            Assert::AreEqual(101L, f1.getSize());

            // 2. Тест Directory та додавання
            Directory d1("Work", 5);
            d1.addFile(f1);
            Assert::AreEqual(1, d1.getCount());

            // 3. Тест логіки множин (Об'єднання)
            Directory d2("Backup", 5);
            d2.addFile(f1); // спільний файл

            Directory dUnion = d1 + d2;
            // В об'єднанні має бути 1 файл (бо d1 і d2 мають однаковий f1)
            Assert::AreEqual(1, dUnion.getCount());

            // 4. Тест об'єму
            long total = dUnion.calculateTotalVolume();
            Assert::AreEqual(101L, total);
        }

        TEST_METHOD(TestSetIntersection)
        {
            Directory d1("A", 5);
            Directory d2("B", 5);
            FileRecord f1("common", "exe", 500);
            FileRecord f2("unique", "txt", 100);

            d1.addFile(f1);
            d1.addFile(f2);
            d2.addFile(f1);

            Directory dInter = d1 * d2; // Перетин
            Assert::AreEqual(1, dInter.getCount());
            Assert::IsTrue(dInter[0].getName() == "common");
        }
    };
}