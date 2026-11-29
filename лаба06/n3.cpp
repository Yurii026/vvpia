#include <iostream>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    const int SIZE = 20;
    int arr[SIZE];

    // Начальное зерно для генерации псевдослучайных чисел
    unsigned int seed = 98765;

    // Заполнение массива случайными числами от 0 до 100
    for (int i = 0; i < SIZE; i++) {
        seed = seed * 1103515245 + 12345;
        int randomVal = (seed / 65536) % 32768;
        arr[i] = randomVal % 101; // Приведение к диапазону 0..100
    }

    // Вывод массива
    cout << "Сгенерированный массив:" << endl;
    for (int i = 0; i < SIZE; i++) {
        cout << arr[i] << " ";
    }
    cout << "\n\n";

    // Поиск самой длинной строго возрастающей последовательности
    int maxLength = 1;       // Максимальная найденная длина
    int maxStartIndex = 0;   // Индекс начала самой длинной последовательности

    int currentLength = 1;   // Длина текущей последовательности
    int currentStart = 0;    // Индекс начала текущей последовательности

    // Проходим по массиву, сравнивая каждый элемент с предыдущим
    for (int i = 1; i < SIZE; i++) {
        if (arr[i] > arr[i - 1]) {
            currentLength++; // Последовательность продолжается
            
            // Если текущая последовательность стала длиннее максимальной, обновляем рекорд
            if (currentLength > maxLength) {
                maxLength = currentLength;
                maxStartIndex = currentStart;
            }
        } else {
            // Последовательность прервалась, сбрасываем счётчик для новой
            currentLength = 1;
            currentStart = i;
        }
    }

    // Вывод результатов
    cout << "Длина самой длинной возрастающей последовательности: " << maxLength << endl;
    cout << "Элементы последовательности: ";
    for (int i = maxStartIndex; i < maxStartIndex + maxLength; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;

    return 0;
}
