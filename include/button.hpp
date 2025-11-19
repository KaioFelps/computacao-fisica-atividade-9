#pragma once

#include "pin_manager.hpp"

namespace core::arduino
{

class Button
{
private:
  const PinManager pin_manager;
  // Inicializa ambos como não pressionados.
  // Lembre-se que os botões, quando pressionados, ficam no estado
  // lógico/digital `LOW` (`false`).
  bool previous_state = true;
  bool current_state = true;

public:
  Button(PinManager pin_manager);
  /**
   * Checa se houve alguma alteração no estado do botão.
   */
  bool has_changed() const;
  /**
   * Se, e somente se, `has_changed() == true`, este método retorna:
   * - `true` se o botão foi pressionado;
   * - `false` se o botão foi solto.
   *
   * Caso contrário, o resultado desta função não tem significado.
   */
  bool has_been_pressed() const;
  /**
   * Checa o nível digital do botão para descobrir se houve interação.
   */
  void check();
};

} // namespace core::arduino