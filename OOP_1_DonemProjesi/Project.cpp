// Dosya: Project.cpp
// Yazan: Taha Burak Erkoç
// Tarih: 14.12.2026
// Açıklama: Project sinifinin fonksiyon implementasyonlari

#include "Project.h"

#include <stdexcept>

using namespace std;

Project::Project(const string& name, double weight, double bonusLimit)
    : Assessment(name, weight), bonusLimit(bonusLimit)
{
    // Bonus siniri negatif veya NaN gelemez
    if (!(bonusLimit >= 0)) {
        throw invalid_argument("Ek puan sınırı negatif olamaz.");
    }
}

// Projede bonusla birlikte alinabilecek en yuksek not 100 + bonusLimit olur
double Project::getMaxScore() const
{
    return 100 + bonusLimit;
}

// Bonus nedeniyle katki agirligin ustune cikabilir; genel ortalama siniri Enrollment tarafinda 100'de tutulur
double Project::contribution(double score) const
{
    return getWeight() * score / 100;
}

string Project::getType() const
{
    return "Project";
}