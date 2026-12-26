// Dosya: Enrollment.h
// Yazan: Emirhan Ulusu
// Tarih: 24.12.2026
// Açıklama: Bir öğrencinin bir derse kaydı ve o dersteki notları.
#pragma once

#include <cstddef>
#include <string>
#include <vector>

class Assessment;
class Student;

// Öğrencinin sahibi değildir (Department siler); bu yüzden kopyalanabilir
// ve vector içinde değer olarak tutulur.
class Enrollment {
public:
    // Her değerlendirme için 0 değerli bir not yuvası açar.
    Enrollment(Student* student, std::size_t assessmentCount);

    Student* getStudent() const;
    const std::vector<double>& getScores() const;
    double getAverage() const;
    const std::string& getLetterGrade() const;

    // Derse yeni değerlendirme eklenince notlara bir 0 ekler.
    void addScoreSlot();
    // Yazan: Taha Burak Erkoç
    void setScore(int index, double score);
    // Yazan: Metehan Doğan
    double calculateAverage(const std::vector<Assessment*>& assessments);
    // Yazan: Metehan Doğan
    void setLetterGrade(const std::string& g);

private:
    Student* student;
    std::vector<double> scores;
    double average;
    std::string letterGrade;
};
