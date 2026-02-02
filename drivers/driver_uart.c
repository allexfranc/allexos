#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/usart.h>
#include "driver_uart.h"
#include <stddef.h>

//PC10 (TX) PC11 (RX)

void driver_uart_init(uint32_t uart_baud_rate) {
    // Enable the clocks for GPIOC and USART3
    rcc_periph_clock_enable(RCC_GPIOC);
    rcc_periph_clock_enable(RCC_USART3);

    // Configure PC10 for USART3_TX (Alternate Function).
    gpio_mode_setup(GPIOC, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO10 | GPIO11);
    gpio_set_af(GPIOC, GPIO_AF7, GPIO10 | GPIO11);

    // Configure USART3.
    usart_set_baudrate(USART3, uart_baud_rate);
    usart_set_databits(USART3, 8);
    usart_set_stopbits(USART3, USART_STOPBITS_1);
    usart_set_mode(USART3, USART_MODE_TX_RX);
    usart_set_parity(USART3, USART_PARITY_NONE);
    usart_set_flow_control(USART3, USART_FLOWCONTROL_NONE);

    // Finally, enable the USART.
    usart_enable(USART3);
}

int driver_uart_read_noblock(void) {
    if (usart_get_flag(USART3, USART_SR_RXNE)) {
        return usart_recv(USART3); // Read byte and clear flag
    }
    
    return -1; // Empty Buffer
}

void driver_usart_send_blocking(uint16_t data){
    usart_send_blocking(USART3, data);
}

static size_t my_strlen(const char *str) {
    size_t len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len;
}

// (Integer to ASCII)
static void itoa(int value, char *str, int base) {
    char *ptr = str, *ptr1 = str, tmp_char;
    int tmp_value;
    if (base < 2 || base > 36) { *str = '\0'; return; }
    do {
        tmp_value = value;
        value /= base;
        *ptr++ = "zyxwvutsrqponmlkjihgfedcba9876543210123456789abcdefghijklmnopqrstuvwxyz"[35 + (tmp_value - value * base)];
    } while (value);
    if (tmp_value < 0) *ptr++ = '-';
    *ptr-- = '\0';
    while(ptr1 < ptr) {
        tmp_char = *ptr;
        *ptr--= *ptr1;
        *ptr1++ = tmp_char;
    }
}

void driver_usart_send_string(const char *str) {
    for (size_t i = 0; i < my_strlen(str); i++) {
		driver_usart_send_blocking(str[i]);
    }
}

void driver_usart_print_value(const char *label, uint16_t value) {
    char buffer[10];
    
    driver_usart_send_string(label);
    
    itoa(value, buffer, 10);
    driver_usart_send_string(buffer);
    
    driver_usart_send_string("\r\n");
}

