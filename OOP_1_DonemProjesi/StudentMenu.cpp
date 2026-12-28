// Yazan: Sidar Özsoy
// Tarih: 27.12.2026
// Açıklama: Öğrenci menüsünün işlemleri.
#include "StudentMenu.h"

#include <iomanip>//input&&output man. 
#include <iostream>

#include "Assessment.h"
#include "Course.h"
#include "Department.h"
#include "Student.h"

using namespace std;
StudentMenu::StudentMenu(Student* student, Department& dept)
    : Menu(dept), student(student)
{
}

void StudentMenu::show()
{
    cout << "\nÖğrenci Menüsü\n"
        << "1. Dersleri listele\n"
        << "2. Derse kaydol\n"
        << "3. Dersi bırak\n"
        << "4. Derslerimi ve notlarımı göster\n"
        << "5. Oturumu kapat\n";
}
void StudentMenu::handleChoice(int choice)
{
    switch (choice) {
    case 1:
        dept.listCourses();
        break;
    case 2:
        enrollCourse();
        break;
    case 3:
        dropCourse();
        break;
    case 4:
        showMyCourses();
        break;
    case 5:
        running = false;
        break;
    default:
        cout << "Geçersiz seçim.\n";
    }
}


void StudentMenu::enrollCourse()
{
    int courseID = 0;
    if (!readInt("Ders kimliği: ", courseID)) {
        return;
    }
    dept.enroll(student, courseID);
    const Course* course = dept.findCourse(courseID);
    cout << course->getID() << ' ' << course->getName() << " ("
        << course->getCredits() << " kredi) dersine kaydoldunuz. Toplam kredi: "
        << dept.totalCredits(student->getID()) << '/' << student->getMaxCredits() << '\n';
}


void StudentMenu::dropCourse()
{
    int courseID = 0;
    if (!readInt("Ders kimliği: ", courseID)) {
        return;
    }
    Course* course = dept.findCourse(courseID);
    course->drop(student->getID());
    cout << course->getName() << " dersini bıraktınız. Toplam kredi: "
        << dept.totalCredits(student->getID()) << '/' << student->getMaxCredits() << '\n';
}

void StudentMenu::showMyCourses() const
{
    cout << fixed << setprecision(2);
    bool any = false;
    for (const Course* course : dept.getCourses()) {
        const Enrollment* enrollment = course->findEnrollment(student->getID());
        if (enrollment == nullptr) {
            continue;
        }
        any = true;
        cout << '\n' << course->getID() << ' ' << course->getName() << " ("
            << course->getCredits() << " kredi, "
            << toString(course->getStatus()) << ")\n";
        const vector<Assessment*>& assessments = course->getAssessments();
        for (size_t i = 0; i < assessments.size(); ++i) {
            cout << "  " << assessments[i]->getName() << " (%"
                << assessments[i]->getWeight() << "): ";
            if (course->getStatus() == CourseStatus::Open) {
                cout << "-\n";
            }
            else {
                cout << enrollment->getScores()[i] << '\n';
            }
        }
        if (course->getStatus() == CourseStatus::Finalized) {
            cout << "  Ortalama: " << enrollment->getAverage()
                << " | Harf: " << enrollment->getLetterGrade() << '\n';
        }
    }
    if (!any) {
        cout << "Kayıtlı dersiniz yok.\n";
    }
    cout << "Toplam kredi: " << dept.totalCredits(student->getID()) << '/'
        << student->getMaxCredits() << '\n';
}
