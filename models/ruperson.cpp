#include "ruperson.hpp"

RuPerson::RuPerson() : Person() {}

QString RuPerson::getFullName() const {
    if (!patronymic.isEmpty()) {
        return lastName + " " + firstName + " " + patronymic;
    }
    return lastName + " " + firstName;
}

QString RuPerson::getCraftInfo() const {
    return "ФИО: " + getFullName() + "\nДата рождения: " + birthDate.toString();
}

void RuPerson::craft() {
    // Реализация в диалоге
}

void RuPerson::setLastName(const QString& name) {
    lastName = name;
}

void RuPerson::setFirstName(const QString& name) {
    firstName = name;
}

void RuPerson::setPatronymic(const QString& name) {
    patronymic = name;
}

QString RuPerson::getLastName() const {
    return lastName;
}

QString RuPerson::getFirstName() const {
    return firstName;
}

QString RuPerson::getPatronymic() const {
    return patronymic;
}
