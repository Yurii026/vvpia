#include <iostream>

using namespace std;

// Функция возведения числа в куб через указатель
void cube(int* ptr) {
    // Проверяем, что указатель не нулевой, перед разыменованием
    if (ptr != nullptr) {
        int val = *ptr;             // Получаем исходное значение по адресу
        *ptr = val * val * val;     // Записываем куб числа обратно по тому же адресу
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    int number = 0;
    cout << "Введите целое число: ";
    cin >> number;

    int* ptrNumber = &number;       // Объявляем указатель и записываем в него адрес переменной

    cout << "Исходное значение: " << number << " (адрес: " << ptrNumber << ")" << endl;

    cube(ptrNumber);                // Передаём указатель в функцию

    cout << "Значение после возведения в куб: " << number << endl;

    return 0;
}
