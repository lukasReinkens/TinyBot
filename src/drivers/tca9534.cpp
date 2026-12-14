
#include "drivers/tca9534.hpp"

#include "pico/stdlib.h"

// Constructor
TCA9534::TCA9534(i2c_inst_t* i2c, uint8_t address)
    : i2c(i2c), address(address) {
}


// Initialize I2C
bool TCA9534::begin(uint8_t sdaPin,
                    uint8_t sclPin,
                    uint32_t baudrate) {

    if (i2c == nullptr) {
        return false;
    }

    i2c_init(i2c, baudrate);

    gpio_set_function(sdaPin, GPIO_FUNC_I2C);
    gpio_set_function(sclPin, GPIO_FUNC_I2C);

    // Enable internal pull-ups
    gpio_pull_up(sdaPin);
    gpio_pull_up(sclPin);

    initialized = true;

    // Check whether device responds
    if (!isConnected()) {
        initialized = false;
        return false;
    }

    return true;
}


// Validate pin number
bool TCA9534::validPin(uint8_t pin) const {
    return pin <= 7;
}


// Write one register
bool TCA9534::writeRegister(uint8_t reg, uint8_t value) {

    if (!initialized) {
        return false;
    }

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


// Read one register
bool TCA9534::readRegister(uint8_t reg, uint8_t& value) {

    if (!initialized) {
        return false;
    }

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


// Check device communication
bool TCA9534::isConnected() {

    uint8_t value;

    // Temporarily allow register access during begin()
    bool previousState = initialized;
    initialized = true;

    bool result = readRegister(REG_INPUT, value);

    initialized = previousState;

    return result;
}


// Configure pin as input or output
bool TCA9534::pinMode(uint8_t pin, bool output) {

    if (!validPin(pin)) {
        return false;
    }

    uint8_t config;

    if (!readRegister(REG_CONFIG, config)) {
        return false;
    }

    uint8_t mask = (1u << pin);

    if (output) {
        config &= ~mask;    // 0 = output
    }
    else {
        config |= mask;     // 1 = input
    }

    return writeRegister(REG_CONFIG, config);
}


// Set pin HIGH or LOW
bool TCA9534::setPin(uint8_t pin, bool state) {

    if (!validPin(pin)) {
        return false;
    }

    uint8_t output;

    if (!readRegister(REG_OUTPUT, output)) {
        return false;
    }

    uint8_t mask = (1u << pin);

    if (state) {
        output |= mask;
    }
    else {
        output &= ~mask;
    }

    return writeRegister(REG_OUTPUT, output);
}


// Set pin HIGH
bool TCA9534::setPinHigh(uint8_t pin) {
    return setPin(pin, true);
}


// Set pin LOW
bool TCA9534::setPinLow(uint8_t pin) {
    return setPin(pin, false);
}


// Read input pin state
bool TCA9534::readPin(uint8_t pin, bool& state) {

    if (!validPin(pin)) {
        return false;
    }

    uint8_t input;

    if (!readRegister(REG_INPUT, input)) {
        return false;
    }

    state = (input & (1u << pin)) != 0;

    return true;
}


// Read input register
bool TCA9534::readInputRegister(uint8_t& value) {
    return readRegister(REG_INPUT, value);
}


// Read output register
bool TCA9534::readOutputRegister(uint8_t& value) {
    return readRegister(REG_OUTPUT, value);
}


// Read configuration register
bool TCA9534::readConfigRegister(uint8_t& value) {
    return readRegister(REG_CONFIG, value);
}


// Write output register
bool TCA9534::writeOutputRegister(uint8_t value) {
    return writeRegister(REG_OUTPUT, value);
}
