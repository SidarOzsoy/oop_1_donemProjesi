// Yazan: Sidar Özsoy
// Tarih: 24.12.2026
#pragma once

#include "User.h"

using namespace std;

class Student : public User {
public:

    Student(long long userID, const string& name, const string& username,
        const string& password, int maxCredits = 30);

    int getMaxCredits() const;

    string getRole() const override;
    string getRoleName() const override;
    void showMenu(Department& dept) override;
    void printProperties() const override;

private:
    int maxCredits;
};
