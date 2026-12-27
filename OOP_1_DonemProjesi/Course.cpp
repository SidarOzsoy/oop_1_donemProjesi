// Dosya: Course.cpp
// Yazan: Taha Burak Erkoç
// Tarih: 14.12.2026
// Açıklama: Course sinifinin fonksiyon implementasyonlari

#include "Course.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

#include "Assessment.h"
#include "GradingPolicy.h"
#include "Instructor.h"
#include "LetterGrading.h"
#include "Student.h"

using namespace std;

// Isimsiz namespace: Buradaki yardimci fonksiyonlar sadece bu .cpp dosyasina ozeldir, disaridan erisilmez
namespace {

// double toplamlarinda 99.9999999999 gibi yuvarlama hatalari olabilecegi icin kucuk bir tolerans payi tutuyoruz
const double EPSILON = 1e-9;

// C++'ta string::length() byte sayisini verir ama Turkce karakterler UTF-8'de 2 byte yer kaplar.
// (c & 0xC0) != 0x80 kontroluyle devam byte'larini atlayip ekranda gorunen gercek karakter sayisini buluyoruz ki tablo kaymasin.
size_t displayWidth(const string& text)
{
    size_t width = 0;
    for (unsigned char c : text) {
        if ((c & 0xC0) != 0x80) {
            ++width;
        }
    }
    return width;
}

// Not tablosundaki sutunlar hizali dursun diye metnin sagina eksik kalan kadar bosluk ekler
string pad(const string& text, size_t width)
{
    const size_t length = displayWidth(text);
    return length < width ? text + string(width - length, ' ') : text;
}

// Ondalikli sayilari ekrana duzgun basmak icin virgulden sonra 2 basamakli string'e cevirir
string twoDecimals(double value)
{
    ostringstream out;
    out << fixed << setprecision(2) << value;
    return out.str();
}

} // namespace

// Ders baslangicta her zaman Open durumunda acilir ve temel parametreler bos/negatif olamaz
Course::Course(int courseID, const string& name, int credits, int capacity,
               Instructor* instructor)
    : courseID(courseID), name(name), credits(credits), capacity(capacity),
      status(CourseStatus::Open), instructor(instructor), policy(nullptr)
{
    if (name.empty() || credits <= 0 || capacity <= 0 || instructor == nullptr) {
        throw invalid_argument(
            "Ders için ad, pozitif kredi, pozitif kapasite ve öğretim elemanı gereklidir.");
    }
    // Hicbir ders politikasiz kalmasin diye varsayilan olarak harf notu sistemi atanir
    policy = new LetterGrading();
}

// Ders silinirken sahip oldugu tum degerlendirmeleri ve politikayi bellekten temizliyoruz (memory leak onlemi)
Course::~Course()
{
    for (Assessment* assessment : assessments) {
        delete assessment;
    }
    delete policy;
}

int Course::getID() const
{
    return courseID;
}

const string& Course::getName() const
{
    return name;
}

int Course::getCredits() const
{
    return credits;
}

int Course::getCapacity() const
{
    return capacity;
}

CourseStatus Course::getStatus() const
{
    return status;
}

Instructor* Course::getInstructor() const
{
    return instructor;
}

// Disaridan politika degistirilmesin diye const pointer donduruyoruz
const GradingPolicy* Course::getPolicy() const
{
    return policy;
}

const vector<Assessment*>& Course::getAssessments() const
{
    return assessments;
}

// Kayit listesi disaridan dogrudan degistirilemesin, sadece enroll/drop uzerinden yonetilsin diye const donuyor
const vector<Enrollment>& Course::getEnrollments() const
{
    return enrollments;
}

// Ogrenci numarasina gore kayit listesinde arama yapar, bulamazsa nullptr doner
const Enrollment* Course::findEnrollment(long long studentID) const
{
    for (const Enrollment& enrollment : enrollments) {
        if (enrollment.getStudent()->getID() == studentID) {
            return &enrollment;
        }
    }
    return nullptr;
}

bool Course::isEnrolled(long long studentID) const
{
    return findEnrollment(studentID) != nullptr;
}

// Derse ekli tum degerlendirmelerin yuzdelik agirliklarini toplar
double Course::getTotalWeight() const
{
    double total = 0.0;
    for (const Assessment* assessment : assessments) {
        total += assessment->getWeight();
    }
    return total;
}

// Degerlendirme ekleme, politika degistirme ve ogrenci kayit islemleri sadece ders Open iken yapilabilir
void Course::requireOpen() const
{
    if (status != CourseStatus::Open) {
        throw logic_error("Bu işlem yalnızca ders açıkken yapılabilir (durum: "
                               + toString(status) + ").");
    }
}

// Derse yeni degerlendirme ekler. Toplam agirlik 100'u gecerse veya ders Open degilse
// gelen pointer'i delete ederek bellek sizintisini onler ve hata firlatir.
void Course::addAssessment(Assessment* a)
{
    if (a == nullptr) {
        throw invalid_argument("Değerlendirme boş olamaz.");
    }
    if (find(assessments.begin(), assessments.end(), a) != assessments.end()) {
        // Bu nesne zaten listede oldugu icin burada delete yapmiyoruz, sadece hata veriyoruz
        throw invalid_argument("Bu değerlendirme derse zaten eklenmiş.");
    }
    if (status != CourseStatus::Open) {
        delete a;
        requireOpen();
    }
    if (getTotalWeight() + a->getWeight() > 100.0 + EPSILON) {
        delete a;
        throw invalid_argument("Toplam ağırlık 100'ü aşamaz.");
    }
    assessments.push_back(a);
    // Derste halihazirda kayitli ogrencilerin not listesine bu yeni degerlendirme icin bos bir yuva aciyoruz
    for (Enrollment& enrollment : enrollments) {
        enrollment.addScoreSlot();
    }
}

// Yazan: Metehan Doğan
// Strategy deseni: Notlandirma politikasi sadece ders Open iken degistirilebilir, eski politika silinir
void Course::setPolicy(GradingPolicy* p)
{
    if (p == nullptr) {
        throw invalid_argument("Notlandırma politikası boş olamaz.");
    }
    // Ayni politika nesnesi tekrar verildiyse silip yeniden atamaya gerek yok
    if (p == policy) {
        requireOpen();
        return;
    }
    if (status != CourseStatus::Open) {
        delete p;
        requireOpen();
    }
    delete policy;
    policy = p;
}

// Yazan: Emirhan Ulusu
// Ogrenciyi derse kaydeder: ders acik olmali, ogrenci zaten kayitli olmamali ve kapasite dolmamali.
// (Ogrencinin toplam kredi siniri Department::enroll tarafinda kontrol edilir.)
void Course::enroll(Student* s)
{
    if (s == nullptr) {
        throw invalid_argument("Öğrenci boş olamaz.");
    }
    requireOpen();
    if (isEnrolled(s->getID())) {
        throw logic_error("Öğrenci bu derse zaten kayıtlı.");
    }
    if (enrollments.size() >= static_cast<size_t>(capacity)) {
        throw logic_error("Ders kapasitesi dolu.");
    }
    // Yeni kayit olusturulurken dersteki mevcut degerlendirme sayisi kadar not alani ayrilir
    enrollments.push_back(Enrollment(s, assessments.size()));
}

// Yazan: Emirhan Ulusu
// Ders aciksa verilen numaradaki ogrencinin kaydini listeden siler
void Course::drop(long long studentID)
{
    requireOpen();
    for (size_t i = 0; i < enrollments.size(); ++i) {
        if (enrollments[i].getStudent()->getID() == studentID) {
            enrollments.erase(enrollments.begin() + static_cast<ptrdiff_t>(i));
            return;
        }
    }
    throw invalid_argument("Öğrenci bu derse kayıtlı değil.");
}

// Dersi Open durumundan Grading (not girisi) asamasina gecirir.
// Agirliklarin toplami tam 100 degilse not girisine gecilmesine izin verilmez.
void Course::startGrading()
{
    requireOpen();
    if (fabs(getTotalWeight() - 100.0) > EPSILON) {
        throw logic_error("Not girişi için toplam ağırlık tam 100 olmalıdır (şu an: "
                               + twoDecimals(getTotalWeight()) + ").");
    }
    status = CourseStatus::Grading;
}

// Sadece Grading asamasindayken belirli bir ogrencinin belirli bir degerlendirmesine not girer.
// Notu kaydetmeden once ogrenci kaydi, indeks siniri ve not araligi (validateScore) kontrol edilir.
void Course::enterScore(long long studentID, int index, double score)
{
    if (status != CourseStatus::Grading) {
        throw logic_error("Not yalnızca not girişi aşamasında girilebilir (durum: "
                               + toString(status) + ").");
    }
    for (Enrollment& enrollment : enrollments) {
        if (enrollment.getStudent()->getID() != studentID) {
            continue;
        }
        if (index < 0 || static_cast<size_t>(index) >= assessments.size()) {
            throw out_of_range("Geçersiz değerlendirme sırası.");
        }
        // Polimorfik kontrol: ilgili degerlendirme (Exam, Homework, Project) kendi max puanina gore dogrular
        assessments[static_cast<size_t>(index)]->validateScore(score);
        enrollment.setScore(index, score);
        return;
    }
    throw invalid_argument("Öğrenci bu derse kayıtlı değil.");
}

// Yazan: Metehan Doğan
// Grading -> Finalized gecisini yapar. Tum ogrencilerin ortalamasini, baraj durumunu ve harf notunu hesaplar.
void Course::finalizeGrades()
{
    if (status != CourseStatus::Grading) {
        throw logic_error("Notlar yalnızca not girişi aşamasındayken kesinleştirilebilir "
                               "(durum: " + toString(status) + ").");
    }
    for (Enrollment& enrollment : enrollments) {
        const double average = enrollment.calculateAverage(assessments);
        // Herhangi bir degerlendirmede (orn. final baraji) gecme kosulu saglanmadiysa ogrenci kalir
        bool passed = true;
        for (size_t i = 0; i < assessments.size(); ++i) {
            if (!assessments[i]->isPassing(enrollment.getScores()[i])) {
                passed = false;
            }
        }
        // Polimorfizm: Hangi harf notunun verilecegini derse atanmis politika (LetterGrading / PassFailGrading) belirler
        enrollment.setLetterGrade(policy->letterFor(average, passed));
    }
    status = CourseStatus::Finalized;
}

// Yazan: Metehan Doğan
// Ogrencilerin notlarini sutun genisliklerini dinamik hesaplayarak hizali bir tablo halinde ekrana basar.
// Ders henuz Finalized olmadiysa ortalama ve harf notu yerine "-" gosterilir.
void Course::printGradeList() const
{
    cout << '\n' << courseID << ' ' << name << " (" << toString(status) << ")\n\n";

    // Ad Soyad sutununun genisligini en uzun ogrenci ismine gore ayarliyoruz
    size_t nameWidth = displayWidth("Ad Soyad");
    for (const Enrollment& enrollment : enrollments) {
        nameWidth = max(nameWidth, displayWidth(enrollment.getStudent()->getName()));
    }
    nameWidth += 2;

    vector<size_t> widths;
    cout << pad("No", 14) << pad("Ad Soyad", nameWidth);
    for (const Assessment* assessment : assessments) {
        widths.push_back(max<size_t>(displayWidth(assessment->getName()), 6) + 2);
        cout << pad(assessment->getName(), widths.back());
    }
    cout << pad("Ortalama", 10) << "Harf\n";

    for (const Enrollment& enrollment : enrollments) {
        const Student* student = enrollment.getStudent();
        cout << pad(to_string(student->getID()), 14)
                  << pad(student->getName(), nameWidth);
        for (size_t i = 0; i < assessments.size(); ++i) {
            cout << pad(twoDecimals(enrollment.getScores()[i]), widths[i]);
        }
        const bool done = status == CourseStatus::Finalized;
        cout << pad(done ? twoDecimals(enrollment.getAverage()) : "-", 10)
                  << (done ? enrollment.getLetterGrade() : "-") << '\n';
    }
    if (enrollments.empty()) {
        cout << "(Kayıtlı öğrenci yok.)\n";
    }
}

// Dersin genel bilgilerini (hoca, kapasite, durum, politika) ve ekli degerlendirmeleri ozet olarak yazdirir
void Course::printProperties() const
{
    cout << courseID << ' ' << name << " (" << credits << " kredi)\n"
              << "  Öğretim elemanı: " << instructor->getTitle() << ' '
              << instructor->getName() << '\n'
              << "  Kayıtlı/Kapasite: " << enrollments.size() << '/' << capacity
              << " | Durum: " << toString(status)
              << " | Politika: " << policy->getName() << '\n'
              << "  Değerlendirmeler (toplam ağırlık %" << twoDecimals(getTotalWeight())
              << "):\n";
    for (size_t i = 0; i < assessments.size(); ++i) {
        const Assessment* assessment = assessments[i];
        cout << "    " << i + 1 << ". " << assessment->getName()
                  << " [" << assessment->getType() << "] %"
                  << twoDecimals(assessment->getWeight())
                  << ", en yüksek not " << twoDecimals(assessment->getMaxScore()) << '\n';
    }
}