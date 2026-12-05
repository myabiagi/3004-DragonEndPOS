QT += core gui sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

INCLUDEPATH += $$PWD/model $$PWD/controller $$PWD/view

# copy the pre-populated database to the build directory only if it is missing
copydb.commands = test -f $$shell_quote($$OUT_PWD/dragonEndPOS.sqlite3) \
    || cp $$shell_quote($$PWD/dragonEndPOS.sqlite3) $$shell_quote($$OUT_PWD/)
QMAKE_EXTRA_TARGETS += copydb
PRE_TARGETDEPS += copydb

DISTFILES += dragonEndPOS.sqlite3 database/schema.sql database/seed.sql database/build_default_db.sh

SOURCES += \
    main.cpp \
    view/mainwindow.cpp \
    view/loginView.cpp \
    view/adminWorkspace.cpp \
    view/cashierWorkspace.cpp \
    view/pickupQueueView.cpp \
    view/managerWorkspace.cpp \
    view/menuManagementView.cpp \
    view/customerWorkspace.cpp \
    view/menuView.cpp \
    view/checkoutView.cpp \
    view/dashboardView.cpp \
    view/kitchenWorkspace.cpp \
    view/kitchenQueueView.cpp \
    view/orderDetailsView.cpp

SOURCES += $$files($$PWD/model/*.cpp)
SOURCES += $$files($$PWD/controller/*.cpp)

HEADERS += \
    view/mainwindow.h \
    view/viewFormatting.h \
    view/loginView.h \
    view/adminWorkspace.h \
    view/cashierWorkspace.h \
    view/pickupQueueView.h \
    view/managerWorkspace.h \
    view/menuManagementView.h \
    view/customerWorkspace.h \
    view/menuView.h \
    view/checkoutView.h \
    view/dashboardView.h \
    view/kitchenWorkspace.h \
    view/kitchenQueueView.h \
    view/orderDetailsView.h

HEADERS += $$files($$PWD/model/*.h)
HEADERS += $$files($$PWD/controller/*.h)

FORMS += \
    view/mainwindow.ui \
    view/loginView.ui \
    view/adminWorkspace.ui \
    view/cashierWorkspace.ui \
    view/pickupQueueView.ui \
    view/managerWorkspace.ui \
    view/menuManagementView.ui \
    view/customerWorkspace.ui \
    view/menuView.ui \
    view/checkoutView.ui \
    view/dashboardView.ui \
    view/kitchenWorkspace.ui \
    view/kitchenQueueView.ui \
    view/orderDetailsView.ui
