#include <iostream>
#include <iomanip>
#include <ctime>
using namespace std;

// --- Введення ---
void InputRow(int** a, int n, int rowNo, int colNo)
{
    cout << "a[" << rowNo << "][" << colNo << "] = ";
    cin >> a[rowNo][colNo];
    if (colNo < n - 1)
        InputRow(a, n, rowNo, colNo + 1);
}

void InputRows(int** a, int n, int rowNo)
{
    InputRow(a, n, rowNo, 0);
    if (rowNo < n - 1)
        InputRows(a, n, rowNo + 1);
}

// --- Виведення ---
void PrintRow(int** a, int n, int rowNo, int colNo)
{
    cout << setw(4) << a[rowNo][colNo];
    if (colNo < n - 1)
        PrintRow(a, n, rowNo, colNo + 1);
    else
        cout << endl;
}

void PrintRows(int** a, int n, int rowNo)
{
    PrintRow(a, n, rowNo, 0);
    if (rowNo < n - 1)
        PrintRows(a, n, rowNo + 1);
}

// --- Перевірка, чи елемент локальний мінімум ---
bool IsLocalMin(int** a, int n, int i, int j)
{
    for (int di = -1; di <= 1; di++)
        for (int dj = -1; dj <= 1; dj++)
        {
            if (di == 0 && dj == 0) continue;
            int ni = i + di, nj = j + dj;
            if (ni >= 0 && ni < n && nj >= 0 && nj < n)
                if (a[i][j] >= a[ni][nj])
                    return false;
        }
    return true;
}

// --- Рекурсивний підрахунок локальних мінімумів у рядку ---
void CountLocalMinRow(int** a, int n, int i, int j, int& count)
{
    if (IsLocalMin(a, n, i, j))
        count++;
    if (j < n - 1)
        CountLocalMinRow(a, n, i, j + 1, count);
}

// --- Рекурсивний підрахунок локальних мінімумів у всій матриці ---
void CountLocalMinMatrix(int** a, int n, int i, int& count)
{
    CountLocalMinRow(a, n, i, 0, count);
    if (i < n - 1)
        CountLocalMinMatrix(a, n, i + 1, count);
}

// --- Головна програма ---
int main()
{
    srand((unsigned)time(NULL));
    int n;
    cout << "n = ";
    cin >> n;

    // динамічне створення матриці
    int** a = new int* [n];
    for (int i = 0; i < n; i++)
        a[i] = new int[n];

    // введення та виведення
    InputRows(a, n, 0);
    cout << "\nMatrix:\n";
    PrintRows(a, n, 0);

    int count = 0;
    CountLocalMinMatrix(a, n, 0, count);

    cout << "\nCount local minimals = " << count << endl;

    // звільнення пам’яті
    for (int i = 0; i < n; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}