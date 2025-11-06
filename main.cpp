#include <iostream>
#include <iomanip>

using namespace std;

void new_array(int** a, int rowCount, int colCount, int i);
void CreateArray(int** a, int rowCount, int colCount, const int Low, const int High, int i, int j);
void Print(int** a, int rowCount, int colCount, int i, int j);
void Change(int** a, const int row1, const int row2, const int colCount, int j);
void Sort(int** a, const int rowCount, const int colCount, int i, int j);
void Calc(int** a, int rowCount, int colCount, int& sum, int& count, int i, int j);
void DeleteArray(int** a, int rowCount, int i);

int main()
{
    srand((unsigned)time(NULL));

    int sum = 0;
    int count = 0;

    int rowCount = 8;
    int colCount = 5;

    int** a = new int* [rowCount];
	new_array(a, rowCount, colCount, 0);

	CreateArray(a, rowCount, colCount, -17, 14, 0, 0);
    cout << "Initial array:" << endl;
	Print(a, rowCount, colCount, 0, 0);

	Sort(a, rowCount, colCount, 0, 0);
    cout << endl;
	cout << "Sorted array:" << endl;
	Print(a, rowCount, colCount, 0, 0);

	Calc(a, rowCount, colCount, sum, count, 0, 0);
	cout << endl;
    cout << "Modified array after sum and counting:" << endl;
	Print(a, rowCount, colCount, 0, 0);

	cout << endl;
    cout << "Sum: " << sum << endl; cout << "Count: " << count << endl;

	DeleteArray(a, rowCount, 0);

    return 0;
}

void new_array(int** a, int rowCount, int colCount, int i)
{
    if (i < rowCount)
    {
        a[i] = new int[colCount];
        new_array(a, rowCount, colCount, i + 1);
    }
}

void CreateArray(int** a, int rowCount, int colCount, const int Low, const int High, int i, int j)
{
    if (i < rowCount)
    {
        if (j < colCount)
        {
            a[i][j] = Low + rand() % (High - Low + 1);
            CreateArray(a, rowCount, colCount, Low, High, i, j + 1);
        }
        else
        {
            CreateArray(a, rowCount, colCount, Low, High, i + 1, 0);
        }
    }
}

void Print(int** a, int rowCount, int colCount, int i, int j)
{
    if (i < rowCount)
    {
        if (j < colCount)
        {
            cout << setw(4) << a[i][j];
            Print(a, rowCount, colCount, i, j + 1);
        }
        else
        {
            cout << endl;
            Print(a, rowCount, colCount, i + 1, 0);
        }
    }
}

void Change(int** a, const int row1, const int row2, const int colCount, int j)
{
    if (j < colCount)
    {
        int temp = a[row1][j];
        a[row1][j] = a[row2][j];
        a[row2][j] = temp;
        Change(a, row1, row2, colCount, j + 1);
    }
}

void Sort(int** a, const int rowCount, const int colCount, int i, int j)
{
    if (i < rowCount - 1)
    {
        if (j < rowCount - i - 1)
        {
            if ((a[j][0] > a[j + 1][0]) ||
                (a[j][0] == a[j + 1][0] && a[j][1] > a[j + 1][1]) ||
                (a[j][0] == a[j + 1][0] && a[j][1] == a[j + 1][1] && a[j][2] > a[j + 1][2]))
            {
                Change(a, j, j + 1, colCount, 0);
            }
            Sort(a, rowCount, colCount, i, j + 1);
        }
        else
            Sort(a, rowCount, colCount, i + 1, 0);
    }
}

void Calc(int** a, int rowCount, int colCount, int& sum, int& count, int i, int j)
{
    if (i < rowCount)
    {
        if (j < colCount)
        {
            if (a[i][j] < 0 && !(a[i][j] % 4 == 0))
            {
                sum += a[i][j];
                a[i][j] = 0;
                count++;
            }
            Calc(a, rowCount, colCount, sum, count, i, j + 1);
        }
        else
            Calc(a, rowCount, colCount, sum, count, i + 1, 0);
    }
}

void DeleteArray(int** a, int rowCount, int i)
{
    if (i < rowCount)
    {
        delete[] a[i];
        DeleteArray(a, rowCount, i + 1);
    }
    else
        delete[] a;
}