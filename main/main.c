//#include <stdio.h>
//#include "freertos/FreeRTOS.h"
//#include "freertos/task.h"


#include "driver/uart.h"
#include "driver/gpio.h"

#define LED_PIN GPIO_NUM_13
#define BTN_PIN GPIO_NUM_4

void app_main(void)
{
	uart_config_t cfg = {
		.baud_rate = 115200,
	    .data_bits = UART_DATA_8_BITS,
	    .parity    = UART_PARITY_DISABLE,
	    .stop_bits = UART_STOP_BITS_1,
	};
	
	uart_driver_install(UART_NUM_2, 256, 0, 0, NULL, 0);
	uart_param_config(UART_NUM_2, &cfg);
	uart_set_pin(UART_NUM_2, 17, 16, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE); // TX=17, RX=16

	gpio_reset_pin(LED_PIN);
	gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT);
	
	gpio_reset_pin(LED_PIN);
	gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT);

	gpio_reset_pin(BTN_PIN);
	gpio_set_direction(BTN_PIN, GPIO_MODE_INPUT);
	gpio_set_pull_mode(BTN_PIN, GPIO_PULLUP_ONLY);

	int led = 0;
	uint8_t b;
	
	int btn_prev = 1;
	TickType_t btn_last = 0;
	
	while (1) {
		if (uart_read_bytes(UART_NUM_2, &b, 1, pdMS_TO_TICKS(100)) == 1 && b == 'T') {
	    	led = !led;
	        gpio_set_level(LED_PIN, led);
	    }
		
		
		int btn = gpio_get_level(BTN_PIN);
		TickType_t now = xTaskGetTickCount();
		if (btn != btn_prev && now - btn_last > pdMS_TO_TICKS(50)) {
		    btn_last = now;
		    if (btn == 0) {
		        uart_write_bytes(UART_NUM_2, "T", 1);
		    }
		    btn_prev = btn;
		}
		
	}

}