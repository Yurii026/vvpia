#include <iostream>

using namespace std;

int main() {
    setlocale(LC_ALL, "rus");

    double a, b, h;

    cout << "Введите начало интервала a: ";
    cin >> a;
    cout << "Введите конец интервала b: ";
    cin >> b;
    cout << "Введите шаг h: ";
    cin >> h;

    // Проверка корректности интервала и шага
    if (a > b || h <= 0) {
        cout << "Ошибка: должно выполняться a <= b и h > 0!" << endl;
        return 1;
    }

    // Настройка вывода: фиксированная точка и 4 знака после запятой
    cout.setf(ios::fixed);
    cout.precision(4);

    cout << "\n-------------------------" << endl;
    cout << "x\t|\ty" << endl;
    cout << "-------------------------" << endl;

    // Используем + 1e-9 для компенсации погрешности накопления типа double
    for (double x = a; x <= b + 1e-9; x += h) {
        // Проверка точки разрыва x = 1 без использования fabs()
        double diff = x - 1.0;
        if (diff < 0) diff = -diff;

        if (diff < 1e-9) {
            cout << x << "\t|\tразрыв" << endl;
            continue; // пропускаем вычисление при x = 1
        }

        double y = (x + 1.0) / (x - 1.0);
        cout << x << "\t|\t" << y << endl;
    }

    cout << "-------------------------" << endl;
    return 0;
}
