#include <iostream>

using namespace std;

// Вспомогательная функция обмена элементов по ссылке
void swapElements(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

// Сортировка пузырьком с подсчетом сравнений и обменов
// arr[] — массив (изменяется на месте), size — передача по значению
// comparisons и swaps — передача по ссылке для возврата статистики
void bubbleSortWithStats(int arr[], int size, int& comparisons, int& swaps) {
    comparisons = 0;
    swaps = 0;

    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            comparisons++; // Фиксируем каждое сравнение элементов
            if (arr[j] > arr[j + 1]) {
                swapElements(arr[j], arr[j + 1]);
                swaps++;   // Фиксируем каждый обмен
            }
        }
    }
}

// Вывод массива на экран (const защищает элементы от случайного изменения)
void printArray(const int arr[], int size) {
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

int main() {
    setlocale(LC_ALL, "Russian");

    const int SIZE = 7;
    int data[SIZE] = { 64, 34, 25, 12, 22, 11, 90 };

    cout << "Исходный массив: ";
    printArray(data, SIZE);

    int totalComparisons = 0;
    int totalSwaps = 0;

    // Сортируем массив и получаем количество операций через ссылки
    bubbleSortWithStats(data, SIZE, totalComparisons, totalSwaps);

    cout << "Отсортированный массив: ";
    printArray(data, SIZE);
    cout << "Количество сравнений: " << totalComparisons << endl;
    cout << "Количество обменов: " << totalSwaps << endl;

    return 0;
}
