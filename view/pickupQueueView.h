#ifndef PICKUPQUEUEVIEW_H
#define PICKUPQUEUEVIEW_H

#include <QWidget>
#include <QString>
#include <memory>
#include <vector>

class Order;

QT_BEGIN_NAMESPACE
namespace Ui {
  class PickupQueueView;
}
QT_END_NAMESPACE

// displays completed orders and requests pickup of the selected order
class PickupQueueView : public QWidget {
  Q_OBJECT

public:
  explicit PickupQueueView(QWidget* parent = nullptr);
  ~PickupQueueView();

  void showOrders(const std::vector<std::shared_ptr<Order>>& orders);
  void showMessage(const QString& message, bool isError);
  void clear();

signals:
  void pickupRequested(int orderNumber);

protected:
  void showEvent(QShowEvent* event) override;

private slots:
  void on_queueTable_itemSelectionChanged();
  void on_pickupButton_clicked();

private:
  int selectedOrderNumber() const;
  Ui::PickupQueueView* ui;
};

#endif
