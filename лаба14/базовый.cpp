#include <iostream>

using namespace std;

class Product {
private:
    char name[50];
    double price;
    int quantity;

    // Вспомогательный метод для безопасного копирования строки без <cstring>
    void copyName(const char* src) {
        int i = 0;
        if (src != nullptr) {
            while (src[i] != '\0' && i < 49) {
                name[i] = src[i];
                i++;
            }
        }
        name[i] = '\0';
    }

public:
    // Конструктор по умолчанию
    Product() : price(0.0), quantity(0) {
        copyName("Без названия");
        cout << "Product() [по умолчанию] вызван для: " << name << endl;
    }

    // Параметризованный конструктор
    Product(const char* productName, double productPrice, int productQty)
        : price(productPrice >= 0 ? productPrice : 0.0),
          quantity(productQty >= 0 ? productQty : 0) {
        copyName(productName);
        cout << "Product(params) вызван для: " << name << endl;
    }

    // Деструктор
    ~Product() {
        cout << "~Product() вызван для: " << name << endl;
    }

    void print() const {
        cout << "Товар: " << name
             << " | Цена: " << price
             << " | Кол-во: " << quantity << endl;
    }
};

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "=== Создание объектов ===" << endl;
    Product p1;
    Product p2("Ноутбук", 75000.0, 5);

    cout << "\n=== Информация о товарах ===" << endl;
    p1.print();
    p2.print();

    cout << "\n=== Завершение программы (вызов деструкторов) ===" << endl;
    return 0;
}
