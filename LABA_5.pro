QT += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    dialogs/passdialog.cpp \
    main.cpp \
    mainwindow.cpp \
    models/amperson.cpp \
    models/person.cpp \
    models/ruperson.cpp

HEADERS += \
    dialogs/passdialog.hpp \
    mainwindow.h \
    models/amperson.h \
    models/person.hpp \
    models/ruperson.hpp

FORMS += \
    dialogs/passdialog.ui \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
