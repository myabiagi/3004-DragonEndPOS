#ifndef DATEFORMAT_H
#define DATEFORMAT_H

#include <QDate>
#include <QDateTime>
#include <QString>
#include <QTime>

// the one date format used for saving and display: YYYY-MM-DD for a date and
// YYYY-MM-DD:HH:MM for a date and time, both in local time
namespace DateFormat {

inline QString datePattern() { return QStringLiteral("yyyy-MM-dd"); }
inline QString dateTimePattern() { return QStringLiteral("yyyy-MM-dd:HH:mm"); }

inline QString dateToText(const QDate& date) {
  return date.toString(datePattern());
}

inline QString dateTimeToText(const QDateTime& dateTime) {
  return dateTime.toString(dateTimePattern());
}

// returns an invalid QDateTime when the text is not YYYY-MM-DD:HH:MM
inline QDateTime dateTimeFromText(const QString& text) {
  QDateTime dateTime = QDateTime::fromString(text, dateTimePattern());

  if (!dateTime.isValid() || dateTimeToText(dateTime) != text)
    return QDateTime();

  return dateTime;
}

// the current time without seconds, so it matches what is saved
inline QDateTime currentMinute() {
  QDateTime now = QDateTime::currentDateTime();
  now.setTime(QTime(now.time().hour(), now.time().minute()));
  return now;
}

}

#endif
