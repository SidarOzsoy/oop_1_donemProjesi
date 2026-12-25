// Dosya: Homework.cpp
// Yazan: Taha Burak Erkoç
// Tarih: 14.12.2026
// Açıklama: Homework sinifinin fonksiyon implementasyonlari

#include "Homework.h"

#include <stdexcept>

using namespace std;

Homework::Homework(const string& name, double weight, double maxScore)
    : Assessment(name, weight), maxScore(maxScore)
{
    // contribution icinde maxScore'a bolecegimiz icin 0, negatif veya NaN olamaz
    if (!(maxScore > 0)) {
        throw invalid_argument("Ödevin en yüksek notu 0'dan büyük olmalıdır.");
    }
}

double Homework::getMaxScore() const
{
    return maxScore;
}

// Odev notunu kendi max puanina oranlayip ortalamadaki agirligini buluyoruz
double Homework::contribution(double score) const
{
    return getWeight() * score / maxScore;
}

string Homework::getType() const
{
    return "Homework";
}