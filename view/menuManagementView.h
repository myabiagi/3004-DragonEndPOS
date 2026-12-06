#ifndef MENUMANAGEMENTVIEW_H
#define MENUMANAGEMENTVIEW_H

#include <QWidget>
#include <QString>
#include <memory>
#include <vector>

class MenuItem;

QT_BEGIN_NAMESPACE
namespace Ui {
  class MenuManagementView;
}
QT_END_NAMESPACE

// displays menu items and requests changes to their prices
class MenuManagementView : public QWidget {
  Q_OBJECT

public:
  explicit MenuManagementView(QWidget* parent = nullptr);
  ~MenuManagementView();

  void showMenuItems(const std::vector<std::shared_ptr<MenuItem>>& items);
  void showMessage(const QString& message, bool isError);
  void clear();

signals:
  void priceUpdateRequested(int menuItemId, int priceCents);

protected:
  void showEvent(QShowEvent* event) override;

private slots:
  void on_menuTable_itemSelectionChanged();
  void on_changePriceButton_clicked();

private:
  int selectedRow() const;
  Ui::MenuManagementView* ui;
};

#endif
