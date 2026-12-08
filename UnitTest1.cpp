#include "pch.h"
#include "../ап 12.3 B/ап 12.3 B.cpp"   // перевірте шлях та назву свого файлу
#include "CppUnitTest.h"
#include <cstdio>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest
{
    TEST_CLASS(UnitTest)
    {
    public:

        // третя оцінка записується і читається правильно
        TEST_METHOD(TestThirdGrade)
        {
            Student s = {};
            s.specialty = INFORMATICS;
            setThirdGrade(s, 4);
            Assert::AreEqual(4, getThirdGrade(s));
        }

        // три критерії порівняння
        TEST_METHOD(TestCompareKeys)
        {
            // спеціальність за назвою: Informatyka < Kompiuterni nauky
            Assert::IsTrue(compareKeys(INFORMATICS, 5, "B", COMP_SCIENCE, 1, "A") < 0);
            // однакова спеціальність: менша оцінка раніше
            Assert::IsTrue(compareKeys(COMP_SCIENCE, 3, "B", COMP_SCIENCE, 5, "A") < 0);
            // однакові спеціальність та оцінка: за прізвищем
            Assert::IsTrue(compareKeys(COMP_SCIENCE, 5, "A", COMP_SCIENCE, 5, "B") < 0);
        }

        // сортування файлу, індекс та обидва види пошуку
        TEST_METHOD(TestSortAndSearch)
        {
            const char* data = "test_data.bin";
            const char* index = "test_index.bin";

            Student students[3] = {
                { "Koval",     1, COMP_SCIENCE, 5, 5,{ 5 } },
                { "Bondar",    1, INFORMATICS,  4, 4,{ 4 } },
                { "Antonenko", 1, COMP_SCIENCE, 3, 3,{ 3 } }
            };
            {
                ofstream f(data, ios::binary);
                f.write(reinterpret_cast<const char*>(students), sizeof(students));
            }

            // індекс: файл даних ще не відсортований
            BuildIndex(data, index);
            Assert::AreEqual(0, BinarySearchByIndex(data, index, "Koval", COMP_SCIENCE, 5));

            // фізичне сортування: Bondar, Antonenko, Koval
            SortFile(data);
            Assert::AreEqual(0, BinarySearch(data, "Bondar", INFORMATICS, 4));
            Assert::AreEqual(1, BinarySearch(data, "Antonenko", COMP_SCIENCE, 3));
            Assert::AreEqual(2, BinarySearch(data, "Koval", COMP_SCIENCE, 5));

            // студента немає
            Assert::AreEqual(-1, BinarySearch(data, "Koval", COMP_SCIENCE, 2));

            remove(data);
            remove(index);
        }
    };
}