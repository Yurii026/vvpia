#include <iostream>

using namespace std;

class SharedPointer {
private:
    int* ptr;           // Указатель на управляемый динамический объект
    int* refCount;      // Указатель на динамический счётчик ссылок

    // Вспомогательный метод уменьшения счётчика и освобождения ресурсов
    void release() {
        if (refCount != nullptr) {
            (*refCount)--;
            cout << "  [release] Счётчик ссылок уменьшен до: " << *refCount << endl;
            if (*refCount == 0) {
                cout << "  [release] Счётчик == 0. Освобождаем память (delete ptr и delete refCount)!" << endl;
                delete ptr;
                delete refCount;
            }
            ptr = nullptr;
            refCount = nullptr;
        }
    }

public:
    // Конструктор по умолчанию (пустой умный указатель)
    SharedPointer() : ptr(nullptr), refCount(nullptr) {
        cout << "SharedPointer() [по умолчанию] создан (nullptr)" << endl;
    }

    // Параметризованный конструктор (принимает владение динамическим указателем)
    explicit SharedPointer(int* rawPtr) : ptr(rawPtr), refCount(nullptr) {
        if (ptr != nullptr) {
            refCount = new int(1);
            cout << "SharedPointer(int*) создан. Значение = " << *ptr
                 << ", use_count = " << *refCount << endl;
        } else {
            cout << "SharedPointer(nullptr) создан." << endl;
        }
    }

    // Конструктор копирования (разделяемое владение + инкремент счётчика ссылок)
    SharedPointer(const SharedPointer& other) : ptr(other.ptr), refCount(other.refCount) {
        if (refCount != nullptr) {
            (*refCount)++;
            cout << "SharedPointer(const SharedPointer&) [копирование]. Значение = " << *ptr
                 << ", use_count = " << *refCount << endl;
        } else {
            cout << "SharedPointer(const SharedPointer&) скопирован пустой указатель." << endl;
        }
    }

    // Деструктор
    ~SharedPointer() {
        cout << "~SharedPointer() вызван:" << endl;
        release();
    }

    // Доступ к сырому указателю
    int* get() const {
        return ptr;
    }

    // Получение количества владельцев
    int use_count() const {
        return (refCount != nullptr) ? *refCount : 0;
    }
};

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "=== 1. Создание основного SharedPointer sp1 ===" << endl;
    SharedPointer sp1(new int(42));
    cout << "sp1: значение = " << *sp1.get() << ", use_count = " << sp1.use_count() << endl;

    {
        cout << "\n=== 2. Вход во вложенный блок и копирование sp2 = sp1 ===" << endl;
        SharedPointer sp2 = sp1;
        SharedPointer sp3(sp2);

        cout << "sp1 use_count = " << sp1.use_count() << endl;
        cout << "sp2 use_count = " << sp2.use_count() << endl;
        cout << "sp3 use_count = " << sp3.use_count() << endl;

        *sp2.get() = 99; // Изменяем данные через один из указателей
        cout << "После *sp2.get() = 99 -> *sp1.get() = " << *sp1.get() << endl;

        cout << "=== Выход из вложенного блока (уничтожение sp3 и sp2) ===" << endl;
    }

    cout << "\n=== 3. После вложенного блока sp1 всё ещё жив ===" << endl;
    cout << "sp1: значение = " << *sp1.get() << ", use_count = " << sp1.use_count() << endl;

    cout << "\n=== 4. Выход из main (уничтожение sp1 и фактическое освобождение памяти) ===" << endl;
    return 0;
}
