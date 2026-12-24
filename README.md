# ESPHome Ansonic SF433-1

ESPHome component that emulates an Ansonic SF433-1 (Group B, 434.075 MHz, fixed-code hand transmitter, also branded RUKU) using a CC1101 433MHz module. The radio is driven by the [`cc1101`](https://esphome.io/components/cc1101/) component. It reproduces the fixed 2-FSK code set by the DIP switches.

## Requirements

- ESPHome board supported by the `cc1101` component.
- CC1101 433MHz module with antenna.

![CC1101 433MHz module with antenna](cc1101-module.jpg)

## Options

### `spi:`
- `clk_pin`/`miso_pin`/`mosi_pin` (*required*): The SPI wiring.

### `cc1101:`
- `cs_pin`/`gdo0_pin` (*required*): The data wiring.
- `frequency` (*required*): This is not necessarily the remote's label because the crystal tolerance could shift the on-air result, so tuning it with an SDR maybe required.
- `fsk_deviation` (*optional*, default `3.5kHz`): How far the two FSK tones sit above and below the center frequency. Only change if replay fails.

### `ansonic_sf433_1:`
- `cc1101_id` (*optional*): If there is more than one `cc1101`.
- `code` (*required*): The 10 DIP switches as a string of `0`/`1`.

### `button:`
- `platform` (*required*): `ansonic_sf433_1`
- `button` (*optional*, default `0`): The button on a multi-button remote.
- `duration` (*optional*, default `500ms`): How long to "hold" the button.

## Example

ESP32-C2 &rarr; CC1101 433MHz wiring. The CC1101 pin number is in brackets. GDO2 (8) is not used and can be left unconnected.

| ESP32-C2 | CC1101 433MHz |
|----------|---------------|
| GND      | GND (1)       |
| 3V3      | VCC (2)       |
| GPIO4    | SCK (5)       |
| GPIO5    | MISO (7)      |
| GPIO6    | MOSI (6)      |
| GPIO7    | CSN (4)       |
| GPIO10   | GDO0 (3)      |

```yaml
external_components:
  - source: github://bbaumgartl/esphome-ansonic-sf433-1

spi:
  clk_pin: GPIO4
  miso_pin: GPIO5
  mosi_pin: GPIO6

cc1101:
  cs_pin: GPIO7
  gdo0_pin: GPIO10
  frequency: 434.075MHz

ansonic_sf433_1:
  code: "0101010101"

button:
  - platform: ansonic_sf433_1
    name: "Garage"
    icon: "mdi:garage"
```

## Alternative Example

The following example does not use this component but the [`remote_transmitter`](https://esphome.io/components/remote_transmitter/) to emulate the signal.

```yaml

spi:
  clk_pin: GPIO4
  mosi_pin: GPIO6
  miso_pin: GPIO5

cc1101:
  cs_pin: GPIO7
  gdo0_pin:
    number: GPIO10
    allow_other_uses: true  # shared with remote_transmitter
  frequency: 434.075MHz
  modulation_type: 2-FSK
  fsk_deviation: 3.5kHz  # tones at +/-3.5 kHz around the frequency

remote_transmitter:
  pin:
    number: GPIO10
    allow_other_uses: true  # shared with cc1101 gdo0_pin
  carrier_duty_percent: 100%  # no carrier (adds a 38 kHz one otherwise)
  on_transmit:
    then:
      - cc1101.begin_tx
  on_complete:
    then:
      - cc1101.begin_rx

button:
  - platform: template
    name: "Garage"
    icon: "mdi:garage"
    on_press:
      - remote_transmitter.transmit_rc_switch_raw:
          code: "010101010100"  # 10 DIP switches + 2 button bits
          protocol:
            pulse_length: 296  # 1 unit = 296 us (short ~300 us, long ~584 us)
            inverted: true  # low tone first in every pair
            sync: [35, 1]  # 10.4 ms low header, then short high start bit
            zero: [2, 1]  # 0 = long low, short high
            one: [1, 2]  # 1 = short low, long high
          repeat:
            times: 24  # frame = 35+1+12*3 = 72 units = 21.3 ms, x24 = ~511 ms press
            wait_time: 0ms  # frames back to back (default is a 25 ms gap)
```

---

Copyright (c) 2026 bbaumgartl. Licensed under the GNU General Public License v2.0 (GPL-2.0-only). See [LICENSE](LICENSE).
