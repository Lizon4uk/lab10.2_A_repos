#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_10.2_A/functions.h"
#include "../Lab_10.2_A/functions.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestLab102A
{
	TEST_CLASS(UnitTestLab102A)
	{
	public:
		
        TEST_METHOD(TestLessFunction)
        {
            Student a{ "Ааа", 1, IK, 5, 5, 3 };
            Student b{ "Ббб", 1, IK, 5, 5, 4 };

            Assert::IsTrue(Less(a, b));
            Assert::IsFalse(Less(b, a));
        }

        TEST_METHOD(TestSortPhysical)
        {
            Student s[3] =
            {
                {"Б", 1, IK, 5, 5, 3},
                {"А", 1, IK, 5, 5, 5},
                {"В", 1, IK, 5, 5, 4}
            };

            SortPhysical(s, 3);

            Assert::AreEqual(std::string("А"), s[0].prizv);
            Assert::AreEqual(std::string("В"), s[1].prizv);
            Assert::AreEqual(std::string("Б"), s[2].prizv);
        }

        TEST_METHOD(TestIndexSort)
        {
            Student s[3] =
            {
                {"Б", 1, IK, 5, 5, 3},
                {"А", 1, IK, 5, 5, 5},
                {"В", 1, IK, 5, 5, 4}
            };

            int index[3];
            BuildIndexArray(index, s, 3);

            Assert::AreEqual(0, index[0]);
            Assert::AreEqual(2, index[1]);
            Assert::AreEqual(1, index[2]);
        }

        TEST_METHOD(TestBinarySearch)
        {
            Student s[3] =
            {
                {"Б", 1, IK, 5, 5, 3},
                {"А", 1, IK, 5, 5, 5},
                {"В", 1, IK, 5, 5, 4}
            };

            int index[3];
            BuildIndexArray(index, s, 3);

            double avg_A = (5 + 5 + 5) / 3.0;

            int pos = BinSearch(index, s, 3, "А", avg_A, 5);

            Assert::AreEqual(1, pos);
        }
	};
}
