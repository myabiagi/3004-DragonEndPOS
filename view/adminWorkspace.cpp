#include "adminWorkspace.h"
#include "ui_adminWorkspace.h"

AdminWorkspace::AdminWorkspace(QWidget* parent)
  : QWidget(parent), ui(new Ui::AdminWorkspace) {
  ui->setupUi(this);
  clear();
}

AdminWorkspace::~AdminWorkspace() {
  delete ui;
}

void AdminWorkspace::showUser(const QString& name, const QString& userType) {
  ui->nameValueLabel->setText(name);
  ui->userTypeValueLabel->setText(userType);
}

void AdminWorkspace::clear() {
  ui->nameValueLabel->clear();
  ui->userTypeValueLabel->clear();
}

void AdminWorkspace::on_logoutButton_clicked() {
  emit logoutRequested();
}
