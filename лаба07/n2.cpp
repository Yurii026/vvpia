#include <iostream>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    const int SIZE = 6;
    int matrix[SIZE][SIZE];

    // Заполнение случайными числами от 1 до 50
    unsigned int seed = 67890;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            seed = seed * 1103515245 + 12345;
            matrix[i][j] = 1 + (seed / 65536) % 50;
        }
    }

    // Вывод матрицы
    cout << "Сгенерированная матрица 6x6:" << endl;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            cout << matrix[i][j] << "\t";
        }
        cout << endl;
    }

    // Сумма элементов на главной диагонали и выше неё (условие j >= i)
    int upperTriangleSum = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = i; j < SIZE; j++) {
            upperTriangleSum += matrix[i][j];
        }
    }

    cout << "\nСумма элементов на главной диагонали и выше неё: " << upperTriangleSum << endl;

    return 0;
}
