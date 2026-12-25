// Dosya: Exam.h
// Yazan: Taha Burak Erkoç
// Tarih: 14.12.2026
// Açıklama: 100 uzerinden degerlendirilen ve opsiyonel baraj notu olan sinav sinifi

#pragma once

#include "Assessment.h"

using namespace std;

class Exam : public Assessment {
public:
    // minScore: dersten gecmek icin gereken minimum sinav notu (baraj yoksa 0 kalir)
    Exam(const string& name, double weight, double minScore = 0);

    double getMaxScore() const override;
    double contribution(double score) const override;
    bool isPassing(double score) const override;
    string getType() const override;

private:
    double minScore;
};