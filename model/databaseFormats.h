#ifndef DATABASEFORMATS_H
#define DATABASEFORMATS_H

#include "menuItem.h"
#include "order.h"
#include "user.h"

#include <QDateTime>
#include <QString>

// conversions between model values and the text stored in the database.
// each fromText function returns false for text the schema does not allow
namespace DatabaseFormats {

QString roleToText(UserRole role);
bool roleFromText(const QString& text, UserRole& role);

QString categoryToText(MenuCategory category);
bool categoryFromText(const QString& text, MenuCategory& category);

QString statusToText(OrderStatus status);
bool statusFromText(const QString& text, OrderStatus& status);

QString sourceToText(OrderSource source);
bool sourceFromText(const QString& text, OrderSource& source);

// dates and times are stored as local-time text YYYY-MM-DD:HH:MM
QString timestampToText(const QDateTime& dateTime);

// invalid text gives an invalid QDateTime
QDateTime timestampFromText(const QString& text);

}

#endif
