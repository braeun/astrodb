#include "cameratable.h"

namespace astrodb {

CameraTable::CameraTable()
{
}

bool CameraTable::importTable(CameraTable* tbl)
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
