#include "mainwindow.h"

#include "applicationController.h"
#include "cashierController.h"
#include "customerController.h"
#include "kitchenController.h"
#include "managerController.h"
#include "orderController.h"
#include "sessionController.h"

#include "databaseLoader.h"
#include "databaseManager.h"
#include "menuCatalog.h"
#include "orderQueue.h"
#include "orderRepository.h"
#include "pickupQueue.h"
#include "pricingService.h"
#include "sqlDataStore.h"
#include "userDirectory.h"

#include <QApplication>
#include <QDebug>
#include <QMessageBox>

namespace {
// report a database problem to the person running the program
int showDatabaseError(const QString& problem) {
    qCritical() << problem;
    QMessageBox::critical(nullptr, QObject::tr("Database Error"),
                          QObject::tr("%1\n\nCheck the runtime database and rebuild if needed.").arg(problem));
    return 1;
}
}

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);

    // open the database copied into the runtime directory by qmake
    DatabaseManager database;

    if (!database.open(DatabaseManager::defaultDatabasePath()))
        return showDatabaseError(database.lastError());

    // the manager outlives the data store, which outlives the model collections
    SqlDataStore dataStore(database);
    UserDirectory users;
    MenuCatalog menu;
    OrderRepository orders;
    OrderQueue orderQueue(orders);
    PickupQueue pickupQueue(orders);
    PricingService pricingService;

    // reconstruct objects before attaching the data store
    DatabaseLoader databaseLoader;

    if (!databaseLoader.load(database.database(), users, menu, orders)) {
        return showDatabaseError(QObject::tr("The saved data could not be loaded: %1").arg(databaseLoader.lastError()));
    }

    // save every change through the same data store
    users.setDataStore(&dataStore);
    menu.setDataStore(&dataStore);
    orders.setDataStore(&dataStore);

    qInfo() << "Using database" << database.database().databaseName();

    // create controllers using the shared model objects
    SessionController sessionController(users);
    ApplicationController applicationController(sessionController);
    CustomerController customerController(sessionController, menu, orders);
    OrderController orderController(sessionController, orders, pricingService);
    KitchenController kitchenController(orderQueue);
    CashierController cashierController(pickupQueue);
    ManagerController managerController(menu);

    // display the main application window; it hands each workspace the controllers it needs
    MainWindow w(applicationController, customerController, orderController,
                 kitchenController, cashierController, managerController);
    w.show();

    return a.exec();
}
