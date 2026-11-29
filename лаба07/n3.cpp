#include <iostream>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    const int SIZE = 5;
    int matrix[SIZE][SIZE];

    // Заполнение случайными числами от 1 до 100
    unsigned int seed = 54321;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            seed = seed * 1103515245 + 12345;
            matrix[i][j] = 1 + (seed / 65536) % 100;
        }
    }

    // Вывод исходной матрицы
    cout << "Исходная матрица 5x5:" << endl;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            cout << matrix[i][j] << "\t";
        }
        cout << endl;
    }

    // Сортировка каждой строки по возрастанию (метод пузырька)
    for (int i = 0; i < SIZE; i++) {
        for (int step = 0; step < SIZE - 1; step++) {
            for (int j = 0; j < SIZE - 1 - step; j++) {
                if (matrix[i][j] > matrix[i][j + 1]) {
                    int temp = matrix[i][j];
                    matrix[i][j] = matrix[i][j + 1];
                    matrix[i][j + 1] = temp;
                }
            }
        }
    }

    // Вывод отсортированной матрицы
    cout << "\nМатрица после сортировки строк по возрастанию:" << endl;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            cout << matrix[i][j] << "\t";
        }
        cout << endl;
    }

    return 0;
}
