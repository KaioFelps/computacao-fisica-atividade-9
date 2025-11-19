#include "arduino_servormotor.hpp"
#include <Arduino.h>

namespace core::arduino
{

ArduinoServoMotor::ArduinoServoMotor(volatile uint16_t *pin, uint16_t step,
                                     uint16_t lower_limit, uint16_t upper_limit)
    : pin(pin), step(step), lower_limit(lower_limit), upper_limit(upper_limit),
      pulse_width(lower_limit)
{
}

void ArduinoServoMotor::increment_angle()
{
  auto new_value = pulse_width + step;
  if (new_value > upper_limit) new_value = upper_limit;
  set_pulse_width(new_value);
}

void ArduinoServoMotor::decrement_angle()
{
  auto new_value = pulse_width - step;
  if (new_value < lower_limit) new_value = lower_limit;
  set_pulse_width(new_value);
}

void ArduinoServoMotor::set_pulse_width(uint16_t value)
{
  pulse_width = value;
  update_servomotor_angle();
}

void ArduinoServoMotor::update_servomotor_angle()
{
  *this->pin = this->pulse_width * 2;
}

uint8_t ArduinoServoMotor::to_angle() const
{
  if (this->pulse_width == this->lower_limit) return 0;
  if (this->pulse_width == this->upper_limit) return 180;
  return map(this->pulse_width, this->lower_limit, this->upper_limit, 0, 180);
}

} // namespace core::arduino