#include "databaseFormats.h"

namespace DatabaseFormats {

QString roleToText(UserRole role) {
  switch (role) {
    case UserRole::Customer:      return QStringLiteral("CUSTOMER");
    case UserRole::KitchenStaff:  return QStringLiteral("KITCHEN_STAFF");
    case UserRole::Cashier:       return QStringLiteral("CASHIER");
    case UserRole::Manager:       return QStringLiteral("MANAGER");
    case UserRole::Administrator: return QStringLiteral("ADMINISTRATOR");
  }

  return QString();
}

bool roleFromText(const QString& text, UserRole& role) {
  if (text == QLatin1String("CUSTOMER"))           role = UserRole::Customer;
  else if (text == QLatin1String("KITCHEN_STAFF")) role = UserRole::KitchenStaff;
  else if (text == QLatin1String("CASHIER"))       role = UserRole::Cashier;
  else if (text == QLatin1String("MANAGER"))       role = UserRole::Manager;
  else if (text == QLatin1String("ADMINISTRATOR")) role = UserRole::Administrator;
  else return false;

  return true;
}

QString categoryToText(MenuCategory category) {
  switch (category) {
    case MenuCategory::Sandwich:     return QStringLiteral("SANDWICH");
    case MenuCategory::HotBeverage:  return QStringLiteral("HOT_BEVERAGE");
    case MenuCategory::ColdBeverage: return QStringLiteral("COLD_BEVERAGE");
  }

  return QString();
}

bool categoryFromText(const QString& text, MenuCategory& category) {
  if (text == QLatin1String("SANDWICH"))           category = MenuCategory::Sandwich;
  else if (text == QLatin1String("HOT_BEVERAGE"))  category = MenuCategory::HotBeverage;
  else if (text == QLatin1String("COLD_BEVERAGE")) category = MenuCategory::ColdBeverage;
  else return false;

  return true;
}

QString statusToText(OrderStatus status) {
  switch (status) {
    case OrderStatus::InProgress: return QStringLiteral("IN_PROGRESS");
    case OrderStatus::Completed:  return QStringLiteral("COMPLETED");
    case OrderStatus::PickedUp:   return QStringLiteral("PICKED_UP");
    case OrderStatus::Cancelled:  return QStringLiteral("CANCELLED");
  }

  return QString();
}

bool statusFromText(const QString& text, OrderStatus& status) {
  if (text == QLatin1String("IN_PROGRESS"))    status = OrderStatus::InProgress;
  else if (text == QLatin1String("COMPLETED")) status = OrderStatus::Completed;
  else if (text == QLatin1String("PICKED_UP")) status = OrderStatus::PickedUp;
  else if (text == QLatin1String("CANCELLED")) status = OrderStatus::Cancelled;
  else return false;

  return true;
}

QString sourceToText(OrderSource source) {
  switch (source) {
    case OrderSource::Online:   return QStringLiteral("ONLINE");
    case OrderSource::InPerson: return QStringLiteral("IN_PERSON");
  }

  return QString();
}

bool sourceFromText(const QString& text, OrderSource& source) {
  if (text == QLatin1String("ONLINE"))         source = OrderSource::Online;
  else if (text == QLatin1String("IN_PERSON")) source = OrderSource::InPerson;
  else return false;

  return true;
}

QString timestampToText(const QDateTime& dateTime) {
  return dateTime.toUTC().toString(QStringLiteral("yyyy-MM-dd'T'HH:mm:ss.zzz'Z'"));
}

QDateTime timestampFromText(const QString& text) {
  // the trailing Z makes qt read the value as utc
  QDateTime utc = QDateTime::fromString(text, Qt::ISODateWithMs);

  return utc.isValid() ? utc.toLocalTime() : QDateTime();
}

}
