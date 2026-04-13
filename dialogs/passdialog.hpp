#ifndef PASSDIALOG_HPP
#define PASSDIALOG_HPP

#include <QDialog>
#include "../models/person.hpp"

QT_BEGIN_NAMESPACE
namespace Ui {
class PassDialog;
}
QT_END_NAMESPACE

class PassDialog : public QDialog {
    Q_OBJECT

public:
    explicit PassDialog(Person* person, int imageMode, QWidget* parent = nullptr);
    ~PassDialog();

    bool shouldRemove() const { return m_removePerson; }

private slots:
    void onPrintClicked();
    void onCancelClicked();

private:
    Ui::PassDialog* ui;
    Person* m_person;
    bool m_removePerson;
    int m_imageMode;

    void loadImage();
};

#endif // PASSDIALOG_HPP
