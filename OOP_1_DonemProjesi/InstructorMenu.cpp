// Dosya: InstructorMenu.cpp
// Yazan: Metehan DoÄŸan
// Tarih: 14.12.2026
// Öğretim elemanı menüsünün işlemleri.
#include "InstructorMenu.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>

#include "Assessment.h"
#include "Course.h"
#include "Department.h"
#include "Exam.h"
#include "Homework.h"
#include "Instructor.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "Project.h"
#include "Student.h"

using namespace std;

// Menu'nün dept ve running alanlarÄ± temel sÄ±nÄ±fta kurulur.
InstructorMenu::InstructorMenu(Instructor* instructor, Department& dept)
    : Menu(dept), instructor(instructor)
{
}

// Seçenekleri yazar.
void InstructorMenu::show()
{
    cout << "\nÃ–ÄŸretim ElemanÄ± MenÃ¼sÃ¼\n"
              << "1. Derslerimi gÃ¶ster\n"
              << "2. DeÄŸerlendirme ekle\n"
              << "3. NotlandÄ±rma politikasÄ±nÄ± deÄŸiÅŸtir\n"
              << "4. Not giriÅŸini baÅŸlat\n"
              << "5. Not gir\n"
              << "6. NotlarÄ± kesinleÅŸtir\n"
              << "7. Not listesini gÃ¶ster\n"
              << "8. Oturumu kapat\n";
}

// Seçime göre işlemi yürütür. Hatalar Menu::run() içinde yakalanır.
void InstructorMenu::handleChoice(int choice)
{
    switch (choice) {
    case 1:
        listMyCourses();
        break;
    case 2:
        addAssessment();
        break;
    case 3:
        changePolicy();
        break;
    case 4:
        startGrading();
        break;
    case 5:
        enterScore();
        break;
    case 6:
        finalizeGrades();
        break;
    case 7:
        printGradeList();
        break;
    case 8:
        running = false;
        break;
    default:
        cout << "GeÃ§ersiz seÃ§im.\n";
    }
}

// Kural: hoca yalnızca kendi dersleri üzerinde işlem yapabilir.
// Girdi akışı bittiyse nullptr döner..
Course* InstructorMenu::askOwnCourse()
{
    int courseID = 0;
    if (!readInt("Ders kimliÄŸi: ", courseID)) {
        return nullptr;
    }
    Course* course = dept.findCourse(courseID);
    if (course->getInstructor() != instructor) {
        throw logic_error("Bu ders size ait deÄŸil.");
    }
    return course;
}

// Yalnızca bu hocanın derslerini yazar.
void InstructorMenu::listMyCourses() const
{
    bool any = false;
    for (const Course* course : dept.getCourses()) {
        if (course->getInstructor() == instructor) {
            course->printProperties();
            any = true;
        }
    }
    if (!any) {
        cout << "Dersiniz yok.\n";
    }
}

// Türü ve türe özel alanı sorup değerlendirme ekler.
void InstructorMenu::addAssessment()
{
    Course* course = askOwnCourse();
    if (course == nullptr) {
        return;
    }
    int type = 0;
    if (!readInt("TÃ¼r (1: Exam, 2: Homework, 3: Project): ", type)) {
        return;
    }
    if (type < 1 || type > 3) {
        throw invalid_argument("GeÃ§ersiz deÄŸerlendirme tÃ¼rÃ¼.");
    }
    string name;
    double weight = 0;
    double extra = 0;
    const char* extraPrompt = type == 1 ? "GeÃ§me alt sÄ±nÄ±rÄ± (yoksa 0): "
                            : type == 2 ? "En yÃ¼ksek not: "
                                        : "Ek puan sÄ±nÄ±rÄ±: ";
    if (!readLine("Ad: ", name) || !readDouble("AÄŸÄ±rlÄ±k (%): ", weight)
        || !readDouble(extraPrompt, extra)) {
        return;
    }
    // Course sahipliği alır; reddederse nesneyi kendisi siler.
    Assessment* assessment = nullptr;
    if (type == 1) {
        assessment = new Exam(name, weight, extra);
    } else if (type == 2) {
        assessment = new Homework(name, weight, extra);
    } else {
        assessment = new Project(name, weight, extra);
    }
    course->addAssessment(assessment);
    cout << "DeÄŸerlendirme eklendi. Toplam aÄŸÄ±rlÄ±k: %" << fixed
              << setprecision(2) << course->getTotalWeight() << '\n';
}

// Strategy: dersin notlandırma kuralını çalışma sırasında değiştirir.
void InstructorMenu::changePolicy()
{
    Course* course = askOwnCourse();
    if (course == nullptr) {
        return;
    }
    int type = 0;
    if (!readInt("Politika (1: Harf, 2: GeÃ§ti/KaldÄ±): ", type)) {
        return;
    }
    if (type == 1) {
        course->setPolicy(new LetterGrading());
    } else if (type == 2) {
        course->setPolicy(new PassFailGrading());
    } else {
        throw invalid_argument("GeÃ§ersiz politika seÃ§imi.");
    }
    cout << "Politika gÃ¼ncellendi: " << course->getPolicy()->getName() << '\n';
}

// Open -> Grading.
void InstructorMenu::startGrading()
{
    Course* course = askOwnCourse();
    if (course == nullptr) {
        return;
    }
    course->startGrading();
    cout << course->getName() << " iÃ§in not giriÅŸi baÅŸladÄ±.\n";
}

// Öğrenci no, değerlendirme sırası (1'den başlar) ve notu sorar.
void InstructorMenu::enterScore()
{
    Course* course = askOwnCourse();
    if (course == nullptr) {
        return;
    }
    course->printProperties();
    long long studentID = 0;
    int order = 0;
    double score = 0;
    if (!readLong("Ã–ÄŸrenci no (12 hane): ", studentID) || !readInt("DeÄŸerlendirme sÄ±rasÄ±: ", order)
        || !readDouble("Not: ", score)) {
        return;
    }
    // Aralık dışı sıra burada elenir; böylece order - 1 taşmaz.
    if (order < 1 || order > static_cast<int>(course->getAssessments().size())) {
        throw out_of_range("GeÃ§ersiz deÄŸerlendirme sÄ±rasÄ±.");
    }
    course->enterScore(studentID, order - 1, score);
    cout << "Not kaydedildi: " << fixed << setprecision(2) << score << '\n';
}

// Grading -> Finalized ve not listesi.
void InstructorMenu::finalizeGrades()
{
    Course* course = askOwnCourse();
    if (course == nullptr) {
        return;
    }
    course->finalizeGrades();
    cout << "Notlar kesinleÅŸtirildi.\n";
    course->printGradeList();
}

// Dersin not listesini yazar.
void InstructorMenu::printGradeList()
{
    Course* course = askOwnCourse();
    if (course == nullptr) {
        return;
    }
    course->printGradeList();
}