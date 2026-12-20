#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

// Функция создания динамического массива с проверкой размера
int* createArray(int size) {
    if (size <= 0) return nullptr;
    // Выделение памяти в куче для массива размером size
    int* arr = new int[size];
    return arr;
}

// Функция заполнения массива случайными числами в диапазоне [min; max]
void fillRandom(int* arr, int size, int minVal, int maxVal) {
    if (arr == nullptr) return;
    for (int i = 0; i < size; i++) {
        arr[i] = minVal + rand() % (maxVal - minVal + 1);
    }
}

// Функция вывода массива на экран
void printArray(const int* arr, int size) {
    if (arr == nullptr) return;
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

// Подсчёт количества различных (уникальных) элементов без доп. структур
int countDistinct(const int* arr, int size) {
    if (arr == nullptr || size <= 0) return 0;

    int distinctCount = 0;
    for (int i = 0; i < size; i++) {
        bool isDuplicate = false;
        // Проверяем, встречался ли текущий элемент левее в массиве
        for (int j = 0; j < i; j++) {
            if (arr[i] == arr[j]) {
                isDuplicate = true;
                break;
            }
        }
        // Если элемент встретился впервые, увеличиваем счётчик
        if (!isDuplicate) {
            distinctCount++;
        }
    }
    return distinctCount;
}

// Функция освобождения памяти и обнуления указателя по ссылке
void deleteArray(int*& arr) {
    // Освобождаем блок памяти, выделенный через new[]
    delete[] arr;
    // Предотвращаем появление висячего указателя
    arr = nullptr;
}

int main() {
    setlocale(LC_ALL, "Russian");
    srand(static_cast<unsigned>(time(nullptr)));

    int size;
    cout << "Введите размер массива: ";
    cin >> size;

    int* arr = createArray(size);
    if (arr == nullptr) {
        cout << "Ошибка: некорректный размер или не удалось выделить память!" << endl;
        return 1;
    }

    // Заполняем числами от 1 до 10, чтобы чаще встречались повторы
    fillRandom(arr, size, 1, 10);

    cout << "Исходный массив: ";
    printArray(arr, size);

    int uniqueElements = countDistinct(arr, size);
    cout << "Количество различных элементов: " << uniqueElements << endl;

    // Освобождение динамической памяти
    deleteArray(arr);

    return 0;
}
