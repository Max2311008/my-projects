#include <iostream>
#include <iomanip>
#include <Windows.h>

class Time {
private:
    int hours;
    int minutes;
public:
    void set(int h, int m) {
        if (h < 0 || h > 23) {
            this->hours = 0;
        }
        else {
            this->hours = h;
        }
        if (m < 0 || m > 59) {
            this->minutes = 0;
        }
        else {
            this->minutes = m;
        }
    }
    int getHours() { return hours; }
    int getMinutes() { return minutes; }
    void print() {
        std::cout << std::setw(2) << std::setfill('0') << hours << ":" << std::setw(2) << minutes << std::endl;
    }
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
    Time t;
    t.set(16, 5);
    std::cout << "Начальное время: ";
    t.print();
    t.addMinutes(45);
    std::cout << "После добавления 45 минут: ";
    t.print();
    t.addMinutes(60);
    std::cout << "После добавления 1 часа(60 минут): ";
    t.print();
    t.set(25, 60);
    std::cout << "После некорректного написания set: ";
    t.print();
    return 0;
}
