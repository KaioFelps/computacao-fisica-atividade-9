#include "arduino_servormotor.hpp"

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

} // namespace core::arduino