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

// timestamps are stored as utc text: YYYY-MM-DDTHH:MM:SS.SSSZ
QString timestampToText(const QDateTime& dateTime);

// read a stored timestamp back as local time; invalid text gives an invalid QDateTime
QDateTime timestampFromText(const QString& text);

}

#endif
