// Dosya: Course.h
// Yazan: Taha Burak Erkoç
// Tarih: 14.12.2026
// Açıklama: Donem icinde acilan bir dersi temsil eden sinif.
// Kapasite, degerlendirme agirliklari, durum gecisleri ve notlandirma kurallari burada yonetilir.

#pragma once

#include <string>
#include <vector>

#include "CourseStatus.h"
#include "Enrollment.h"

using namespace std;

// Header bagimliligini azaltmak ve dongusel include olmasin diye ileri bildirim (forward declaration) kullaniyoruz
class Assessment;
class GradingPolicy;
class Instructor;
class Student;

// Sahiplik mantigi:
// - Course, icindeki Assessment ve GradingPolicy nesnelerinin sahibidir (destructor bunlari siler).
// - Instructor ve Student nesnelerinin sahibi degildir (ders silinince hoca veya ogrenci silinmez).
class Course {
public:
    // Varsayilan notlandirma politikasi olarak LetterGrading atanir
    Course(int courseID, const string& name, int credits, int capacity,
           Instructor* instructor);
    ~Course();

    // Sinif icinde dinamik bellek (raw pointer) tuttugumuz icin varsayilan kopyalama yapilirsa
    // iki nesne ayni bellegi silmeye calisir (double free). Bu yuzden kopyalamayi kapattik.
    Course(const Course&) = delete;
    Course& operator=(const Course&) = delete;

    int getID() const;
    const string& getName() const;
    int getCredits() const;
    int getCapacity() const;
    CourseStatus getStatus() const;
    Instructor* getInstructor() const;
    const GradingPolicy* getPolicy() const;
    const vector<Assessment*>& getAssessments() const;
    const vector<Enrollment>& getEnrollments() const;

    // Verilen numaradaki ogrencinin kaydini bulur, kayitli degilse nullptr doner
    const Enrollment* findEnrollment(long long studentID) const;
    bool isEnrolled(long long studentID) const;
    double getTotalWeight() const;

    // Yeni degerlendirme ekler ve bellek sahipligini alir; kurala uymazsa bellek sizintisi olmasin diye siler
    void addAssessment(Assessment* a);
    // Yazan: Metehan Doğan
    // Notlandirma politikasini degistirir ve sahipligini alir; reddederse gelen nesneyi siler
    void setPolicy(GradingPolicy* p);
    // Yazan: Emirhan Ulusu
    void enroll(Student* s);
    // Yazan: Emirhan Ulusu
    void drop(long long studentID);
    void startGrading();
    void enterScore(long long studentID, int index, double score);
    // Yazan: Metehan Doğan
    void finalizeGrades();
    // Yazan: Metehan Doğan
    void printGradeList() const;
    void printProperties() const;

private:
    // Dersin durumu Open degilse islem yapilmasini engellemek icin logic_error firlatir
    void requireOpen() const;

    int courseID;
    string name;
    int credits;
    int capacity;
    CourseStatus status;
    Instructor* instructor;
    vector<Assessment*> assessments;
    vector<Enrollment> enrollments;
    GradingPolicy* policy;
};