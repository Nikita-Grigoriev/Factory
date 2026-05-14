#pragma once

#include "Product.h"

#include <limits>
#include <queue>
#include <vector>

struct Machine {
public:
  explicit Machine(std::vector<std::size_t> &&times)
      : _times(std::move(times)) {}

  explicit Machine(std::size_t m) : _times(m, {}) {};

  [[nodiscard]] std::size_t idle_time(std::size_t current_time) const {
    return _current_task_finish_time == std::numeric_limits<std::size_t>::max()
               ? current_time + _sum_queue_times
               : _sum_queue_times + _current_task_finish_time;
  }

  [[nodiscard]] std::size_t get_time(std::size_t op_type) const {
    return _times[op_type];
  }

  [[nodiscard]] std::size_t sum_queue_times() const { return _sum_queue_times; }

  [[nodiscard]] std::size_t queue_size() const { return _product_queue.size(); }

  void add_product_to_queue(Product const &product) {
    _sum_queue_times += _times[product.type];
    _product_queue.push(product);
  }

  void set_free() {
    _current_task_finish_time = std::numeric_limits<std::size_t>::max();
  }

  Product start_next(std::size_t current_time) {
    Product process_product = _product_queue.front();
    _sum_queue_times -= _times[process_product.type];
    _current_task_finish_time = current_time + _times[process_product.type];
    _product_queue.pop();
    return process_product;
  }

private:
  std::vector<std::size_t> _times;
  std::queue<Product> _product_queue = std::queue<Product>();
  std::size_t _sum_queue_times = 0;
  std::size_t _current_task_finish_time =
      std::numeric_limits<std::size_t>::max();
};
