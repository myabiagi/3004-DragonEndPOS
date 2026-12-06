#include "pickupQueueView.h"
#include "ui_pickupQueueView.h"

#include "order.h"
#include "viewFormatting.h"

#include <QHeaderView>
#include <QTimer>
#include <QSignalBlocker>
#include <QTableWidgetItem>
#include <QVariant>

namespace {
  enum PickupColumn {
    OrderNumberColumn = 0,
    CustomerColumn,
    ItemsColumn,
    PlacedColumn
  };
}

PickupQueueView::PickupQueueView(QWidget* parent)
  : QWidget(parent), ui(new Ui::PickupQueueView) {
  ui->setupUi(this);
  ui->queueTable->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
  ui->queueTable->horizontalHeader()->setSectionResizeMode(ItemsColumn, QHeaderView::Stretch);
  ui->queueTable->verticalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
  connect(ui->queueTable->horizontalHeader(), &QHeaderView::sectionResized, this,
      [this](int, int, int) {
        QTimer::singleShot(0, this, [this]() {
          ui->queueTable->resizeRowsToContents();
        });
      });
  clear();
}

void PickupQueueView::showEvent(QShowEvent* event) {
  QWidget::showEvent(event);
  QTimer::singleShot(0, this, [this]() {
    ui->queueTable->resizeRowsToContents();
  });
}

PickupQueueView::~PickupQueueView() {
  delete ui;
}

void PickupQueueView::showOrders(const std::vector<std::shared_ptr<Order>>& orders) {
  clear();
  QSignalBlocker blocker(ui->queueTable);

  for (const std::shared_ptr<Order>& order : orders) {
    if (order == nullptr || order->getStatus() != OrderStatus::Completed)
      continue;

    const int row = ui->queueTable->rowCount();
    ui->queueTable->insertRow(row);

    QTableWidgetItem* numberItem = new QTableWidgetItem(QString::number(order->getOrderNumber()));
    numberItem->setData(Qt::UserRole, order->getOrderNumber());
    ui->queueTable->setItem(row, OrderNumberColumn, numberItem);
    ui->queueTable->setItem(row, CustomerColumn, new QTableWidgetItem(order->getCustomerName()));
    ui->queueTable->setItem(row, ItemsColumn, new QTableWidgetItem(ViewFormatting::orderItemsSummary(*order)));
    ui->queueTable->setItem(row, PlacedColumn, new QTableWidgetItem(order->getPlacedAtDisplayString()));
  }

  const int count = ui->queueTable->rowCount();
  ui->countLabel->setText(count == 0 ? tr("No orders ready for pickup.") : tr("%1 order(s) ready for pickup.").arg(count));
  ui->queueTable->resizeRowsToContents();
}

void PickupQueueView::showMessage(const QString& message, bool isError) {
  ui->messageLabel->setStyleSheet(isError ? QStringLiteral("color: #c62828;") : QStringLiteral("color: #2e7d32;"));
  ui->messageLabel->setText(message);
}

void PickupQueueView::clear() {
  QSignalBlocker blocker(ui->queueTable);
  ui->queueTable->setRowCount(0);
  ui->countLabel->setText(tr("No orders ready for pickup."));
  ui->pickupButton->setEnabled(false);
  ui->messageLabel->clear();
}

int PickupQueueView::selectedOrderNumber() const {
  const QList<QTableWidgetItem*> selected = ui->queueTable->selectedItems();

  if (selected.isEmpty())
    return -1;

  return ui->queueTable->item(selected.first()->row(), OrderNumberColumn)->data(Qt::UserRole).toInt();
}

void PickupQueueView::on_queueTable_itemSelectionChanged() {
  ui->pickupButton->setEnabled(selectedOrderNumber() != -1);
}

void PickupQueueView::on_pickupButton_clicked() {
  const int orderNumber = selectedOrderNumber();

  if (orderNumber != -1)
    emit pickupRequested(orderNumber);
}
