QT += core gui sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

INCLUDEPATH += $$PWD/model $$PWD/controller $$PWD/view $$PWD/database

# sqlite schema, default data and the classes that create, load and save the database
SOURCES += $$files($$PWD/database/*.cpp)
HEADERS += $$files($$PWD/database/*.h)
RESOURCES += database/database.qrc
DISTFILES += database/schema.sql database/seed.sql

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
    view/orderDetailsView.cpp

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
    view/orderDetailsView.h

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
    view/orderDetailsView.ui
