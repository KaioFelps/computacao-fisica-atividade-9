#include "arduino_setup.hpp"
#include <Arduino.h>
#include <avr/io.h>

namespace core::arduino
{

volatile bool button_read_enabled = false;

volatile bool can_read_buttons()
{
  SREG = 0;
  noInterrupts();
  const auto state = button_read_enabled;
  interrupts();
  return state;
}
void read_button() { button_read_enabled = false; }

void setup(ArduinoServoMotor *servomotor)
{
  // Observe que:
  // 0 = entrada (input)
  // 1 = saída (output)

  // todos os pinos do registrador D são saídas (são os segmentos dos
  // displays)
  DDRD = 0xFF;
  // os 3 primeiros pinos são saídas (são os dígitos 1, 2 e 3)
  DDRC |= 0b000111;

  // Botões
  // liga o pull-up dos botões
  PORTB |= (1 << PB3) | (1 << PB4);
  // torna os pinos dos botões entradas
  DDRB &= ~((1 << PB3) | (1 << PB4));

  // Configurações do servo-motor
  // observe que PWM significa Pulsed Width Modulated (modulação por largura de
  // pulso).
  //
  // torna o pino PB1 uma saída (é o servo em que o sinal PWM será gerado)
  DDRB |= (1 << PB1);
  // TOP      = 39999
  // frequencia_timer = 2000000 Hz
  // Período  = (TOP+1) / frequencia_timer
  //          ​= 40000 / 2000000 Hz
  //          = 0.02s
  //          = 20ms
  // é o período/frequência do sinal PWM
  ICR1 = 39999;
  // Seta o OCR1A com o valor incial do servo motor
  servomotor->update_servomotor_angle();

  // Configurações do Timer/Counter (TC) 1
  // liga o bit WGM11
  TCCR1A = (1 << WGM11);
  // essa combinação seleciona o modo 14 (fast PWM)
  // o bit CS11, quando ligado, configura o prescaler pra 8, que é o que
  // permite a contagem de 20ms conforme visto acima
  TCCR1B |= (1 << CS11) | (1 << WGM12) | (1 << WGM13);
  // TIMSK1 = (1<<OCIE0A);

  // começa a gerar o sinal PWM (só pode ser iniciado
  // depois de configurado o timer, naturalmente).
  // Nessas configurações, o pino fica em HIGH no início do período
  // e se torna LOW quando o contador atinge o valor definido em
  // OCR1A.
  TCCR1A |= (1 << COM1A1);
  // ativa interrupção quando o timer 1 estourar (a cada 20ms, segundo as
  // configurações acima)
  TIMSK1 |= 1;

  // Configurações do TC 0 (para os botões)
  // ativa o modo normal
  TCCR0A &= 0b11111100;
  TCCR0B &= 0b11110111;
  // prescaler de 1024
  TCCR0B |= 0b00000101;
  // ativa interrupção por estouro do timer 0 (a cada 0,256ms)
  TIMSK0 |= 1;

  sei();
}

ISR(TIMER0_OVF_vect) { button_read_enabled = true; }

} // namespace core::arduino