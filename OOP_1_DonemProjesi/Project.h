// Dosya: Project.h
// Yazan: Taha Burak Erkoç
// Tarih: 14.12.2026
// Açıklama: 100 uzerinden degerlendirilen ve bonus puan eklenebilen proje sinifi

#pragma once

#include "Assessment.h"

using namespace std;

class Project : public Assessment {
public:
    // bonusLimit: projeden alinabilecek maksimum ek puan (0 veya pozitif olmali)
    Project(const string& name, double weight, double bonusLimit);

    double getMaxScore() const override;
    double contribution(double score) const override;
    string getType() const override;

private:
    double bonusLimit;
};