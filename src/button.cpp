#include "button.hpp"

namespace core::arduino
{

Button::Button(PinManager pin_manager) : pin_manager(pin_manager) {}

bool Button::has_changed() const
{
  return this->current_state != this->previous_state;
}

bool Button::has_been_pressed() const { return !this->current_state; }

void Button::check()
{
  this->previous_state = this->current_state;
  this->current_state = this->pin_manager.get_digital_level();
}

} // namespace core::arduino