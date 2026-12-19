#include "board/board_init.hpp"
#include "board/pins.hpp"
#include "pico/stdlib.h"
#include <stdio.h>
#include "drivers/tca9534.hpp"

namespace {
    TCA9534 IOMultiplexer(i2c1, Board::TCA9534_address);
}

void Board::BoardInitialize(void){
                                           
    gpio_init(Board::Power);                                               //enable Power hold
    gpio_put(Board::Power, 1);
    gpio_set_dir(Board::Power, GPIO_OUT);

    Board::SerialInitialize();                                                    //initialize serial communication
    Board::TCA9534Initialize();
}

void Board::SerialInitialize(void){

    stdio_init_all();    
    sleep_ms(2000);
    printf("\n============================\n");
    printf("TinyBot - RP2040 Starting\n");
    printf("============================\n");
}

void Board::TCA9534Initialize(void){
    TCA9534 IOMultiplexer(i2c1, Board::TCA9534_address);
    IOMultiplexer.begin(I2C_1_SDA, I2C_1_SCL, 100000);

    if (IOMultiplexer.isConnected()){
        printf("IO Multiplexer connected succesfully\n");
    }
    else {printf("IO Multiplexer could not be found\n");}
}

void Board::PowerLEDInitialize(void){

    printf("Configuring Power LED...\n");

    bool led_ok = IOMultiplexer.setPinHigh(Board::Power_LED);

    if (!led_ok) {

        printf("ERROR: Power LED configuration failed!\n");

        while (true) {
            tight_loop_contents();
        }
    }

    printf("Power LED configured successfully!\n");
    printf("Power LED should now be ON.\n");

}
