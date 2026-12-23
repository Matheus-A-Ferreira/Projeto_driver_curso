#ifndef GPIO_DRIVER_H
  #define GPIO_DRIVER_H

  #include <stdint.h>

  typedef struct{
    volatile uint8_t port_in;
    volatile uint8_t port_dir;
    volatile uint8_t port_out;
  }gpio_port_t;
typedef struct{
    gpio_port_t *port;
    uint8_t bit;
  } gpio_pin_t;
  
  #ifdef __AVR__ 
    /*#define GPIO_DIR_REG  (*(volatile uint8_t *)0x24)
    #define GPIO_IN_REG (*(volatile uint8_t*) 0x23)
    #define GPIO_OUT_REG (*(volatile uint8_t*) 0x25)*/
    #define GPIO_PORT_B ((gpio_port_t *)0x23)

  #else            /* compilando no PC */
    extern gpio_port_t sim_port_b;
    #define GPIO_PORT_B  (&sim_port_b)

  #endif

  //Macro da máscara
  #define GPIO_PIN_MASK(pin) ((uint8_t)(1<<(pin)))
  #define GPIO_PIN(port, bit) ((gpio_pin_t){(port), (bit)})

  //nível
  typedef enum{
    GPIO_LOW = 0,
    GPIO_HIGH = 1
  } gpio_level_t;

  //modo
  typedef enum{
    GPIO_MODE_IN = 0,
    GPIO_MODE_OUT = 1
  } gpio_mode_t;

  //inicia o pino definindo se é entrada ou saída
  void gpio_init(gpio_pin_t gpio_pin, gpio_mode_t mode);

  //define se um pino de saída está em high ou low
  void gpio_write(gpio_pin_t gpio_pin, gpio_level_t level);

  //inverte o nível de um pino
  void gpio_toggle(gpio_pin_t gpio_pin);

  //lê um pino
  gpio_level_t gpio_read(gpio_pin_t gpio_pin);
#endif