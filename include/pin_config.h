#pragma once

// Waveshare ESP32-S3-Touch-AMOLED-1.75 (CO5300 AMOLED over QSPI, CST9217 touch)
// See Hardware Reference at https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.75/blob/main/HARDWARE_REFERENCE.md

#define SCREEN_WIDTH  466
#define SCREEN_HEIGHT 466

// Display (QSPI)
#define LCD_CS     12
#define LCD_PCLK   38
#define LCD_DATA0  4
#define LCD_DATA1  5
#define LCD_DATA2  6
#define LCD_DATA3  7
#define LCD_RESET  39

// Touch / shared I2C bus (used from Example 2 onward; CST9217 at 0x5A)
#define IIC_SDA    15
#define IIC_SCL    14
#define TP_INT     11
#define TP_RESET   40
