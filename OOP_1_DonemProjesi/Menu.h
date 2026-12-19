// Dosya: Menu.h
// Yazan: Sidar Özsoy
// Tarih: 14.12.2026
// Açıklama: Menüler için soyut temel sınıf ve güvenli girdi okuma yardımcıları.
#pragma once

#include <string>

using namespace std;

class Department;

// Design pattern: Template Method.
// run() döngünün iskeletini belirler; show() ve handleChoice() adımlarını
// türeyen sınıflar (StudentMenu, InstructorMenu) doldurur.
class Menu {
public:
    explicit Menu(Department& dept);
    virtual ~Menu() = default;

    // Seçenekleri ekrana yazar.
    virtual void show() = 0;
    // Seçilen işlemi yürütür.
    virtual void handleChoice(int choice) = 0;

    // Template Method: running true olduğu sürece göster -> oku -> işle.
    void run();

    // Sağlam girdi okuma. Girdi akışı biterse (EOF) false döner.
    static bool readInt(const string& prompt, int& value);
    static bool readLong(const string& prompt, long long& value);
    static bool readDouble(const string& prompt, double& value);
    static bool readLine(const string& prompt, string& value);

protected:
    Department& dept;
    bool running;
};
