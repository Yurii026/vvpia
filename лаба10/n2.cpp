#include <iostream>

using namespace std;

// Функция вычисления суммы и произведения цифр числа
// n передается по значению (исходное число в main не испортится при делении)
// sum и product передаются по ссылке для возврата сразу двух результатов
void digitStats(int n, int& sum, int& product) {
    // Работаем с модулем числа на случай, если введено отрицательное
    if (n < 0) {
        n = -n;
    }

    // Особый случай для нуля
    if (n == 0) {
        sum = 0;
        product = 0;
        return;
    }

    sum = 0;
    product = 1;

    // Последовательно отделяем последнюю цифру числа
    while (n > 0) {
        int digit = n % 10;
        sum += digit;
        product *= digit;
        n /= 10;
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    int number = 2345;
    int digitsSum = 0, digitsProduct = 0;

    cout << "Исходное число: " << number << endl;

    // Передаем number по значению, а переменные для ответов — по ссылке
    digitStats(number, digitsSum, digitsProduct);

    cout << "Сумма цифр: " << digitsSum << endl;
    cout << "Произведение цифр: " << digitsProduct << endl;

    return 0;
}
