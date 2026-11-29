#ifndef ASTRODB_BODYFEATURETABLE_H
#define ASTRODB_BODYFEATURETABLE_H

#include "data/bodyfeature.h"
#include <string>
#include <vector>

namespace astrodb {

class BodyFeatureTable
{
public:
  BodyFeatureTable();
  virtual ~BodyFeatureTable() = default;

  virtual bool contains(const std::string& name, const std::string& body) = 0;

  virtual std::vector<std::string> getNameList(const std::string& body) = 0;

  virtual std::vector<BodyFeature> getAll() = 0;

  virtual std::vector<BodyFeature> getAll(const std::string& body) = 0;

  virtual std::vector<BodyFeature> getInArea(const std::string& body, double l0, double b0, double d);

  virtual BodyFeature get(const std::string& name, const std::string& body) = 0;

  virtual BodyFeature getClosest(const std::string& body, double l0, double b0);

  virtual bool add(BodyFeature c) = 0;

  virtual bool update(const BodyFeature& c) = 0;

  virtual bool remove(int64_t id) = 0;

  virtual bool importTable(BodyFeatureTable* tbl);

};

} // namespace astrodb

#endif // BODYFEATURETABLE_H
