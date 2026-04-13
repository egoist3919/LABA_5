#include "passdialog.hpp"
#include "ui_passdialog.h"
#include <QPixmap>
#include <QRandomGenerator>
#include <QDir>

PassDialog::PassDialog(Person* person, int imageMode, QWidget* parent)
    : QDialog(parent)
    , ui(new Ui::PassDialog)
    , m_person(person)
    , m_removePerson(false)
    , m_imageMode(imageMode)
{
    ui->setupUi(this);

    ui->infoLabel->setText(m_person->getCraftInfo());
    loadImage();

    connect(ui->printButton, &QPushButton::clicked, this, &PassDialog::onPrintClicked);
    connect(ui->cancelButton, &QPushButton::clicked, this, &PassDialog::onCancelClicked);
}

PassDialog::~PassDialog()
{
    delete ui;
}

void PassDialog::loadImage()
{
    if (m_imageMode == 1) {
        QPixmap pixmap(":/default.png");
        if (!pixmap.isNull()) {
            ui->imageLabel->setPixmap(pixmap);
        }
    }
    else if (m_imageMode == 2) {
        QDir dir("img_res");
        if (dir.exists()) {
            QStringList filters;
            filters << "*.png" << "*.jpg" << "*.jpeg";
            QStringList files = dir.entryList(filters);
            if (!files.isEmpty()) {
                int randomIndex = QRandomGenerator::global()->bounded(files.size());
                QPixmap pixmap(dir.filePath(files[randomIndex]));
                ui->imageLabel->setPixmap(pixmap);
            }
        }
    }
    else if (m_imageMode == 3) {
        int uniqueId = m_person->getCode();
        QPixmap pixmap(QString("img_%1.png").arg(uniqueId));
        if (!pixmap.isNull()) {
            ui->imageLabel->setPixmap(pixmap);
        }
    }

    ui->imageLabel->setScaledContents(true);
}

void PassDialog::onPrintClicked()
{
    m_removePerson = true;
    accept();
}

void PassDialog::onCancelClicked()
{
    m_removePerson = false;
    reject();
}
