#include "arduino_ss_display_driver.hpp"
#include <Arduino.h>

namespace core::arduino
{
////////////////////////////////////////////////
// `ArduinoSevenSegmentsDisplayDriver`
////////////////////////////////////////////////
ArduinoSevenSegmentsDisplayDriver::ArduinoSevenSegmentsDisplayDriver(Pins pins_)
    : pins(pins_)
{
}

void ArduinoSevenSegmentsDisplayDriver::set_digit(
    display::DisplayDriver::DigitLed led,
    core::display::DisplayDigit digit) const
{
  using core::display::DisplayDigit;
  using display::DisplayDriver;

  // forma o digito nos segmentos de um dígito de 7 segmentos
  // mapa dos segmentos:
  // A - top
  // B - top right
  // C - bottom right
  // D - bottom
  // E - bottom left
  // F - top left
  // G - middle
  //
  // observe que para ativar um segmento é necessário colocá-lo em `LOW`,
  // pois o display está conectado no ânodo ou alguma coisa assim
  // veja: https://docs.wokwi.com/parts/wokwi-7segment
  uint8_t new_state;
  switch (digit)
  {
  case (DisplayDigit::ZERO):
    this->set_segments_digital_level(false);
    this->pins.segment_g.set_digital_level(true);
    break;

  case (DisplayDigit::ONE):
    this->set_segments_digital_level(true);
    this->pins.segment_b.set_digital_level(false);
    this->pins.segment_c.set_digital_level(false);
    break;

  case (DisplayDigit::TWO):
    this->set_segments_digital_level(false);
    this->pins.segment_f.set_digital_level(true);
    this->pins.segment_c.set_digital_level(true);
    break;

  case (DisplayDigit::THREE):
    this->set_segments_digital_level(false);
    this->pins.segment_f.set_digital_level(true);
    this->pins.segment_e.set_digital_level(true);
    break;

  case (DisplayDigit::FOUR):
    this->set_segments_digital_level(false);
    this->pins.segment_a.set_digital_level(true);
    this->pins.segment_e.set_digital_level(true);
    this->pins.segment_d.set_digital_level(true);
    break;

  case (DisplayDigit::FIVE):
    this->set_segments_digital_level(false);
    this->pins.segment_b.set_digital_level(true);
    this->pins.segment_e.set_digital_level(true);
    break;

  case (DisplayDigit::SIX):
    this->set_segments_digital_level(false);
    this->pins.segment_b.set_digital_level(true);
    break;

  case (DisplayDigit::SEVEN):
    this->set_segments_digital_level(true);
    this->pins.segment_a.set_digital_level(false);
    this->pins.segment_b.set_digital_level(false);
    this->pins.segment_c.set_digital_level(false);
    break;

  case (DisplayDigit::EIGHT):
    this->set_segments_digital_level(false);
    break;

  case (DisplayDigit::NINE):
    this->set_segments_digital_level(false);
    this->pins.segment_e.set_digital_level(true);
    break;
  }

  switch (led)
  {
  case DisplayDriver::DigitLed::DIG1:
    this->pins.digit_1.set_digital_level(true);
    break;

  case DisplayDriver::DigitLed::DIG2:
    this->pins.digit_2.set_digital_level(true);
    break;

  case DisplayDriver::DigitLed::DIG3:
    this->pins.digit_3.set_digital_level(true);
    break;
  }
}

void ArduinoSevenSegmentsDisplayDriver::turn_leds_off() const
{
  this->pins.digit_1.set_digital_level(false);
  this->pins.digit_2.set_digital_level(false);
  this->pins.digit_3.set_digital_level(false);
}

void ArduinoSevenSegmentsDisplayDriver::set_segments_digital_level(
    bool digital_level) const
{
  this->pins.segment_a.set_digital_level(digital_level);
  this->pins.segment_b.set_digital_level(digital_level);
  this->pins.segment_c.set_digital_level(digital_level);
  this->pins.segment_d.set_digital_level(digital_level);
  this->pins.segment_e.set_digital_level(digital_level);
  this->pins.segment_f.set_digital_level(digital_level);
  this->pins.segment_g.set_digital_level(digital_level);
}

} // namespace core::arduino