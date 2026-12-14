
#include <stdio.h>
#include "pico/stdlib.h"
#include "board/pins.hpp"
#include "board/board_init.hpp"
#include "drivers/tca9534.hpp"

int main() {

    Board::BoardInitialize();



    while (true) {
        IOMultiplexer.writePin(Board::Power_LED, 0);
        busy_wait_ms(2000);
        IOMultiplexer.writePin(Board::Power_LED, 1);
        busy_wait_ms(2000);
    };

    return 0;
}
