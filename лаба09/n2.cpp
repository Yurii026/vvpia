#include <iostream>

using namespace std;

// Прототипы функций
void fillRandom(int arr[], int size, int min, int max);
void printArray(const int arr[], int size);

int main() {
    setlocale(LC_ALL, "Russian");

    const int SIZE = 10;
    int numbers[SIZE];
    int minVal, maxVal;

    cout << "Введите минимальное значение диапазона: ";
    cin >> minVal;
    cout << "Введите максимальное значение диапазона: ";
    cin >> maxVal;

    // Проверка корректности границ диапазона
    if (minVal > maxVal) {
        cout << "Ошибка: минимум больше максимума. Границы поменяны местами." << endl;
        int temp = minVal;
        minVal = maxVal;
        maxVal = temp;
    }

    // Заполнение и вывод массива
    fillRandom(numbers, SIZE, minVal, maxVal);
    cout << "Сгенерированный массив: ";
    printArray(numbers, SIZE);

    return 0;
}

// Функция заполнения массива псевдослучайными числами в заданном диапазоне
// Параметры: arr[] - массив, size - размер, min и max - границы генерации
void fillRandom(int arr[], int size, int min, int max) {
    if (size <= 0) return;

    // Начальное зерно (seed) на основе адреса массива в памяти
    unsigned long seed = reinterpret_cast<unsigned long>(arr);

    for (int i = 0; i < size; i++) {
        // Линейный конгруэнтный метод генерации случайного числа
        seed = (seed * 1103515245 + 12345) & 0x7fffffff;
        arr[i] = min + (seed % (max - min + 1));
    }
}

// Функция вывода массива на экран (const запрещает изменение массива)
void printArray(const int arr[], int size) {
    cout << "[";
    for (int i = 0; i < size; i++) {
        cout << arr[i];
        if (i < size - 1) {
            cout << ", ";
        }
    }
    cout << "]" << endl;
}
