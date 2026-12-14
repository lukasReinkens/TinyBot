#pragma once
#include <cstdint>
#include <board/board_init.cpp>

namespace Board {

    void BoardInitialize(void);
    void SerialInitialize(void);
    void TCA9534Initialize(void);
    void PowerLEDInitialize(void);
}