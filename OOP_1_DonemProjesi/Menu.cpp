// Yazan: Sidar Özsoy
//Tarih : 20.12.2026

#include "Menu.h"

#include <exception>//hata yakalama için kulanıldı 
#include <iostream>
#include <limits>//33. satırda sonsuz döngü riski varmiş kontrol amaclı attıgımda ai ekletti.

using namespace std;

namespace {

// düzügün input girildi mi kontrollu
template <typename T>
bool readNumber(const string& prompt, T& value)
{
    while (true) {
        cout << prompt;
        T candidate{};
        if (cin >> candidate) {
            // Sayıdan sonraki gerekesiz bişey varsa siler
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

} 

// Menü uygulama açılır açılmaz çalişir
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


bool Menu::readInt(const string& prompt, int& value)
{
    return readNumber(prompt, value);
}

// 12 haneli stID okur
bool Menu::readLong(const string& prompt, long long& value)
{
    return readNumber(prompt, value);
}

bool Menu::readDouble(const string& prompt, double& value)
{
    return readNumber(prompt, value);
}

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
