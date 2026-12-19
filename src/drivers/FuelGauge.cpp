#include "drivers/FuelGauge.hpp"

//Constructor
FuelGauge::FuelGauge(i2c_inst_t* i2c, uint8_t address)
    : i2c(i2c), address(address) {
}

bool FuelGauge::begin(uint8_t sdaPin, uint8_t sclPin, uint32_t baudRate){

}; 