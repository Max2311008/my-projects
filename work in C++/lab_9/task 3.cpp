#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cstring>
#include <utility>
#include <Windows.h>
using namespace std;
void generatePassword(char* out, int len, bool digits);              
void generatePassword(char* out, int len, bool digits, bool spec);   
int  countDigits(int n);                                             
pair<int, int> countTypes(const char* p);                             
void analyze(const char* p, int& score, bool& hasDigit, bool& hasSpec); 
void generatePassword(char* out, int len, bool digits) {
    const char* set = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    int size = digits ? 62 : 52;
    for (int i = 0; i < len; i++) {
        out[i] = set[rand() % size];   
    }
    out[len] = '\0';                  
}
void generatePassword(char* out, int len, bool digits, bool spec) {
    const char* set = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()-_=+";
    int size = 62;
    if (spec)  size += 12;
    if (!digits) size -= 10;
    for (int i = 0; i < len; i++) {
        out[i] = set[rand() % size];
    }
    out[len] = '\0';
}
int countDigits(int n) {
    if (n < 10) return 1;
    return 1 + countDigits(n / 10);
}

pair<int, int> countTypes(const char* p) {
    int letters = 0, digits = 0;

    for (int i = 0; p[i] != '\0'; i++) {
        if (p[i] >= '0' && p[i] <= '9') digits++;
        else if ((p[i] >= 'a' && p[i] <= 'z') || (p[i] >= 'A' && p[i] <= 'Z')) letters++;
    }
    return make_pair(letters, digits);
}
void analyze(const char* p, int& score, bool& hasDigit, bool& hasSpec) {
    hasDigit = false;
    hasSpec = false;

    for (int i = 0; p[i] != '\0'; i++) {
        if (p[i] >= '0' && p[i] <= '9')       hasDigit = true;
        if (strchr("!@#$%^&*()-_=+", p[i]))   hasSpec = true;
    }
    score = 0;
    if (hasDigit)        score++;
    if (hasSpec)         score++;
    if (strlen(p) >= 12) score++;
}
int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    srand(static_cast<unsigned>(time(nullptr)));

    int len;
    cout << "Длина пароля: ";
    cin >> len;

    char pwd[256];
    generatePassword(pwd, len, true);
    cout << "Без спец: " << pwd << endl;
    generatePassword(pwd, len, true, true);
    cout << "Со спец:  " << pwd << endl;
    int score;
    bool d, s;
    analyze(pwd, score, d, s);
    cout << "Оценка: " << score << "/3"
        << ", цифры: " << d
        << ", спец: " << s << endl;
    pair<int, int> t = countTypes(pwd);
    cout << "Букв: " << t.first << ", цифр: " << t.second << endl;


    return 0;
}
