#include "ansonic_sf433_1.h"
#include "esphome/core/log.h"
#include <algorithm>

namespace esphome {
namespace ansonic_sf433_1 {

static const char *const TAG = "ansonic_sf433_1";

// Line timing in microseconds.
static const uint32_t HEADER_US = 10300;
static const uint32_t SHORT_US = 300;
static const uint32_t LONG_US = 584;
static const uint32_t FRAME_US = HEADER_US + SHORT_US + 12 * (SHORT_US + LONG_US);

AnsonicSF4331 *global_ansonic = nullptr;

void AnsonicSF4331::setup() {
  global_ansonic = this;
  this->radio_->set_modulation_type(cc1101::Modulation::MODULATION_2_FSK);
}

static void key(InternalGPIOPin *pin, bool level, uint32_t us) {
  pin->digital_write(level);
  delayMicroseconds(us);
}

void AnsonicSF4331::send(uint8_t button, uint32_t duration_ms) {
  if (this->radio_->is_failed())
    return;
  // 12 bits: 10 DIP switches + 2 button bits, MSB first.
  uint16_t bits = this->code_ << 2 | (button & 3);
  uint32_t frames = std::max<uint32_t>(1, (duration_ms * 1000 + FRAME_US / 2) / FRAME_US);
  ESP_LOGD(TAG, "Sending for %ums (%u frames)", (unsigned) duration_ms, (unsigned) frames);

  // begin_tx/begin_rx switch GDO0 between output and input.
  this->pin_->digital_write(false);
  this->radio_->begin_tx();
  for (uint32_t f = 0; f < frames; f++) {
    // Low-tone header, short high start bit, then 1 = short low + long high,
    // 0 = long low + short high.
    key(this->pin_, false, HEADER_US);
    key(this->pin_, true, SHORT_US);
    for (int i = 11; i >= 0; i--) {
      bool one = (bits >> i) & 1;
      key(this->pin_, false, one ? SHORT_US : LONG_US);
      key(this->pin_, true, one ? LONG_US : SHORT_US);
    }
  }
  this->pin_->digital_write(false);
  this->radio_->begin_rx();
}

void AnsonicButton::dump_config() {
  LOG_BUTTON("", "Ansonic SF433-1 Button", this);
  ESP_LOGCONFIG(TAG, "  Button: %u, Duration: %ums", this->button_, (unsigned) this->duration_ms_);
}

}  // namespace ansonic_sf433_1
}  // namespace esphome
