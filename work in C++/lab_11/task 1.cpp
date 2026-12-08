#include <iostream>
#include <Windows.h>

// Прототип функции 
void swap(int* a, int* b);

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    // Создание переменных
    int x = 5;
    int y = 10;
    std::cout << "==== Данные до вызова функции ====" << std::endl;
    std::cout << "x = " << x << ", Адрес x" << &x << std::endl;
    std::cout << "y = " << y << ", Адрес y" << &y << std::endl;

    swap(&x, &y);
    std::cout << "==== Данные после вызова  функции ====" << std::endl;
    std::cout << "x = " << x << ", Адрес x" << &x << std::endl;
    std::cout << "y = " << y << ", Адрес y" << &y << std::endl;

    return 0;
}

void swap(int* a, int* b) {
    // Проверка указателей перед разыменованием 
    if (a == nullptr || b == nullptr) {
        std::cout << "Ошибка: передан нулевой указатель!" << std::endl;
        return;
    }
    int temp = *a; // сохраняем значение, на которое указывает a
    *a = *b;       // записываем значение b в ячейку a
    *b = temp;     // записываем сохранённое значение в ячейку b
}
