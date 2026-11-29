#include "bodyfeaturetableqt.h"
#include <QDebug>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>


namespace astrodb {

BodyFeatureTableQt::BodyFeatureTableQt(const QString& con):
  con(con)
{
}

bool BodyFeatureTableQt::contains(const std::string& name, const std::string& body)
{
  QSqlDatabase db = QSqlDatabase::database(con);
  if (!(db.isValid() && db.isOpen())) return false;
  QSqlQuery q(db);
  q.prepare("SELECT name FROM BodyFeatures WHERE name=? AND body=?");
  q.bindValue(0,QString::fromStdString(name));
  q.bindValue(1,QString::fromStdString(body));
  bool ret = q.exec();
  lastError = q.lastError().text();
  if (!ret)
  {
    qWarning() << q.lastError();
    qWarning() << q.executedQuery();
    return false;
  }
  return q.next();
}

std::vector<std::string> BodyFeatureTableQt::getNameList(const std::string& body)
{
  std::vector<std::string> names;
  QSqlDatabase db = QSqlDatabase::database(con);
  if (!(db.isValid() && db.isOpen())) return names;
  QSqlQuery q(db);
  q.prepare("SELECT name FROM BodyFeatures WHERE body=?");
  q.bindValue(0,QString::fromStdString(body));
  bool ret = q.exec();
  lastError = q.lastError().text();
  if (!ret)
  {
    qWarning() << q.lastError();
    qWarning() << q.executedQuery();
  }
  else
  {
    while (q.next())
    {
      names.push_back(q.value(0).toString().toStdString());
    }
  }
  return names;
}

std::vector<BodyFeature> BodyFeatureTableQt::getAll()
{
  std::vector<BodyFeature> list;
  QSqlDatabase db = QSqlDatabase::database(con);
  if (!(db.isValid() && db.isOpen())) return list;
  QSqlQuery q(db);
  q.prepare("SELECT id,name,body,type,l,b FROM BodyFeatures;");
  bool ret = q.exec();
  lastError = q.lastError().text();
  if (!ret)
  {
    qWarning() << q.lastError();
    qWarning() << q.executedQuery();
  }
  else
  {
    while (q.next())
    {
      std::string name = q.value(1).toString().toStdString();
      std::string body = q.value(2).toString().toStdString();
      std::string type = q.value(3).toString().toStdString();
      double l = q.value(4).toDouble();
      double b = q.value(5).toDouble();
      int64_t id = q.value(0).toLongLong();
      BodyFeature f(name,body,type,l,b,id);
      list.push_back(f);
    }
  }
  return list;
}

std::vector<BodyFeature> BodyFeatureTableQt::getAll(const std::string& body)
{
  std::vector<BodyFeature> list;
  QSqlDatabase db = QSqlDatabase::database(con);
  if (!(db.isValid() && db.isOpen())) return list;
  QSqlQuery q(db);
  q.prepare("SELECT id,name,body,type,l,b FROM BodyFeatures WHERE body=?;");
  q.bindValue(0,QString::fromStdString(body));
  bool ret = q.exec();
  lastError = q.lastError().text();
  if (!ret)
  {
    qWarning() << q.lastError();
    qWarning() << q.executedQuery();
  }
  else
  {
    while (q.next())
    {
      std::string name = q.value(1).toString().toStdString();
      std::string body = q.value(2).toString().toStdString();
      std::string type = q.value(3).toString().toStdString();
      double l = q.value(4).toDouble();
      double b = q.value(5).toDouble();
      int64_t id = q.value(0).toLongLong();
      BodyFeature f(name,body,type,l,b,id);
      list.push_back(f);
    }
  }
  return list;
}

BodyFeature BodyFeatureTableQt::get(const std::string& name, const std::string& body)
{
  QSqlDatabase db = QSqlDatabase::database(con);
  if (!(db.isValid() && db.isOpen())) return BodyFeature();
  QSqlQuery q(db);
  q.prepare("SELECT id,name,body,type,l,b FROM BodyFeatures WHERE name=? AND body=?;");
  q.bindValue(0,QString::fromStdString(name));
  q.bindValue(1,QString::fromStdString(body));
  bool ret = q.exec();
  lastError = q.lastError().text();
  if (!ret)
  {
    qWarning() << q.lastError();
    qWarning() << q.executedQuery();
  }
  else
  {
    if (q.next())
    {
      std::string name = q.value(1).toString().toStdString();
      std::string body = q.value(2).toString().toStdString();
      std::string type = q.value(3).toString().toStdString();
      double l = q.value(4).toDouble();
      double b = q.value(5).toDouble();
      int64_t id = q.value(0).toLongLong();
      return BodyFeature(name,body,type,l,b,id);
    }
  }
  return BodyFeature();
}

bool BodyFeatureTableQt::add(BodyFeature f)
{
  QSqlDatabase db = QSqlDatabase::database(con);
  if (!(db.isValid() && db.isOpen())) return false;
  if (f.getName().empty() || f.getBody().empty())
  {
    return false;
  }
  QSqlQuery q(db);
  q.prepare("INSERT INTO BodyFeatures (name,body,type,l,b) VALUES (?,?,?,?,?)");
  q.bindValue(0,QString::fromStdString(f.getName()));
  q.bindValue(1,QString::fromStdString(f.getBody()));
  q.bindValue(2,QString::fromStdString(f.getType()));
  q.bindValue(3,f.getL());
  q.bindValue(4,f.getB());
  bool ret = q.exec();
  lastError = q.lastError().text();
  if (!ret)
  {
    qWarning() << q.lastError();
    qWarning() << q.executedQuery();
  }
  return ret;
}

bool BodyFeatureTableQt::update(const BodyFeature& f)
{
  if (f.getId() < 0) return add(f);
  QSqlDatabase db = QSqlDatabase::database(con);
  if (!(db.isValid() && db.isOpen())) return false;
  QSqlQuery q(db);
  q.prepare("UPDATE BodyFeatures SET name=?,body=?,type=?,l=?,b=? WHERE id=?");
  q.bindValue(0,QString::fromStdString(f.getName()));
  q.bindValue(1,QString::fromStdString(f.getBody()));
  q.bindValue(2,QString::fromStdString(f.getType()));
  q.bindValue(3,f.getL());
  q.bindValue(4,f.getB());
  q.bindValue(5,(qlonglong)f.getId());
  bool ret = q.exec();
  lastError = q.lastError().text();
  if (!ret)
  {
    qWarning() << q.lastError();
    qWarning() << q.executedQuery();
  }
  return ret;
}

bool BodyFeatureTableQt::remove(int64_t id)
{
  QSqlDatabase db = QSqlDatabase::database(con);
  if (!(db.isValid() && db.isOpen())) return false;
  QSqlQuery q(db);
  q.prepare("DELETE FROM BodyFeatures where id=?");
  q.bindValue(0,(qlonglong)id);
  bool ret = q.exec();
  lastError = q.lastError().text();
  if (!ret)
  {
    qWarning() << q.lastError();
    qWarning() << q.executedQuery();
  }
  return ret;
}


} // namespace astrodb
