#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <conio.h>
#include <windows.h>
using namespace std;

#define N 5             // размер квадратной матрицы


void printMatrix(float m[][N]);
float findMinMatrix(float m[][N]);
float findMaxMatrix(float m[][N]);

float findMinLower(float m[][N]);     // минимум нижнетреугольной части (включая главную диагональ)
float findMaxLower(float m[][N]);
float findMinUpper(float m[][N]);     // минимум верхнетреугольной части (включая главную диагональ)
float findMaxUpper(float m[][N]);

float findMinMainDiag(float m[][N]);  // главная диагональ: элементы m[i][i]
float findMaxMainDiag(float m[][N]);
float findMinAntiDiag(float m[][N]);  // побочная (второстепенная) диагональ: m[i][N-1-i]
float findMaxAntiDiag(float m[][N]);

float averageMatrix(float m[][N]);    // среднее арифметическое всех элементов
float averageLower(float m[][N]);     // среднее нижнетреугольной части (вкл. диагональ)
float averageUpper(float m[][N]);     // среднее верхнетреугольной части (вкл. диагональ)

void sumRows(float m[][N], float sums[]);   // суммы элементов каждой строки
void sumCols(float m[][N], float sums[]);   // суммы элементов каждого столбца

void minRows(float m[][N], float mins[]);
void maxRows(float m[][N], float maxs[]);
void avgRows(float m[][N], float avgs[]);

void minCols(float m[][N], float mins[]);
void maxCols(float m[][N], float maxs[]);
void avgCols(float m[][N], float avgs[]);

void printArray1D(float arr[], int size, const char* title);

float findClosestToAvg(float m[][N]);       // элемент, ближайший по значению к общему среднему

float sumLowerTriangle(float m[][N]);       // сумма элементов нижней треугольной части (вкл. диагональ)
float sumUpperTriangle(float m[][N]);       // сумма элементов верхней треугольной части (вкл. диагональ)

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    float m[N][N];
    float rowSums[N], colSums[N];
    float rowMins[N], rowMaxs[N], rowAvgs[N];
    float colMins[N], colMaxs[N], colAvgs[N];

    // Инициализация генератора случайных чисел (текущее время как seed)
    srand(static_cast<unsigned>(time(nullptr)));

    // Заполнение матрицы случайными числами в диапазоне [0.00 .. 9.99]
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            m[i][j] = (rand() % 1000) / 100.0f;

    cout << "Исходная матрица:\n";
    printMatrix(m);

    // Устанавливаем формат вывода вещественных чисел: фиксированный, 2 знака после запятой
    cout << fixed << setprecision(2);


    cout << "\nМинимум матрицы:                    " << findMinMatrix(m) << endl;
    cout << "Максимум матрицы:                   " << findMaxMatrix(m) << endl;

    // Нижняя треугольная часть: элементы, где номер столбца ≤ номера строки (j ≤ i), включая диагональ
    cout << "Мин. нижнетреугольной части:        " << findMinLower(m) << endl;
    cout << "Макс. нижнетреугольной части:       " << findMaxLower(m) << endl;

    // Верхняя треугольная часть: элементы, где номер столбца ≥ номера строки (j ≥ i), включая диагональ
    cout << "Мин. верхнетреугольной части:       " << findMinUpper(m) << endl;
    cout << "Макс. верхнетреугольной части:      " << findMaxUpper(m) << endl;

    // Главная диагональ: m[0][0], m[1][1], ..., m[N-1][N-1]
    cout << "Мин. главной диагонали:             " << findMinMainDiag(m) << endl;
    cout << "Макс. главной диагонали:            " << findMaxMainDiag(m) << endl;

    // Побочная (второстепенная) диагональ: m[0][N-1], m[1][N-2], ..., m[N-1][0]
    cout << "Мин. второстепенной диагонали:      " << findMinAntiDiag(m) << endl;
    cout << "Макс. второстепенной диагонали:     " << findMaxAntiDiag(m) << endl;

    cout << "\nСреднее всей матрицы:               " << averageMatrix(m) << endl;
    cout << "Среднее нижнетреуг. части:          " << averageLower(m) << endl;
    cout << "Среднее верхнетреуг. части:         " << averageUpper(m) << endl;

    // Вычисляем и выводим характеристики по строкам
    sumRows(m, rowSums);
    minRows(m, rowMins);
    maxRows(m, rowMaxs);
    avgRows(m, rowAvgs);

    printArray1D(rowSums, N, "Суммы строк            ");
    printArray1D(rowMins, N, "Минимумы строк         ");
    printArray1D(rowMaxs, N, "Максимумы строк        ");
    printArray1D(rowAvgs, N, "Средние по строкам     ");

    // Вычисляем и выводим характеристики по столбцам
    sumCols(m, colSums);
    minCols(m, colMins);
    maxCols(m, colMaxs);
    avgCols(m, colAvgs);

    printArray1D(colSums, N, "Суммы столбцов         ");
    printArray1D(colMins, N, "Минимумы столбцов      ");
    printArray1D(colMaxs, N, "Максимумы столбцов     ");
    printArray1D(colAvgs, N, "Средние по столбцам    ");

    // Суммы треугольных частей (без деления — просто сумма элементов)
    cout << "\nСумма нижнетреугольной части:       " << sumLowerTriangle(m) << endl;
    cout << "Сумма верхнетреугольной части:      " << sumUpperTriangle(m) << endl;

    // Находим элемент, наиболее близкий к общему среднему значению матрицы
    cout << "\nЭлемент, ближайший к общему среднему: "
        << findClosestToAvg(m) << endl;

    cout << "\nНажмите любую клавишу для выхода...\n";
    _getch();

    return 0;
}

// Вывод матрицы в красивом виде (ширина поля 8 символов)
void printMatrix(float m[][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            cout << setw(8) << m[i][j];
        cout << endl;
    }
}

// Минимум / максимум всей матрицы
float findMinMatrix(float m[][N]) {
    float minVal = m[0][0];
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (m[i][j] < minVal) minVal = m[i][j];
    return minVal;
}

float findMaxMatrix(float m[][N]) {
    float maxVal = m[0][0];
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (m[i][j] > maxVal) maxVal = m[i][j];
    return maxVal;
}

// Нижняя треугольная часть (включая главную диагональ): j <= i
float findMinLower(float m[][N]) {
    float minVal = m[0][0];
    for (int i = 0; i < N; i++)
        for (int j = 0; j <= i; j++)
            if (m[i][j] < minVal) minVal = m[i][j];
    return minVal;
}

float findMaxLower(float m[][N]) {
    float maxVal = m[0][0];
    for (int i = 0; i < N; i++)
        for (int j = 0; j <= i; j++)
            if (m[i][j] > maxVal) maxVal = m[i][j];
    return maxVal;
}

// Верхняя треугольная часть (включая главную диагональ): j >= i
float findMinUpper(float m[][N]) {
    float minVal = m[0][0];
    for (int i = 0; i < N; i++)
        for (int j = i; j < N; j++)
            if (m[i][j] < minVal) minVal = m[i][j];
    return minVal;
}

float findMaxUpper(float m[][N]) {
    float maxVal = m[0][0];
    for (int i = 0; i < N; i++)
        for (int j = i; j < N; j++)
            if (m[i][j] > maxVal) maxVal = m[i][j];
    return maxVal;
}

// Главная диагональ
float findMinMainDiag(float m[][N]) {
    float minVal = m[0][0];
    for (int i = 0; i < N; i++)
        if (m[i][i] < minVal) minVal = m[i][i];
    return minVal;
}

float findMaxMainDiag(float m[][N]) {
    float maxVal = m[0][0];
    for (int i = 0; i < N; i++)
        if (m[i][i] > maxVal) maxVal = m[i][i];
    return maxVal;
}

// Побочная (второстепенная) диагональ
float findMinAntiDiag(float m[][N]) {
    float minVal = m[0][N - 1];
    for (int i = 0; i < N; i++)
        if (m[i][N - 1 - i] < minVal) minVal = m[i][N - 1 - i];
    return minVal;
}

float findMaxAntiDiag(float m[][N]) {
    float maxVal = m[0][N - 1];
    for (int i = 0; i < N; i++)
        if (m[i][N - 1 - i] > maxVal) maxVal = m[i][N - 1 - i];
    return maxVal;
}

// Среднее арифметическое всех элементов матрицы
float averageMatrix(float m[][N]) {
    float sum = 0.0f;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            sum += m[i][j];
    return sum / (N * N);
}

// Среднее нижнетреугольной части (считаем количество элементов, т.к. их (N*(N+1))/2)
float averageLower(float m[][N]) {
    float sum = 0.0f;
    int count = 0;
    for (int i = 0; i < N; i++)
        for (int j = 0; j <= i; j++) {
            sum += m[i][j];
            count++;
        }
    return (count > 0) ? sum / count : 0.0f;
}

float averageUpper(float m[][N]) {
    float sum = 0.0f;
    int count = 0;
    for (int i = 0; i < N; i++)
        for (int j = i; j < N; j++) {
            sum += m[i][j];
            count++;
        }
    return (count > 0) ? sum / count : 0.0f;
}

// Суммы, минимумы, максимумы, средние по строкам
void sumRows(float m[][N], float sums[]) {
    for (int i = 0; i < N; i++) {
        sums[i] = 0.0f;
        for (int j = 0; j < N; j++)
            sums[i] += m[i][j];
    }
}

void minRows(float m[][N], float mins[]) {
    for (int i = 0; i < N; i++) {
        mins[i] = m[i][0];
        for (int j = 1; j < N; j++)
            if (m[i][j] < mins[i]) mins[i] = m[i][j];
    }
}

void maxRows(float m[][N], float maxs[]) {
    for (int i = 0; i < N; i++) {
        maxs[i] = m[i][0];
        for (int j = 1; j < N; j++)
            if (m[i][j] > maxs[i]) maxs[i] = m[i][j];
    }
}

void avgRows(float m[][N], float avgs[]) {
    for (int i = 0; i < N; i++) {
        float sum = 0.0f;
        for (int j = 0; j < N; j++) sum += m[i][j];
        avgs[i] = sum / N;
    }
}

// Аналогично по столбцам
void sumCols(float m[][N], float sums[]) {
    for (int j = 0; j < N; j++) {
        sums[j] = 0.0f;
        for (int i = 0; i < N; i++)
            sums[j] += m[i][j];
    }
}

void minCols(float m[][N], float mins[]) {
    for (int j = 0; j < N; j++) {
        mins[j] = m[0][j];
        for (int i = 1; i < N; i++)
            if (m[i][j] < mins[j]) mins[j] = m[i][j];
    }
}

void maxCols(float m[][N], float maxs[]) {
    for (int j = 0; j < N; j++) {
        maxs[j] = m[0][j];
        for (int i = 1; i < N; i++)
            if (m[i][j] > maxs[j]) maxs[j] = m[i][j];
    }
}

void avgCols(float m[][N], float avgs[]) {
    for (int j = 0; j < N; j++) {
        float sum = 0.0f;
        for (int i = 0; i < N; i++)
            sum += m[i][j];
        avgs[j] = sum / N;
    }
}

// Вывод одномерного массива с заголовком
void printArray1D(float arr[], int size, const char* title) {
    cout << title << ": ";
    for (int i = 0; i < size; i++)
        cout << arr[i] << "  ";
    cout << endl;
}

// Поиск элемента, наиболее близкого к среднему значению всей матрицы
float findClosestToAvg(float m[][N]) {
    float avg = averageMatrix(m);
    float closest = m[0][0];
    float minDiff = fabsf(m[0][0] - avg);

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            float diff = fabsf(m[i][j] - avg);
            if (diff < minDiff) {
                minDiff = diff;
                closest = m[i][j];
            }
        }
    }
    return closest;
}

// Сумма элементов нижней / верхней треугольной части (без усреднения)
float sumLowerTriangle(float m[][N]) {
    float sum = 0.0f;
    for (int i = 0; i < N; i++)
        for (int j = 0; j <= i; j++)
            sum += m[i][j];
    return sum;
}

float sumUpperTriangle(float m[][N]) {
    float sum = 0.0f;
    for (int i = 0; i < N; i++)
        for (int j = i; j < N; j++)
            sum += m[i][j];
    return sum;
}