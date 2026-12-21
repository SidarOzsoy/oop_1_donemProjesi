// Yazan: Sidar Özsoy
// //Tarih : 20.12.2026
// Açıklama: Sisteme giriş yapan kullanıcılar için soyut (abstract) temel sınıf.
#pragma once

#include <string>

using namespace std;

class Department;

// Abstraction: User tek başına oluşturulamaz; Student ve Instructor ondan türer.
class User {
public:
    
    User(long long userID, const string& name, const string& username,
         const string& password);//kulancı oluşturma yapıcı fonkisiyon

    // Abstract sınıf olduğu için destructor virtual'dır.  
    //eğer virtural olmasa idi bu classlardan türetilen class nesneleri düzgün yıkılmaz.
    virtual ~User() = default;

    // Kullanıcının private keyini döndürür mesela öğrenciler için öğrenci no.
    long long getID() const;
    const string& getName() const;
    const string& getUsername() const;

    // Girilen Verileri kontrol eder ve bilgiler dogru ise true döndürür.
    bool checkAccount(const string& user, const string& pass) const;

    // Rölün ingilzice adı
    virtual string getRole() const = 0;
    // Rolün ekranda kullanılan Türkçe adı.
    virtual string getRoleName() const = 0;
    // Role uygun menüyü açar (polymorphism).
    virtual void showMenu(Department& dept) = 0;
    // Kullanıcının özelliklerini ekrana yazadırır.
    virtual void printProperties() const = 0;

private:
    long long userID;
    string name;
    string username;
    string password;
};
