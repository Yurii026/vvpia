#include <iostream>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    const int ROWS = 5;
    const int COLS = 3;
    const int TARGET_COL = 2; // Третий столбец (индекс 2)
    int matrix[ROWS][COLS];

    // Простой генератор псевдослучайных чисел (без сторонних библиотек)
    unsigned int seed = 12345;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            seed = seed * 1103515245 + 12345;
            matrix[i][j] = 1 + (seed / 65536) % 50; // Диапазон 1..50
        }
    }

    // Вывод матрицы
    cout << "Сгенерированная матрица 5x3:" << endl;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            cout << matrix[i][j] << "\t";
        }
        cout << endl;
    }

    // Вычисление суммы элементов третьего столбца
    int colSum = 0;
    for (int i = 0; i < ROWS; i++) {
        colSum += matrix[i][TARGET_COL];
    }

    cout << "\nСумма элементов третьего столбца: " << colSum << endl;

    return 0;
}
