#include "telescopetable.h"

namespace astrodb {

TelescopeTable::TelescopeTable()
{
}

bool TelescopeTable::importTable(TelescopeTable* tbl)
{
  bool success = true;
  for (const auto& c : tbl->getAll())
  {
    if (!contains(c.getModel()))
    {
      success &= add(c);
    }
  }
  return success;
}

} // namespace astrodb
