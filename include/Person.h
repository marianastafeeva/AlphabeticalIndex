#pragma once

#include <string>

namespace lab {

class Person {
private:
    std::string firstName_;
    std::string lastName_;
    int birthYear_;

public:
    Person() : firstName_(""), lastName_(""), birthYear_(0) {}

    Person(const std::string& firstName, const std::string& lastName, int birthYear)
        : firstName_(firstName), lastName_(lastName), birthYear_(birthYear) {}

    std::string GetFirstName() const { return firstName_; }
    std::string GetLastName() const { return lastName_; }
    int GetBirthYear() const { return birthYear_; }
    
    std::string GetFullName() const {
        return firstName_ + " " + lastName_;
    }
};

}