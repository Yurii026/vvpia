#include <iostream>
#include <string>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    string text;
    cout << "Введите строку: ";
    getline(cin, text);

    // Проверяем, достаточно ли символов для удаления первого и последнего
    if (text.length() <= 2) {
        cout << "Результат: (пустая строка, так как символов было 2 или меньше)" << endl;
    } else {
        // Извлекаем подстроку, начиная со второго символа (индекс 1),
        // длиной на 2 символа меньше исходной строки
        string result = text.substr(1, text.length() - 2);
        cout << "Результат: " << result << endl;
    }

    return 0;
}
