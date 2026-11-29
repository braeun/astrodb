#include "bodyfeature.h"

namespace astrodb {

BodyFeature::BodyFeature():
  id(-1),
  l(0),
  b(0)
{
}

BodyFeature::BodyFeature(const std::string name, const std::string body, const std::string type, double l, double b, int64_t id):
  id(id),
  name(name),
  body(body),
  type(type),
  l(l),
  b(b)
{
}

int64_t BodyFeature::getId() const
{
  return id;
}

void BodyFeature::setId(int64_t i)
{
  id = i;
}

const std::string& BodyFeature::getName() const
{
  return name;
}

void BodyFeature::setName(const std::string& s)
{
  name = s;
}

const std::string& BodyFeature::getBody() const
{
  return body;
}

void BodyFeature::setBody(const std::string& s)
{
  body = s;
}

const std::string& BodyFeature::getType() const
{
  return type;
}

void BodyFeature::setType(const std::string& s)
{
  type = s;
}

double BodyFeature::getL() const
{
  return l;
}

void BodyFeature::setL(double v)
{
  l = v;
}

double BodyFeature::getB() const
{
  return b;
}

void BodyFeature::setB(double v)
{
  b = v;;
}

void BodyFeature::update(const BodyFeature& c)
{
  int64_t tmp = id;
  *this = c;
  id = tmp;
}

BodyFeature::operator bool() const
{
  return !name.empty();
}

} // namespace astrodb
