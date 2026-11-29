#include <iostream>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    const int SIZE = 10; // Размер статического массива
    int arr[SIZE];

    // Заполнение массива с клавиатуры
    cout << "Введите " << SIZE << " целых чисел:" << endl;
    for (int i = 0; i < SIZE; i++) {
        cout << "arr[" << i << "] = ";
        cin >> arr[i];
    }

    // Вывод введённого массива
    cout << "\nВведённый массив: ";
    for (int i = 0; i < SIZE; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;

    // Поиск индекса первого нулевого элемента
    int zeroIndex = -1; // -1 означает, что нулевой элемент не найден
    for (int i = 0; i < SIZE; i++) {
        if (arr[i] == 0) {
            zeroIndex = i;
            break; // Прерываем цикл при первом совпадении
        }
    }

    // Вывод результата
    if (zeroIndex != -1) {
        cout << "Индекс первого нулевого элемента: " << zeroIndex << endl;
    }
    else {
        cout << "Результат: -1 (нулевых элементов в массиве нет)" << endl;
    }

    return 0;
}
