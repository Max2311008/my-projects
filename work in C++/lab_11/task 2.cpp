#include <iostream>
#include <Windows.h>

void multiplyArray(int* arr, int size, int factor);

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    int size = 5;

    // Динамически выделяем память под массив
    int* myArray = new int[size] {3, 2, 8, 15, 1};
    int factor = 6;

    std::cout << "=== До умножения ===" << std::endl;
    // Выводим массив через арифметику указателей
    for (int* p = myArray; p < myArray + size; p++) {
        std::cout << *p << " ";
    }
    std::cout << "\nУмножаем каждый элемент на " << factor << "\n";

    // Вызываем функцию, передавая указатель на первый элемент
    multiplyArray(myArray, size, factor);

    std::cout << "=== После умножения ===" << std::endl;
    // Выводим массив 
    for (int i = 0; i < size; i++) {
        std::cout << myArray[i] << " ";
    }
    std::cout << std::endl;

    // Освобождаем память
    delete[] myArray;
    return 0;
}

void multiplyArray(int* arr, int size, int factor) {
    //Проверка на нулевой указатель 
    if (arr == nullptr || size <= 0) {
        std::cout << "[Ошибка] Некорректный массив или размер!" << std::endl;
        return;
    }

    // Умножение элементов. 
    for (int* p = arr; p < arr + size; p++) {
        *p = (*p) * factor;
    }
}
