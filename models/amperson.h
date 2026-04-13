#ifndef AMPERSON_H
#define AMPERSON_H

#include "person.hpp"

// Американский формат: Имя, Второе имя, Фамилия
class AmPerson : public Person {
public:
    AmPerson();

    QString getFullName() const override;
    QString getCraftInfo() const override;
    void craft() override;

    // Сеттеры
    void setFirstName(const QString& name);
    void setMiddleName(const QString& name);
    void setLastName(const QString& name);

    // Геттеры
    QString getFirstName() const;
    QString getMiddleName() const;
    QString getLastName() const;

private:
    QString firstName;
    QString middleName;
    QString lastName;
};

#endif // AMPERSON_H
