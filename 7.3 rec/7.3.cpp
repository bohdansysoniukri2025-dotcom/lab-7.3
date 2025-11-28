#include <iostream>
#include <iomanip>
#include <limits> 

using namespace std;

void CreateRec(int** a, const int rowCount, const int colCount, const int Low, const int High, int i = 0, int j = 0);
void InputRec(int** a, const int rowCount, const int colCount, int i = 0, int j = 0);
void PrintRec(int** a, const int rowCount, const int colCount, int i = 0, int j = 0);

// --- Завдання 1 ---
bool RowHasNegative(int* row, const int colCount, int j = 0);
int RowProduct(int* row, const int colCount, int j = 0);
int CalcProductRec(int** a, const int rowCount, const int colCount, int i = 0, bool found = false);

// --- Завдання 2 ---
int SumDiagonalRec(int** a, const int rowCount, const int colCount, int r, int c);
void ScanTopRow(int** a, const int rowCount, const int colCount, int j, int& currentMax);
void ScanLeftCol(int** a, const int rowCount, const int colCount, int i, int& currentMax);
void FindMaxDiagonalSumRec(int** a, const int rowCount, const int colCount, int& maxSum);


int main()
{
    srand((unsigned)time(NULL));

    int rowCount, colCount;
    cout << "k (rows) = "; cin >> rowCount;
    cout << "n (cols) = "; cin >> colCount;

    int **a = new int*[rowCount];
    for (int i = 0; i < rowCount; i++)
        a[i] = new int[colCount];

    // Введення (рекурсивно)
    InputRec(a, rowCount, colCount);
    
    cout << "Matrix:";
    PrintRec(a, rowCount, colCount);

    // --- Завдання 1 ---
   
    int product = CalcProductRec(a, rowCount, colCount);
    
    if (product != 0)
        cout << "Product of elements in rows without negatives: " << product << endl;
    else
        cout << "No rows without negative elements found." << endl;

    // --- Завдання 2 ---
    int maxSum = -1000000; 
    FindMaxDiagonalSumRec(a, rowCount, colCount, maxSum);
    cout << "Maximum sum among diagonals parallel to main: " << maxSum << endl;

    // Очищення пам'яті
    for (int i = 0; i < rowCount; i++)
        delete [] a[i];
    delete [] a;

    return 0;
}


// Рекурсивне створення
void CreateRec(int** a, const int rowCount, const int colCount, const int Low, const int High, int i, int j)
{
    if (i == rowCount) return; 

    a[i][j] = Low + rand() % (High - Low + 1);

    if (j + 1 < colCount)
        CreateRec(a, rowCount, colCount, Low, High, i, j + 1); 
    else
        CreateRec(a, rowCount, colCount, Low, High, i + 1, 0); 
}

// Рекурсивне введення
void InputRec(int** a, const int rowCount, const int colCount, int i, int j)
{
    if (i == rowCount) return;

    if (j == 0) cout << "Row " << i << ":" << endl;
    cout << "a[" << i << "][" << j << "] = ";
    cin >> a[i][j];

    if (j + 1 < colCount)
        InputRec(a, rowCount, colCount, i, j + 1);
    else
        InputRec(a, rowCount, colCount, i + 1, 0);
}

// Рекурсивне виведення
void PrintRec(int** a, const int rowCount, const int colCount, int i, int j)
{
    if (i == rowCount) return;

    if (j == 0) cout << endl; 
    cout << setw(5) << a[i][j];

    if (j + 1 < colCount)
        PrintRec(a, rowCount, colCount, i, j + 1);
    else
        PrintRec(a, rowCount, colCount, i + 1, 0);
}

// --- Логіка завдання 1 ---

// Перевірка рядка на наявність мінуса
bool RowHasNegative(int* row, const int colCount, int j)
{
    if (j == colCount) return false; 
    if (row[j] < 0) return true;     
    return RowHasNegative(row, colCount, j + 1);
}

// Добуток елементів рядка
int RowProduct(int* row, const int colCount, int j)
{
    if (j == colCount) return 1; 
    return row[j] * RowProduct(row, colCount, j + 1);
}

int CalcProductRec(int** a, const int rowCount, const int colCount, int i, bool found)
{
    if (i == rowCount) return found ? 1 : 0; // Якщо знайшли хоч щось - повертаємо нейтральну 1 для множення, інакше 0

    if (!RowHasNegative(a[i], colCount))
    {
        // Якщо рядок підходить: множимо його добуток на результат рекурсії далі
        return RowProduct(a[i], colCount) * CalcProductRec(a, rowCount, colCount, i + 1, true);
    }
    else
    {
        // Якщо не підходить: просто йдемо далі, передаємо поточний стан found
        return CalcProductRec(a, rowCount, colCount, i + 1, found);
    }
}

int SumDiagonalRec(int** a, const int rowCount, const int colCount, int r, int c)
{
    if (r >= rowCount || c >= colCount) return 0; 
    return a[r][c] + SumDiagonalRec(a, rowCount, colCount, r + 1, c + 1);
}

// Прохід по верхньому рядку (змінюється стовпчик j)
void ScanTopRow(int** a, const int rowCount, const int colCount, int j, int& currentMax)
{
    if (j == colCount) return;

    int sum = SumDiagonalRec(a, rowCount, colCount, 0, j);
    if (sum > currentMax) currentMax = sum;

    ScanTopRow(a, rowCount, colCount, j + 1, currentMax);
}

// Прохід по лівому стовпчику (змінюється рядок i, починаємо з 1, бо 0,0 вже пройшли)
void ScanLeftCol(int** a, const int rowCount, const int colCount, int i, int& currentMax)
{
    if (i == rowCount) return;

    int sum = SumDiagonalRec(a, rowCount, colCount, i, 0);
    if (sum > currentMax) currentMax = sum;

    ScanLeftCol(a, rowCount, colCount, i + 1, currentMax);
}

// Основна функція для завдання 2
void FindMaxDiagonalSumRec(int** a, const int rowCount, const int colCount, int& maxSum)
{
    maxSum = std::numeric_limits<int>::min(); 
    
    ScanTopRow(a, rowCount, colCount, 0, maxSum);
    ScanLeftCol(a, rowCount, colCount, 1, maxSum);
}