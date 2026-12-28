// Dosya: Enrollment.cpp
// Yazan: Emirhan Ulusu
// Tarih: 24.12.2026
// Açıklama: Ders kaydını oluşturur ve not alanlarını yönetir.
#include "Enrollment.h"

#include "Assessment.h"

#include <cmath>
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

// 26.12.2026 - Not işlemleri eklendi.
// Yazan: Taha Burak Erkoç
// Verilen sıradaki notu kaydeder. Geçersiz sıra hiçbir notu değiştirmez.
// Notun aralık denetimi Course::enterScore içinde yapılır.
void Enrollment::setScore(int index, double score)
{
    if (index < 0 || static_cast<std::size_t>(index) >= scores.size()) {
        throw std::out_of_range("Geçersiz değerlendirme sırası.");
    }
    scores[static_cast<std::size_t>(index)] = score;
}

// Yazan: Metehan Doğan
// Katkıları toplar; toplam 100'ü geçerse 100 alınır. Girilmemiş not 0'dır.
// Sonuç iki ondalığa yuvarlanır, saklanır ve döndürülür.
double Enrollment::calculateAverage(const std::vector<Assessment*>& assessments)
{
    if (assessments.size() != scores.size()) {
        throw std::logic_error("Not sayısı değerlendirme sayısıyla uyuşmuyor.");
    }
    double total = 0.0;
    for (std::size_t i = 0; i < assessments.size(); ++i) {
        if (assessments[i] == nullptr) {
            throw std::invalid_argument("Değerlendirme boş olamaz.");
        }
        total += assessments[i]->contribution(scores[i]);
    }
    if (total > 100.0) {
        total = 100.0;
    }
    average = std::round(total * 100.0) / 100.0;
    return average;
}

// Yazan: Metehan Doğan
// Politikanın belirlediği harf notunu saklar.
void Enrollment::setLetterGrade(const std::string& g)
{
    letterGrade = g;
}
