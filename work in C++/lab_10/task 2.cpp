#define NOMINMAX
#include <iostream>
#include <string>
#include <Windows.h>
#include <limits>

void replaceChar(std::string& str, char oldChar, char newChar);

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    std::string text;
    char oldC, newC;
    std::cout << "Введите строку: ";
    std::getline(std::cin, text);
    std::cout << "Какой символ заменить? ";
    std::cin >> oldC;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "На какой символ заменить? ";
    std::cin >> newC;
    std::cout << "\nСтрока до замены: " << text << "\n";
    replaceChar(text, oldC, newC);
    std::cout << "Строка после замены: " << text << "\n";
    return 0;
}
void replaceChar(std::string& str, char oldChar, char newChar) {
    for (char& c : str) {
        if (c == oldChar) {
            c = newChar; 
        }
    }
}
