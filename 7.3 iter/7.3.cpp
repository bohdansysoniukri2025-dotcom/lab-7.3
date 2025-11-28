#include <iostream>
#include <iomanip>
#include <limits> 

using namespace std;

void Create(int** a, const int rowCount, const int colCount, const int Low, const int High);
void Input(int** a, const int rowCount, const int colCount);
void Print(int** a, const int rowCount, const int colCount);

int CalcProductInPositiveRows(int** a, const int rowCount, const int colCount);

int SumDiagonal(int** a, const int rowCount, const int colCount, int startRow, int startCol);

void FindMaxDiagonalSum(int** a, const int rowCount, const int colCount, int& maxSum);

// === Головна функція ===
int main()
{
    srand((unsigned)time(NULL)); 

    int rowCount, colCount;
    cout << "k (rows) = "; cin >> rowCount;
    cout << "n (cols) = "; cin >> colCount;


    int **a = new int*[rowCount];
    for (int i = 0; i < rowCount; i++)
        a[i] = new int[colCount];

    Input(a, rowCount, colCount);


    Print(a, rowCount, colCount);

    // --- Завдання 1 ---
    int product = CalcProductInPositiveRows(a, rowCount, colCount);
    if (product != 0)
        cout << "Product of elements in rows without negatives: " << product << endl;
    else
        cout << "No rows without negative elements found (or product is 0)." << endl;

    // --- Завдання 2 ---
    int maxSum;
    FindMaxDiagonalSum(a, rowCount, colCount, maxSum);
    cout << "Maximum sum among diagonals parallel to the main one: " << maxSum << endl;

    // Очищення пам'яті
    for (int i = 0; i < rowCount; i++)
        delete [] a[i];
    delete [] a;

    return 0;
}

// === Реалізація функцій ===

void Create(int** a, const int rowCount, const int colCount, const int Low, const int High)
{
    for (int i = 0; i < rowCount; i++)
        for (int j = 0; j < colCount; j++)
            a[i][j] = Low + rand() % (High - Low + 1);
}

void Input(int** a, const int rowCount, const int colCount)
{
    cout << "Enter matrix elements:" << endl;
    for (int i = 0; i < rowCount; i++)
    {
        for (int j = 0; j < colCount; j++)
        {
            cout << "a[" << i << "][" << j << "] = ";
            cin >> a[i][j];
        }
        cout << endl;
    }
}

void Print(int** a, const int rowCount, const int colCount)
{
    cout << endl;
    for (int i = 0; i < rowCount; i++)
    {
        for (int j = 0; j < colCount; j++)
            cout << setw(5) << a[i][j];
        cout << endl;
    }
    cout << endl;
}

// Завдання 1: Добуток елементів у тих рядках, які не містять від’ємних
int CalcProductInPositiveRows(int** a, const int rowCount, const int colCount)
{
    int totalProduct = 1;
    bool foundAnyRow = false; // Прапорець, чи знайшли ми хоч один такий рядок

    for (int i = 0; i < rowCount; i++)
    {
        bool hasNegative = false;
        // Перевіряємо рядок на наявність від'ємних
        for (int j = 0; j < colCount; j++)
        {
            if (a[i][j] < 0)
            {
                hasNegative = true;
                break;
            }
        }

        // Якщо від'ємних немає, множимо елементи цього рядка
        if (!hasNegative)
        {
            foundAnyRow = true;
            for (int j = 0; j < colCount; j++)
            {
                totalProduct *= a[i][j];
            }
        }
    }

    if (foundAnyRow)
        return totalProduct;
    else
        return 0; // Якщо таких рядків не було
}

// Допоміжна функція: рахує суму діагоналі, починаючи з a[startRow][startCol]
int SumDiagonal(int** a, const int rowCount, const int colCount, int startRow, int startCol)
{
    int sum = 0;
    int i = startRow;
    int j = startCol;

    // Йдемо по діагоналі вниз-вправо, поки не вийдемо за межі матриці
    while (i < rowCount && j < colCount)
    {
        sum += a[i][j];
        i++;
        j++;
    }
    return sum;
}

// Завдання 2: Максимум серед сум діагоналей (паралельних головній)

void FindMaxDiagonalSum(int** a, const int rowCount, const int colCount, int& maxSum)
{
    maxSum = std::numeric_limits<int>::min(); 
    int currentSum;


    for (int j = 0; j < colCount; j++)
    {
        currentSum = SumDiagonal(a, rowCount, colCount, 0, j);
        if (currentSum > maxSum)
            maxSum = currentSum;
    }

    for (int i = 1; i < rowCount; i++)
    {
        currentSum = SumDiagonal(a, rowCount, colCount, i, 0);
        if (currentSum > maxSum)
            maxSum = currentSum;
    }
}