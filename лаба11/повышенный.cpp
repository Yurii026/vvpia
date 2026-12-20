#include <iostream>

using namespace std;

// Функция для побайтового вывода содержимого памяти с помощью void* и приведения к char*
void printBytes(const void* data, int sizeInBytes) {
    if (data == nullptr || sizeInBytes <= 0) {
        return;
    }

    // Приводим универсальный указатель void* к const char*, так как размер char равен 1 байту
    const char* bytePtr = static_cast<const char*>(data);

    cout << "Побайтовое представление (" << sizeInBytes << " байт):" << endl;
    for (int i = 0; i < sizeInBytes; i++) {
        // Вычисляем адрес текущего байта через арифметику указателей
        const char* currentByte = bytePtr + i;
        
        // Приводим к unsigned char и затем к int, чтобы вывести числовое значение байта (0..255)
        int byteValue = static_cast<int>(static_cast<unsigned char>(*currentByte));

        cout << "Байт [" << i << "] по адресу " 
             << static_cast<const void*>(currentByte) 
             << " = " << byteValue << endl;
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    // Пример числа int (обычно занимает 4 байта: 0x01020304)
    int number = 16909060; 

    // Универсальный указатель void* может хранить адрес любого типа данных
    void* voidPtr = &number;

    // voidPtr++;      // ОШИБКА КОМПИЛЯЦИИ: размер типа неизвестен, арифметика запрещена
    // *voidPtr = 10;  // ОШИБКА КОМПИЛЯЦИИ: нельзя разыменовать void* без приведения типа

    cout << "Исходное число int: " << number << endl;
    cout << "Начальный адрес (voidPtr): " << voidPtr << endl << endl;

    // Передаём void* в функцию для побайтового просмотра через приведение к char*
    printBytes(voidPtr, sizeof(number));

    cout << "\nИзменим первый (младший) байт числа через char* на 255:" << endl;
    char* charPtr = static_cast<char*>(voidPtr); // Явное приведение к char*
    *charPtr = static_cast<char>(255);           // Запись 1 байта по адресу

    cout << "Новое значение числа int: " << number << endl;

    return 0;
}
