#include "gpio_driver.h"



#ifdef __AVR__
  //#define F_CPU 16000000UL //Já definido no plataformio
  #include <util/delay.h>
#else
  #include <stdio.h>
#endif

#define LED_PIN 4 //pino 28 no atmega32u4
#define BLINK_DELAY_MS 1000 //delay de 1 segundo
#define BLINK_CYCLES 10

int main(void){
  gpio_init(LED_PIN, GPIO_MODE_OUT);//inicia o pino 28

  #ifdef __AVR__
    while(1){
      gpio_toggle(LED_PIN);
      _delay_ms(BLINK_DELAY_MS);
    }
  #else
    for (int i=0;i<BLINK_CYCLES;i++){

    }
  #endif
}