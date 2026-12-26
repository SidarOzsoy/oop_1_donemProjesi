// Dosya: LetterGrading.cpp
// Yazan: Metehan Doğan
// Açıklama: AA-FF harf notu kuralı.
#include "LetterGrading.h"

using namespace std;

// Ortalama iki ondalığa yuvarlanmış olarak gelir.
// Asgari koşullardan biri sağlanmadıysa FF verilir.
string LetterGrading::letterFor(double average, bool passed) const
{
    if (!passed) {
        return "FF";
    }
    if (average >= 90) return "AA";
    if (average >= 85) return "BA";
    if (average >= 80) return "BB";
    if (average >= 75) return "CB";
    if (average >= 70) return "CC";
    if (average >= 65) return "DC";
    if (average >= 60) return "DD";
    if (average >= 50) return "FD";
    return "FF";
}

// Politikanın ekrandaki adı.
string LetterGrading::getName() const
{
    return "Harf";
}