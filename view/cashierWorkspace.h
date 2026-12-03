#ifndef CASHIERWORKSPACE_H
#define CASHIERWORKSPACE_H

#include <QString>
#include <QWidget>

class CashierController;
class PickupQueueView;

QT_BEGIN_NAMESPACE
namespace Ui {
  class CashierWorkspace;
}
QT_END_NAMESPACE

// coordinates the cashier's pickup queue
class CashierWorkspace : public QWidget {
  Q_OBJECT

public:
  explicit CashierWorkspace(CashierController& cashierController, QWidget* parent = nullptr);
  ~CashierWorkspace();

  // load the cashier screen for the current staff member
  void loadForUser(const QString& staffName);

  // clear the previous staff member's screen
  void clear();

signals:
  void logoutRequested();

private slots:
  void on_logoutButton_clicked();
  void on_refreshButton_clicked();

  // respond to requests from the pickup queue view
  void handleMarkPickedUp(int orderNumber);

private:
  void refreshQueue();

  Ui::CashierWorkspace* ui;
  CashierController& cashierController;

  PickupQueueView* pickupQueueView;
};

#endif
