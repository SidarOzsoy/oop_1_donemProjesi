// Dosya: InstructorMenu.h
// Yazan: Metehan Doğan
// Tarih: 14.12.2026
// Açıklama: Öğretim elemanı menüsü (Menu'den türer).
#pragma once

#include "Menu.h"

class Course;
class Instructor;

class InstructorMenu : public Menu {
public:
    // Hoca ve bölüm menüye ait değildir; yalnızca kullanılır.
    InstructorMenu(Instructor* instructor, Department& dept);

    void show() override;
    void handleChoice(int choice) override;

private:
    // Ders kimliğini sorar; ders bu hocaya ait değilse hata fırlatır.
    Course* askOwnCourse();

    void listMyCourses() const;
    void addAssessment();
    void changePolicy();
    void startGrading();
    void enterScore();
    void finalizeGrades();
    void printGradeList();

    Instructor* instructor;
};
