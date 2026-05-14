#include <fstream>
#include <iostream>
#include <queue>
#include <sstream>
#include <string>
#include <vector>

#include "Event.h"
#include "Machine.h"
#include "Product.h"
#include "Workshop.h"

struct ParseException : public std::exception {
  explicit ParseException(std::string reason) : _reason(std::move(reason)) {}

  [[nodiscard]] const char *what() const noexcept override {
    return _reason.c_str();
  }

private:
  std::string _reason;
};

std::pair<std::string, std::vector<std::size_t>>
read_next_line_tokens(std::ifstream &file) {
  std::string line;

  if (!std::getline(file, line)) {
    throw ParseException("Error: There are not enough lines");
  }

  std::stringstream ss(line);
  std::string token;

  std::vector<std::size_t> tokens;
  while (ss >> token) {
    std::size_t val;
    try {
      val = static_cast<std::size_t>(std::stoull(token));
    } catch (std::invalid_argument const &e) {
      throw ParseException(line);
    } catch (std::out_of_range const &e) {
      throw ParseException(line);
    }
    tokens.push_back(val);
  }
  return {line, tokens};
}

std::pair<std::size_t, std::size_t> parse_m_n(std::ifstream &file) {
  auto [line, tokens] = read_next_line_tokens(file);

  if (tokens.size() != 2 || (tokens[0] < 1) || (tokens[0] > 100) ||
      (tokens[1] < 1) || (tokens[1] > 100)) {
    throw ParseException(line);
  }

  return {tokens[0], tokens[1]};
}

std::vector<std::vector<std::size_t>>
parse_durations_matrix(std::ifstream &file, std::size_t m, std::size_t n) {
  if (m == 1) {
    return {};
  }

  std::vector<std::vector<std::size_t>> durations_matrix(
      n, std::vector<std::size_t>(m - 1, 0));

  for (std::size_t i = 0; i < m - 1; ++i) {
    auto [line, tokens] = read_next_line_tokens(file);

    if (tokens.size() != n) {
      throw ParseException(line);
    }

    for (std::size_t j = 0; j < n; ++j) {
      if (tokens[j] > 10000) {
        throw ParseException(line);
      }
      durations_matrix[j][i] = tokens[j];
    }
  }

  return durations_matrix;
}

std::priority_queue<Event, std::vector<Event>, std::greater<>>
parse_initial_queues(std::ifstream &file, std::vector<Machine> &machines,
                     std::size_t m, std::size_t n) {
  std::priority_queue<Event, std::vector<Event>, std::greater<>> events;

  std::size_t total_products = 0;
  std::size_t product_id = 0;

  for (std::size_t i = 0; i < n; ++i) {
    std::size_t current_time = 0;
    auto [line, tokens] = read_next_line_tokens(file);

    if (tokens.empty()) {
      throw ParseException(line);
    }

    if (tokens.size() != tokens[0] + 1) {
      throw ParseException(line);
    }

    total_products += tokens[0];

    if (total_products > 100000) {
      throw ParseException(line);
    }

    for (std::size_t p = 1; p <= tokens[0]; ++p) {
      if (tokens[p] > m - 2) {
        throw ParseException(line);
      }

      auto product = Product{product_id, tokens[p]};

      machines[i].add_product_to_queue(product);
      ++product_id;

      events.emplace(START{product, i, current_time});
      current_time += machines[i].get_time(tokens[p]);
    }
  }

  return events;
}

std::vector<Machine> parse_machines(std::ifstream &file, std::size_t m,
                                    std::size_t n) {
  auto durations_matrix = parse_durations_matrix(file, m, n);

  std::vector<Machine> machines;
  machines.reserve(n);

  for (auto &&times : durations_matrix) {
    machines.emplace_back(std::move(times));
  }

  return machines;
}

Workshop parse_workshop(std::ifstream &file) {
  auto [m, n] = parse_m_n(file);

  std::vector<Machine> machines = parse_machines(file, m, n);

  auto events = parse_initial_queues(file, machines, m, n);

  return {std::move(machines), std::move(events), Logger(), m};
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    std::cerr << "Error: Input file not specified." << std::endl
              << "Usage: " << argv[0] << " <input_filepath>" << std::endl;
    return 1;
  }

  std::ifstream input_file(argv[1]);

  if (!input_file.is_open()) {
    std::cerr << "Error: Cannot open file " << argv[1] << std::endl;
    return 1;
  }

  try {
    Workshop workshop = parse_workshop(input_file);
    workshop.simulate();
  } catch (ParseException const &e) {
    std::cout << e.what();
  }
}
