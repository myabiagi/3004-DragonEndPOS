#include "databaseManager.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSqlError>
#include <QSqlQuery>
#include <QStandardPaths>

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

  // create the folder that will hold the database file
  QFileInfo fileInfo(databasePath);

  if (!QDir().mkpath(fileInfo.absolutePath())) {
    errorMessage = QStringLiteral("Could not create the folder %1.").arg(fileInfo.absolutePath());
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
  if (!execute(QStringLiteral("PRAGMA foreign_keys = ON"))) {
    return false;
  }

  QSqlQuery check(db);

  if (!check.exec(QStringLiteral("PRAGMA foreign_keys")) || !check.next() ||
      check.value(0).toInt() != 1) {
    errorMessage = QStringLiteral("This SQLite build does not enforce foreign keys.");
    return false;
  }

  return true;
}

bool DatabaseManager::initialize() {
  errorMessage.clear();

  QSqlDatabase db = database();

  if (!db.isOpen()) {
    errorMessage = QStringLiteral("The database is not open.");
    return false;
  }

  int version = readSchemaVersion();

  if (version < 0) {
    return false;
  }

  // nothing to do for a database this build already created
  if (version == SchemaVersion) {
    return true;
  }

  if (version > SchemaVersion) {
    errorMessage = QStringLiteral("The database uses schema version %1, but this build supports up to %2.")
                     .arg(version)
                     .arg(SchemaVersion);
    return false;
  }

  // version 0 with tables present means the file was not made by this app
  int tableCount = countUserTables();

  if (tableCount < 0) {
    return false;
  }

  if (tableCount > 0) {
    errorMessage = QStringLiteral("The database file has tables but no schema version; it was not created by DragonEndPOS.");
    return false;
  }

  // create the schema and default data together so a failure leaves an empty file
  if (!db.transaction()) {
    errorMessage = QStringLiteral("Could not start a transaction: %1").arg(db.lastError().text());
    return false;
  }

  bool created = executeScript(QStringLiteral(":/database/schema.sql")) &&
                 executeScript(QStringLiteral(":/database/seed.sql")) &&
                 execute(QStringLiteral("PRAGMA user_version = %1").arg(SchemaVersion));

  if (!created) {
    db.rollback();
    return false;
  }

  if (!db.commit()) {
    errorMessage = QStringLiteral("Could not save the new database: %1").arg(db.lastError().text());
    db.rollback();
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
  QString folder = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);

  return QDir(folder).filePath(QStringLiteral("dragonend.db"));
}

QStringList DatabaseManager::splitStatements(const QString& script) {
  QStringList statements;
  QString current;
  QChar quote;
  bool inComment = false;

  for (int i = 0; i < script.size(); ++i) {
    const QChar c = script.at(i);

    // skip -- comments up to the end of the line
    if (inComment) {
      if (c == QLatin1Char('\n')) {
        inComment = false;
        current += c;
      }

      continue;
    }

    // inside quotes, only the matching quote ends the text; a doubled quote
    // such as 'Sorcerer''s' closes and reopens, which keeps the state correct
    if (!quote.isNull()) {
      current += c;

      if (c == quote) {
        quote = QChar();
      }

      continue;
    }

    if (c == QLatin1Char('-') && i + 1 < script.size() && script.at(i + 1) == QLatin1Char('-')) {
      inComment = true;
      continue;
    }

    if (c == QLatin1Char('\'') || c == QLatin1Char('"')) {
      quote = c;
      current += c;
      continue;
    }

    if (c == QLatin1Char(';')) {
      QString statement = current.trimmed();

      if (!statement.isEmpty()) {
        statements.append(statement);
      }

      current.clear();
      continue;
    }

    current += c;
  }

  QString statement = current.trimmed();

  if (!statement.isEmpty()) {
    statements.append(statement);
  }

  return statements;
}

bool DatabaseManager::executeScript(const QString& resourcePath) {
  QFile file(resourcePath);

  if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
    errorMessage = QStringLiteral("Could not read %1.").arg(resourcePath);
    return false;
  }

  const QStringList statements = splitStatements(QString::fromUtf8(file.readAll()));

  for (const QString& statement : statements) {
    if (!execute(statement)) {
      errorMessage = QStringLiteral("%1: %2").arg(resourcePath, errorMessage);
      return false;
    }
  }

  return true;
}

bool DatabaseManager::execute(const QString& statement) {
  QSqlQuery query(database());

  if (!query.exec(statement)) {
    errorMessage = QStringLiteral("%1 (in: %2)")
                     .arg(query.lastError().text(), statement.left(80).simplified());
    return false;
  }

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

int DatabaseManager::countUserTables() {
  QSqlQuery query(database());

  if (!query.exec(QStringLiteral("SELECT COUNT(*) FROM sqlite_master "
                                 "WHERE type IN ('table', 'view') AND name NOT LIKE 'sqlite_%'")) ||
      !query.next()) {
    errorMessage = QStringLiteral("Could not inspect the database: %1").arg(query.lastError().text());
    return -1;
  }

  return query.value(0).toInt();
}
