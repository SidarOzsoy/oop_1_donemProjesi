// Dosya: Department.cpp
// Yazan: Emirhan Ulusu
// Tarih: 26.12.2026
// Açıklama: Department sınıfının method'ları.
#include "Department.h"

#include <algorithm>
#include <iostream>
#include <stdexcept>

#include "Course.h"
#include "CourseStatus.h"
#include "GradingPolicy.h"
#include "Instructor.h"
#include "Student.h"
#include "User.h"

using namespace std;

// Bölümün adı saklanır.
Department::Department(const string& name)
    : name(name)
{
}

// Önce dersler (kullanıcıları işaret ederler), sonra kullanıcılar silinir.
Department::~Department()
{
    for (Course* course : courses) {
        delete course;
    }
    for (User* user : users) {
        delete user;
    }
}

// Bölüm adı.
const string& Department::getName() const
{
    return name;
}

// Bölümün dersleri.
const vector<Course*>& Department::getCourses() const
{
    return courses;
}

// Kimlik ve kullanıcı adı benzersiz olmalıdır.
void Department::addUser(User* user)
{
    if (user == nullptr) {
        throw invalid_argument("Kullanıcı boş olamaz.");
    }
    if (find(users.begin(), users.end(), user) != users.end()) {
        throw invalid_argument("Bu kullanıcı zaten eklenmiş.");
    }
    bool duplicate = findById(users, user->getID()) != nullptr;
    for (const User* existing : users) {
        if (existing->getUsername() == user->getUsername()) {
            duplicate = true;
        }
    }
    if (duplicate) {
        delete user;
        throw invalid_argument("Aynı kimlik ya da kullanıcı adı zaten var.");
    }
    users.push_back(user);
}

// Ders kimliği benzersiz olmalıdır.
void Department::addCourse(Course* course)
{
    if (course == nullptr) {
        throw invalid_argument("Ders boş olamaz.");
    }
    if (find(courses.begin(), courses.end(), course) != courses.end()) {
        throw invalid_argument("Bu ders zaten eklenmiş.");
    }
    if (findById(courses, course->getID()) != nullptr) {
        delete course;
        throw invalid_argument("Aynı kimlikte bir ders zaten var.");
    }
    courses.push_back(course);
}

// Hangi alanın yanlış olduğu söylenmez.
User* Department::login(const string& user, const string& pass) const
{
    for (User* candidate : users) {
        if (candidate->checkAccount(user, pass)) {
            return candidate;
        }
    }
    throw runtime_error("Kullanıcı adı veya şifre hatalı.");
}

// findById template'i ile arar.
Course* Department::findCourse(int courseID) const
{
    Course* course = findById(courses, courseID);
    if (course == nullptr) {
        throw runtime_error("Ders bulunamadı.");
    }
    return course;
}

// Kural: toplam kredi maxCredits'i asla aşmaz. Diğer kurallar Course::enroll'da.
void Department::enroll(Student* s, int courseID)
{
    if (s == nullptr) {
        throw invalid_argument("Öğrenci boş olamaz.");
    }
    Course* course = findCourse(courseID);
    const int currentCredits = totalCredits(s->getID());
    // Zaten kayıtlıysa asıl hata "zaten kayıtlı" olmalı; onu Course verir.
    if (!course->isEnrolled(s->getID())
        && course->getCredits() > s->getMaxCredits() - currentCredits) {
        throw logic_error("Kredi sınırı aşılıyor (mevcut: "
                               + to_string(currentCredits) + ", ders: "
                               + to_string(course->getCredits()) + ", sınır: "
                               + to_string(s->getMaxCredits()) + ").");
    }
    course->enroll(s);
}

// Kayıtlı olunan derslerin kredileri toplanır.
int Department::totalCredits(long long studentID) const
{
    int total = 0;
    for (const Course* course : courses) {
        if (course->isEnrolled(studentID)) {
            total += course->getCredits();
        }
    }
    return total;
}

// Her dersi tek satırda özetler.
void Department::listCourses() const
{
    cout << '\n' << name << " - Dersler\n";
    for (const Course* course : courses) {
        const Instructor* instructor = course->getInstructor();
        cout << course->getID() << " | " << course->getName()
                  << " | " << course->getCredits() << " kredi"
                  << " | " << instructor->getTitle() << ' ' << instructor->getName()
                  << " | " << course->getEnrollments().size() << '/' << course->getCapacity()
                  << " | " << toString(course->getStatus())
                  << " | " << course->getPolicy()->getName() << '\n';
    }
}

// findById template'i ile kullanıcı arar.
bool Department::hasUser(long long userID) const
{
    return findById(users, userID) != nullptr;
}

// Kullanıcı adları benzersizdir.
bool Department::hasUsername(const string& username) const
{
    for (const User* user : users) {
        if (user->getUsername() == username) {
            return true;
        }
    }
    return false;
}

// findById template'i ile ders arar.
bool Department::hasCourse(int courseID) const
{
    return findById(courses, courseID) != nullptr;
}

// Kimlik bir öğrenciye aitse de nullptr döner.
Instructor* Department::findInstructor(long long userID) const
{
    return dynamic_cast<Instructor*>(findById(users, userID));
}

// Ders eklerken seçim yapılabilmesi için hocaları yazar.
void Department::listInstructors() const
{
    for (User* user : users) {
        if (dynamic_cast<Instructor*>(user) != nullptr) {
            user->printProperties();
        }
    }
}
