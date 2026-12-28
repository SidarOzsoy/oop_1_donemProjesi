// Yazan: Sidar Özsoy
// Tarih: 27.12.2026

#pragma once

#include "Menu.h"

class Student;

class StudentMenu : public Menu {
public:
    
    StudentMenu(Student* student, Department& dept);

    void show() override;
    void handleChoice(int choice) override;

private:
    void enrollCourse();
    void dropCourse();
    void showMyCourses() const;

    Student* student;
};
