#include "managerWorkspace.h"
#include "ui_managerWorkspace.h"

#include "managerController.h"
#include "menuManagementView.h"

ManagerWorkspace::ManagerWorkspace(ManagerController& managerController, QWidget* parent)
  : QWidget(parent),
    ui(new Ui::ManagerWorkspace),
    managerController(managerController),
    menuView(nullptr) {
  ui->setupUi(this);
  menuView = new MenuManagementView(this);
  ui->contentLayout->addWidget(menuView);

  connect(menuView, &MenuManagementView::priceUpdateRequested,
          this, &ManagerWorkspace::handlePriceUpdateRequested);
}

ManagerWorkspace::~ManagerWorkspace() {
  delete ui;
}

void ManagerWorkspace::loadForUser(const QString& staffName) {
  clear();
  ui->welcomeLabel->setText(tr("Manager: %1").arg(staffName));
  refreshMenu();
}

void ManagerWorkspace::clear() {
  ui->welcomeLabel->clear();
  menuView->clear();
}

void ManagerWorkspace::on_logoutButton_clicked() {
  emit logoutRequested();
}

void ManagerWorkspace::on_refreshButton_clicked() {
  refreshMenu();
}

void ManagerWorkspace::refreshMenu() {
  menuView->showMenuItems(managerController.getMenuItems());
}

void ManagerWorkspace::handlePriceUpdateRequested(int menuItemId, int priceCents) {
  PriceUpdateResult result = managerController.updateMenuItemPrice(menuItemId, priceCents);
  refreshMenu();
  menuView->showMessage(result.message, !result.success);
}
