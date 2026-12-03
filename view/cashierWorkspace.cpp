#include "cashierWorkspace.h"
#include "ui_cashierWorkspace.h"

#include "cashierController.h"

#include "pickupQueueView.h"

CashierWorkspace::CashierWorkspace(CashierController& cashierController, QWidget* parent)
  : QWidget(parent),
    ui(new Ui::CashierWorkspace),
    cashierController(cashierController),
    pickupQueueView(nullptr) {
  ui->setupUi(this);

  pickupQueueView = new PickupQueueView(this);
  ui->mainLayout->addWidget(pickupQueueView);

  // the workspace handles requests from its child view
  connect(pickupQueueView, &PickupQueueView::markPickedUpRequested,
          this, &CashierWorkspace::handleMarkPickedUp);
}

CashierWorkspace::~CashierWorkspace() {
  delete ui;
}

void CashierWorkspace::loadForUser(const QString& staffName) {
  clear();
  ui->welcomeLabel->setText(tr("Cashier: %1").arg(staffName));
  refreshQueue();
}

void CashierWorkspace::clear() {
  ui->welcomeLabel->clear();
  pickupQueueView->clear();
}

void CashierWorkspace::on_logoutButton_clicked() {
  emit logoutRequested();
}

void CashierWorkspace::on_refreshButton_clicked() {
  pickupQueueView->showMessage(QString(), false);
  refreshQueue();
}

void CashierWorkspace::refreshQueue() {
  pickupQueueView->showOrders(cashierController.getPickupOrders());
}

void CashierWorkspace::handleMarkPickedUp(int orderNumber) {
  CashierActionResult result = cashierController.markPickedUp(orderNumber);

  refreshQueue();
  pickupQueueView->showMessage(result.message, !result.success);
}
