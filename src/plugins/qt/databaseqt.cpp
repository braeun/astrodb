#include "databaseqt.h"
#include <astrodb/utils.h>
#include <QDateTime>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QFileInfo>

namespace astrodb {

DatabaseQt::DatabaseQt(const std::string& driver, const std::string& dbname, const std::string& user, const std::string& passwd)
{
  std::string name = dbname;
  con = QDateTime::currentDateTimeUtc().toString(Qt::DateFormat::ISODateWithMs);
  if (QString::fromStdString(driver).toUpper() == "QSQLITE")
  {
    if (name.empty())
    {
      name = utils::getUserDataPath() + "/astrodb.sqlite";
    }
    setupSQLite(name,user,passwd);
  }
  if (name.empty())
  {
    name = "astrodb";
  }
  auto db = QSqlDatabase::addDatabase(QString::fromStdString(driver),con);
  db.setDatabaseName(QString::fromStdString(name));
  db.setUserName(QString::fromStdString(user));
  db.setPassword(QString::fromStdString(passwd));
  bodyFeatureTable = std::make_unique<BodyFeatureTableQt>(con);
  cameraTable = std::make_unique<CameraTableQt>(con);
  infoSnippetTable = std::make_unique<InfoSnippetTableQt>(con);
  objectTable = std::make_unique<ObjectTableQt>(con);
  observerTable = std::make_unique<ObserverTableQt>(con);
  telescopeTable = std::make_unique<TelescopeTableQt>(con);
}

std::string DatabaseQt::getBackend() const
{
  QSqlDatabase db = QSqlDatabase::database(con);
  return db.driverName().toStdString();
}

std::string DatabaseQt::getName() const
{
  QSqlDatabase db = QSqlDatabase::database(con);
  return db.databaseName().toStdString();
}

void DatabaseQt::commit()
{
}

BodyFeatureTable* DatabaseQt::getBodyFeatureTable()
{
  return bodyFeatureTable.get();
}

CameraTable* DatabaseQt::getCameraTable()
{
  return cameraTable.get();
}

InfoSnippetTable* DatabaseQt::getInfoSnippetTable()
{
  return infoSnippetTable.get();
}

ObjectTable* DatabaseQt::getObjectTable()
{
  return objectTable.get();
}

ObserverTable* DatabaseQt::getObserverTable()
{
  return observerTable.get();
}

TelescopeTable* DatabaseQt::getTelescopeTable()
{
  return telescopeTable.get();
}

static const char* cmds[]{
  "CREATE TABLE BodyFeatures(id INTEGER PRIMARY KEY, name TEXT NOT NULL, body TEXT NOT NULL, type TEXT NOT NULL, l REAL, b REAL);",
  "CREATE TABLE Cameras (id INTEGER PRIMARY KEY,model VARCHAR(128) UNIQUE NOT NULL,width INTEGER,height INTEGER,pixelwidth REAL,pixelheight REAL,sensorwidth REAL,sensorheight REAL,bpp INTEGER);",
  "CREATE TABLE Objects (id INTEGER PRIMARY KEY,name VARCHAR(128) UNIQUE NOT NULL);",
  "CREATE TABLE Observers (id INTEGER PRIMARY KEY,name VARCHAR(128) UNIQUE NOT NULL);",
  "CREATE TABLE Telescopes (id INTEGER PRIMARY KEY,model VARCHAR(128) UNIQUE NOT NULL,focallength REAL,aperture REAL);",
  "CREATE TABLE InfoSnippets (id INTEGER PRIMARY KEY,key VARCHAR(128) NOT NULL,context VARCHAR(128) NOT NULL,note TEXT);"
};

void DatabaseQt::setupSQLite(const std::string& dbname, const std::string& user, const std::string& passwd)
{
  if (!QFileInfo::exists(QString::fromStdString(dbname)))
  {
    QString connectionName;
    {
      auto db = QSqlDatabase::addDatabase("QSQLITE");
      connectionName = db.connectionName();
      db.setDatabaseName(QString::fromStdString(dbname));
      db.setUserName(QString::fromStdString(user));
      db.setPassword(QString::fromStdString(passwd));
      if (!db.open())
      {
        throw std::runtime_error("Failed to open SQLITE database");
      }
      for (int i=0;i<6;++i)
      {
        QSqlQuery q(db);
        q.prepare(cmds[i]);
        bool ret = q.exec();
        if (!ret) throw std::runtime_error(q.lastError().text().toStdString());
      }
      db.close();
    }
    QSqlDatabase::removeDatabase(connectionName);
  }
}



} // namespace astrodb
