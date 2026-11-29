#include <iostream>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    const int SIZE = 20;
    int arr[SIZE];

    // Переменная для генерации псевдослучайных чисел без <cstdlib>
    unsigned int seed = 12345; 

    // Заполнение массива случайными числами от -50 до 50
    for (int i = 0; i < SIZE; i++) {
        seed = seed * 1103515245 + 12345; // Линейный конгруэнтный метод
        int randomVal = (seed / 65536) % 32768;
        arr[i] = -50 + (randomVal % 101); // Приведение к диапазону -50..50
    }

    // Вывод сгенерированного массива
    cout << "Сгенерированный массив:" << endl;
    for (int i = 0; i < SIZE; i++) {
        cout << arr[i] << "\t";
        if ((i + 1) % 10 == 0) {
            cout << endl; // Перенос строки каждые 10 элементов
        }
    }

    // Подсчёт локальных минимумов (элемент строго меньше левого и правого соседа)
    int localMinCount = 0;
    cout << "\nНайденные локальные минимумы:" << endl;
    for (int i = 1; i < SIZE - 1; i++) {
        if (arr[i] < arr[i - 1] && arr[i] < arr[i + 1]) {
            cout << "arr[" << i << "] = " << arr[i] 
                 << " (соседи: " << arr[i - 1] << " и " << arr[i + 1] << ")" << endl;
            localMinCount++;
        }
    }

    cout << "\nКоличество локальных минимумов: " << localMinCount << endl;

    return 0;
}
