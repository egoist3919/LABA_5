#ifndef RUPERSON_HPP
#define RUPERSON_HPP

#include "person.hpp"

// Русский формат: Фамилия, Имя, Отчество
class RuPerson : public Person {
public:
    RuPerson();

    QString getFullName() const override;
    QString getCraftInfo() const override;
    void craft() override;

    // Сеттеры
    void setLastName(const QString& name);
    void setFirstName(const QString& name);
    void setPatronymic(const QString& name);

    // Геттеры
    QString getLastName() const;
    QString getFirstName() const;
    QString getPatronymic() const;

private:
    QString lastName;
    QString firstName;
    QString patronymic;
};

#endif // RUPERSON_HPP
