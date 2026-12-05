#include "cashierWorkspace.h"
#include "ui_cashierWorkspace.h"

#include "cashierController.h"
#include "pickupQueueView.h"

CashierWorkspace::CashierWorkspace(CashierController& cashierController, QWidget* parent)
  : QWidget(parent),
    ui(new Ui::CashierWorkspace),
    cashierController(cashierController),
    pickupView(nullptr) {
  ui->setupUi(this);
  pickupView = new PickupQueueView(this);
  ui->contentLayout->addWidget(pickupView);

  connect(pickupView, &PickupQueueView::pickupRequested,
          this, &CashierWorkspace::handlePickupRequested);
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
  pickupView->clear();
}

void CashierWorkspace::on_logoutButton_clicked() {
  emit logoutRequested();
}

void CashierWorkspace::on_refreshButton_clicked() {
  refreshQueue();
}

void CashierWorkspace::refreshQueue() {
  pickupView->showOrders(cashierController.getReadyOrders());
}

void CashierWorkspace::handlePickupRequested(int orderNumber) {
  CashierActionResult result = cashierController.markOrderPickedUp(orderNumber);
  refreshQueue();
  pickupView->showMessage(result.message, !result.success);
}
