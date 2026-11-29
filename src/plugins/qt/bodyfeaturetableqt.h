#ifndef ASTRODB_BODYFEATURETABLEQT_H
#define ASTRODB_BODYFEATURETABLEQT_H

#include <astrodb/bodyfeaturetable.h>
#include <astrodb/data/bodyfeature.h>
#include <QString>

class QSqlQuery;

namespace astrodb {

class BodyFeatureTableQt: public BodyFeatureTable
{
public:
  BodyFeatureTableQt(const QString& con);
  ~BodyFeatureTableQt() = default;

  virtual bool contains(const std::string& name, const std::string& body) override;

  virtual std::vector<std::string> getNameList(const std::string& body) override;

  virtual std::vector<BodyFeature> getAll() override;

  virtual std::vector<BodyFeature> getAll(const std::string& body) override;

  virtual BodyFeature get(const std::string& name, const std::string& body) override;

  virtual bool add(BodyFeature c) override;

  virtual bool update(const BodyFeature& c) override;

  virtual bool remove(int64_t id) override;

private:
  QString con;
  QString lastError;
};

} // namespace astrodb

#endif // BODYFEATURETABLEQT_H
