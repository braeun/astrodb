#include "jsondbplugin.h"
#include "jsondatabase.h"
#include <sstream>

namespace astrodb {

JsonDBPlugin::JsonDBPlugin()
{
}

JsonDBPlugin::~JsonDBPlugin()
{
}

std::string JsonDBPlugin::getName() const
{
  return "Internal Json DB Plugin";
}

std::string JsonDBPlugin::getVersion() const
{
  std::ostringstream s;
  s << VERSION_MAJOR << "." << VERSION_MINOR << "." << VERSION_PATCH;
  return s.str();
}

std::vector<std::string> JsonDBPlugin::getDrivers() const
{
  std::vector<std::string> list;
  list.push_back("JSON");
  return list;
}

Database* JsonDBPlugin::connect(const std::string& driver, const std::string& db, const std::string& user, const std::string& passwd, const std::string& con)
{
  disconnect(con);
  auto p = std::make_unique<JsonDatabase>(db);
  databases[con] = std::move(p);
  return databases[con].get();
}

} // namespace astrodb
