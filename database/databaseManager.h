#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QSqlDatabase>
#include <QString>
#include <QStringList>

class DatabaseManager {
public:
  // the schema version this build creates and understands
  static const int SchemaVersion = 1;

  // each manager owns one named qt sql connection
  explicit DatabaseManager(const QString& connectionName = QStringLiteral("dragonend"));

  // close the connection and release it from qt's connection list
  ~DatabaseManager();

  DatabaseManager(const DatabaseManager&) = delete;
  DatabaseManager& operator=(const DatabaseManager&) = delete;

  // open (or create) the sqlite file and turn on foreign key enforcement
  bool open(const QString& databasePath);

  // create the schema and default data in a new database; an existing
  // database at the current version is left unchanged
  bool initialize();

  // access the open connection and its qt connection name
  QSqlDatabase database() const;
  QString getConnectionName() const;

  // describe the most recent failure
  QString lastError() const;

  // the database file inside the application's data folder
  static QString defaultDatabasePath();

  // split a sql script into statements, ignoring -- comments and
  // semicolons inside quoted text
  static QStringList splitStatements(const QString& script);

private:
  // run every statement in a bundled sql resource file
  bool executeScript(const QString& resourcePath);

  // run one statement and record any error
  bool execute(const QString& statement);

  // read pragma user_version, or -1 on failure
  int readSchemaVersion();

  // count the tables that already exist, or -1 on failure
  int countUserTables();

  QString connectionName;
  QString errorMessage;
};

#endif
