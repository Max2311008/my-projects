
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <Windows.h>

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    int size;

    std::cout << "Введите размер массива: ";
    std::cin >> size;

    if (size <= 0) {
        std::cout << "Ошибка: размер должен быть положительным!" << std::endl;
        return 1;
    }

    // Выделение динамической памяти
    int* arr = new int[size];

    // Заполнение случайными числами (0..99)
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    for (int i = 0; i < size; i++) {
        arr[i] = std::rand() % 100;
    }

    // Вывод исходного массива
    std::cout << "\nИсходный массив: ";
    for (int i = 0; i < size; i++) {
        std::cout << arr[i] << " ";
    }
    std::cout << std::endl;

    // Ввод индекса для удаления
    int index;
    std::cout << "Введите индекс элемента для удаления (0.." << size - 1 << "): ";
    std::cin >> index;

    // Проверка корректности индекса
    if (index < 0 || index >= size) {
        std::cout << "Ошибка: индекс вне диапазона!" << std::endl;
        delete[] arr;
        arr = nullptr;
        return 1;
    }

    // Сдвиг элементов влево
    for (int i = index; i < size - 1; i++) {
        arr[i] = arr[i + 1];
    }

    // Уменьшение размера
    size--;

    // Вывод массива после удаления
    std::cout << "Массив после удаления элемента с индексом " << index << ": ";
    for (int i = 0; i < size; i++) {
        std::cout << arr[i] << " ";
    }
    std::cout << std::endl;

    // Освобождение памяти
    delete[] arr;
    arr = nullptr;

    return 0;
}
