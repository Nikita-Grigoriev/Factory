#include "Event.h"

bool Event::operator>(const Event &other) const {
  std::size_t time1 =
      std::visit([](auto const &type) { return type.finish_time; }, _op_type);
  std::size_t time2 = std::visit(
      [](auto const &type) { return type.finish_time; }, other._op_type);

  if (time1 != time2)
    return time1 > time2;
  return _op_type.index() > other._op_type.index();
}
