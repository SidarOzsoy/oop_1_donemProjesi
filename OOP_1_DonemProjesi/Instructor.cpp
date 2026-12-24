// Yazan: Sidar Özsoy
// Tarih: 24.12.2026
#include "Instructor.h"

#include <iostream>

#include "InstructorMenu.h"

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

void Instructor::showMenu(Department& dept)
{
    InstructorMenu(this, dept).run();
}

void Instructor::printProperties() const
{
    cout << "Sicil No: " << getID() << " | " << title << ' ' << getName()
        << " | Kullanıcı adı: " << getUsername() << '\n';
}
