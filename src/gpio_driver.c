#include "gpio_driver.h"

//simula os registradores ao compilar para PC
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

void gpio_write(uint8_t gpio_pin, gpio_level_t level){
    if(level == GPIO_HIGH){//se nível foi alto (1)
        GPIO_OUT_REG |= GPIO_PIN_MASK(gpio_pin);//liga o bit
    }else{//se for baixo (0)
        GPIO_OUT_REG &= ~GPIO_PIN_MASK(gpio_pin);//zera o bit
    }
}

void gpio_toggle(uint8_t gpio_pin){
    //inverte o bit
    GPIO_OUT_REG ^= GPIO_PIN_MASK(gpio_pin);
}

gpio_level_t gpio_read(uint8_t gpio_pin){
    if((GPIO_IN_REG & GPIO_PIN_MASK(gpio_pin)) !=0){//se registrador e máscara não forem 0
        return GPIO_HIGH;//retorna alto (1)
    }else{//se forem 0
        return GPIO_LOW; //retorna baixo (0)
    }
}