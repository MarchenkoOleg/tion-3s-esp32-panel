#pragma once

#include "esphome/components/climate/climate.h"
#include "esphome/core/component.h"

#include <atomic>
#include <string>

namespace esphome {
namespace niceui {

// Команды управления из панели /app. Обрабатываются в главном цикле,
// а не в задаче httpd — POST-обработчики не блокируются BLE-стеком.
struct PendingCmd {
  std::atomic<bool> has{false};
  std::string field;    // "target_temperature" | "fan_mode" | "mode"
  std::string value;
};

class NiceUi : public Component {
 public:
  void setup() override;
  void loop() override;
  float get_setup_priority() const override { return setup_priority::LATE; }

  void set_climate(climate::Climate *climate) { this->climate_ = climate; }

  // Потокобезопасная постановка команды из задачи httpd
  void enqueue(const std::string &field, const std::string &value);

 protected:
  bool registered_{false};
  void try_register_();
  void apply_pending_();

  climate::Climate *climate_{nullptr};
  PendingCmd pending_;
  PendingCmd pending_intake_;
  PendingCmd pending_boost_;
  PendingCmd pending_sound_;
  PendingCmd pending_reconnect_;

  friend class NiceUiHandler;
};

}  // namespace niceui
}  // namespace esphome
