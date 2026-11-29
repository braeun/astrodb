#ifndef ASTRODB_SQLITE3DATABASE_H
#define ASTRODB_SQLITE3DATABASE_H

#include <astrodb/database.h>
#include <sqlite3.h>
#include <memory>
#include <string>

namespace astrodb {

class CameraTable;
class Sqlite3BodyFeatureTable;
class Sqlite3CameraTable;
class Sqlite3InfoSnippetTable;
class Sqlite3ObjectTable;
class Sqlite3ObserverTable;
class Sqlite3TelescopeTable;
class ObjectTable;
class ObserverTable;
class TelescopeTable;

class Sqlite3Database: public Database
{
public:
  Sqlite3Database(const std::string& filename);
  ~Sqlite3Database();

  virtual std::string getBackend() const override;

  virtual std::string getName() const override;

  virtual void commit() override;

  virtual BodyFeatureTable* getBodyFeatureTable() override;

  virtual CameraTable* getCameraTable() override;

  virtual ObjectTable* getObjectTable() override;

  virtual ObserverTable* getObserverTable() override;

  virtual TelescopeTable* getTelescopeTable() override;

  virtual InfoSnippetTable* getInfoSnippetTable() override;

private:
  // void setupSQLite(const std::string& filename);

  std::string filename;
  sqlite3* db;
  std::unique_ptr<Sqlite3BodyFeatureTable> bodyFeatureTable;
  std::unique_ptr<Sqlite3CameraTable> cameraTable;
  std::unique_ptr<Sqlite3ObjectTable> objectTable;
  std::unique_ptr<Sqlite3ObserverTable> observerTable;
  std::unique_ptr<Sqlite3TelescopeTable> telescopeTable;
  std::unique_ptr<Sqlite3InfoSnippetTable> infoSnippetTable;
};

} // namespace astrodb

#endif // SQLITE3DATABASE_H
