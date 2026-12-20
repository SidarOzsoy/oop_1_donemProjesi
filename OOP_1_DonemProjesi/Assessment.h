// Dosya: Assessment.h
// Yazan: Taha Burak Erkoç
// Tarih: 14.12.2026
// Açıklama: Ders icindeki degerlendirmeler (vize, final, odev vb.) icin temel soyut sinif

#pragma once

#include <string>

using namespace std;

class Assessment {
public:
    Assessment(const string& name, double weight);
    virtual ~Assessment() = default;

    const string& getName() const;
    double getWeight() const;

    // Alt siniflar kendi max puanini ve ortalamaya etkisini hesaplayacak
    virtual double getMaxScore() const = 0;
    virtual double contribution(double score) const = 0;

    // Girilen not aralik disindaysa hata firlatir
    void validateScore(double score) const;

    // Ekstra gecme sarti olan siniflar (final baraji gibi) bunu override edebilir
    virtual bool isPassing(double score) const;
    virtual string getType() const;

private:
    string name;
    double weight;
};