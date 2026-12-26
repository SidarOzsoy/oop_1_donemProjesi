// Yazan: Sidar Özsoy
// Tarih: 24.12.2026
#include "Student.h"

#include <iostream>
#include <stdexcept>//hata bildirim kütüphansesi

using namespace std;


Student::Student(long long userID, const string& name, const string& username,
    const string& password, int maxCredits)
    : User(userID, name, username, password), maxCredits(maxCredits)
{
    if (maxCredits < 0) {
        throw invalid_argument("Kredi sınırı negatif olamaz.");
    }
}


int Student::getMaxCredits() const
{
    return maxCredits;
}


string Student::getRole() const
{
    return "Student";
}


string Student::getRoleName() const
{
    return "Öğrenci";
}

void Student::showMenu(Department&)
{
    // 4. aşamada StudentMenu bu noktada çalıştırılacak.
    cout << "Öğrenci menüsü henüz hazır değil.\n";
}


void Student::printProperties() const
{
    cout << "Öğrenci No: " << getID() << " | Ad Soyad: " << getName()
        << " | Kullanıcı adı: " << getUsername()
        << " | En fazla kredi: " << maxCredits << '\n';
}
