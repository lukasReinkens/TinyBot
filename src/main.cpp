
#include <stdio.h>
#include "pico/stdlib.h"

#include "board/pins.hpp"
#include "board/board_init.hpp"
#include "drivers/tca9534.hpp"

int main() {

    Board::board_initialize();

    // ==========================================
    // 3. Initialize TCA9534
    // ==========================================

    printf("Initializing TCA9534...\n");

    


    // ==========================================
    // 4. Configure Power LED
    // ==========================================

    printf("Configuring Power LED...\n");

    bool led_ok = io_expander.setPinOutput(
        Board::Power_LED,
        true
    );

    if (!led_ok) {

        printf("ERROR: Power LED configuration failed!\n");

        while (true) {
            tight_loop_contents();
        }
    }

    printf("Power LED configured successfully!\n");
    printf("Power LED should now be ON.\n");


    // ==========================================
    // 5. Main loop
    // ==========================================

    while (true) {
        io_expander.writePin(Board::Power_LED, 0);
        busy_wait_ms(2000);
        io_expander.writePin(Board::Power_LED, 1);
        busy_wait_ms(2000);
    }

    return 0;
}
