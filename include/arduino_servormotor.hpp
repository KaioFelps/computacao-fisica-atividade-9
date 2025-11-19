#pragma once

#include "pin_manager.hpp"
#include <stdint.h>
#include <stdlib.h>

namespace core::arduino
{

class ArduinoServoMotor
{
private:
  volatile uint16_t *pin;
  uint16_t step;
  uint16_t lower_limit;
  uint16_t upper_limit;
  uint16_t pulse_width;

public:
  ArduinoServoMotor(volatile uint16_t *pin, uint16_t step, uint16_t lower_limit,
                    uint16_t upper_limit);

  void update_servomotor_angle();
  void increment_angle();
  void decrement_angle();
  void set_pulse_width(uint16_t value);
  uint8_t to_angle() const;
};

} // namespace core::arduino