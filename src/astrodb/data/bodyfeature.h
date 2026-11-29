#ifndef ASTRODB_BODYFEATURE_H
#define ASTRODB_BODYFEATURE_H

#include <cstdint>
#include <string>

namespace astrodb {

class BodyFeature
{
public:
  BodyFeature();
  BodyFeature(const std::string name, const std::string body, const std::string type, double l, double b, int64_t id=-1);

  int64_t getId() const;

  void setId(int64_t i);

  const std::string& getName() const;

  void setName(const std::string& s);

  const std::string& getBody() const;

  void setBody(const std::string& s);

  const std::string& getType() const;

  void setType(const std::string& s);

  double getL() const;

  void setL(double v);

  double getB() const;

  void setB(double v);

  /**
   * @brief Update the camera data keeping the id.
   * @param c the camera data
   */
  void update(const BodyFeature& c);

  explicit operator bool() const;

private:
  int64_t id;
  std::string name;
  std::string body;
  std::string type;
  double l;
  double b;

};

} // namespace astrodb

#endif // BODYFEATURE_H
