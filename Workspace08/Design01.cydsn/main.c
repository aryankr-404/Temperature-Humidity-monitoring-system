#include "project.h"
#include <stdio.h>

#define DHT_PIN_Write Pin_DHT22_Write
#define DHT_PIN_Read  Pin_DHT22_Read
#define DHT_PIN_MODE_OUT Pin_DHT22_SetDriveMode(PIN_DM_STRONG)
#define DHT_PIN_MODE_IN  Pin_DHT22_SetDriveMode(PIN_DM_DIG_HIZ)

uint8_t humidity_MSB, humidity_LSB, temp_MSB, temp_LSB;
int16_t temperature;
uint16_t humidity;
char lcd_buffer[32];

/* Function to create a precise delay in microseconds */
void delay_us(uint32_t us) {
    CyDelayUs(us);
}

/* Function to read 1 bit from DHT22 */
uint8_t DHT22_Read_Bit() {
    uint8_t bit_value = 0;
    while (DHT_PIN_Read() == 0);  // Wait for LOW
    CyDelayUs(30);                // Delay to check HIGH pulse width
    if (DHT_PIN_Read() == 1) bit_value = 1;
    while (DHT_PIN_Read() == 1);  // Wait for HIGH to end
    return bit_value;
}

/* Function to read 1 byte (8 bits) from DHT22 */
uint8_t DHT22_Read_Byte() {
    uint8_t result = 0;
    for (uint8_t i = 0; i < 8; i++) {
        result <<= 1;
        result |= DHT22_Read_Bit();
    }
    return result;
}

/* Function to read temperature and humidity from DHT22 */
uint8_t DHT22_Read_Data() {
    uint8_t checksum;
    
    // Send Start Signal
    DHT_PIN_MODE_OUT;  // Set pin as output
    DHT_PIN_Write(0);  // Pull pin LOW
    CyDelay(18);       // Keep LOW for 18ms
    DHT_PIN_Write(1);  // Pull pin HIGH
    delay_us(30);      // Wait 20-40us

    // Set pin as input to receive data
    DHT_PIN_MODE_IN;

    // Wait for response
    if (DHT_PIN_Read()) return 0;  // No response, exit
    while (!DHT_PIN_Read());       // Wait for HIGH
    while (DHT_PIN_Read());        // Wait for LOW (80µs)
    
    // Read Data: Humidity MSB, LSB, Temperature MSB, LSB, Checksum
    humidity_MSB = DHT22_Read_Byte();
    humidity_LSB = DHT22_Read_Byte();
    temp_MSB = DHT22_Read_Byte();
    temp_LSB = DHT22_Read_Byte();
    checksum = DHT22_Read_Byte();

    // Convert data
    humidity = (humidity_MSB << 8) | humidity_LSB;
    temperature = (temp_MSB << 8) | temp_LSB;
    
    // Handle negative temperatures (MSB's highest bit is sign)
    if (temp_MSB & 0x80) {
        temperature = -((temp_MSB & 0x7F) << 8 | temp_LSB);
    }

    // Verify checksum (optional, improves accuracy)
    if (checksum != ((humidity_MSB + humidity_LSB + temp_MSB + temp_LSB) & 0xFF)) {
        return 0;  // Checksum mismatch
    }

    return 1;  // Successful read
}

int main(void) {
    CyGlobalIntEnable;  // Enable global interrupts

    // Initialize LCD and USB-UART
    LCD_Char_Start();       
    USBUART_Start(0, USBUART_5V_OPERATION);

    LCD_Char_ClearDisplay();
    LCD_Char_PrintString("DHT22 Init...");

    CyDelay(2000);  // Wait for sensor to stabilize

    while (!USBUART_GetConfiguration()) {
        // Wait until USB-UART is ready
    }
    USBUART_CDC_Init();  // Initialize CDC (virtual COM port)

    for (;;) {
        LCD_Char_ClearDisplay();
        LCD_Char_PrintString("Reading DHT22...");
        CyDelay(1000);  // Wait before new reading

        if (DHT22_Read_Data()) {
            LCD_Char_ClearDisplay();
            sprintf(lcd_buffer, "Temp: %d.%dC", temperature / 10, temperature % 10);
            LCD_Char_PrintString(lcd_buffer);
            LCD_Char_Position(1, 0);
            sprintf(lcd_buffer, "Humi: %d.%d%%", humidity / 10, humidity % 10);
            LCD_Char_PrintString(lcd_buffer);

            // Send data via USB-UART (Format: "T:25.5C H:60.0%")
            sprintf(lcd_buffer, "T:%d.%dC H:%d.%d%%\r\n", temperature / 10, temperature % 10, humidity / 10, humidity % 10);
            USBUART_PutString(lcd_buffer);
        } else {
            LCD_Char_ClearDisplay();
            LCD_Char_PrintString("DHT22 Error!");
            USBUART_PutString("DHT22 Error!\r\n");
        }

        CyDelay(2000);  // Delay between readings
    }
}