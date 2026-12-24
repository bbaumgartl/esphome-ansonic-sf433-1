// Ansonic SF433-1 garage remote emulator. Uses ESPHome's cc1101 component in
// 2-FSK async mode and keys the remote's frame on its GDO0 pin.
#pragma once
#include "esphome/core/component.h"
#include "esphome/core/hal.h"
#include "esphome/components/button/button.h"
#include "esphome/components/cc1101/cc1101.h"

namespace esphome {
namespace ansonic_sf433_1 {

class AnsonicSF4331 : public Component {
 public:
  void set_radio(cc1101::CC1101Component *radio) { radio_ = radio; }
  void set_pin(InternalGPIOPin *pin) { pin_ = pin; }
  void set_code(uint16_t code) { code_ = code; }

  void setup() override;
  // After the cc1101 component, so its registers can be changed.
  float get_setup_priority() const override { return setup_priority::DATA - 1.0f; }

  void send(uint8_t button, uint32_t duration_ms);

 protected:
  cc1101::CC1101Component *radio_{nullptr};
  InternalGPIOPin *pin_{nullptr};
  uint16_t code_{0};
};

// The single configured remote, used by the buttons.
extern AnsonicSF4331 *global_ansonic;

class AnsonicButton : public button::Button, public Component {
 public:
  void set_button(uint8_t button) { button_ = button; }
  void set_duration(uint32_t ms) { duration_ms_ = ms; }
  void dump_config() override;

 protected:
  void press_action() override { global_ansonic->send(button_, duration_ms_); }
  uint8_t button_{0};
  uint32_t duration_ms_{500};
};

}  // namespace ansonic_sf433_1
}  // namespace esphome
