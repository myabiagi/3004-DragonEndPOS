#ifndef MANAGERWORKSPACE_H
#define MANAGERWORKSPACE_H

#include <QWidget>
#include <QString>

class ManagerController;
class MenuManagementView;

QT_BEGIN_NAMESPACE
namespace Ui {
  class ManagerWorkspace;
}
QT_END_NAMESPACE

// coordinates the manager's menu and price updates
class ManagerWorkspace : public QWidget {
  Q_OBJECT

public:
  explicit ManagerWorkspace(ManagerController& managerController, QWidget* parent = nullptr);
  ~ManagerWorkspace();

  void loadForUser(const QString& staffName);
  void clear();

signals:
  void logoutRequested();

private slots:
  void on_logoutButton_clicked();
  void on_refreshButton_clicked();
  void handlePriceUpdateRequested(int menuItemId, int priceCents);

private:
  void refreshMenu();

  Ui::ManagerWorkspace* ui;
  ManagerController& managerController;
  MenuManagementView* menuView;
};

#endif
