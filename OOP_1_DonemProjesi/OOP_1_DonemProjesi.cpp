// Yazan: Sidar Özsoy
// Tarih: 28.12.2026
// Ders kayıt ve not sistemi - başlangıç verileri ve ana menü
#include <iostream>
#include <exception>
#include <string>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif
#include "Department.h"
#include "Course.h"
#include "Student.h"
#include "Instructor.h"
#include "Menu.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "PassFailGrading.h"

using namespace std;

namespace {
// Department kullanıcıları ve dersleri, Course değerlendirmeleri yönetir.
void loadDemo(Department& dept, bool registrationDemo)
{
    auto mehmet = new Instructor(201, "Mehmet Yılmaz", "myilmaz", "12345", "Dr.");
    dept.addUser(mehmet);
    auto elif = new Instructor(202, "Elif Şahin", "esahin", "12345", "Doç. Dr.");
    dept.addUser(elif);

    auto ali = new Student(152120231001LL, "Ali Kaya", "akaya", "12345");
    dept.addUser(ali);
    auto ayse = new Student(152120231002LL, "Ayşe Demir", "ademir", "12345");
    dept.addUser(ayse);
    auto can = new Student(152120231003LL, "Can Öztürk", "cozturk", "12345");
    dept.addUser(can);
    auto zeynep = new Student(152120231004LL, "Zeynep Arslan", "zarslan", "12345");
    dept.addUser(zeynep);
    auto mert = new Student(152120231005LL, "Mert Aydın", "maydin", "12345", 8);
    dept.addUser(mert);

    auto oop = new Course(101, "Nesne Tabanlı Programlama I", 4, 30, mehmet);
    dept.addCourse(oop);
    oop->addAssessment(new Exam("Midterm", 30));
    oop->addAssessment(new Homework("Homework", 20, 10));
    oop->addAssessment(new Exam("Final", 50, 40));

    auto ds = new Course(102, "Veri Yapıları", 5, 2, elif);
    dept.addCourse(ds);
    ds->addAssessment(new Exam("Vize", 30));
    ds->addAssessment(new Project("Proje", 30, 10));
    ds->addAssessment(new Exam("Final", 40, 40));

    auto english = new Course(103, "Mesleki İngilizce", 3, 30, mehmet);
    dept.addCourse(english);
    english->setPolicy(new PassFailGrading());
    english->addAssessment(new Exam("Quiz", 30));
    english->addAssessment(new Homework("Ödev", 30, 100));
    english->addAssessment(new Project("Sunum", 40, 0));

    auto math = new Course(104, "Ayrık Matematik", 4, 30, elif);
    dept.addCourse(math);
    math->addAssessment(new Exam("Vize", 40));
    math->addAssessment(new Homework("Ödev", 10, 10));
    math->addAssessment(new Exam("Final", 50, 40));

    dept.enroll(ayse, 103);
    dept.enroll(can, 102);
    dept.enroll(zeynep, 103);
    dept.enroll(mert, 104);

    // PDF'deki kayıt örneğinde Ali 8 krediyle başlar ve 101 henüz açıktır.
    if (registrationDemo) {
        dept.enroll(ali, 102);
        dept.enroll(ali, 103);
        dept.enroll(ayse, 101);
        return;
    }

    // Varsayılan durumda OrnekVeriler.md'deki sonuçları sistem hesaplar.
    dept.enroll(ali, 101);
    dept.enroll(ali, 104);
    dept.enroll(ayse, 101);
    dept.enroll(ayse, 102);
    oop->startGrading();
    oop->enterScore(ali->getID(), 0, 70);
    oop->enterScore(ali->getID(), 1, 8);
    oop->enterScore(ali->getID(), 2, 60);
    oop->enterScore(ayse->getID(), 0, 85);
    oop->enterScore(ayse->getID(), 1, 10);
    oop->enterScore(ayse->getID(), 2, 35);
    oop->finalizeGrades();
}

void mainMenu(Department& dept)
{
    while (true) {
        cout << "\nAna Menü\n1. Giriş yap\n2. Dersleri listele\n3. Çıkış\n";
        int choice = 0;
        if (!Menu::readInt("Seçiminiz: ", choice) || choice == 3)
            return;
        try {
            if (choice == 1) {
                string username, password;
                if (!Menu::readLine("Kullanıcı adını giriniz: ", username)
                    || !Menu::readLine("Şifreyi giriniz: ", password))
                    return;
                User* user = dept.login(username, password);
                cout << "Hoş geldiniz, " << user->getName()
                     << " (" << user->getRoleName() << ")\n";
                user->showMenu(dept);
            } else if (choice == 2) {
                dept.listCourses();
            } else {
                cout << "Geçersiz seçim.\n";
            }
        } catch (const exception& e) {
            cout << "Hata: " << e.what() << '\n';
        }
    }
}
}

int main(int argc, char* argv[])
{
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    try {
        Department dept("Bilgisayar Mühendisliği");
        loadDemo(dept, argc > 1 && string(argv[1]) == "--kayit-demo");
        mainMenu(dept);
    } catch (const exception& e) {
        cerr << "Başlatma hatası: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
