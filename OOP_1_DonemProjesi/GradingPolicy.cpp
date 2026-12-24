// Dosya: GradingPolicy.cpp
// Yazan: Metehan Doğan
// Tarih: 19.12.2026
// Açıklama: Notlandırma politikasının varsayılan davranışı.

#include "GradingPolicy.h"

using namespace std;

// Alt sınıflar kendi notlandırma politikalarının
// adını döndürmek için bu metodu yeniden tanımlar.
string GradingPolicy::getName() const
{
    return "Bilinmiyor";
}