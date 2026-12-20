#include <iostream>

using namespace std;

// Класс кэша с вытеснением наименее используемых элементов (LRU)
class Cache {
private:
    int* keys;       // динамический массив ключей
    int* values;     // динамический массив значений
    int capacity;    // максимальная ёмкость кэша
    int size;        // текущее количество элементов

    // Приватный метод поиска индекса элемента по ключу
    int findIndex(int key) {
        for (int i = 0; i < size; i++) {
            if (keys[i] == key) {
                return i;
            }
        }
        return -1;
    }

    // Приватный метод перемещения элемента в конец (как самого свежего)
    void moveToMostRecent(int index) {
        int tempKey = keys[index];
        int tempVal = values[index];
        for (int i = index; i < size - 1; i++) {
            keys[i] = keys[i + 1];
            values[i] = values[i + 1];
        }
        keys[size - 1] = tempKey;
        values[size - 1] = tempVal;
    }

public:
    // Инициализация кэша с проверкой корректности размера (валидация)
    void init(int cap) {
        if (cap <= 0) {
            cout << "Ошибка: размер кэша должен быть > 0. Установлено значение 3." << endl;
            this->capacity = 3;
        } else {
            this->capacity = cap;
        }
        this->size = 0;
        this->keys = new int[this->capacity];
        this->values = new int[this->capacity];
    }

    // Освобождение динамической памяти
    void clear() {
        delete[] keys;
        delete[] values;
        keys = nullptr;
        values = nullptr;
        size = 0;
    }

    // Геттеры
    int getCapacity() {
        return capacity;
    }

    int getSize() {
        return size;
    }

    // Получение значения по ключу (-1, если ключ не найден)
    int get(int key) {
        int idx = findIndex(key);
        if (idx == -1) {
            cout << "Ключ " << key << " не найден в кэше." << endl;
            return -1;
        }
        int val = values[idx];
        moveToMostRecent(idx); // обновляем порядок использования
        return val;
    }

    // Добавление или обновление пары ключ-значение с валидацией
    void put(int key, int value) {
        if (key < 0) {
            cout << "Ошибка валидации: отрицательный ключ (" << key << ") не допускается!" << endl;
            return;
        }

        int idx = findIndex(key);
        if (idx != -1) {
            // Ключ уже есть — обновляем значение и делаем его самым свежим
            values[idx] = value;
            moveToMostRecent(idx);
            return;
        }

        if (size == capacity) {
            // Кэш заполнен: вытесняем самый старый элемент (с индексом 0)
            cout << "Кэш полон. Вытесняется ключ: " << keys[0] << endl;
            for (int i = 0; i < size - 1; i++) {
                keys[i] = keys[i + 1];
                values[i] = values[i + 1];
            }
            size--;
        }

        // Добавляем новый элемент в конец (самый свежий)
        keys[size] = key;
        values[size] = value;
        size++;
    }

    // Вывод текущего состояния кэша (от старых к новым)
    void print() {
        cout << "Кэш [старые -> новые] (" << size << "/" << capacity << "): ";
        if (size == 0) {
            cout << "пуст";
        }
        for (int i = 0; i < size; i++) {
            cout << "[" << keys[i] << ":" << values[i] << "] ";
        }
        cout << endl;
    }
};

int main() {
    setlocale(LC_ALL, "Russian");

    // Создание динамического объекта через указатель (требование повышенного уровня)
    Cache* lru = new Cache;

    // Проверка валидации при некорректной ёмкости
    lru->init(-2);
    lru->clear();

    // Инициализация с нормальной ёмкостью 3
    lru->init(3);

    // Проверка валидации ключа
    lru->put(-5, 100);

    // Заполнение кэша
    lru->put(1, 10);
    lru->put(2, 20);
    lru->put(3, 30);
    lru->print();

    // Обращение к ключу 1 (он станет самым свежим, а ключ 2 — самым старым)
    cout << "Чтение ключа 1: " << lru->get(1) << endl;
    lru->print();

    // Добавление нового элемента вызовет вытеснение ключа 2
    lru->put(4, 40);
    lru->print();

    // Попытка прочитать вытесненный ключ 2
    lru->get(2);

    // Освобождение памяти
    lru->clear();
    delete lru;

    return 0;
}
