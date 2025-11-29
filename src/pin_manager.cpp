#include "pin_manager.hpp"

namespace core::arduino
{

PinManager::PinManager(volatile uint8_t *register_, uint8_t pin_)
    : pin_(pin_), register_(register_)
{
}

bool PinManager::get_digital_level() const
{
  return ((*this->register_) & (1 << this->pin_)) != 0;
}

void PinManager::set_digital_level(bool digital_level) const
{
  if (digital_level)
  {
    *(this->register_) |= (1 << this->pin_);
    return;
  }

  *(this->register_) &= ~(1 << this->pin_);
}

} // namespace core::arduino