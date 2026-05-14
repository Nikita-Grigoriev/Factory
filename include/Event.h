#pragma once

#include <cstdint>
#include <format>
#include <iostream>
#include <variant>

#include "EventImplementations.h"

template <typename MEMBER, typename VARIANT>
concept variant_member = requires(VARIANT v, MEMBER t) { v = t; };

struct Event {
public:
  using event_variant = std::variant<FINISH, START, WAIT, READY>;

  template <typename EVENT_TYPE>
    requires variant_member<EVENT_TYPE, event_variant>
  explicit Event(EVENT_TYPE type) : _op_type(type) {}

  bool operator>(const Event &other) const;

  [[nodiscard]] std::size_t finish_time() const {
    return std::visit([](auto const &type) { return type.finish_time; },
                      _op_type);
  }

  std::string process(Workshop &workshop) {
    return std::visit(
        [&](const auto &type) { return type.process_impl(workshop); },
        _op_type);
  }

private:
  event_variant _op_type;
};
