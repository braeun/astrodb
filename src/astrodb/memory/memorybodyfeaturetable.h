#ifndef ASTRODB_MEMORYBODYFEATURETABLE_H
#define ASTRODB_MEMORYBODYFEATURETABLE_H

#include "../bodyfeaturetable.h"
#include <vector>

namespace astrodb {

class MemoryBodyFeatureTable: public BodyFeatureTable
{
public:
  MemoryBodyFeatureTable();
  ~MemoryBodyFeatureTable() = default;

  virtual bool contains(const std::string& name, const std::string& body) override;

  virtual std::vector<std::string> getNameList(const std::string& body) override;

  virtual std::vector<BodyFeature> getAll() override;

  virtual std::vector<BodyFeature> getAll(const std::string& body) override;

  virtual BodyFeature get(const std::string& name, const std::string& body) override;

  virtual bool add(BodyFeature c) override;

  virtual bool update(const BodyFeature& c) override;

  virtual bool remove(int64_t id) override;

private:
  size_t findIndex(int64_t id);

  int64_t id;
  std::vector<BodyFeature> data;

};

} // namespace astrodb

#endif // MEMORYBODYFEATURETABLE_H
