#include "bodyfeaturetable.h"
#include <cmath>

namespace astrodb {

BodyFeatureTable::BodyFeatureTable()
{
}

std::vector<BodyFeature> BodyFeatureTable::getInArea(const std::string& body, double l0, double b0, double d)
{
  std::vector<BodyFeature> list;
  double sb0 = std::sin(b0);
  double cb0 = std::cos(b0);
  double cd = std::cos(d);
  for (const auto& f : getAll(body))
  {
    /* calculate cos(distance) - if value > cos(d) then distance < d */
    double v = sb0 * std::sin(f.getB()) + cb0 * std::cos(f.getB()) * cos(f.getL()-l0);
    if (v > cd)
    {
      list.push_back(f);
    }
  }
  return list;
}

BodyFeature BodyFeatureTable::getClosest(const std::string& body, double l0, double b0)
{
  BodyFeature feature;
  double sb0 = std::sin(b0);
  double cb0 = std::cos(b0);
  double cd = -1.0;
  for (const auto& f : getAll(body))
  {
    /* calculate cos(distance) - if value > cos(d) then distance < d */
    double v = sb0 * std::sin(f.getB()) + cb0 * std::cos(f.getB()) * cos(f.getL()-l0);
    if (v > cd)
    {
      cd = v;
      feature = f;
    }
  }
  return feature;

}


bool BodyFeatureTable::importTable(BodyFeatureTable* tbl)
{
  bool success = true;
  for (const auto& f : tbl->getAll())
  {
    if (!contains(f.getName(),f.getBody()))
    {
      success &= add(f);
    }
  }
  return success;
}

} // namespace astrodb
