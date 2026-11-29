#include <iostream>

using namespace std;

int main() {
    setlocale(LC_ALL, "rus");

    double epsilon;

    cout << "Введите точность вычисления epsilon (например, 0.000001): ";
    cin >> epsilon;

    // Полная проверка корректности ввода (включая защиту от ввода букв)
    if (cin.fail() || epsilon <= 0.0 || epsilon >= 1.0) {
        cin.clear(); // сброс флага ошибки потока
        cin.ignore(10000, '\n'); // очистка буфера ввода
        cout << "Ошибка: точность должна быть числом в диапазоне (0; 1)!" << endl;
        return 1;
    }

    double sum = 0.0;      // аккумулятор для накопления суммы ряда
    double term = 1.0;     // нулевой член ряда: a_0 = 1 / 0! = 1
    int termsCount = 0;    // счётчик просуммированных членов ряда

    // Суммируем, пока очередной член ряда не станет меньше заданной точности
    while (term >= epsilon) {
        sum += term;
        termsCount++;

        // Рекуррентная формула перехода к следующему члену ряда:
        // a_{n+1} = a_n / termsCount
        term = term / termsCount;
    }

    // Эталонное значение числа e для сравнения без <cmath>
    const double EXACT_E = 2.718281828459045;
    double error = EXACT_E - sum;
    if (error < 0) error = -error;

    cout.setf(ios::fixed);
    cout.precision(10);

    cout << "\nРезультаты вычислений:" << endl;
    cout << "Вычисленное значение e : " << sum << endl;
    cout << "Эталонное значение e   : " << EXACT_E << endl;
    cout << "Абсолютная погрешность : " << error << endl;
    cout << "Количество членов ряда : " << termsCount << endl;

    return 0;

