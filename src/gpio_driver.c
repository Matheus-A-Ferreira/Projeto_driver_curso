#include "gpio_driver.h"

//simula registradores no PC quando não estou com AVR conectado
#ifndef __AVR__
volatile uint8_t sim_dir=0;
volatile uint8_t sim_in=0;
volatile uint8_t sim_out=0;
#endif

//Prepara o pino para uso
void gpio_init(uint8_t gpio_pin, gpio_mode_t mode){
    if(mode == GPIO_MODE_OUT){//se for saída
        GPIO_DIR_REG |= GPIO_PIN_MASK(gpio_pin);//liga DDRB(set)
    }else{//se for entrada
        GPIO_DIR_REG &= ~GPIO_PIN_MASK(gpio_pin);//limpa o bit
    }
}