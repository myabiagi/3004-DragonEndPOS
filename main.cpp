#include "mainwindow.h"

#include "applicationController.h"
#include "customerController.h"
#include "kitchenController.h"
#include "orderController.h"
#include "sessionController.h"

#include "databaseLoader.h"
#include "databaseManager.h"
#include "defaultDataLoader.h"
#include "sqlDataStore.h"
#include "menuCatalog.h"
#include "orderQueue.h"
#include "orderRepository.h"
#include "pricingService.h"
#include "userDirectory.h"

#include <QApplication>
#include <QDebug>
#include <memory>

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);

    // create the shared model objects
    UserDirectory users;
    MenuCatalog menu;
    OrderRepository orders;
    OrderQueue orderQueue(orders);
    PricingService pricingService;

    // open the sqlite database, creating it with the default data on first launch
    DatabaseManager database;
    std::unique_ptr<SqlDataStore> dataStore;

    if (database.open(DatabaseManager::defaultDatabasePath()) && database.initialize()) {
        // load the saved users, menu and orders into the model
        DatabaseLoader databaseLoader;

        if (!databaseLoader.load(database.database(), users, menu, orders)) {
            qCritical() << "Failed to load saved data from"
                        << database.database().databaseName() << ":" << databaseLoader.lastError();
            qCritical() << "Delete the database file to recreate it with the default data.";
            return 1;
        }

        // save new orders, completions and profile changes from now on
        dataStore.reset(new SqlDataStore(database.getConnectionName()));
        orders.setDataStore(dataStore.get());

        qInfo() << "Using database" << database.database().databaseName();
    } else {
        // without a database the app still runs, but changes are lost on exit
        qWarning() << "Database unavailable:" << database.lastError();
        qWarning() << "Running with default data in memory only; changes will not be saved.";

        DefaultDataLoader dataLoader;

        if (!dataLoader.loadDefaults(users, menu, orders)) {
            qCritical() << "Failed to load default system data";
            return 1;
        }
    }

    // create controllers using the shared model objects
    SessionController sessionController(users);
    ApplicationController applicationController(sessionController);
    CustomerController customerController(sessionController, menu, orders);
    OrderController orderController(sessionController, orders, pricingService);
    KitchenController kitchenController(orderQueue);

    // display the main application window; it hands each workspace the controllers it needs
    MainWindow w(applicationController, customerController, orderController, kitchenController);
    w.show();

    return a.exec();
}
