#ifndef ADMINWORKSPACE_H
#define ADMINWORKSPACE_H

#include <QWidget>
#include <QString>

QT_BEGIN_NAMESPACE
namespace Ui {
  class AdminWorkspace;
}
QT_END_NAMESPACE

// displays basic information for the system administrator
class AdminWorkspace : public QWidget {
  Q_OBJECT

public:
  explicit AdminWorkspace(QWidget* parent = nullptr);
  ~AdminWorkspace();

  // display the current administrator's name and role
  void showUser(const QString& name, const QString& userType);

  // clear administrator information on logout
  void clear();

signals:
  void logoutRequested();

private slots:
  void on_logoutButton_clicked();

private:
  Ui::AdminWorkspace* ui;
};

#endif
