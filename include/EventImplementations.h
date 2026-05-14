#pragma once

#include "Product.h"

#include <string>

struct Workshop;

struct BASE_TYPE {
  Product product;
  std::size_t machine_id;
  std::size_t finish_time;
};

struct Event;

struct FINISH : BASE_TYPE {
  std::string process_impl(Workshop &workshop) const;
};

struct START : BASE_TYPE {
  std::string process_impl(Workshop &workshop) const;
};

struct WAIT : BASE_TYPE {
  std::string process_impl(Workshop &workshop) const;
};

struct READY : BASE_TYPE {
  std::string process_impl(Workshop &workshop) const;
};
