#pragma once

#include <stdint.h>

namespace core::arduino
{

class PinManager
{
private:
  const uint8_t pin_;
  volatile uint8_t *const register_;

public:
  PinManager(volatile uint8_t *register_, uint8_t pin_);
  /**
   * Obtém o nível digital do pino interpretado como booleano, onde:
   * - `LOW` = `false`,
   * - `HIGHT` = `true.
   */
  bool get_digital_level() const;
  /**
   * Altera o nível digital do pino, onde `true` é o nível alto e `false` o
   * baixo.
   */
  void set_digital_level(bool digital_level) const;
};

} // namespace core::arduino