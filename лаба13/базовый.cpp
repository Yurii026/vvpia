#include <iostream>
#include <string>

using namespace std;

// Базовый класс Product с открытыми полями
class Product {
public:
    string name;     // название товара
    double price;    // цена за единицу
    int quantity;    // количество

    // Метод для установки значений полей
    void set(string n, double p, int q) {
        name = n;
        price = p;
        quantity = q;
    }

    // Метод для вывода информации о товаре
    void print() {
        cout << "Товар: " << name
             << ", Цена: " << price
             << ", Количество: " << quantity
             << ", Общая стоимость: " << totalCost() << endl;
    }

    // Метод для расчёта общей стоимости товара
    double totalCost() {
        return price * quantity;
    }
};

int main() {
    setlocale(LC_ALL, "Russian");

    // Создание статических объектов класса Product
    Product p1, p2;

    // Заполнение через метод set()
    p1.set("Ноутбук", 55000.50, 2);
    p1.print();

    // Прямой доступ к открытым полям через точку
    p2.name = "Мышь компьютерная";
    p2.price = 1200.0;
    p2.quantity = 5;
    p2.print();

    return 0;
}
