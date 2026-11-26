#define NOMINMAX
#include <iostream>
#include <Windows.h>
#include <limits>
#include <iomanip>
using namespace std;
int reverseNumber(int n);
bool isPalindromeNumber(int n);
void coutPalindromes(const int arr[], int size, int& count) {
	count = 0;
	for (int i = 0; i < size; i++)
		if (isPalindromeNumber(arr[i]))
			count++;
}
int reverseNumber(int n) {
	int rev = 0;
	while (n > 0) {
		rev = rev * 10 + n % 10;
		n /= 10;
	}
	return rev;
}
bool isPalindromeNumber(int n) {
	if (n < 0) return false;
	return n == reverseNumber(n);
}

int main(){
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
	int n;
	while (true) {
		if (cin >> n && n >= 0) {
			break;
		}
		cout << "Ошибка! Введите положительное число заново.\n";//Вывод текста на экран

		cin.clear();// сброс флага ошибки
		cin.ignore(numeric_limits<streamsize>::max(), '\n');// очистка буфера от мусора

	}
	if (isPalindromeNumber(n)) {
		cout << n << " - Является палиндромом" << endl;
	}
	else {
		cout << n << " - Неявляется палиндромом" << endl;
	}
	int size;
	while (true) {
		cout << "Введите размер массива: ";
		if (cin >> size && size > 0 && size <= 100) {
			break;
		}
		cout << "Ошибка! Введите положительное число заново.\n";//Вывод текста на экран

		cin.clear();// сброс флага ошибки
		cin.ignore(numeric_limits<streamsize>::max(), '\n');// очистка буфера от мусора

	}
	int arr[100];
	for (int i = 0; i < size; i++) {
		while (true) {
			cout << i << " элемент массива: ";
			if (cin >> arr[i]) break;
			cout << "Ошибка! Введите целое число заново.\n";
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
		}
	}
	int count;
	coutPalindromes(arr, size, count);
	cout << "\nВ массиве количество палиндромов = " << count << endl;
	return 0;
}
