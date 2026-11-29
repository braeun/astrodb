#ifndef ASTRODB_SQLITE3BODYFEATURETABLE_H
#define ASTRODB_SQLITE3BODYFEATURETABLE_H

#include <astrodb/bodyfeaturetable.h>
#include <astrodb/data/bodyfeature.h>
#include <sqlite3.h>

namespace astrodb {

class Sqlite3BodyFeatureTable: public BodyFeatureTable
{
public:
  Sqlite3BodyFeatureTable(sqlite3* db);
  ~Sqlite3BodyFeatureTable() = default;

  virtual bool contains(const std::string& name, const std::string& body) override;

  virtual std::vector<std::string> getNameList(const std::string& body) override;

  virtual std::vector<BodyFeature> getAll() override;

  virtual std::vector<BodyFeature> getAll(const std::string& body) override;

  virtual BodyFeature get(const std::string& name, const std::string& body) override;

  virtual bool add(BodyFeature c) override;

  virtual bool update(const BodyFeature& c) override;

  virtual bool remove(int64_t id) override;

private:
  void assertTable();

  sqlite3* db;
};

} // namespace astrodb

#endif // SQLITE3BODYFEATURETABLE_H
