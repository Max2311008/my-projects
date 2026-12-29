#include <iostream>
#include <iomanip>
#include <Windows.h>

class Time {
private:
    int hours;
    int minutes;

public:
    // Конструктор по умолчанию
    Time() : hours(0), minutes(0) {
        std::cout << "Time(): ";
        print();
    }

    // Параметризованный конструктор
    Time(int h, int m) {
        set(h, m);
        std::cout << "Time(h, m): ";
        print();
    }

    // Деструктор
    ~Time() {
        std::cout << "~Time(): ";
        print();
    }

    // Установка времени с проверкой
    void set(int h, int m) {
        if (h >= 0 && h < 24) {
            hours = h;
        }
        else {
            hours = 0;
        }

        if (m >= 0 && m < 60) {
            minutes = m;
        }
        else {
            minutes = 0;
        }
    }

    int getHours() {
        return hours;
    }

    int getMinutes() {
        return minutes;
    }

    // Вывод времени
    void print() {
        std::cout << std::setfill('0')
            << std::setw(2) << hours << ":"
            << std::setw(2) << minutes
            << std::endl;
    }

    // Добавление минут
    void addMinutes(int add) {
        int total = hours * 60 + minutes + add;

        total = ((total % 1440) + 1440) % 1440;

        hours = total / 60;
        minutes = total % 60;
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    Time t1;
    Time t2(23, 45);

    {
        Time t3(25, 60);
        std::cout << "Выход из внутреннего блока"
            << std::endl;
    }

    t2.addMinutes(30);
    std::cout << "После +30 минут: ";
    t2.print();

    t2.addMinutes(-90);
    std::cout << "После -90 минут: ";
    t2.print();

    std::cout << "Конец main" << std::endl;

    return 0;
}
