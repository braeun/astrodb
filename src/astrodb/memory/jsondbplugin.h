#ifndef ASTRODB_JSONDBPLUGIN_H
#define ASTRODB_JSONDBPLUGIN_H

#include <astrodb/plugin.h>

namespace astrodb {

class JsonDBPlugin: public Plugin
{
public:
  JsonDBPlugin();
  ~JsonDBPlugin();

  virtual std::string getName() const override;

  virtual std::string getVersion() const override;

  virtual std::vector<std::string> getDrivers() const override;

  virtual Database* connect(const std::string& driver, const std::string& db, const std::string& user, const std::string& passwd, const std::string& con) override;

};

} // namespace astrodb

#endif // JSONDBPLUGIN_H
