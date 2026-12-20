#include <iostream>
#include <iomanip>

using namespace std;

// Структура для хранения данных о студенте
struct Student {
    char surname[50];
    int group;
    double averageGrade;
};

// Ввод данных о студентах
void inputStudents(Student* list, int count) {
    if (list == nullptr) return;
    for (int i = 0; i < count; i++) {
        cout << "\nСтудент №" << i + 1 << ":" << endl;
        cout << "  Фамилия (без пробелов): ";
        cin >> list[i].surname;
        cout << "  Номер группы: ";
        cin >> list[i].group;
        cout << "  Средний балл: ";
        cin >> list[i].averageGrade;
    }
}

// Вывод таблицы студентов
void printStudents(const Student* list, int count) {
    if (list == nullptr || count <= 0) return;
    cout << left << setw(5) << "№"
         << setw(20) << "Фамилия"
         << setw(12) << "Группа"
         << setw(15) << "Средний балл" << endl;
    cout << "----------------------------------------------------" << endl;

    for (int i = 0; i < count; i++) {
        cout << left << setw(5) << i + 1
             << setw(20) << list[i].surname
             << setw(12) << list[i].group
             << fixed << setprecision(2) << list[i].averageGrade << endl;
    }
}

// Сортировка студентов по убыванию среднего балла (метод пузырька)
void sortByGradeDesc(Student* list, int count) {
    if (list == nullptr) return;
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (list[j].averageGrade < list[j + 1].averageGrade) {
                Student temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }
}

// Поиск студентов по номеру группы
void searchByGroup(const Student* list, int count, int targetGroup) {
    if (list == nullptr) return;
    bool found = false;
    cout << "\nРезультаты поиска по группе " << targetGroup << ":" << endl;

    for (int i = 0; i < count; i++) {
        if (list[i].group == targetGroup) {
            cout << "- " << list[i].surname
                 << " (средний балл: " << fixed << setprecision(2) << list[i].averageGrade << ")" << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "Студенты данной группы не найдены." << endl;
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    int count;
    cout << "Введите количество студентов: ";
    cin >> count;

    if (count <= 0) {
        cout << "Ошибка: количество студентов должно быть больше нуля!" << endl;
        return 1;
    }

    // Выделяем динамическую память под массив из count структур Student
    Student* students = new Student[count];

    // Заполняем массив данными
    inputStudents(students, count);

    cout << "\n=== Исходный список студентов ===" << endl;
    printStudents(students, count);

    // Сортируем по убыванию среднего балла
    sortByGradeDesc(students, count);
    cout << "\n=== Список после сортировки по убыванию среднего балла ===" << endl;
    printStudents(students, count);

    // Выполняем поиск по группе
    int searchGroup;
    cout << "\nВведите номер группы для поиска: ";
    cin >> searchGroup;
    searchByGroup(students, count, searchGroup);

    // Освобождаем динамически выделенную память под массив структур
    delete[] students;
    // Обнуляем указатель для предотвращения обращения к освобождённой памяти
    students = nullptr;

    return 0;
}
