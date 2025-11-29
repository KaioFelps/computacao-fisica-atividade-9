#pragma once

#include "display_driver.hpp"
#include "pin_manager.hpp"
#include <stdint.h>

namespace core::arduino
{

class ArduinoSevenSegmentsDisplayDriver : public core::display::DisplayDriver
{
public:
  struct Pins
  {
    PinManager segment_a;
    PinManager segment_b;
    PinManager segment_c;
    PinManager segment_d;
    PinManager segment_e;
    PinManager segment_f;
    PinManager segment_g;
    PinManager digit_1;
    PinManager digit_2;
    PinManager digit_3;
  };

  ArduinoSevenSegmentsDisplayDriver(Pins pins);

  /**
   * Altera os valores lógicos dos segmentos para reproduzir o formato de
   * `digit`.
   */
  void set_digit(display::DisplayDriver::DigitLed led,
                 core::display::DisplayDigit digit) const final;

  /**
   * Desliga todos os segmentos (colocando-os em nível digital alto) e todos os
   * leds.
   */
  void turn_leds_off() const;

private:
  ArduinoSevenSegmentsDisplayDriver() = default;

  Pins pins;

  /**
   * Coloca todos os segmentos em `digital_level`, onde:
   * - `true`: desliga todos os segmentos; e
   * - `false`: liga todos os segmentos.
   */
  void set_segments_digital_level(bool digital_level) const;
};
} // namespace core::arduino
