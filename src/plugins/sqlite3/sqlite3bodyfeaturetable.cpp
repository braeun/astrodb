#include "sqlite3bodyfeaturetable.h"
#include <cstring>
#include <iostream>

namespace astrodb {

Sqlite3BodyFeatureTable::Sqlite3BodyFeatureTable(sqlite3* db):
  db(db)
{
  assertTable();
}

bool Sqlite3BodyFeatureTable::contains(const std::string& name, const std::string& body)
{
  std::string sqlQuery = "SELECT name FROM BodyFeatures WHERE name=? AND body=?;";
  sqlite3_stmt* s;
  int ret = sqlite3_prepare_v2(db,sqlQuery.c_str(),sqlQuery.length(),&s,nullptr);
  sqlite3_bind_text(s,1,name.c_str(),-1,SQLITE_STATIC);
  sqlite3_bind_text(s,2,body.c_str(),-1,SQLITE_STATIC);
  ret = sqlite3_step(s);
  sqlite3_finalize(s);
  return ret == SQLITE_ROW;
}

std::vector<std::string> Sqlite3BodyFeatureTable::getNameList(const std::string& body)
{
  std::string sqlQuery = "SELECT name FROM BodyFeatures WHERE body=?;";
  sqlite3_stmt* s;
  int ret = sqlite3_prepare_v2(db,sqlQuery.c_str(),sqlQuery.length(),&s,nullptr);
  sqlite3_bind_text(s,1,body.c_str(),-1,SQLITE_STATIC);
  std::vector<std::string> names;
  while ((ret = sqlite3_step(s)) == SQLITE_ROW)
  {
    names.push_back((const char*)sqlite3_column_text(s,0));
  }
  sqlite3_finalize(s);
  return names;
}

std::vector<BodyFeature> Sqlite3BodyFeatureTable::getAll()
{
  std::string sqlQuery = "SELECT id,name,body,type,l,b FROM BodyFeatures;";
  sqlite3_stmt* s;
  int ret = sqlite3_prepare_v2(db,sqlQuery.c_str(),sqlQuery.length(),&s,nullptr);
  std::vector<BodyFeature> list;
  while ((ret = sqlite3_step(s)) == SQLITE_ROW)
  {
    std::string name = (const char*)sqlite3_column_text(s,1);
    std::string body = (const char*)sqlite3_column_text(s,2);
    std::string type = (const char*)sqlite3_column_text(s,3);
    double l = sqlite3_column_double(s,4);
    double b = sqlite3_column_double(s,5);
    BodyFeature f(name,body,type,l,b,sqlite3_column_int(s,0));
    list.push_back(f);
  }
  sqlite3_finalize(s);
  return list;
}

std::vector<BodyFeature> Sqlite3BodyFeatureTable::getAll(const std::string& body)
{
  std::string sqlQuery = "SELECT id,name,body,type,l,b FROM BodyFeatures WHERE body=?;";
  sqlite3_stmt* s;
  int ret = sqlite3_prepare_v2(db,sqlQuery.c_str(),sqlQuery.length(),&s,nullptr);
  sqlite3_bind_text(s,1,body.c_str(),-1,SQLITE_STATIC);
  std::vector<BodyFeature> list;
  while ((ret = sqlite3_step(s)) == SQLITE_ROW)
  {
    std::string name = (const char*)sqlite3_column_text(s,1);
    std::string body = (const char*)sqlite3_column_text(s,2);
    std::string type = (const char*)sqlite3_column_text(s,3);
    double l = sqlite3_column_double(s,4);
    double b = sqlite3_column_double(s,5);
    BodyFeature f(name,body,type,l,b,sqlite3_column_int(s,0));
    list.push_back(f);
  }
  sqlite3_finalize(s);
  return list;
}

BodyFeature Sqlite3BodyFeatureTable::get(const std::string& name, const std::string& body)
{
  std::string sqlQuery = "SELECT id,name,body,type,l,b FROM BodyFeatures WHERE name=? AND body=?;";
  sqlite3_stmt* s;
  int ret = sqlite3_prepare_v2(db,sqlQuery.c_str(),sqlQuery.length(),&s,nullptr);
  sqlite3_bind_text(s,1,name.c_str(),-1,SQLITE_STATIC);
  sqlite3_bind_text(s,2,body.c_str(),-1,SQLITE_STATIC);
  BodyFeature f;
  if ((ret = sqlite3_step(s)) == SQLITE_ROW)
  {
    std::string name = (const char*)sqlite3_column_text(s,1);
    std::string body = (const char*)sqlite3_column_text(s,2);
    std::string type = (const char*)sqlite3_column_text(s,3);
    double l = sqlite3_column_double(s,4);
    double b = sqlite3_column_double(s,5);
    f = BodyFeature(name,body,type,l,b,sqlite3_column_int(s,0));
  }
  sqlite3_finalize(s);
  return f;
}

bool Sqlite3BodyFeatureTable::add(BodyFeature f)
{
  std::string sql = "INSERT INTO BodyFeatures (name,body,type,l,b) VALUES (?,?,?,?,?);";
  sqlite3_stmt* s;
  int ret = sqlite3_prepare_v2(db,sql.c_str(),sql.length(),&s,nullptr);
  if (ret != SQLITE_OK)
  {
    std::string err = sqlite3_errmsg(db);
    std::cout << "Sqlite3CameraTable::add - " << err << std::endl;
    sqlite3_finalize(s);
    return false;
  }
  if (f.getName().empty() || f.getBody().empty()) return false;
  sqlite3_bind_text(s,1,f.getName().c_str(),-1,SQLITE_STATIC);
  sqlite3_bind_text(s,2,f.getBody().c_str(),-1,SQLITE_STATIC);
  sqlite3_bind_text(s,3,f.getType().c_str(),-1,SQLITE_STATIC);
  sqlite3_bind_double(s,4,f.getL());
  sqlite3_bind_double(s,5,f.getB());
  ret = sqlite3_step(s);
  if (ret != SQLITE_DONE)
  {
    std::string err = sqlite3_errmsg(db);
    std::cout << "Sqlite3CameraTable::add - " << ret << " " << err << std::endl;
  }
  sqlite3_finalize(s);
  return ret == SQLITE_DONE;
}

bool Sqlite3BodyFeatureTable::update(const BodyFeature& f)
{
  if (f.getId() < 0)
  {
    return add(f);
  }
  std::string sql = "UPDATE BodyFeatures SET name=?,body=?,type=?,l=?,b=? WHERE id=?;";
  sqlite3_stmt* s;
  int ret = sqlite3_prepare_v2(db,sql.c_str(),sql.length(),&s,nullptr);
  if (ret != SQLITE_OK)
  {
    std::string err = sqlite3_errmsg(db);
    std::cout << "Sqlite3CameraTable::update - " << err << std::endl;
    sqlite3_finalize(s);
    return false;
  }
  sqlite3_bind_text(s,1,f.getName().c_str(),-1,SQLITE_STATIC);
  sqlite3_bind_text(s,2,f.getBody().c_str(),-1,SQLITE_STATIC);
  sqlite3_bind_text(s,3,f.getType().c_str(),-1,SQLITE_STATIC);
  sqlite3_bind_double(s,4,f.getL());
  sqlite3_bind_double(s,5,f.getB());
  sqlite3_bind_int64(s,6,f.getId());
  ret = sqlite3_step(s);
  if (ret != SQLITE_DONE)
  {
    std::string err = sqlite3_errmsg(db);
    std::cout << "Sqlite3CameraTable::update - " << ret << " " << err << std::endl;
  }
  sqlite3_finalize(s);
  return ret == SQLITE_DONE;
}

bool Sqlite3BodyFeatureTable::remove(int64_t id)
{
  std::string sqlQuery = "DELETE FROM BodyFeatures WHERE id=?;";
  sqlite3_stmt* s;
  int ret = sqlite3_prepare_v2(db,sqlQuery.c_str(),sqlQuery.length(),&s,nullptr);
  sqlite3_bind_int64(s,1,id);
  ret = sqlite3_step(s);
  sqlite3_finalize(s);
  return ret == SQLITE_DONE;
}




void Sqlite3BodyFeatureTable::assertTable()
{
  const char* sqlQuery = "SELECT name FROM sqlite_schema WHERE type='table' AND name='BodyFeatures';";
  const char* sqlCreate = "CREATE TABLE BodyFeatures("
                          "id INTEGER PRIMARY KEY, "
                          "name          TEXT    NOT NULL, "
                          "body          TEXT    NOT NULL, "
                          "type          TEXT    NOT NULL, "
                          "l          REAL, "
                          "b         REAL); ";
  sqlite3_stmt* s;
  int ret = sqlite3_prepare_v2(db,sqlQuery,std::strlen(sqlQuery),&s,nullptr);
  ret = sqlite3_step(s);
  sqlite3_finalize(s);
  if (ret == SQLITE_DONE)
  {
    char* messaggeError;
    ret = sqlite3_exec(db, sqlCreate, nullptr, 0, &messaggeError);
    if (ret != SQLITE_OK)
    {
      std::cerr << "Error create table " << messaggeError << std::endl;
      sqlite3_free(messaggeError);
    }
    // else
    //   std::cout << "Table created successfully" << std::endl;
  }
  else
  {
    // std::cout << "Table exists" << std::endl;
  }
}

} // namespace astrodb
