#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QSqlDatabase>
#include <QString>

class DatabaseManager {
public:
  // the schema version of the pre-populated database this build understands
  static const int SchemaVersion = 3;

  // each manager owns one named qt sql connection
  explicit DatabaseManager(const QString& connectionName = QStringLiteral("dragonend"));

  // close the connection and release it from qt's connection list
  ~DatabaseManager();

  DatabaseManager(const DatabaseManager&) = delete;
  DatabaseManager& operator=(const DatabaseManager&) = delete;

  // open the database file, first restoring the default database if the
  // file does not exist. an existing file is never reset
  bool open(const QString& databasePath);

  // access the open connection and its qt connection name
  QSqlDatabase database() const;
  QString getConnectionName() const;

  // describe the most recent failure
  QString lastError() const;

  // the database file in the project's database folder
  static QString defaultDatabasePath();

  // the clean default database built into the program
  static QString defaultDataResource();

private:
  // copy the built-in default database to the given path
  bool restoreDefaultDatabase(const QString& databasePath);

  // read pragma user_version, or -1 on failure
  int readSchemaVersion();

  QString connectionName;
  QString errorMessage;
};

#endif
