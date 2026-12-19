// Dosya: User.cpp
// Yazan: Sidar Özsoy
// Tarih: 14.12.2026
// Açıklama: User sınıfının ortak method'ları.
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

// Kimliği döndürür; nesneyi değiştirmez.
long long User::getID() const
{
    return userID;
}

// Kullanıcının adını soyadını döndürür.
const string& User::getName() const
{
    return name;
}

// Giriş için kullanılan kullanıcı adını döndürür.
const string& User::getUsername() const
{
    return username;
}

// Hem kullanıcı adı hem şifre birebir uyuşmalıdır. Şifre dışarı verilmez.
bool User::checkAccount(const string& user, const string& pass) const
{
    return user == username && pass == password;
}
