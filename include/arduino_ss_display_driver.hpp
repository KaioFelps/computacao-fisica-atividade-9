#pragma once

#include "display_driver.hpp"
#include <stdint.h>

namespace core::arduino
{

class ArduinoSevenSegmentsDisplayDriver : public core::display::DisplayDriver
{
public:
  typedef struct
  {
    uint8_t segment_a;
    uint8_t segment_b;
    uint8_t segment_c;
    uint8_t segment_d;
    uint8_t segment_e;
    uint8_t segment_f;
    uint8_t segment_g;
    uint8_t digit_1;
    uint8_t digit_2;
    uint8_t digit_3;
    uint8_t colon;
  } Pins;

  typedef struct
  {
    volatile uint8_t *digits;
    volatile uint8_t *segments;
  } Registers;

  ArduinoSevenSegmentsDisplayDriver(Pins pins, Registers registers);

  void set_digit(display::DisplayDriver::DigitLed led,
                 core::display::DisplayDigit digit) const final;

  void turn_leds_off() const;

private:
  ArduinoSevenSegmentsDisplayDriver() = default;

  Pins pins;
  Registers registers;

  void set_segments_register_state(uint8_t state) const;
  void set_digits_register_state(uint8_t state) const;
};
} // namespace core::arduino
