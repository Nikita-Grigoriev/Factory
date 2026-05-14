#include "../include/Workshop.h"
#include "../include/Event.h"

void Workshop::simulate() {
  while (!_events.empty()) {
    simulate_step();
  }

  _logger.log(std::format("stop {}", _current_time));
  _logger.log("\n");
}

void Workshop::simulate_step() {
  Event event = _events.top();
  _events.pop();

  _current_time = event.finish_time();

  _logger.log(event.process(*this));
  _logger.log("\n");
}

void Workshop::add_product(const Product &product) {
  std::size_t best_machine = get_machine_priority_id();
  _events.emplace(
      WAIT{Product{product.id, product.type + 1}, best_machine, _current_time});
}

void Workshop::transition_product(const Product &product,
                                  std::size_t from_machine_id) {
  if (product.type != _m - 2) {
    add_product(product);
  } else {
    _events.emplace(READY{product, from_machine_id, _current_time});
  }
}

std::size_t Workshop::get_machine_priority_id() {
  std::size_t result = 0;
  std::size_t time = std::numeric_limits<std::size_t>::max();
  for (std::size_t machine_id = 0; machine_id < _machines.size();
       ++machine_id) {
    if (_machines[machine_id].sum_queue_times() < time) {
      result = machine_id;
      time = _machines[machine_id].sum_queue_times();
    }
  }

  return result;
}
