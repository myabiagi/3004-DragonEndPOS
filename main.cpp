#include "mainwindow.h"

#include "applicationController.h"
#include "cashierController.h"
#include "customerController.h"
#include "kitchenController.h"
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
  const QString path = DatabaseManager::defaultDatabasePath();

  qCritical() << problem;
  QMessageBox::critical(nullptr, QObject::tr("Database Error"),
                        QObject::tr("%1\n\nDelete %2 and start the program again to restore "
                                    "the default data.").arg(problem, path));
  return 1;
}
}

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);

    // create the shared model objects; completed orders move from the kitchen
    // queue to the pickup queue
    UserDirectory users;
    MenuCatalog menu;
    OrderRepository orders;
    PickupQueue pickupQueue(orders);
    OrderQueue orderQueue(orders, pickupQueue);
    PricingService pricingService;
    orders.setQueues(&orderQueue, &pickupQueue);

    // open the database in the project folder; if the file is missing, it is
    // restored from the default database built into the program
    DatabaseManager database;

    if (!database.open(DatabaseManager::defaultDatabasePath())) {
        return showDatabaseError(database.lastError());
    }

    // build the users, menu, orders and both queues from the saved records
    DatabaseLoader databaseLoader;

    if (!databaseLoader.load(database.database(), users, menu, orders, orderQueue, pickupQueue)) {
        return showDatabaseError(QObject::tr("The saved data could not be loaded: %1")
                                   .arg(databaseLoader.lastError()));
    }

    // save every change to the database as soon as it happens
    SqlDataStore dataStore(database.getConnectionName());
    orders.setDataStore(&dataStore);

    qInfo() << "Using database" << database.database().databaseName();

    // create controllers using the shared model objects
    SessionController sessionController(users);
    ApplicationController applicationController(sessionController);
    CustomerController customerController(sessionController, menu, orders);
    OrderController orderController(sessionController, orders, pricingService);
    KitchenController kitchenController(orderQueue);
    CashierController cashierController(pickupQueue);

    // display the main application window; it hands each workspace the controllers it needs
    MainWindow w(applicationController, customerController, orderController,
                 kitchenController, cashierController);
    w.show();

    return a.exec();
}
