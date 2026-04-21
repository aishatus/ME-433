#include <stdio.h> // set pico_enable_stdio_usb to 1 in CMakeLists.txt 
#include "pico/stdlib.h" // CMakeLists.txt must have pico_stdlib in target_link_libraries
#include "hardware/pwm.h" // CMakeLists.txt must have hardware_pwm in target_link_libraries
#include "hardware/adc.h" // CMakeLists.txt must have hardware_adc in target_link_libraries 

void setServo(int angle);

#define PWMPIN 16

bool timer_interrupt_function(__unused struct repeating_timer *t) {
    // read the adc
    uint16_t result1 = adc_read();
    // print the voltage
    printf("%f\r\n",(float)result1/4095*3.3);
    return true;
}

int main() {
    /// \tag::setup_pwm[]
    stdio_init_all();
    sleep_ms(2000);

    struct repeating_timer timer;
    add_repeating_timer_ms(-100, timer_interrupt_function, NULL, &timer);

    gpio_set_function(PWMPIN, GPIO_FUNC_PWM);

    // Find out which PWM slice is connected to GPIO 0 (it's slice 0)
    uint slice_num = pwm_gpio_to_slice_num(PWMPIN);
    pwm_set_clkdiv(slice_num, 125); // sets the clock speed

    pwm_set_wrap(slice_num, 20000);
    pwm_set_enabled(slice_num, true);

    // turn on the adc
    adc_init();
    adc_gpio_init(26); // pin GP26 is pin ADC0
    adc_select_input(0); // sample from ADC0

    while(true) {
       int i =0;
       for(i=10; i<170;i++){
        setServo(i);
        sleep_ms(10);
       } // do nothing, the timer interrupt will print the voltage every 10ms
       for(i=170; i>10;i--){
        setServo(i);
        sleep_ms(10);
       }
    }
   
}

void setServo(int angle){
    pwm_set_gpio_level(PWMPIN, ((angle/180.0)*2000)+500); // set the duty cycle to 50%
}