#include "pickupQueueView.h"
#include "ui_pickupQueueView.h"

#include "order.h"
#include "viewFormatting.h"

#include <QHeaderView>
#include <QSignalBlocker>
#include <QTableWidgetItem>

namespace {
  enum PickupColumn {
    OrderNumberColumn = 0,
    CustomerColumn,
    PlacedColumn,
    ItemsColumn,
    TotalColumn
  };

  const int OrderNumberRole = Qt::UserRole;
}

PickupQueueView::PickupQueueView(QWidget* parent)
  : QWidget(parent), ui(new Ui::PickupQueueView) {
  ui->setupUi(this);
  ui->pickupTable->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
  ui->pickupTable->horizontalHeader()->setSectionResizeMode(ItemsColumn, QHeaderView::Stretch);
  clear();
}

PickupQueueView::~PickupQueueView() {
  delete ui;
}

void PickupQueueView::showOrders(const std::vector<std::shared_ptr<Order>>& orders) {
  // rebuild the table without emitting selection signals for each row
  QSignalBlocker blocker(ui->pickupTable);
  ui->pickupTable->setRowCount(0);

  for (const std::shared_ptr<Order>& order : orders) {
    if (order == nullptr) {
      continue;
    }

    const int row = ui->pickupTable->rowCount();
    ui->pickupTable->insertRow(row);

    QTableWidgetItem* numberItem = new QTableWidgetItem(QString::number(order->getOrderNumber()));
    numberItem->setData(OrderNumberRole, order->getOrderNumber());

    ui->pickupTable->setItem(row, OrderNumberColumn, numberItem);
    ui->pickupTable->setItem(row, CustomerColumn, new QTableWidgetItem(order->getCustomerName()));
    ui->pickupTable->setItem(row, PlacedColumn, new QTableWidgetItem(order->getPlacedAtDisplayString()));
    ui->pickupTable->setItem(row, ItemsColumn,
                             new QTableWidgetItem(ViewFormatting::orderItemsSummary(*order)));
    ui->pickupTable->setItem(row, TotalColumn,
                             new QTableWidgetItem(ViewFormatting::money(order->getTotalCents())));
  }

  const int count = ui->pickupTable->rowCount();

  ui->countLabel->setText(count == 0 ? tr("No orders are waiting for pickup.")
                                     : tr("%1 order(s) waiting for pickup.").arg(count));

  // the cashier picks an order before handing it over
  ui->markPickedUpButton->setEnabled(false);
}

void PickupQueueView::showMessage(const QString& message, bool isError) {
  ui->messageLabel->setStyleSheet(isError ? QStringLiteral("color: #c62828;")
                                          : QStringLiteral("color: #2e7d32;"));
  ui->messageLabel->setText(message);
}

void PickupQueueView::clear() {
  QSignalBlocker blocker(ui->pickupTable);
  ui->pickupTable->setRowCount(0);
  ui->countLabel->setText(tr("No orders are waiting for pickup."));
  ui->messageLabel->clear();
  ui->markPickedUpButton->setEnabled(false);
}

void PickupQueueView::on_pickupTable_itemSelectionChanged() {
  ui->markPickedUpButton->setEnabled(selectedOrderNumber() != -1);
}

void PickupQueueView::on_markPickedUpButton_clicked() {
  const int orderNumber = selectedOrderNumber();

  if (orderNumber != -1) {
    emit markPickedUpRequested(orderNumber);
  }
}

int PickupQueueView::selectedOrderNumber() const {
  const QList<QTableWidgetItem*> selected = ui->pickupTable->selectedItems();

  if (selected.isEmpty()) {
    return -1;
  }

  return ui->pickupTable->item(selected.first()->row(), OrderNumberColumn)->data(OrderNumberRole).toInt();
}
