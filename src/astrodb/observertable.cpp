#include "observertable.h"

namespace astrodb {

ObserverTable::ObserverTable()
{
}

bool ObserverTable::importTable(ObserverTable* tbl)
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
