// Dosya: Enrollment.cpp
// Yazan: Emirhan Ulusu
// Tarih: 24.12.2026
// Açıklama: Ders kaydını oluşturur ve not alanlarını yönetir.
#include "Enrollment.h"

#include <stdexcept>

// Kayıt mutlaka bir öğrenciye bağlı olmalıdır.
Enrollment::Enrollment(Student* student, std::size_t assessmentCount)
    : student(student), scores(assessmentCount, 0.0), average(0.0)
{
    if (student == nullptr) {
        throw std::invalid_argument("Kayıt için öğrenci gereklidir.");
    }
}

// Kayıtlı öğrenciyi döndürür.
Student* Enrollment::getStudent() const
{
    return student;
}

// Notlar, dersin değerlendirmeleriyle aynı sıradadır.
const std::vector<double>& Enrollment::getScores() const
{
    return scores;
}

// Kesinleştirmede hesaplanan ortalama.
double Enrollment::getAverage() const
{
    return average;
}

// Kesinleştirmede belirlenen harf notu (öncesinde boş).
const std::string& Enrollment::getLetterGrade() const
{
    return letterGrade;
}

// Not sayısı her zaman değerlendirme sayısına eşit kalır.
void Enrollment::addScoreSlot()
{
    scores.push_back(0.0);
}
