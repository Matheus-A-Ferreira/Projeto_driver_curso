#include "gpio_driver.h"

#ifndef __AVR__
volatile uint8_t sim_dir=0;
volatile uint8_t sim_in=0;
volatile uint8_t sim_out=0;
#endif