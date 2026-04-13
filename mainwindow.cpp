#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "models/ruperson.hpp"
#include "models/amperson.h"
#include "dialogs/passdialog.hpp"
#include <QFileDialog>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include <QDebug>
#include <QModelIndex>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_imageMode(2)
{
    ui->setupUi(this);

    ui->tableWidget->setColumnCount(3);
    ui->tableWidget->setHorizontalHeaderLabels({"Код", "ФИО", "Дата рождения"});
    ui->tableWidget->horizontalHeader()->setStretchLastSection(true);

    connect(ui->loadButton, &QPushButton::clicked, this, &MainWindow::onLoadButtonClicked);
    connect(ui->tableWidget, &QTableWidget::doubleClicked, this, &MainWindow::onTableDoubleClicked);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onLoadButtonClicked() {
    QMessageBox::StandardButton reply = QMessageBox::question(this, "Загрузка",
                                                              "Загрузить из заданного файла (data.txt)?",
                                                              QMessageBox::Yes | QMessageBox::No);

    QString filename;
    if (reply == QMessageBox::Yes) {
        filename = "data.txt";
    } else {
        filename = QFileDialog::getOpenFileName(this, "Выберите файл", "", "Text files (*.txt)");
    }

    if (!filename.isEmpty()) {
        loadFromFile(filename);
    }
}

// ===== ЭТА ФУНКЦИЯ ДОЛЖНА БЫТЬ =====
void MainWindow::onTableDoubleClicked(const QModelIndex &index) {
    int row = index.row();
    if (row >= 0 && row < m_persons.size()) {
        auto person = m_persons[row];

        PassDialog dialog(person.get(), m_imageMode, this);
        if (dialog.exec() == QDialog::Accepted && dialog.shouldRemove()) {
            m_persons.removeAt(row);
            updateTable();
            saveToFile("data.txt");
        }
    }
}
// ===================================

void MainWindow::loadFromFile(const QString& filename) {
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, "Ошибка", "Не удалось открыть файл: " + filename);
        return;
    }

    m_persons.clear();
    QTextStream in(&file);
    int lineNumber = 0;

    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        lineNumber++;
        if (line.isEmpty()) continue;

        QStringList parts = line.split(',');
        if (parts.size() < 7) {
            qDebug() << "Ошибка в строке" << lineNumber;
            continue;
        }

        int code = parts[0].toInt();
        BirthDate date;

        if (code == 1) {
            auto person = std::make_shared<RuPerson>();
            person->setCode(code);
            person->setLastName(parts[1]);
            person->setFirstName(parts[2]);
            person->setPatronymic(parts[3]);
            date.day = parts[4].toInt();
            date.month = parts[5].toInt();
            date.year = parts[6].toInt();
            person->setBirthDate(date);
            m_persons.append(person);
        }
        else if (code == 2) {
            auto person = std::make_shared<AmPerson>();
            person->setCode(code);
            person->setFirstName(parts[1]);
            person->setMiddleName(parts[2]);
            person->setLastName(parts[3]);
            date.month = parts[4].toInt();
            date.day = parts[5].toInt();
            date.year = parts[6].toInt();
            person->setBirthDate(date);
            m_persons.append(person);
        }
    }

    file.close();
    QMessageBox::information(this, "Успех", QString("Загружено %1 записей").arg(m_persons.size()));
    updateTable();
}

void MainWindow::updateTable() {
    ui->tableWidget->setRowCount(m_persons.size());

    for (int i = 0; i < m_persons.size(); ++i) {
        auto person = m_persons[i];
        ui->tableWidget->setItem(i, 0, new QTableWidgetItem(QString::number(person->getCode())));
        ui->tableWidget->setItem(i, 1, new QTableWidgetItem(person->getFullName()));
        ui->tableWidget->setItem(i, 2, new QTableWidgetItem(person->getBirthDate().toString()));
    }

    ui->tableWidget->resizeColumnsToContents();
}

void MainWindow::saveToFile(const QString& filename) {
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly)) {
        qDebug() << "Не удалось открыть файл для записи:" << filename;
        return;
    }

    QTextStream out(&file);

    for (const auto& person : m_persons) {
        if (auto ruPerson = std::dynamic_pointer_cast<RuPerson>(person)) {
            out << person->getCode() << ","
                << ruPerson->getLastName() << ","
                << ruPerson->getFirstName() << ","
                << ruPerson->getPatronymic() << ","
                << person->getBirthDate().day << ","
                << person->getBirthDate().month << ","
                << person->getBirthDate().year << "\n";
        }
        else if (auto amPerson = std::dynamic_pointer_cast<AmPerson>(person)) {
            out << person->getCode() << ","
                << amPerson->getFirstName() << ","
                << amPerson->getMiddleName() << ","
                << amPerson->getLastName() << ","
                << person->getBirthDate().month << ","
                << person->getBirthDate().day << ","
                << person->getBirthDate().year << "\n";
        }
    }

    file.close();
}
