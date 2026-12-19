// Dosya: User.h
// Yazan: Sidar Özsoy
// Tarih: 14.12.2026
// Açıklama: Sisteme giriş yapan kullanıcılar için soyut (abstract) temel sınıf.
#pragma once

#include <string>

using namespace std;

class Department;

// Abstraction: User tek başına oluşturulamaz; Student ve Instructor ondan türer.
class User {
public:
    // Kimlik, ad, kullanıcı adı ve şifreyi alır. Boş alan kabul edilmez.
    User(long long userID, const string& name, const string& username,
         const string& password);

    // Abstract sınıf olduğu için destructor virtual'dır.
    virtual ~User() = default;

    // Kullanıcının benzersiz kimliğini döndürür (öğrenciler için öğrenci no).
    long long getID() const;
    const string& getName() const;
    const string& getUsername() const;

    // Verilen kullanıcı adı ve şifre bu hesaba aitse true döndürür.
    bool checkAccount(const string& user, const string& pass) const;

    // "Student" ya da "Instructor"; yalnızca ekranda göstermek içindir.
    virtual string getRole() const = 0;
    // Rolün ekranda kullanılan Türkçe adı.
    virtual string getRoleName() const = 0;
    // Role uygun menüyü açar (polymorphism).
    virtual void showMenu(Department& dept) = 0;
    // Kullanıcının özelliklerini ekrana yazar.
    virtual void printProperties() const = 0;

private:
    long long userID;
    string name;
    string username;
    string password;
};
