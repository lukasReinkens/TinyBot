#pragma once

#include <cstdint>

namespace Board {

    constexpr uint8_t ESP_UART_RX = 0;                  //ESP UART RX
    constexpr uint8_t ESP_UART_TX = 1;                  //ESP UART TX
    constexpr uint8_t ESP_UART_CTS = 2;                 //ESP UART CTS
    constexpr uint8_t ESP_UART_RTS = 3;                 //ESP UART RTS
    constexpr uint8_t ESP_enable = 4;                   //ESP enable
    constexpr uint8_t ESP_bootsel = 5;                  //ESP boot select

    constexpr uint8_t I2S_BCLK = 6;                     //I2S BCLK
    constexpr uint8_t I2S_LRCK = 7;                     //I2S LRCK
    constexpr uint8_t I2S_SPK_Data = 8;                 //I2S SPK Data
    constexpr uint8_t I2S_MIC_Data = 9;                 //I2S Mic Data

    constexpr uint8_t I2C_1_SDA = 10;                   //I2C 1 SDA
    constexpr uint8_t I2C_1_SCL = 11;                   //I2C 1 SCL
    constexpr uint8_t I2C_0_SDA = 12;                   //I2C 0 SDA
    constexpr uint8_t I2C_0_SCL = 13;                   //I2C 0 SCL

    constexpr uint8_t INT1_MPU6050 = 14;                //Interrupt 1 MPU 6050

    constexpr uint8_t Power = 15;                       //Power hold

    constexpr uint8_t CAM_CS = 17;                      //Camera CS
    constexpr uint8_t CAM_SCK = 18;                     //Camera SCK
    constexpr uint8_t CAM_MOSI = 19;                    //Camera MOSI
    constexpr uint8_t CAM_MISO = 20;                    //Camera MISO

    constexpr uint8_t Motor_A_Encoder_1 = 21;           //Motor A Encoder 1
    constexpr uint8_t Motor_A_Encoder_2 = 22;           //Motor A Encoder 2
    constexpr uint8_t Motor_B_Encoder_1 = 23;           //Motor B Encoder 1
    constexpr uint8_t Motor_B_Encoder_2 = 24;           //Motor B Encoder 2
    constexpr uint8_t Motor_A_PWM_1 = 26;               //Motor A PWM 1
    constexpr uint8_t Motor_A_PWM_2 = 27;               //Motor A PWM 2
    constexpr uint8_t Motor_B_PWM_1 = 28;               //Motor B PWM 1
    constexpr uint8_t Motor_B_PWM_2 = 29;               //Motor B PWM 2

    constexpr uint8_t TCA9534_address = 0x38;           //IO Expander I2C Address
    constexpr uint8_t CHG = 0;                          //IO Expander CHG
    constexpr uint8_t PGOOD = 1;                        //IO Expander P Good
    constexpr uint8_t Buck_Boost_PGOOD = 2;             //IO Expander Buck Boost P Good
    constexpr uint8_t Motor_Fault = 3;                  //IO Expander Motor Fault
    constexpr uint8_t Motor_Sleep = 4;                  //IO Expander Motor Sleep
    constexpr uint8_t Status_LED = 5;                   //IO Expander Status LED
    constexpr uint8_t Power_LED = 6;                    //IO Expander Power LED

    constexpr uint8_t FuelGaugeAddressWrite = 0x55;     //Fuel Gauge I2C Address 7Bit

}