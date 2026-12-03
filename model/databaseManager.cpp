#include "databaseManager.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSqlError>
#include <QSqlQuery>

DatabaseManager::DatabaseManager(const QString& connectionName)
  : connectionName(connectionName) {
}

DatabaseManager::~DatabaseManager() {
  // the connection must be closed and out of scope before it is removed
  {
    QSqlDatabase db = QSqlDatabase::database(connectionName, false);

    if (db.isValid()) {
      db.close();
    }
  }

  if (QSqlDatabase::contains(connectionName)) {
    QSqlDatabase::removeDatabase(connectionName);
  }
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

  // the default data is restored only when the database file is missing
  if (!fileInfo.exists() && !restoreDefaultDatabase(fileInfo.absoluteFilePath())) {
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

  if (version < 0) {
    return false;
  }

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

QString DatabaseManager::getConnectionName() const { return connectionName; }

QString DatabaseManager::lastError() const { return errorMessage; }

QString DatabaseManager::defaultDatabasePath() {
#ifdef DRAGONEND_DATABASE_PATH
  // set by the project file to <project folder>/database/dragonend.db
  return QStringLiteral(DRAGONEND_DATABASE_PATH);
#else
  return QDir(QCoreApplication::applicationDirPath()).filePath(QStringLiteral("dragonend.db"));
#endif
}

QString DatabaseManager::defaultDataResource() {
  return QStringLiteral(":/database/dragonend_default.db");
}

bool DatabaseManager::restoreDefaultDatabase(const QString& databasePath) {
  QFileInfo fileInfo(databasePath);

  if (!QDir().mkpath(fileInfo.absolutePath())) {
    errorMessage = QStringLiteral("Could not create the folder %1.").arg(fileInfo.absolutePath());
    return false;
  }

  if (!QFile::copy(defaultDataResource(), databasePath)) {
    errorMessage = QStringLiteral("Could not create %1 from the default database.").arg(databasePath);
    return false;
  }

  // files copied out of qt resources are read-only
  QFile::setPermissions(databasePath, QFile::ReadOwner | QFile::WriteOwner |
                                      QFile::ReadGroup | QFile::ReadOther);
  return true;
}

int DatabaseManager::readSchemaVersion() {
  QSqlQuery query(database());

  if (!query.exec(QStringLiteral("PRAGMA user_version")) || !query.next()) {
    errorMessage = QStringLiteral("Could not read the schema version: %1").arg(query.lastError().text());
    return -1;
  }

  return query.value(0).toInt();
}
