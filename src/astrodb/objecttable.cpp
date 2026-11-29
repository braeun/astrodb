#include "objecttable.h"

namespace astrodb {

ObjectTable::ObjectTable()
{
}

bool ObjectTable::importTable(ObjectTable* tbl)
{
  bool success = true;
  for (const auto& c : tbl->getAll())
  {
    if (!contains(c.getName()))
    {
      success &= add(c);
    }
  }
  return success;
}

} // namespace astrodb
