#include "board/board_init.hpp"
#include "board/pins.hpp"
#include "pico/stdlib.h"
#include <stdio.h>
#include "drivers/tca9534.hpp"

void Board::board_initialize(void){
                                           
    gpio_init(Board::Power);                                                //enable Power hold
    gpio_put(Board::Power, 1);
    gpio_set_dir(Board::Power, GPIO_OUT);

    serial_initialize();                                                    //initialize serial communication
    tca9534_initialize();                                                   //initialize tca9534 IO-Expander
}

void Board::serial_initialize(void){

    stdio_init_all();    
    sleep_ms(2000);
    printf("\n============================\n");
    printf("AI Robot - RP2040 Starting\n");
    printf("============================\n");
}

void Board::tca9534_initialize(void){

    TCA9534 io_expander(
        i2c1,
        Board::TCA9534_address
    );

    bool i2c_ok = io_expander.begin(
        Board::I2C_1_SDA,
        Board::I2C_1_SCL
    );

    if(i2c_ok){
        printf("TCA9534 initialized\n");
    }
    else{
        printf("TCA9534 initialization failed\n");
    }
}