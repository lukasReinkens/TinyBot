
#pragma once

#include <cstdint>
#include "hardware/i2c.h"

class TCA9534 {

public:

    // Constructor
    TCA9534(i2c_inst_t* i2c, uint8_t address);

    // Initialize I2C and check device communication
    bool begin(uint8_t sdaPin,
               uint8_t sclPin,
               uint32_t baudrate = 100000);

    // Configure individual pins
    bool pinMode(uint8_t pin, bool output);

    // Set output pin state
    bool setPin(uint8_t pin, bool state);
    bool setPinHigh(uint8_t pin);
    bool setPinLow(uint8_t pin);

    // Read pin state
    bool readPin(uint8_t pin, bool& state);

    // Read complete registers
    bool readInputRegister(uint8_t& value);
    bool readOutputRegister(uint8_t& value);
    bool readConfigRegister(uint8_t& value);

    // Write complete output register
    bool writeOutputRegister(uint8_t value);

    // Check device communication
    bool isConnected();

private:

    i2c_inst_t* i2c;
    uint8_t address;
    bool initialized = false;

    // TCA9534 register addresses
    static constexpr uint8_t REG_INPUT    = 0x00;
    static constexpr uint8_t REG_OUTPUT   = 0x01;
    static constexpr uint8_t REG_POLARITY = 0x02;
    static constexpr uint8_t REG_CONFIG   = 0x03;

    // Internal register communication
    bool writeRegister(uint8_t reg, uint8_t value);
    bool readRegister(uint8_t reg, uint8_t& value);

    // Validate pin number
    bool validPin(uint8_t pin) const;

};
