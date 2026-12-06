#ifndef CASHIERWORKSPACE_H
#define CASHIERWORKSPACE_H

#include <QWidget>
#include <QString>

class CashierController;
class PickupQueueView;

QT_BEGIN_NAMESPACE
namespace Ui {
  class CashierWorkspace;
}
QT_END_NAMESPACE

// coordinates the cashier's pickup list and actions
class CashierWorkspace : public QWidget {
  Q_OBJECT

public:
  explicit CashierWorkspace(CashierController& cashierController, QWidget* parent = nullptr);
  ~CashierWorkspace();

  void loadForUser(const QString& staffName);
  void clear();

signals:
  void logoutRequested();

private slots:
  void on_logoutButton_clicked();
  void on_refreshButton_clicked();
  void handlePickupRequested(int orderNumber);

private:
  void refreshQueue();

  Ui::CashierWorkspace* ui;
  CashierController& cashierController;
  PickupQueueView* pickupView;
};

#endif
