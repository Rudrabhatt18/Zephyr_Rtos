/* AUTHOR: RUDRA BHATT
 * DATE:June 21, 2026
 * DESCRIPTION: RGB LED Color Cycling Application for the FRDM-MCXN236 board.
 * This program configures the onboard Red, Green, and Blue LEDs 
 * via GPIO devicetree specs and uses additive color mixing to 
 * manually cycle through all 7 distinct primary and secondary 
 * color states using precise 1-second delays.
 */
#include  <zephyr/kernel.h>
#include  <zephyr/drivers/gpio.h>

#define RED_LED DT_NODELABEL(red_led)
#define GREEN_LED DT_NODELABEL(green_led)
#define BLUE_LED DT_NODELABEL(blue_led)

const struct  gpio_dt_spec red_led=GPIO_DT_SPEC_GET(RED_LED,gpios);
const struct  gpio_dt_spec blue_led=GPIO_DT_SPEC_GET(BLUE_LED,gpios);
const struct  gpio_dt_spec green_led=GPIO_DT_SPEC_GET(GREEN_LED,gpios);

//LOG_MODULE_REGISTER(main);
int main(){
        int ret;
        gpio_pin_configure_dt(&red_led,GPIO_OUTPUT_ACTIVE);
        gpio_pin_configure_dt(&green_led,GPIO_OUTPUT_INACTIVE);
        gpio_pin_configure_dt(&blue_led,GPIO_OUTPUT_INACTIVE);

        while (1)
    {
       // --- State 0: All Off  ---
        gpio_pin_set_dt(&red_led, 0);
        gpio_pin_set_dt(&green_led, 0);
        gpio_pin_set_dt(&blue_led, 0);
        k_msleep(1000);

        // --- State 1: Pure Red ---
        gpio_pin_set_dt(&red_led, 1);
        gpio_pin_set_dt(&green_led, 0);
        gpio_pin_set_dt(&blue_led, 0);
        k_msleep(1000); 

        // --- State 2: Pure Blue ---
        gpio_pin_set_dt(&red_led, 0);
        gpio_pin_set_dt(&green_led, 0);
        gpio_pin_set_dt(&blue_led, 1);
        k_msleep(1000); 

        // --- State 3: Pure Green ---
        gpio_pin_set_dt(&red_led, 0);
        gpio_pin_set_dt(&green_led, 1);  
        gpio_pin_set_dt(&blue_led, 0);
        k_msleep(1000); 

        // --- State 4: Cyan (Green + Blue) ---
        gpio_pin_set_dt(&red_led, 0);
        gpio_pin_set_dt(&green_led, 1);    
        gpio_pin_set_dt(&blue_led, 1);
        k_msleep(1000);

        // --- State 5: Yellow (Red + Green) ---
        gpio_pin_set_dt(&red_led, 1);
        gpio_pin_set_dt(&green_led, 1);    
        gpio_pin_set_dt(&blue_led, 0);
        k_msleep(1000);

        // --- State 6: Magenta / Pink (Red + Blue) ---
        gpio_pin_set_dt(&red_led, 1);
        gpio_pin_set_dt(&green_led, 0);    
        gpio_pin_set_dt(&blue_led, 1);
        k_msleep(1000);

        // --- State 7: White (Red + Green + Blue) ---
        gpio_pin_set_dt(&red_led, 1);
        gpio_pin_set_dt(&green_led, 1);    
        gpio_pin_set_dt(&blue_led, 1);
        k_msleep(1000);
    }
    
}