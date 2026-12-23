#include "gpio_driver.h"



#ifdef __AVR__
  //#define F_CPU 16000000UL //Já definido no plataformio
  #include <util/delay.h>
#else
  #include <stdio.h>
  #ifdef _WIN32
    #include <windows.h> //Sleep(ms)
  #else
    #include <unistd.h> //usleep(us)
  #endif
#endif

#define LED_PIN GPIO_PIN(GPIO_PORT_B, 4) //pino 28 no atmega32u4 (PB4)
#define BLINK_DELAY_MS 1000 //delay de 1 segundo
#define BLINK_CYCLES 10
#define USEC_PER_MS 100

int main(void){
  gpio_init(LED_PIN, GPIO_MODE_OUT);//inicia o pino 28

  #ifdef __AVR__
    while(1){
      gpio_toggle(LED_PIN);
      _delay_ms(BLINK_DELAY_MS);
    }
  #else
    for (int i=0;i<BLINK_CYCLES;i++){
      gpio_toggle(LED_PIN);
      if((sim_out & GPIO_PIN_MASK(LED_PIN))!=0){
        printf("Ciclo %d: ON\n", i);
      }else{
        printf("Ciclo %d: OFF\n", i);
      }
      #ifdef _WIN32
        Sleep(BLINK_DELAY_MS);
      #else
        usleep(BLINK_DELAY_MS * USEC_PER_MS);
      #endif
    }
    return 0;
  #endif
}