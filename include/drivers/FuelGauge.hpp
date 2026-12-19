#include <cstdint>
#include "hardware/i2c.h"

class FuelGauge {

    public: 
        FuelGauge(i2c_inst_t* i2c, uint8_t address);                 //constructor

        bool begin(uint8_t sdaPin, uint8_t sclPin, uint32_t baudRate);
        bool readCommand(uint8_t command, uint16_t& value);
        bool initialized = false;

    private:    
        i2c_inst_t* i2c;
        uint8_t address;
};