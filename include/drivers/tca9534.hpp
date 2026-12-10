
#pragma once

#include <cstdint>
#include "hardware/i2c.h"
#include "board/pins.hpp"

class TCA9534 {

public:

    // Constructor
    TCA9534(i2c_inst_t* i2c, uint8_t address);

    // Initialize I2C and check device communication
    bool begin(uint8_t sdaPin,
               uint8_t sclPin,
               uint32_t baudrate = 100000);

    // Configure a pin as output
    bool setPinOutput(uint8_t pin, bool initialState = false);

    // Change the state of an output pin
    bool writePin(uint8_t pin, bool state);

private:

    i2c_inst_t* i2c;
    uint8_t address;

    // TCA9534 registers
    static constexpr uint8_t REG_INPUT = 0x00;
    static constexpr uint8_t REG_OUTPUT = 0x01;
    static constexpr uint8_t REG_POLARITY = 0x02;
    static constexpr uint8_t REG_CONFIG = 0x03;

    // Internal register access
    bool writeRegister(uint8_t reg, uint8_t value);
    bool readRegister(uint8_t reg, uint8_t& value);

};
