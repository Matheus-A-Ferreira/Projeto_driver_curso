#include "gpio_driver.h"

//simula os registradores ao compilar para PC
#ifndef __AVR__
volatile uint8_t sim_dir=0;
volatile uint8_t sim_in=0;
volatile uint8_t sim_out=0;
#endif

//Prepara o pino para uso
void gpio_init(gpio_pin_t gpio_pin, gpio_mode_t mode){
    if(mode == GPIO_MODE_OUT){//se for saída
        gpio_pin.port->port_dir |= GPIO_PIN_MASK(gpio_pin.bit);//liga DDRB(set)
    }else{//se for entrada
         gpio_pin.port->port_dir &= ~GPIO_PIN_MASK(gpio_pin.bit);//limpa o bit
    }
}

void gpio_write(gpio_pin_t gpio_pin, gpio_level_t level){
    if(level == GPIO_HIGH){//se nível foi alto (1)
        gpio_pin.port->port_out |= GPIO_PIN_MASK(gpio_pin.bit);//liga o bit
    }else{//se for baixo (0)
        gpio_pin.port->port_out &= ~GPIO_PIN_MASK(gpio_pin.bit);//zera o bit
    }
}

void gpio_toggle(gpio_pin_t gpio_pin){
    //inverte o bit
    gpio_pin.port->port_out ^= GPIO_PIN_MASK(gpio_pin.bit);
}

gpio_level_t gpio_read(gpio_pin_t gpio_pin){
    if((gpio_pin.port->port_in & GPIO_PIN_MASK(gpio_pin.bit)) !=0){//se registrador e máscara não forem 0
        return GPIO_HIGH;//retorna alto (1)
    }else{//se forem 0
        return GPIO_LOW; //retorna baixo (0)
    }
}