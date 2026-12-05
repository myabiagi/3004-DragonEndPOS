#include "databaseManager.h"

#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QSqlError>
#include <QSqlQuery>

DatabaseManager::DatabaseManager(const QString& connectionName)
  : connectionName(connectionName) {
}

DatabaseManager::~DatabaseManager() {
  if (!QSqlDatabase::contains(connectionName))
    return;

  // the connection must be closed and out of scope before it is removed
  {
    QSqlDatabase db = QSqlDatabase::database(connectionName, false);

    if (db.isValid())
      db.close();
  }

  QSqlDatabase::removeDatabase(connectionName);
}

bool DatabaseManager::open(const QString& databasePath) {
  errorMessage.clear();

  if (!QSqlDatabase::isDriverAvailable(QStringLiteral("QSQLITE"))) {
    errorMessage = QStringLiteral("The Qt SQLite driver (QSQLITE) is not available.");
    return false;
  }

  if (QSqlDatabase::contains(connectionName)) {
    errorMessage = QStringLiteral("The database connection is already open.");
    return false;
  }

  QFileInfo fileInfo(databasePath);

  // option a copies the source database during the build, not at runtime
  if (!fileInfo.isFile() || !fileInfo.isReadable() || !fileInfo.isWritable()) {
    errorMessage = QStringLiteral("The runtime database %1 is missing or not writable. Rebuild the project.")
                     .arg(fileInfo.absoluteFilePath());
    return false;
  }

  QSqlDatabase db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), connectionName);
  db.setDatabaseName(fileInfo.absoluteFilePath());

  if (!db.open()) {
    errorMessage = QStringLiteral("Could not open %1: %2")
                     .arg(fileInfo.absoluteFilePath(), db.lastError().text());
    return false;
  }

  // sqlite ignores foreign keys unless every connection turns them on
  QSqlQuery query(db);

  if (!query.exec(QStringLiteral("PRAGMA foreign_keys = ON")) ||
      !query.exec(QStringLiteral("PRAGMA foreign_keys")) || !query.next() ||
      query.value(0).toInt() != 1) {
    errorMessage = QStringLiteral("Could not turn on foreign key checks for %1.")
                     .arg(fileInfo.absoluteFilePath());
    return false;
  }

  int version = readSchemaVersion();

  if (version < 0)
    return false;

  if (version != SchemaVersion) {
    errorMessage = QStringLiteral("%1 is not a DragonEndPOS database for this version "
                                  "(schema version %2, expected %3).")
                     .arg(fileInfo.absoluteFilePath())
                     .arg(version)
                     .arg(SchemaVersion);
    return false;
  }

  return true;
}

QSqlDatabase DatabaseManager::database() const {
  return QSqlDatabase::database(connectionName, false);
}

QString DatabaseManager::lastError() const { return errorMessage; }

QString DatabaseManager::defaultDatabasePath() {
  return QDir(QCoreApplication::applicationDirPath()).filePath(QStringLiteral("dragonEndPOS.sqlite3"));
}

int DatabaseManager::readSchemaVersion() {
  QSqlQuery query(database());

  if (!query.exec(QStringLiteral("PRAGMA user_version")) || !query.next()) {
    errorMessage = QStringLiteral("Could not read the schema version: %1").arg(query.lastError().text());
    return -1;
  }

  return query.value(0).toInt();
}
