#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVector>
#include <memory>

class Person;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onLoadButtonClicked();
    void onTableDoubleClicked(const QModelIndex &index);

private:
    Ui::MainWindow *ui;
    QVector<std::shared_ptr<Person>> m_persons;
    int m_imageMode;

    void loadFromFile(const QString& filename);
    void updateTable();
    void saveToFile(const QString& filename);
};

#endif // MAINWINDOW_H
