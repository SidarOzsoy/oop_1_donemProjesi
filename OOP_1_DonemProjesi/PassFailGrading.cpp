// Dosya: PassFailGrading.cpp
// Yazan: Metehan Doğan
// Açıklama: YT/YZ kuralı.
#include "PassFailGrading.h"

using namespace std;

// YT için ortalama en az 60 ve passed true olmalıdır.
string PassFailGrading::letterFor(double average, bool passed) const
{
    return (passed && average >= 60) ? "YT" : "YZ";
}

// Politikanın ekrandaki adı.
string PassFailGrading::getName() const
{
    return "Geçti/Kaldı";
}