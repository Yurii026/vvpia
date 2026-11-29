#include <iostream>
#include <string>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    string text;
    cout << "Введите строку: ";
    getline(cin, text);

    if (text.empty()) {
        cout << "Ошибка: введена пустая строка." << endl;
        return 0;
    }

    string result = "";
    string currentWord = "";

    // Проходим по строке с конца в начало
    for (int i = text.length() - 1; i >= 0; i--) {
        if (text[i] == ' ') {
            // Если накопилось слово, добавляем его в итоговую строку
            if (!currentWord.empty()) {
                if (!result.empty()) {
                    result += " "; // Разделяем слова пробелом
                }
                result += currentWord;
                currentWord.clear(); // Очищаем временную строку
            }
        } else {
            // Поскольку движемся справа налево, приписываем символ в начало слова
            currentWord = text[i] + currentWord;
        }
    }

    // Добавляем самое первое слово из исходной строки, если оно осталось
    if (!currentWord.empty()) {
        if (!result.empty()) {
            result += " ";
        }
        result += currentWord;
    }

    cout << "Результат: " << result << endl;

    return 0;
}
