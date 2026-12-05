#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QSqlDatabase>
#include <QString>
#include <QVariant>

class DatabaseManager {
public:
  // the schema version of the pre-populated database this build understands
  static const int SchemaVersion = 4;

  // each manager owns one named qt sql connection
  explicit DatabaseManager(const QString& connectionName = QStringLiteral("dragonend"));

  // close the connection and release it from qt's connection list
  ~DatabaseManager();

  DatabaseManager(const DatabaseManager&) = delete;
  DatabaseManager& operator=(const DatabaseManager&) = delete;

  // open the pre-populated runtime database without resetting saved data
  bool open(const QString& databasePath);

  // access the open connection
  QSqlDatabase database() const;

  // describe the most recent failure
  QString lastError() const;

  // the database file beside the executable
  static QString defaultDatabasePath();

private:
  // read pragma user_version, or -1 on failure
  int readSchemaVersion();

  QString connectionName;
  QString errorMessage;
};

#endif
