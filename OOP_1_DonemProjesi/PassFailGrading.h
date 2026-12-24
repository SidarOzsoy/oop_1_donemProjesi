// Dosya: PassFailGrading.h
// Yazan: Metehan Doğan
// Açıklama: Geçti/Kaldı politikası (Strategy).
#pragma once

#include "GradingPolicy.h"

using namespace std;

// Design pattern: Strategy'nin ikinci somut stratejisi.
class PassFailGrading : public GradingPolicy {
public:
    string letterFor(double average, bool passed) const override;
    string getName() const override;
};