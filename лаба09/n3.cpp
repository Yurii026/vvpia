#include <iostream>

using namespace std;

const int MAX_LEN = 256; // Максимальная длина строки

// Прототипы функций
void clearInputBuffer();
int getStringLength(const char str[]);
void inputString(char str[], int maxSize);
void printString(const char str[]);
void reverseString(char str[]);
void replaceSubstring(char str[], const char oldSub[], const char newSub[], int maxSize);
int countWords(const char str[]);
void printMenu();

int main() {
    setlocale(LC_ALL, "Russian");

    char text[MAX_LEN] = "Пример исходного текста для работы редактора";
    char oldSub[MAX_LEN];
    char newSub[MAX_LEN];
    int choice = -1;

    do {
        printMenu();
        cin >> choice;

        // Защита от некорректного ввода пунктов меню
        if (cin.fail()) {
            clearInputBuffer();
            cout << "Ошибка: введите число от 0 до 5." << endl;
            continue;
        }
        clearInputBuffer(); // Очищаем символ переноса строки после ввода числа

        switch (choice) {
            case 1:
                inputString(text, MAX_LEN);
                break;
            case 2:
                printString(text);
                break;
            case 3:
                reverseString(text);
                cout << "Строка успешно перевёрнута." << endl;
                printString(text);
                break;
            case 4:
                cout << "Введите подстроку для поиска: ";
                cin.getline(oldSub, MAX_LEN);
                cout << "Введите новую подстроку для замены: ";
                cin.getline(newSub, MAX_LEN);
                replaceSubstring(text, oldSub, newSub, MAX_LEN);
                printString(text);
                break;
            case 5:
                cout << "Количество слов в строке: " << countWords(text) << endl;
                break;
            case 0:
                cout << "Работа программы завершена." << endl;
                break;
            default:
                cout << "Неверный пункт меню. Попробуйте снова." << endl;
        }
    } while (choice != 0);

    return 0;
}

// Очистка буфера ввода без использования <limits>
void clearInputBuffer() {
    cin.clear();
    while (cin.get() != '\n' && !cin.eof()) {
        // Пропускаем оставшиеся символы в потоке
    }
}

// Вспомогательная функция вычисления длины C-строки
int getStringLength(const char str[]) {
    int len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len;
}

// 1. Функция ввода строки с клавиатуры
void inputString(char str[], int maxSize) {
    cout << "Введите новую строку: ";
    cin.getline(str, maxSize);
    if (cin.fail()) {
        clearInputBuffer();
    }
}

// 2. Функция вывода текущей строки на экран
void printString(const char str[]) {
    cout << "Текущая строка: \"" << str << "\"" << endl;
}

// 3. Функция реверса (переворота) строки на месте
void reverseString(char str[]) {
    int left = 0;
    int right = getStringLength(str) - 1;
    while (left < right) {
        char temp = str[left];
        str[left] = str[right];
        str[right] = temp;
        left++;
        right--;
    }
}

// 4. Функция замены всех вхождений подстроки oldSub на newSub
void replaceSubstring(char str[], const char oldSub[], const char newSub[], int maxSize) {
    int strLen = getStringLength(str);
    int oldLen = getStringLength(oldSub);
    int newLen = getStringLength(newSub);

    if (oldLen == 0) {
        cout << "Ошибка: искомая подстрока не может быть пустой." << endl;
        return;
    }

    char buffer[MAX_LEN];
    int i = 0; // Индекс в исходной строке
    int j = 0; // Индекс в буферной строке
    bool found = false;

    while (i < strLen && j < maxSize - 1) {
        // Проверяем совпадение подстроки с текущей позиции i
        bool match = true;
        if (i + oldLen <= strLen) {
            for (int k = 0; k < oldLen; k++) {
                if (str[i + k] != oldSub[k]) {
                    match = false;
                    break;
                }
            }
        } else {
            match = false;
        }

        if (match) {
            found = true;
            // Копируем новую подстроку в буфер
            for (int k = 0; k < newLen && j < maxSize - 1; k++) {
                buffer[j++] = newSub[k];
            }
            i += oldLen; // Перепрыгиваем через старую подстроку
        } else {
            buffer[j++] = str[i++];
        }
    }
    buffer[j] = '\0';

    if (!found) {
        cout << "Подстрока не найдена." << endl;
        return;
    }

    // Переписываем результат обратно в исходный массив
    for (int k = 0; k <= j; k++) {
        str[k] = buffer[k];
    }
    cout << "Замена выполнена." << endl;
}

// 5. Функция подсчёта количества слов в строке
int countWords(const char str[]) {
    int count = 0;
    bool inWord = false;

    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] != ' ' && str[i] != '\t' && str[i] != '\n') {
            if (!inWord) {
                inWord = true;
                count++;
            }
        } else {
            inWord = false;
        }
    }
    return count;
}

// Вывод главного меню редактора
void printMenu() {
    cout << "\n===== ТЕКСТОВЫЙ РЕДАКТОР =====" << endl;
    cout << "1. Ввод новой строки" << endl;
    cout << "2. Вывод строки" << endl;
    cout << "3. Реверс строки" << endl;
    cout << "4. Замена подстроки" << endl;
    cout << "5. Подсчёт слов" << endl;
    cout << "0. Выход" << endl;
    cout << "Выберите действие: ";
}
