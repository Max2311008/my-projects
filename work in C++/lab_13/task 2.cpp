#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <Windows.h>

class String {
private:
    char* str;

    void copyFrom(const char* value) {
        if (value == nullptr) value = "";
        int len = static_cast<int>(std::strlen(value));
        char* buf = new char[len + 1];
        std::strcpy(buf, value);
        delete[] str;
        str = buf;
    }

public:
    // Конструктор по умолчанию
    String() {
        str = new char[1];
        str[0] = '\0';
    }

    // Конструктор с параметром
    String(const char* value) {
        str = new char[1];
        str[0] = '\0';
        copyFrom(value);
    }

    // Конструктор копирования 
    String(const String& other) {
        int len = static_cast<int>(std::strlen(other.str));
        str = new char[len + 1];
        std::strcpy(str, other.str);
    }

    // Оператор присваивания 
    String& operator=(const String& other) {
        if (this == &other) return *this;
        copyFrom(other.str);
        return *this;
    }

    // Деструктор
    ~String() {
        delete[] str;
    }

    // Установка значения
    void set(const char* value) {
        copyFrom(value);
    }

    void print() const {
        std::cout << str << std::endl;
    }

    // Длина
    int length() const {
        return static_cast<int>(std::strlen(str));
    }

    // Конкатенация
    void concat(const char* other) {
        if (other == nullptr) return;

        int len1 = static_cast<int>(std::strlen(str));
        int len2 = static_cast<int>(std::strlen(other));

        char* temp = new char[len1 + len2 + 1];
        std::strcpy(temp, str);
        std::strcat(temp, other);

        delete[] str;
        str = temp;
    }

    const char* c_str() const { return str; }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    String s;

    s.set("Hello");
    std::cout << "Строка: ";
    s.print();
    std::cout << "Длина: " << s.length() << std::endl;

    s.concat(", world!");
    std::cout << "После concat: ";
    s.print();
    std::cout << "Новая длина: " << s.length() << std::endl;

    // Проверка копирования 
    String s2 = s;
    s2.concat("!!!");
    std::cout << "Копия после concat: ";
    s2.print();
    std::cout << "Оригинал: ";
    s.print();

    // Динамический объект
    String* p = new String();
    p->set("Dynamic");
    std::cout << "Динамическая строка: ";
    p->print();
    p->concat(" object");
    std::cout << "После concat: ";
    p->print();
    delete p;

    return 0;
}
