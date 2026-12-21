#include "gpio_driver.h"

#define LED_PIN 4 //pino 28 no atmega32u4
#define BLINK_DELAY_MS 1000 //delay de 1 segundo
int main(void){
  gpio_init(LED_PIN, GPIO_MODE_OUT);//inicia o pino 28
  while(1){
    gpio_toggle(LED_PIN);

  }
}