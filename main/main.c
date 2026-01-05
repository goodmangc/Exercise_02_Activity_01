/*
George Goodman 2026-01-05

Turn on an LED when a button is pressed; turn it off when released.

The LED circuit consists of an LED and a current-limiting resistor 
(R1, about 330 Ohms). The LED positive terminal is connected to 
GPIO_NUM_10; R1 connects the LED negative terminal to ground.

The button circuit is active high and consists of a SPST momentary 
pushbutton switch (S2) and a pull down resistor (R3, about 1K). S2 
connects GPIO_NUM_4 to VDD; R2 connects GPIO_NUM_4 to ground. 
*/

#include <stdio.h>
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"


//A function to specify delays in milliseconds
void delay_ms(int t) {
    vTaskDelay(t /portTICK_PERIOD_MS);
}

#define LED_GPIO GPIO_NUM_10
#define BUTTON GPIO_NUM_4
#define LOOP_DELAY_MS 20

void app_main(void)
{
    gpio_reset_pin(LED_GPIO);
    gpio_set_direction(LED_GPIO, GPIO_MODE_OUTPUT);
    gpio_reset_pin(BUTTON);
    gpio_set_direction(BUTTON, GPIO_MODE_INPUT);
    gpio_set_level(LED_GPIO, 0);
   
   while (1) {
      if (gpio_get_level(BUTTON)) {
        gpio_set_level(LED_GPIO, 1);
      }
      else {
        gpio_set_level(LED_GPIO, 0);
      }
    delay_ms(LOOP_DELAY_MS);
   }
}