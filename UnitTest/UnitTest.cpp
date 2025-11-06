#include "pch.h"
#include "CppUnitTest.h"
#include "../main.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest
{
	TEST_CLASS(UnitTest)
	{
	public:
		
        TEST_METHOD(CalcTest)
        {
            const int rows = 3;
            const int cols = 4;

            int** a = new int* [rows];

            int values[3][4] = {
                {-1, -2, -3, -4},
                {-5, -6, -7, -8},
                {-9, 3, -1, -2}
            };

            for (int i = 0; i < rows; ++i) {
                a[i] = new int[cols];
                for (int j = 0; j < cols; ++j) {
                    a[i][j] = values[i][j];
                }
            }

            int sum = 0, count = 0;
            Calc(a, rows, cols, sum, count, 0, 0);
            Assert::AreEqual(-36, sum);
            Assert::AreEqual(9, count);

            for (int i = 0; i < rows; ++i) delete[] a[i];
            delete[] a;
        }
        TEST_METHOD(SortTest)
        {
            const int rows = 4;
            const int cols = 3;

            int** a = new int* [rows];

            int values[4][3] = {
                {3, 2, 1},
                {1, 3, 2},
                {3, 1, 2},
                {1, 2, 3}
            };

            int expected[4][3] = {
                {1, 2, 3},
                {1, 3, 2},
                {3, 1, 2},
                {3, 2, 1}
            };

            for (int i = 0; i < rows; ++i) {
                a[i] = new int[cols];
                for (int j = 0; j < cols; ++j) {
                    a[i][j] = values[i][j];
                }
            }

            Sort(a, rows, cols, 0, 0);

            for (int i = 0; i < rows; ++i)
                for (int j = 0; j < cols; ++j)
                    Assert::AreEqual(expected[i][j], a[i][j]);

            for (int i = 0; i < rows; ++i) delete[] a[i];
            delete[] a;
        }
	};
}
