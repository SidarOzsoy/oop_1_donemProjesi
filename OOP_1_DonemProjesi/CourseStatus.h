// Dosya: CourseStatus.h
// Yazan: Taha Burak Erkoç
// Tarih: 14.12.2026
// Açıklama: Dersin asamalarini tutan enum (Open -> Grading -> Finalized sirasiyla ilerler)

#pragma once

#include <string>

using namespace std;

enum class CourseStatus {
    Open,      // Ders acik, ogrenci ve degerlendirme ayarlari degistirilebilir
    Grading,   // Sadece not girisi yapilir
    Finalized  // Kilitli, artik degisiklik yapilamaz
};

// Durumu ekrana Turkce yazdirmak icin
inline string toString(CourseStatus status)
{
    switch (status) {
    case CourseStatus::Open:
        return "Açık";
    case CourseStatus::Grading:
        return "Not girişi";
    case CourseStatus::Finalized:
        return "Kesinleşti";
    }
    return "Bilinmiyor";
}