#pragma once

#include "digit.hpp"
#include <stdint.h>

namespace core::display
{

class DisplayDriver
{
public:
  enum DigitLed
  {
    DIG1,
    DIG2,
    DIG3,
  };

  virtual void set_digit(DigitLed pin, DisplayDigit digit) const = 0;
};

} // namespace core::display
