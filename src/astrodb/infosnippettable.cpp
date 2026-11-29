#include "infosnippettable.h"

namespace astrodb {

InfoSnippetTable::InfoSnippetTable()
{
}

bool InfoSnippetTable::importTable(InfoSnippetTable* tbl)
{
  bool success = true;
  for (const auto& s : tbl->getSnippets("",""))
  {
    // if (contains(s.getId()))
    // {
    //   if (doupdate)
    //   {
    //     success &= update(s);
    //   }
    // }
    // else
    {
      success &= add(s);
    }
  }
  return success;
}

} // namespace astrodb
