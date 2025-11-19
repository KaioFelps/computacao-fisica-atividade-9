#pragma once

#include <stdint.h>

namespace core::arduino
{

class PinManager
{
private:
  const uint8_t pin_;
  const volatile uint8_t *register_;

public:
  PinManager(volatile uint8_t *register_, uint8_t pin_);
  /**
   * Obtém o nível digital do pino interpretado como booleano, onde:
   * - `LOW` = `false`,
   * - `HIGHT` = `true.
   */
  bool get_digital_level() const;
};

} // namespace core