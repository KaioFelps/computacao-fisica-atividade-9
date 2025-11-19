#pragma once

#include "arduino_servormotor.hpp"

namespace core::arduino
{

volatile bool can_read_buttons();
void read_button();

void setup(ArduinoServoMotor *servomotor);

} // namespace core::arduino