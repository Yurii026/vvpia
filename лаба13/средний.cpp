#include <iostream>
#include <cmath>

using namespace std;

// Класс комплексного числа с инкапсуляцией
class Complex {
private:
    double re; // действительная часть
    double im; // мнимая часть

public:
    // Сеттеры с использованием указателя this
    void setRe(double re) {
        this->re = re;
    }

    void setIm(double im) {
        this->im = im;
    }

    void set(double re, double im) {
        this->re = re;
        this->im = im;
    }

    // Геттеры для чтения закрытых полей
    double getRe() {
        return re;
    }

    double getIm() {
        return im;
    }

    // Вывод комплексного числа в алгебраической форме
    void print() {
        cout << re;
        if (im >= 0) {
            cout << " + " << im << "i";
        } else {
            cout << " - " << -im << "i";
        }
        cout << endl;
    }

    // Сложение комплексных чисел
    Complex add(const Complex& other) {
        Complex res;
        res.set(this->re + other.re, this->im + other.im);
        return res;
    }

    // Вычитание комплексных чисел
    Complex subtract(const Complex& other) {
        Complex res;
        res.set(this->re - other.re, this->im - other.im);
        return res;
    }

    // Умножение комплексных чисел: (a + bi)(c + di) = (ac - bd) + (ad + bc)i
    Complex multiply(const Complex& other) {
        Complex res;
        double newRe = this->re * other.re - this->im * other.im;
        double newIm = this->re * other.im + this->im * other.re;
        res.set(newRe, newIm);
        return res;
    }

    // Модуль комплексного числа
    double abs() {
        return sqrt(re * re + im * im);
    }
};

int main() {
    setlocale(LC_ALL, "Russian");

    Complex c1, c2;
    c1.set(3.0, 4.0);
    c2.set(1.0, -2.0);

    cout << "c1 = ";
    c1.print();
    cout << "c2 = ";
    c2.print();

    cout << "Модуль c1: " << c1.abs() << endl;

    Complex sum = c1.add(c2);
    cout << "c1 + c2 = ";
    sum.print();

    Complex diff = c1.subtract(c2);
    cout << "c1 - c2 = ";
    diff.print();

    Complex prod = c1.multiply(c2);
    cout << "c1 * c2 = ";
    prod.print();

    // Работа с массивом объектов
    Complex arr[2];
    arr[0].set(2.0, 5.0);
    arr[1].set(-1.0, 3.0);
    cout << "\nСумма элементов массива: ";
    arr[0].add(arr[1]).print();

    return 0;
}
