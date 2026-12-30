#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include <stdint.h>
#include "driver_display.h"
#include "allexos_config.h"

#define LCD_CMD_CLEAR           	0x01
#define LCD_CMD_HOME            	0x02  
#define LCD_CMD_DISPLAY_ON      	0x0C
#define LCD_CMD_DISPLAY_OFF     	0x08
#define LCD_CMD_WAKE_UP         	0x30
#define LCD_CMD_FUNCTION_SET    	0x38  // 8-bit, 2-line, 5x8 font
#define LCD_CMD_ENTRY_MODE      	0x06  // Increment, no shift
#define LCD_CMD_CURSOR_OFF      	0x0C  // Display on, cursor off
#define LCD_CMD_CURSOR_ON       	0x0E  // Display on, cursor on, no blink
#define LCD_CMD_CURSOR_BLINK    	0x0F  // Display on, cursor on, blink
#define LCD_CMD_SHIFT_CURSOR_LEFT  	0x10  // Move cursor left

#define NUM_COLUMNS					20
#define NUM_LINES					4

#define DISPLAY_PORT                GPIOE
#define RS_PIN                      GPIO4
#define EN_PIN                      GPIO5
#define D0_PIN                      GPIO7
#define D1_PIN                      GPIO8
#define D2_PIN                      GPIO9
#define D3_PIN                      GPIO10
#define D4_PIN                      GPIO11
#define D5_PIN                      GPIO12
#define D6_PIN                      GPIO13
#define D7_PIN                      GPIO14

static void driver_display_delay_ms(uint32_t ms);
static void driver_display_command(uint8_t i);
static void driver_display_write_data_pins(uint8_t data);
static void driver_display_delay_micro(uint32_t micro);

void driver_display_init(void)
{
    //Config the Board's Hardware
    rcc_periph_clock_enable(RCC_GPIOE);
    gpio_mode_setup(DISPLAY_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, RS_PIN);
    gpio_mode_setup(DISPLAY_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, EN_PIN);
    gpio_mode_setup(DISPLAY_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, D0_PIN);
    gpio_mode_setup(DISPLAY_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, D1_PIN);
    gpio_mode_setup(DISPLAY_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, D2_PIN);
    gpio_mode_setup(DISPLAY_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, D3_PIN);
    gpio_mode_setup(DISPLAY_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, D4_PIN);
    gpio_mode_setup(DISPLAY_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, D5_PIN);
    gpio_mode_setup(DISPLAY_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, D6_PIN);
    gpio_mode_setup(DISPLAY_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, D7_PIN);

    
    //Config the Display
    gpio_clear(DISPLAY_PORT, EN_PIN);
	driver_display_delay_ms(100);
	driver_display_command(LCD_CMD_WAKE_UP);
	driver_display_delay_ms(30);
	driver_display_command(LCD_CMD_WAKE_UP);
	driver_display_delay_ms(10);
	driver_display_command(LCD_CMD_WAKE_UP);
	driver_display_delay_ms(10);
	driver_display_command(LCD_CMD_FUNCTION_SET);
	driver_display_command(LCD_CMD_SHIFT_CURSOR_LEFT);
	driver_display_command(LCD_CMD_CURSOR_OFF);
	driver_display_command(LCD_CMD_ENTRY_MODE);
	driver_display_delay_ms(10);
	driver_display_command(LCD_CMD_CLEAR);
	driver_display_delay_ms(10);

    //Clear and set Home
    driver_display_clear_screen();
    driver_display_home();
}

void driver_display_write_char(char i){
	driver_display_write_data_pins(i);
	gpio_set(DISPLAY_PORT, RS_PIN);
	gpio_set(DISPLAY_PORT, EN_PIN);
	driver_display_delay_micro(1);
	gpio_clear(DISPLAY_PORT, EN_PIN);
	driver_display_delay_micro(50);
}

void driver_display_clear_screen(void){
	driver_display_command(LCD_CMD_CLEAR);
	driver_display_delay_ms(2);
}

void driver_display_write_string(const char* str){
	while(*str){
		driver_display_write_char(*str++);
	}
}

void driver_display_home(void){
	driver_display_command(LCD_CMD_HOME);
	driver_display_delay_ms(2);
}


void driver_display_write_int(int value) {
    char buffer[12];
    int i = 11;
    int is_negative = 0;
    
    buffer[i--] = '\0';
    
    if (value == 0) {
        buffer[i] = '0';
        driver_display_write_string(&buffer[i]);
        return;
    }
    
    if (value < 0) {
        is_negative = 1;
        value = -value;  
    }
    
    while (value > 0) {
        buffer[i--] = (value % 10) + '0';
        value /= 10;
    }
    
    if (is_negative) {
        buffer[i] = '-';
    } else {
        i++;  // Move back to first digit
    }
    
    // Display starting from first character
    driver_display_write_string(&buffer[i]);
}

void driver_display_write_uint(uint32_t value){
	char buffer[11];
    int i = 10;
    
    buffer[i--] = '\0';
    
    if (value == 0) {
        buffer[i] = '0';
        driver_display_write_string(&buffer[i]);
        return;
    }
    
    while (value > 0) {
        buffer[i--] = (value % 10) + '0';
        value /= 10;
    }

	i++;  // Move back to first digit
    
    
    // Display starting from first character
    driver_display_write_string(&buffer[i]);
}

void driver_display_write_hex(uint32_t value){
	
	if(value == 0){
		driver_display_write_string("0x00000000");
		return;
	}
	
	char buffer[11];
    int i = 10;
    
    buffer[i--] = '\0';
	  
	while (i>=0) {
		if(value != 0){
			uint8_t remainder = (value % 16);
	
			if (remainder>=10){
				buffer[i--] = 'A' + (remainder - 10);
			}
			else{
				buffer[i--] = remainder + '0';
			}
			value /= 16;
		}
		else{
			if (i!=1){
				buffer[i--] = '0';
			} else{
				buffer[i--] = 'x';
			}
		}
    }

	i++;  // Move back to first digit
    
    // Display starting from first character
    driver_display_write_string(&buffer[i]);
}


void driver_display_set_cursor(uint8_t row, uint8_t col){
	uint8_t address;
	switch(row){
		case 0: 
			address = 0x00 + col; 
			break;
		case 1: 
			address = 0x40 + col; 
			break;
		case 2: 
			address = 0x14 + col; 
			break;
		case 3: 	
			address = 0x54 + col; 
			break;
		default:
			return;
	}
	driver_display_command(0x80 | address);
}

void driver_display_write_2digit(uint32_t num, uint8_t space) {
    if (num < 10) {
		if (space){
			driver_display_write_char(' ');
		}
		else{
			driver_display_write_char('0');
		}
    }
    driver_display_write_uint(num);
}

void driver_display_clear_line(uint8_t line){
	driver_display_set_cursor(line, 0);
	for(int i = 0; i<NUM_COLUMNS; i++){
		driver_display_write_char(' ');
	}
	driver_display_set_cursor(line, 0);
}

static void driver_display_command(uint8_t i){
	
    driver_display_write_data_pins(i);

	gpio_clear(DISPLAY_PORT, RS_PIN);

	gpio_set(DISPLAY_PORT, EN_PIN);

	driver_display_delay_micro(1);

	gpio_clear(DISPLAY_PORT, EN_PIN);

	driver_display_delay_micro(50);
}

static void driver_display_write_data_pins(uint8_t data){
    uint16_t set_mask = 0;
    uint16_t clear_mask = 0;

    if (data & (1<<0) ){set_mask |= D0_PIN;} else {clear_mask |= D0_PIN;}
    if (data & (1<<1) ){set_mask |= D1_PIN;} else {clear_mask |= D1_PIN;}
    if (data & (1<<2) ){set_mask |= D2_PIN;} else {clear_mask |= D2_PIN;}
    if (data & (1<<3) ){set_mask |= D3_PIN;} else {clear_mask |= D3_PIN;}
    if (data & (1<<4) ){set_mask |= D4_PIN;} else {clear_mask |= D4_PIN;}
    if (data & (1<<5) ){set_mask |= D5_PIN;} else {clear_mask |= D5_PIN;}
    if (data & (1<<6) ){set_mask |= D6_PIN;} else {clear_mask |= D6_PIN;}
    if (data & (1<<7) ){set_mask |= D7_PIN;} else {clear_mask |= D7_PIN;}

	gpio_set(DISPLAY_PORT, set_mask);
    gpio_clear(DISPLAY_PORT, clear_mask);
}

static void driver_display_delay_micro(uint32_t micro){
    if (micro == 0) return;
    /*
    A loop iteration takes about 4 cycles
    ex.: 168 000 000 / 1000 per ms = 168 000
    168 000 / 4 = 42 000 iterations per ms
    */
    uint32_t loop_iterations_per_micro =  OS_SYSTEM_CLOCK_HZ/4000000;

    if (loop_iterations_per_micro == 0) loop_iterations_per_micro = 1;

    uint32_t loops = loop_iterations_per_micro * micro;
    
    __asm__ volatile (
        "1: \n"
        " subs %0, %0, #1 \n"   // subtracts 1 from the counter (ex.: r3 = r3 - 1)
        " bne 1b \n"            // branch not equal (to zero): jump back to label 1 (numeric to avoid redefinition if inlined)
        : "+r" (loops)          // Output/Input (+): loads 'loops' into reg (e.g. r3) at start, saves reg back to 'loops' at end
        :                       // No extra inputs
        : "cc"                  // Clobber: flags (condition codes) changed
    );
}


static void driver_display_delay_ms(uint32_t ms) {

    
    if (ms == 0) return;
    /*
    A loop iteration takes about 4 cycles
    ex.: 168 000 000 / 1000 per ms = 168 000
    168 000 / 4 = 42 000 iterations per ms
    */

    
    uint32_t loop_iterations_per_ms =  OS_SYSTEM_CLOCK_HZ/4000;

    if (loop_iterations_per_ms == 0) loop_iterations_per_ms = 1;
    
    uint32_t loops = loop_iterations_per_ms * ms;

    __asm__ volatile (
        "1: \n"
        " subs %0, %0, #1 \n"   // subtracts 1 from the counter (ex.: r3 = r3 - 1)
        " bne 1b \n"            // branch not equal (to zero): jump back to label 1 (numeric to avoid redefinition if inlined)
        : "+r" (loops)          // Output/Input (+): loads 'loops' into reg (e.g. r3) at start, saves reg back to 'loops' at end
        :                       // No extra inputs
        : "cc"                  // Clobber: flags (condition codes) changed
    );

    
}