// Dosya: GradingPolicy.h
// Yazan: Metehan Doğan
// Tarih: 19.12.2026
// Açıklama: Notlandırma politikalarının soyut temel sınıfı.

#pragma once

#include <string>

using namespace std;

// Strategy tasarım deseninin temel sınıfı.
class GradingPolicy {
public:
    // Alt sınıfların güvenli şekilde silinmesini sağlar.
    virtual ~GradingPolicy() = default;

    // Ortalama ve geçme koşuluna göre sonuç notunu belirler.
    // Alt sınıflar bu metodu kendi kurallarına göre tanımlar.
    virtual string letterFor(double average, bool passed) const = 0;

    // Kullanılan notlandırma politikasının adını döndürür.
    virtual string getName() const;
};