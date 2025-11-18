#include "arduino_ss_display_driver.hpp"
#include <Arduino.h>
#include <avr/io.h>
#include <util/delay.h>

using core::arduino::ArduinoSevenSegmentsDisplayDriver;
using core::display::DisplayDigit;
using core::display::DisplayDigitHelper;
using core::display::DisplayDriver;

/////////////////////////////////////////////////////////
// PINS
/////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////
// Setup & Loop
/////////////////////////////////////////////////////////

static const auto arduino_display_driver = ArduinoSevenSegmentsDisplayDriver(
    ArduinoSevenSegmentsDisplayDriver::Pins{
        .segment_a = PD0,
        .segment_b = PD1,
        .segment_c = PD2,
        .segment_d = PD3,
        .segment_e = PD4,
        .segment_f = PD5,
        .segment_g = PD6,
        .digit_1 = PC5, // o dígito mais à direita
        .digit_2 = PC4, // o dígito do meio
        .digit_3 = PC3, // o dígito mais à esquerda
    },
    ArduinoSevenSegmentsDisplayDriver::Registers{
        .digits = &PORTC,
        .segments = &PORTD,
    });

/////////////////////////////////////////////////////////
// Main
/////////////////////////////////////////////////////////
int main()
{
  // Observe que:
  // 0 = entrada (input)
  // 1 = saída (output)
  //
  // todos os pinos do registrador D são saídas (são os segmentos dos displays)
  DDRD = 0xFF;
  // os 3 primeiros pinos são saídas (são os dígitos 1, 2 e 3)
  DDRC |= 0b000111;

  DDRB = 2;
  ICR1 = 39999; // 20ms
  OCR1A = 1050;
  TCCR1A = (1 << WGM11);
  TCCR1B |= (1 << CS11) | (1 << WGM12) | (1 << WGM13);
  // TIMSK1 = (1<<OCIE0A);

  // ativar a saída no pino somente depois
  // de configurar o modo de operação do timer
  TCCR1A |= (1 << COM1A1);

  interrupts();

  auto digit = 0;

  while (true)
  {
    // OCR1A = 4000;   //regra de três para determinar este valor: ICR1(TOP) =
    // 20 ms, OCR1A (4000) = 2 ms)
    OCR1A = 1050; // valor ajustado, OCR1A (1050) = 0,525 ms - valor mínimo  0
                  // grau para servo motor Tower Pro não vibrar

    arduino_display_driver.set_digit(DisplayDriver::DigitLed::DIG1,
                                     DisplayDigitHelper::from_uint8(digit));
    digit = ++digit % 10;

    _delay_ms(1000);
    OCR1A = 2000; // valor ajustado, OCR1A (2048) = 1,000 ms -
    arduino_display_driver.turn_leds_off();
    arduino_display_driver.set_digit(DisplayDriver::DIG2,
                                     DisplayDigitHelper::from_uint8(digit));
    digit = ++digit % 10;

    _delay_ms(1000);
    OCR1A = 3000; // valor ajustado, OCR1A (3072) = 1,500 ms -
    arduino_display_driver.turn_leds_off();
    arduino_display_driver.set_digit(DisplayDriver::DIG3,
                                     DisplayDigitHelper::from_uint8(digit));
    digit = ++digit % 10;

    _delay_ms(1000);
    OCR1A = 4000; // valor ajustado, OCR1A (4114) = 2,000 ms -
    arduino_display_driver.turn_leds_off();
    arduino_display_driver.set_digit(DisplayDriver::DIG1,
                                     DisplayDigitHelper::from_uint8(digit));
    digit = ++digit % 10;

    _delay_ms(1000);
    OCR1A = 4950; // valor ajustado, OCR1A (5138) = 2,475 ms - valor mínimo  180
    arduino_display_driver.turn_leds_off();
    arduino_display_driver.set_digit(DisplayDriver::DIG2,
                                     DisplayDigitHelper::from_uint8(digit));
    digit = ++digit % 10;

    _delay_ms(1000);
    arduino_display_driver.turn_leds_off();
    arduino_display_driver.set_digit(DisplayDriver::DIG3,
                                     DisplayDigitHelper::from_uint8(digit));
    digit = ++digit % 10;
    // graus para servo motor Tower Pro não vibrar
    _delay_ms(2000);
  }

  return 0;
}

// ISR(TIMER1_COMPA_vect) {
//   PORTB ^= 1;
// }