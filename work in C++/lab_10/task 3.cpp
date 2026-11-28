#define NOMINMAX
#include <iostream>
#include <Windows.h>
#include <limits>
#include <algorithm> // Для std::sort 
void binarySearch(const int arr[], int size, int target, int& outIndex, bool& found);

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    const int SIZE = 10;
    int arr[SIZE] = { 12, 45, 3, 89, 23, 67, 90, 1, 55, 34 };
    std::sort(arr, arr + SIZE);
    std::cout << "Отсортированный массив: ";
    for (int i = 0; i < SIZE; i++) {
        std::cout << arr[i] << " ";
    }
    std::cout << "\n\n";

    int target;
    std::cout << "Введите число для поиска: ";
    while (!(std::cin >> target)) {
        std::cout << "ОШИБКА! Введите целое число: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    int index = -1;       
    bool isFound = false; 

    binarySearch(arr, SIZE, target, index, isFound);

    if (isFound) {
        std::cout << "Элемент " << target << " найден на индексе: " << index << "\n";
    }
    else {
        std::cout << "Элемент " << target << " не найден в массиве.\n";
    }

    return 0;
}
void binarySearch(const int arr[], int size, int target, int& outIndex, bool& found) {
    int left = 0;
    int right = size - 1;
    found = false;
    outIndex = -1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) {
            outIndex = mid;
            found = true;
            return;
        }
        else if (arr[mid] < target) {
            left = mid + 1;
        }
        else {
            right = mid - 1;
        }
    }
}
