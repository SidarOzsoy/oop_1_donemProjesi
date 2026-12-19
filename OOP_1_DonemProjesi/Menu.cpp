// Dosya: Menu.cpp
// Yazan: Sidar Özsoy
// Tarih: 14.12.2026
// Açıklama: Menü döngüsü (Template Method) ve girdi okuma yardımcıları.
#include "Menu.h"

#include <exception>
#include <iostream>
#include <limits>

using namespace std;

namespace {

// Sayı okur. Harf ya da "12abc" gibi bozuk girdide akışı toparlayıp tekrar sorar.
template <typename T>
bool readNumber(const string& prompt, T& value)
{
    while (true) {
        cout << prompt;
        T candidate{};
        if (cin >> candidate) {
            // Sayıdan sonra satırda boşluk dışında bir şey kalmamalı.
            string rest;
            getline(cin, rest);
            if (rest.find_first_not_of(" \t\r") == string::npos) {
                value = candidate;
                return true;
            }
        } else {
            if (cin.eof()) {
                return false;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cout << "Geçersiz giriş, lütfen bir sayı giriniz.\n";
    }
}

} // namespace

// Menü başlangıçta çalışır durumdadır.
Menu::Menu(Department& dept)
    : dept(dept), running(true)
{
}

// Template Method: adımların sırası burada sabittir. Kural ihlalleri burada
// yakalanır, böylece hata mesajı gösterilir ve program çalışmaya devam eder.
void Menu::run()
{
    running = true;
    while (running) {
        show();
        int choice = 0;
        if (!readInt("Seçiminiz: ", choice)) {
            break;
        }
        try {
            handleChoice(choice);
        } catch (const exception& e) {
            cout << "Hata: " << e.what() << '\n';
        }
    }
}

// Tam sayı okur.
bool Menu::readInt(const string& prompt, int& value)
{
    return readNumber(prompt, value);
}

// Büyük tam sayı (12 haneli öğrenci no) okur.
bool Menu::readLong(const string& prompt, long long& value)
{
    return readNumber(prompt, value);
}

// Ondalıklı sayı okur.
bool Menu::readDouble(const string& prompt, double& value)
{
    return readNumber(prompt, value);
}

// Boş olmayan bir satır okur.
bool Menu::readLine(const string& prompt, string& value)
{
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            return false;
        }
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.find_first_not_of(" \t") != string::npos) {
            value = line;
            return true;
        }
        cout << "Boş bırakılamaz.\n";
    }
}
