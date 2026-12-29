#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>

#ifdef _WIN32
#include <Windows.h>
#endif

class String {
private:
    char* str;

    // Копирование строки в новую область памяти
    char* copyString(const char* value) {
        if (value == nullptr) {
            value = "";
        }

        char* buf = new char[std::strlen(value) + 1];
        std::strcpy(buf, value);
        return buf;
    }

public:
    // Конструктор по умолчанию
    String() {
        str = new char[1];
        str[0] = '\0';

        std::cout << "String(): пустая строка"
            << std::endl;
    }

    // Конструктор с параметром
    explicit String(const char* value) {
        str = copyString(value);

        std::cout << "String(value): " << str
            << std::endl;
    }

    // Конструктор копирования (глубокая копия)
    String(const String& other) {
        str = copyString(other.str);

        std::cout << "String(copy): " << str
            << std::endl;
    }

    // Оператор копирующего присваивания
    String& operator=(const String& other) {
        if (this != &other) {
            char* buf = copyString(other.str);

            delete[] str;
            str = buf;
        }

        return *this;
    }

    // Деструктор
    ~String() {
        std::cout << "~String(): " << str
            << std::endl;

        delete[] str;
    }

    // Установка нового значения
    void set(const char* value) {
        char* buf = copyString(value);

        delete[] str;
        str = buf;
    }

    // Получение длины строки
    int length() const {
        return static_cast<int>(std::strlen(str));
    }

    // Получение указателя на строку
    const char* c_str() const {
        return str;
    }

    // Вывод строки
    void print() const {
        std::cout << str << std::endl;
    }

    // Объединение строк
    void concat(const char* other) {
        if (other == nullptr) {
            return;
        }

        char* temp = new char[
            std::strlen(str) + std::strlen(other) + 1
        ];

        std::strcpy(temp, str);
        std::strcat(temp, other);

        delete[] str;
        str = temp;
    }
};

// Передача объекта по значению
void printByValue(String s) {
    std::cout << "Передача по значению: ";
    s.print();
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    String empty;
    String s1("Hello");

    // Вызов конструктора копирования
    String s2 = s1;

    // Изменение копии
    s2.concat(", world!");

    std::cout << "Оригинал: ";
    s1.print();

    std::cout << "Копия: ";
    s2.print();

    std::cout << "Длина копии: " << s2.length()
        << std::endl;

    // Копирование при передаче в функцию
    printByValue(s1);

    // Проверка оператора присваивания
    empty = s2;
    s2.set("Changed");

    std::cout << "После присваивания: ";
    empty.print();

    std::cout << "Конец main" << std::endl;

    return 0;
}
