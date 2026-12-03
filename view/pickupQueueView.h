#ifndef PICKUPQUEUEVIEW_H
#define PICKUPQUEUEVIEW_H

#include <QString>
#include <QWidget>

#include <memory>
#include <vector>

class Order;

QT_BEGIN_NAMESPACE
namespace Ui {
  class PickupQueueView;
}
QT_END_NAMESPACE

// displays completed orders waiting for pickup and lets the cashier hand one over
class PickupQueueView : public QWidget {
  Q_OBJECT

public:
  explicit PickupQueueView(QWidget* parent = nullptr);
  ~PickupQueueView();

  // display the orders waiting for pickup, oldest first
  void showOrders(const std::vector<std::shared_ptr<Order>>& orders);

  // display feedback after a cashier action
  void showMessage(const QString& message, bool isError);

  // clear the list and any message
  void clear();

signals:
  void markPickedUpRequested(int orderNumber);

private slots:
  void on_pickupTable_itemSelectionChanged();
  void on_markPickedUpButton_clicked();

private:
  // the selected order number, or -1 when nothing is selected
  int selectedOrderNumber() const;

  Ui::PickupQueueView* ui;
};

#endif
