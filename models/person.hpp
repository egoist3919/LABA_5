#ifndef PERSON_HPP
#define PERSON_HPP

#include <QString>

// Структура для даты рождения
struct BirthDate {
    int day;
    int month;
    int year;

    // Метод для вывода даты в формате дд.мм.гггг
    QString toString() const {
        return QString("%1.%2.%3")
        .arg(day, 2, 10, QChar('0'))
            .arg(month, 2, 10, QChar('0'))
            .arg(year);
    }
};

// Базовый абстрактный класс Person
class Person {
public:
    Person();
    virtual ~Person();

    // Чисто виртуальные методы (обязательны для наследников)
    virtual void craft() = 0;
    virtual QString getFullName() const = 0;
    virtual QString getCraftInfo() const = 0;

    // Геттеры и сеттеры
    int getCode() const;
    void setCode(int code);

    BirthDate getBirthDate() const;
    void setBirthDate(const BirthDate& date);

protected:
    int code;
    BirthDate birthDate;
};

#endif // PERSON_HPP
