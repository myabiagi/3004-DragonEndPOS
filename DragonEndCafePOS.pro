QT += core gui sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

INCLUDEPATH += $$PWD/model $$PWD/controller $$PWD/view

# the app reads and writes the pre-populated database in this project folder,
# wherever the build runs from. a clean default copy is built into the program
# and restores the file if it is deleted
DEFINES += DRAGONEND_DATABASE_PATH=\\\"$$PWD/database/dragonend.db\\\"
RESOURCES += database/database.qrc
DISTFILES += database/schema.sql database/seed.sql database/build_default_db.sh

SOURCES += \
    main.cpp \
    view/mainwindow.cpp \
    view/loginView.cpp \
    view/staffWorkspace.cpp \
    view/customerWorkspace.cpp \
    view/menuView.cpp \
    view/checkoutView.cpp \
    view/dashboardView.cpp \
    view/kitchenWorkspace.cpp \
    view/kitchenQueueView.cpp \
    view/orderDetailsView.cpp \
    view/cashierWorkspace.cpp \
    view/pickupQueueView.cpp

SOURCES += $$files($$PWD/model/*.cpp)
SOURCES += $$files($$PWD/controller/*.cpp)

HEADERS += \
    view/mainwindow.h \
    view/viewFormatting.h \
    view/loginView.h \
    view/staffWorkspace.h \
    view/customerWorkspace.h \
    view/menuView.h \
    view/checkoutView.h \
    view/dashboardView.h \
    view/kitchenWorkspace.h \
    view/kitchenQueueView.h \
    view/orderDetailsView.h \
    view/cashierWorkspace.h \
    view/pickupQueueView.h

HEADERS += $$files($$PWD/model/*.h)
HEADERS += $$files($$PWD/controller/*.h)

FORMS += \
    view/mainwindow.ui \
    view/loginView.ui \
    view/staffWorkspace.ui \
    view/customerWorkspace.ui \
    view/menuView.ui \
    view/checkoutView.ui \
    view/dashboardView.ui \
    view/kitchenWorkspace.ui \
    view/kitchenQueueView.ui \
    view/orderDetailsView.ui \
    view/cashierWorkspace.ui \
    view/pickupQueueView.ui
