#pragma once

#include "Event.h"
#include "Logger.h"
#include "Machine.h"
#include <queue>

struct Workshop {
  Workshop(
      std::vector<Machine> &&machines,
      std::priority_queue<Event, std::vector<Event>, std::greater<>> &&events,
      Logger &&logger, std::size_t m)
      : _logger(std::move(logger)), _machines(std::move(machines)),
        _events(std::move(events)), _m(m) {}

  void simulate();

  void add_product_to_machine(Product const &product,
                              std::size_t to_machine_id) {
    _machines[to_machine_id].add_product_to_queue(product);
  }

  void add_product(Product const &product);

  void transition_product(Product const &product, std::size_t from_machine_id);

  std::size_t get_machine_priority_id();

  Machine &machine(std::size_t machine_id) { return _machines[machine_id]; }

  std::priority_queue<Event, std::vector<Event>, std::greater<>> &events() {
    return _events;
  }

  [[nodiscard]] std::size_t current_time() const { return _current_time; }

private:
  void simulate_step();

  Logger _logger;
  std::vector<Machine> _machines{};
  std::priority_queue<Event, std::vector<Event>, std::greater<>> _events{};
  std::size_t _current_time = 0;
  std::size_t _m;
};
