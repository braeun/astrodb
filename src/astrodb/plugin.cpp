#include "plugin.h"

namespace astrodb {

Plugin::Plugin()
{
}

Plugin::~Plugin()
{
  databases.clear();
}

std::string Plugin::getName() const
{
  return "undefined";
}

std::string Plugin::getVersion() const
{
  return "undefined";
}

std::vector<std::string> Plugin::getDrivers() const
{
  return {};
}

Database* Plugin::connect(const std::string& driver, const std::string& db, const std::string& user, const std::string& passwd, const std::string& con)
{
  return nullptr;
}

Database* Plugin::get(const std::string& con)
{
  if (databases.find(con) != databases.end())
  {
    return databases.at(con).get();
  }
  return nullptr;
}

void Plugin::disconnect(const std::string& con)
{
  auto it = databases.find(con);
  if (it != databases.end())
  {
    databases.erase(it);
  }
}

void Plugin::disconnectAll()
{
  databases.clear();
}


} // namespace astrodb
