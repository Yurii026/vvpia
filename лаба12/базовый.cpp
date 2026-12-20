#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    srand(static_cast<unsigned>(time(nullptr)));

    int size;
    cout << "Введите размер массива: ";
    cin >> size;

    if (size <= 0) {
        cout << "Ошибка: размер массива должен быть положительным!" << endl;
        return 1;
    }

    // Выделяем динамическую память в куче под одномерный массив из size элементов
    int* arr = new int[size];

    // Заполняем массив случайными числами от -50 до 50
    cout << "Сгенерированный массив: ";
    for (int i = 0; i < size; i++) {
        arr[i] = -50 + rand() % 101;
        cout << arr[i] << " ";
    }
    cout << endl;

    int threshold;
    cout << "Введите пороговое число: ";
    cin >> threshold;

    // Подсчёт элементов меньше заданного порога
    int count = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] < threshold) {
            count++;
        }
    }

    cout << "Количество элементов меньше " << threshold << ": " << count << endl;

    // Обязательно освобождаем выделенную под массив память с помощью delete[]
    delete[] arr;
    // Обнуляем указатель, чтобы он не стал висячим
    arr = nullptr;

    return 0;
}
