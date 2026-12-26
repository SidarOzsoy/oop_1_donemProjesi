// Dosya: LetterGrading.h
// Yazan: Metehan Doğan
// Açıklama: Harf notu tablosunu kullanan politika (Strategy).
#pragma once

#include "GradingPolicy.h"

using namespace std;

// Design pattern: Strategy'nin birinci somut stratejisi.
class LetterGrading : public GradingPolicy {
public:
    string letterFor(double average, bool passed) const override;
    string getName() const override;
};