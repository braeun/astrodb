#include "memorybodyfeaturetable.h"
#include <chrono>

namespace astrodb {

MemoryBodyFeatureTable::MemoryBodyFeatureTable():
  id(0)
{
}

bool MemoryBodyFeatureTable::contains(const std::string& name, const std::string& body)
{
  for (const auto& f : data)
  {
    if (f.getName() == name && f.getBody() == body) return true;
  }
  return false;
}

std::vector<std::string> MemoryBodyFeatureTable::getNameList(const std::string& body)
{
  std::vector<std::string> names;
  for (const auto& f : data)
  {
    if (f.getBody() == body)
    {
      names.push_back(f.getName());
    }
  }
  return names;
}

std::vector<BodyFeature> MemoryBodyFeatureTable::getAll()
{
  return data;
}

std::vector<BodyFeature> MemoryBodyFeatureTable::getAll(const std::string& body)
{
  std::vector<BodyFeature> list;
  for (const auto& f : data)
  {
    if (f.getBody() == body)
    {
      list.push_back(f);
    }
  }
  return list;
}

BodyFeature MemoryBodyFeatureTable::get(const std::string& name, const std::string& body)
{
  for (const auto& f : data)
  {
    if (f.getName() == name && f.getBody() == body) return f;
  }
  return BodyFeature();
}

bool MemoryBodyFeatureTable::add(BodyFeature c)
{
  if (contains(c.getName(),c.getBody())) return false;
  ++id;
  c.setId(id);
  if (c.getName().empty())
  {
    auto duration = std::chrono::system_clock::now().time_since_epoch();
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(duration).count();
    c.setName("Object "+std::to_string(ms));
  }
  data.push_back(c);
  return true;
}

bool MemoryBodyFeatureTable::update(const BodyFeature& c)
{
  for (auto& f : data)
  {
    if (f.getId() == c.getId())
    {
      f.update(c);
      return true;
    }
  }
  return false;
}

bool MemoryBodyFeatureTable::remove(int64_t id)
{
  int index = findIndex(id);
  if (index >= 0)
  {
    data.erase(data.begin()+index);
    return true;
  }
  return false;
}

size_t MemoryBodyFeatureTable::findIndex(int64_t id)
{
  ssize_t index = 0;
  for (const auto& s : data)
  {
    if (s.getId() == id) return index;
    ++index;
  }
  return -1;
}

} // namespace astrodb
