// Yazan: Sidar Özsoy
// Tarih: 24.12.2026
#pragma once

#include "User.h"

using namespace std;

class Instructor : public User {
public:
    Instructor(int userID, const string& name, const string& username,
        const string& password, const string& title);

    const string& getTitle() const;

    string getRole() const override;
    string getRoleName() const override;
    void showMenu(Department& dept) override;
    void printProperties() const override;

private:
    string title;
};
