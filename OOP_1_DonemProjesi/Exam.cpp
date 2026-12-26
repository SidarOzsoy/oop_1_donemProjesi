// Dosya: Exam.cpp
// Yazan: Taha Burak Erkoç
// Tarih: 14.12.2026
// Açıklama: Exam sinifinin fonksiyon implementasyonlari

#include "Exam.h"

#include <stdexcept>

using namespace std;

Exam::Exam(const string& name, double weight, double minScore)
    : Assessment(name, weight), minScore(minScore)
{
    // Baraj notu 0-100 disinda veya NaN gelirse kabul etme
    if (!(minScore >= 0 && minScore <= 100)) {
        throw invalid_argument("Sınav alt sınırı 0 ile 100 arasında olmalıdır.");
    }
}

double Exam::getMaxScore() const
{
    return 100;
}

// Sinav 100 luk sistemde oldugu icin agirlik oranina gore katkisi hesaplaniyor
double Exam::contribution(double score) const
{
    return getWeight() * score / 100;
}

// Girilen not barajin altinda kalirsa ogrenci dersten gecemez
bool Exam::isPassing(double score) const
{
    return score >= minScore;
}

string Exam::getType() const
{
    return "Exam";
}