
#include "drivers/tca9534.hpp"
#include "pico/stdlib.h"

// Constructor
TCA9534::TCA9534(i2c_inst_t* i2c, uint8_t address)
    : i2c(i2c), address(address) {
}


// Initialize I2C peripheral
bool TCA9534::begin(uint8_t sdaPin,
                    uint8_t sclPin,
                    uint32_t baudrate) {

    i2c_init(i2c, baudrate);

    gpio_set_function(sdaPin, GPIO_FUNC_I2C);
    gpio_set_function(sclPin, GPIO_FUNC_I2C);

    // Check whether the TCA9534 responds
    uint8_t value;

    return readRegister(REG_INPUT, value);
}


// Write one byte to a TCA9534 register
bool TCA9534::writeRegister(uint8_t reg, uint8_t value) {

    uint8_t data[2] = {reg, value};

    int result = i2c_write_blocking(
        i2c,
        address,
        data,
        2,
        false
    );

    return result == 2;
}


// Read one byte from a TCA9534 register
bool TCA9534::readRegister(uint8_t reg, uint8_t& value) {

    int result = i2c_write_blocking(
        i2c,
        address,
        &reg,
        1,
        true
    );

    if (result != 1) {
        return false;
    }

    result = i2c_read_blocking(
        i2c,
        address,
        &value,
        1,
        false
    );

    return result == 1;
}


// Configure a TCA9534 pin as output
bool TCA9534::setPinOutput(uint8_t pin, bool initialState) {

    if (pin > 7) {
        return false;
    }

    uint8_t mask = (1u << pin);
    uint8_t value;

    // Set initial output level before enabling output
    if (!readRegister(REG_OUTPUT, value)) {
        return false;
    }

    if (initialState) {
        value |= mask;
    } else {
        value &= ~mask;
    }

    if (!writeRegister(REG_OUTPUT, value)) {
        return false;
    }

    // Configure pin as output (0 = output)
    if (!readRegister(REG_CONFIG, value)) {
        return false;
    }

    value &= ~mask;

    return writeRegister(REG_CONFIG, value);
}


// Change output state
bool TCA9534::writePin(uint8_t pin, bool state) {

    if (pin > 7) {
        return false;
    }

    uint8_t mask = (1u << pin);
    uint8_t value;

    if (!readRegister(REG_OUTPUT, value)) {
        return false;
    }

    if (state) {
        value |= mask;
    } else {
        value &= ~mask;
    }

    return writeRegister(REG_OUTPUT, value);
}
