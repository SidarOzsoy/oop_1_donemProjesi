// Dosya: Department.h
// Yazan: Emirhan Ulusu
// Tarih: 26.12.2026
// Açıklama: Kullanıcıları ve dersleri tutar, aralarındaki işlemleri yürütür.
#pragma once

#include <string>
#include <vector>

using namespace std;

class Course;
class Instructor;
class Student;
class User;

// Bölüm, kullanıcıların ve derslerin sahibidir (destructor siler).
class Department {
public:
    explicit Department(const string& name);
    ~Department();

    // Sahiplik taşıdığı için kopyalanamaz.
    Department(const Department&) = delete;
    Department& operator=(const Department&) = delete;

    const string& getName() const;
    const vector<Course*>& getCourses() const;

    // Sahipliği alır; aynı kimlik ya da kullanıcı adı varsa nesneyi silip reddeder.
    void addUser(User* user);
    // Sahipliği alır; aynı ders kimliği varsa nesneyi silip reddeder.
    void addCourse(Course* course);

    // Hesap bulunamazsa runtime_error fırlatır.
    User* login(const string& user, const string& pass) const;
    // Ders bulunamazsa runtime_error fırlatır.
    Course* findCourse(int courseID) const;
    // Kredi sınırını denetleyip öğrenciyi derse kaydeder.
    void enroll(Student* s, int courseID);
    // Öğrencinin kayıtlı olduğu derslerin toplam kredisi.
    int totalCredits(long long studentID) const;
    void listCourses() const;
    // Bu kimlikte / kullanıcı adında / ders kodunda kayıt var mı?
    bool hasUser(long long userID) const;
    bool hasUsername(const string& username) const;
    bool hasCourse(int courseID) const;
    // Sicil numarası bir öğretim elemanına ait değilse nullptr döner.
    Instructor* findInstructor(long long userID) const;
    void listInstructors() const;

private:
    // Template: getID() method'u olan her tür için kimliğe göre arama.
    template <typename T>
    T* findById(const vector<T*>& items, long long id) const
    {
        for (T* item : items) {
            if (item->getID() == id) {
                return item;
            }
        }
        return nullptr;
    }

    string name;
    vector<User*> users;
    vector<Course*> courses;
};
