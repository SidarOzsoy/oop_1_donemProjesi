// Yazan: Sidar Özsoy
// Tarih: 24.12.2026
#include "Instructor.h"

#include <iostream>

using namespace std;


Instructor::Instructor(int userID, const string& name, const string& username,
    const string& password, const string& title)
    : User(userID, name, username, password), title(title)
{
}


const string& Instructor::getTitle() const
{
    return title;
}


string Instructor::getRole() const
{
    return "Instructor";
}

string Instructor::getRoleName() const
{
    return "Öğretim Elemanı";
}

void Instructor::showMenu(Department&)
{
    // 4. aşamada InstructorMenu bu noktada çalıştırılacak.
    cout << "Öğretim elemanı menüsü henüz hazır değil.\n";
}

void Instructor::printProperties() const
{
    cout << "Sicil No: " << getID() << " | " << title << ' ' << getName()
        << " | Kullanıcı adı: " << getUsername() << '\n';
}
