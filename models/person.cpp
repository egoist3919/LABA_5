#include "person.hpp"

Person::Person() : code(0) {
    birthDate = {0, 0, 0};
}

Person::~Person() {}

int Person::getCode() const {
    return code;
}

void Person::setCode(int code) {
    this->code = code;
}

BirthDate Person::getBirthDate() const {
    return birthDate;
}

void Person::setBirthDate(const BirthDate& date) {
    birthDate = date;
}
