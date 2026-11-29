#include <iostream>
#include <string>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    string email;
    cout << "Введите email-адрес: ";
    getline(cin, email);

    if (email.empty()) {
        cout << "Некорректный email: строка пуста." << endl;
        return 0;
    }

    // Проверка на отсутствие пробелов и табуляций с помощью методов string
    if (email.find(' ') != string::npos || email.find('\t') != string::npos) {
        cout << "Некорректный email: адрес не должен содержать пробелы." << endl;
        return 0;
    }

    // Поиск первого и последнего вхождения символа '@'
    size_t atPos = email.find('@');
    size_t lastAtPos = email.rfind('@');

    // Проверяем, что '@' существует, он ровно один и не стоит на краях строки
    if (atPos == string::npos || atPos != lastAtPos || atPos == 0 || atPos == email.length() - 1) {
        cout << "Некорректный email: неверное расположение или количество символов '@'." << endl;
        return 0;
    }

    // Поиск точки в доменной части (начиная со следующего символа после '@')
    size_t dotPos = email.find('.', atPos + 1);

    if (dotPos == string::npos) {
        cout << "Некорректный email: отсутствует точка после '@'." << endl;
        return 0;
    }

    // Проверяем, что точка не стоит сразу после '@' и не является последним символом
    if (dotPos == atPos + 1 || email[email.length() - 1] == '.') {
        cout << "Некорректный email: некорректное расположение точки в домене." << endl;
        return 0;
    }

    cout << "Email-адрес корректен!" << endl;

    return 0;
}
