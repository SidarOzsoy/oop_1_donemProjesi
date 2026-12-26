// Dosya: Homework.h
// Yazan: Taha Burak Erkoç
// Tarih: 14.12.2026
// Açıklama: Kendi maksimum puanina (orn. 10, 20, 50) gore notlandirilan odev sinifi

#pragma once

#include "Assessment.h"

using namespace std;

class Homework : public Assessment {
public:
    // maxScore: odevin tam puani, 0'dan buyuk olmali
    Homework(const string& name, double weight, double maxScore);

    double getMaxScore() const override;
    double contribution(double score) const override;
    string getType() const override;

private:
    double maxScore;
};