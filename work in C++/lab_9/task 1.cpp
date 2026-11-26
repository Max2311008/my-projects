#define NOMINMAX
#include <iostream>
#include <Windows.h>
#include <limits>
#include <iomanip>
using namespace std;
double restanglePerimeter(double a, double b) {
	while (true) {
		std::cout << "Введите число a: ";
		if (std::cin >> a && a > 0) {
			break;
		}
			// ввод числа с повтором ввода данных при ошибке
			cout << "ОШИБКА! Введите число заново.\n"; // ввод текста на экран
			cin.clear(); // сброс флага ошибки
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			// очистка буфера от мусора
	}
	while (true) {
		std::cout << "Введите число b: ";
		if (std::cin >> b && b > 0) {
			break;
		}
			// ввод числа с повтором ввода данных при ошибке
			std::cout << "ОШИБКА! Введите число заново.\n"; // ввод текста на экран
			std::cin.clear(); // сброс флага ошибки
			std::cin.ignore(numeric_limits<streamsize>::max(), '\n');
			// очистка буфера от мусора
	}
	double p = 2 * (a + b);
	cout << "Периметр прямоугольника: " << p << endl;
	return p;
}
int main(){
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
	double a = 0, b = 0;
	double p = restanglePerimeter(a, b);
	cout << "Результат: " << p << endl;
		
	return 0;
}
