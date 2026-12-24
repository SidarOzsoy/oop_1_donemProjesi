// Dosya: Assessment.cpp
// Yazan: Taha Burak Erkoç
// Tarih: 14.12.2026
// Açıklama: Assessment sinifinin ortak fonksiyonlari

#include "Assessment.h"

#include <sstream>
#include <stdexcept>

using namespace std;

Assessment::Assessment(const string& name, double weight)
    : name(name), weight(weight)
{
    if (name.empty()) {
        throw invalid_argument("Değerlendirme adı boş olamaz.");
    }
    // Agirlik 0, negatif ya da NaN gelirse kabul etme
    if (!(weight > 0)) {
        throw invalid_argument("Ağırlık 0'dan büyük olmalıdır.");
    }
}

const string& Assessment::getName() const
{
    return name;
}

double Assessment::getWeight() const
{
    return weight;
}

void Assessment::validateScore(double score) const
{
    // Kosulun tersini aliyoruz ki NaN geldiginde de yakalansin
    if (!(score >= 0 && score <= getMaxScore())) {
        ostringstream message;
        message << "Geçersiz not: " << name << " için not 0 ile "
                << getMaxScore() << " arasında olmalıdır.";
        throw out_of_range(message.str());
    }
}

// Varsayilan olarak ekstra gecme kosulu yok
bool Assessment::isPassing(double) const
{
    return true;
}

string Assessment::getType() const
{
    return "Değerlendirme";
}