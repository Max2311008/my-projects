#define NOMINMAX
#include <iostream>
#include <Windows.h>
#include <limits>

void square(int& value);

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    int number;
    std::cout << "Введите целое число: ";
    while (!(std::cin >> number)) {
        std::cout << "ОШИБКА! Введите целое число: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    square(number);
    std::cout << "Число в квадрате: " << number << "\n";

    return 0;
}

void square(int& value) {
    value = value * value;
}
