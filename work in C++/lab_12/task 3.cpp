
#include <iostream>
#include <Windows.h>

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    int d1, d2, d3;

    std::cout << "Введите размеры трёхмерного массива (d1 d2 d3): ";
    std::cin >> d1 >> d2 >> d3;

    // Проверка корректности размеров
    if (d1 <= 0 || d2 <= 0 || d3 <= 0) {
        std::cout << "Ошибка: размеры должны быть положительными!" << std::endl;
        return 1;
    }

    // Выделяем массив указателей на слои
    int*** arr = new int** [d1];

    // Для каждого слоя создаём массив указателей на строки
    for (int i = 0; i < d1; i++) {
        arr[i] = new int* [d2];

        // Для каждой строки создаём массив элементов (столбцов)
        for (int j = 0; j < d2; j++) {
            arr[i][j] = new int[d3];
        }
    }

    // Заполнение массива
    for (int i = 0; i < d1; i++) {
        for (int j = 0; j < d2; j++) {
            for (int k = 0; k < d3; k++) {
                arr[i][j][k] = i * 100 + j * 10 + k; 
            }
        }
    }

    // Вывод массива
    std::cout << "\nТрёхмерный массив:\n";
    for (int i = 0; i < d1; i++) {
        std::cout << "Слой " << i << ":\n";
        for (int j = 0; j < d2; j++) {
            for (int k = 0; k < d3; k++) {
                std::cout << arr[i][j][k] << " ";
            }
            std::cout << std::endl;
        }
        std::cout << std::endl;
    }

    // Освобождение памяти (в обратном порядке!)
    for (int i = 0; i < d1; i++) {
        for (int j = 0; j < d2; j++) {
            delete[] arr[i][j];
        }
        delete[] arr[i];
    }
    delete[] arr;
    arr = nullptr;

    return 0;
}
