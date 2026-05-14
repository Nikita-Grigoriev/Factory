#include "EventImplementations.h"
#include "Event.h"
#include "Logger.h"
#include "Workshop.h"

std::string FINISH::process_impl(Workshop &workshop) const {
  workshop.machine(machine_id).set_free();

  workshop.transition_product(product, machine_id);

  return std::format("finish {} {} {} {}", finish_time, product.id,
                     product.type, machine_id);
}

std::string START::process_impl(Workshop &workshop) const {
  workshop.machine(machine_id).start_next(finish_time);

  workshop.events().emplace(FINISH{
      product, machine_id,
      finish_time + workshop.machine(machine_id).get_time(product.type)});

  return std::format("start {} {} {} {}", finish_time, product.id, product.type,
                     machine_id);
}

std::string WAIT::process_impl(Workshop &workshop) const {
  workshop.add_product_to_machine(product, machine_id);
  std::size_t time =
      workshop.machine(machine_id).idle_time(workshop.current_time()) -
      workshop.machine(machine_id).get_time(product.type);

  workshop.events().emplace(START{product, machine_id, time});

  return std::format("wait {} {} {} {} {}", finish_time, product.id,
                     product.type, machine_id,
                     workshop.machine(machine_id).queue_size() - 1);
}

std::string READY::process_impl(Workshop &) const {
  return std::format("ready {} {} {}", finish_time, product.id, machine_id);
}
