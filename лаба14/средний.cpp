#include <iostream>

using namespace std;

class Temperature {
private:
    double celsius;

public:
    // Конструктор по умолчанию (0 °C)
    Temperature() : celsius(0.0) {
        cout << "Temperature() [по умолчанию] вызван: " << celsius << " °C" << endl;
    }

    // Параметризованный конструктор (защита от значений ниже абсолютного нуля -273.15 °C)
    Temperature(double tempC) : celsius(tempC < -273.15 ? -273.15 : tempC) {
        cout << "Temperature(double) вызван: " << celsius << " °C" << endl;
    }

    // Конструктор копирования
    Temperature(const Temperature& other) : celsius(other.celsius) {
        cout << "Temperature(const Temperature&) [копирование] вызван: " << celsius << " °C" << endl;
    }

    // Деструктор
    ~Temperature() {
        cout << "~Temperature() вызван: " << celsius << " °C" << endl;
    }

    void setCelsius(double tempC) {
        if (tempC >= -273.15) {
            celsius = tempC;
        }
    }

    double toFahrenheit() const {
        return celsius * 9.0 / 5.0 + 32.0;
    }

    void print() const {
        cout << "Температура: " << celsius << " °C (" << toFahrenheit() << " °F)" << endl;
    }
};

// Демонстрация вызова конструктора копирования при передаче объекта по значению
void showTemperatureByValue(Temperature t) {
    cout << "Внутри функции showTemperatureByValue: ";
    t.print();
}

// Демонстрация возврата объекта из функции
Temperature createBoilingWater() {
    Temperature boiling(100.0);
    return boiling;
}

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "=== 1. Создание объектов ===" << endl;
    Temperature t1;
    Temperature t2(36.6);

    cout << "\n=== 2. Прямое копирование (Temperature t3 = t2) ===" << endl;
    Temperature t3 = t2;
    t3.setCelsius(25.0);
    t2.print();
    t3.print();

    cout << "\n=== 3. Передача объекта в функцию по значению ===" << endl;
    showTemperatureByValue(t2);

    cout << "\n=== 4. Возврат объекта из функции ===" << endl;
    Temperature t4 = createBoilingWater();
    t4.print();

    cout << "\n=== 5. Выход из main (обратный порядок деструкторов) ===" << endl;
    return 0;
}
