// Yazan: Sidar Özsoy
//Tarih : 20.12.2026
#include "User.h"

#include <stdexcept>

using namespace std;

// Geçersiz (boş) hesap bilgisiyle kullanıcı oluşturulmasını engeller.
User::User(long long userID, const string& name, const string& username,
           const string& password)
    : userID(userID), name(name), username(username), password(password)
{
    if (name.empty() || username.empty() || password.empty()) {
        throw invalid_argument("Ad, kullanıcı adı ve şifre boş olamaz.");
    }
}

// Kimliği döndürür.
long long User::getID() const
{
    return userID;
}

const string& User::getName() const
{
    return name;
}

const string& User::getUsername() const
{
    return username;
}

// Girdi ile tutulan veriyi karşılaştırır.
bool User::checkAccount(const string& user, const string& pass) const
{
    return user == username && pass == password;
}
