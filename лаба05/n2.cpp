#include <iostream>

using namespace std;


// Вычисляем e^(x * ln(2)) через ряд Тейлора
double powerOfTwo(double x) {
    const double LN2 = 0.6931471805599453; // натуральный логарифм 2
    double power = x * LN2;
    double sum = 1.0;
    double term = 1.0;
    int n = 1;

    // Суммируем члены ряда e^z = 1 + z + z^2/2! + ... пока член > 1e-12
    while (term > 1e-12 || term < -1e-12) {
        term = term * power / n;
        sum += term;
        n++;
    }
    return sum;
}

int main() {
    setlocale(LC_ALL, "rus");

    double startX, endX, step;
    const double EPSILON = 1e-7; // допустимая погрешность для сравнения double

    cout << "Введите начало интервала a: ";
    cin >> startX;
    cout << "Введите конец интервала b: ";
    cin >> endX;
    cout << "Введите шаг h: ";
    cin >> step;

    // Проверка корректности параметров табуляции
    if (startX > endX || step <= 0) {
        cout << "Ошибка: некорректный интервал или шаг (нужно a <= b, h > 0)!" << endl;
        return 1;
    }

    int integerCount = 0; // счётчик целых значений функции

    cout.setf(ios::fixed);
    cout.precision(4);

    // Шапка отформатированной таблицы
    cout << "\n+---------------+---------------+" << endl;
    cout << "| x\t\t| y = 2^x\t|" << endl;
    cout << "+---------------+---------------+" << endl;

    // Цикл табуляции по интервалу [a, b]
    for (double x = startX; x <= endX + 1e-9; x += step) {
        double y = powerOfTwo(x);

        cout << "| " << x << "\t| " << y << "\t|" << endl;

        // Проверка на целое число без использования round() и fabs()
        long long nearestInt = (y >= 0) ? (long long)(y + 0.5) : (long long)(y - 0.5);
        double diff = y - nearestInt;
        if (diff < 0) diff = -diff;

        if (diff < EPSILON) {
            integerCount++;
        }
    }

    cout << "+---------------+---------------+" << endl;
    cout << "Количество целых значений функции на интервале: " << integerCount << endl;

    return 0;
}
