#include "amperson.h"

AmPerson::AmPerson() : Person() {}

QString AmPerson::getFullName() const {
    return firstName + " " + middleName + " " + lastName;
}

QString AmPerson::getCraftInfo() const {
    return "Name: " + getFullName() + "\nDate of birth: " + birthDate.toString();
}

void AmPerson::craft() {
    // Реализация в диалоге
}

void AmPerson::setFirstName(const QString& name) {
    firstName = name;
}

void AmPerson::setMiddleName(const QString& name) {
    middleName = name;
}

void AmPerson::setLastName(const QString& name) {
    lastName = name;
}

QString AmPerson::getFirstName() const {
    return firstName;
}

QString AmPerson::getMiddleName() const {
    return middleName;
}

QString AmPerson::getLastName() const {
    return lastName;
}
