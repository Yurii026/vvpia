#include <iostream>

using namespace std;

// Прототип функции
int max(int a, int b);

int main() {
    setlocale(LC_ALL, "Russian");

    int num1, num2;
    cout << "Введите первое целое число: ";
    cin >> num1;
    cout << "Введите второе целое число: ";
    cin >> num2;

    // Вызов функции и вывод результата
    int maximum = max(num1, num2);
    cout << "Максимальное число: " << maximum << endl;

    return 0;
}

// Определение функции поиска максимума из двух чисел
// Параметры: a, b - сравниваемые целые числа
// Возвращает: наибольшее из двух чисел
int max(int a, int b) {
    if (a > b) {
        return a;
    } else {
        return b;
    }
}
