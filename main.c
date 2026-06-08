#include "main.h"
#include "adc.h"
#include "i2c.h"
#include "gpio.h"
#include <stdio.h>

// ---------------- LCD I2C FUNCTIONS ---------------- //
#define LCD_ADDR (0x27 << 1) // Adjust to your module (0x27 or 0x3F)
#define LCD_BACKLIGHT 0x08   // PCF8574 Bit 3 controls the Backlight

void lcd_send_cmd(char cmd);
void lcd_send_data(char data);
void lcd_init(void);
void lcd_send_string(char *str);
void lcd_set_cursor(uint8_t row, uint8_t col);
void lcd_clear(void);

// ---------------- Sensor Variables ---------------- //
uint32_t adc_val_lm35 = 0;
uint32_t adc_val_acs = 0;
uint32_t adc_val_mq2 = 0;

float tempC = 0;
float current = 0;
float gas_value = 0;

// ---------------- Helper Functions ---------------- //
void Read_ADC_Values(void);

int main(void)
{
  HAL_Init();
  SystemClock_Config();

  MX_GPIO_Init();
  MX_ADC1_Init();
  MX_I2C1_Init();

  lcd_init();
  lcd_send_string("STM32 BMS READY");
  HAL_Delay(1500);
  lcd_clear();

  while (1)
  {
    Read_ADC_Values();

    // ---- Convert readings ----
    tempC = (adc_val_lm35 * 3.3 / 4095.0) * 100.0; // 10mV/°C
    current = ((adc_val_acs * 3.3 / 4095.0) - 2.5) / 0.066; // ACS712 30A version
    gas_value = adc_val_mq2 * (3.3 / 4095.0);

    // ---- Display on LCD ----
    char line1[17];
    char line2[17];

    // Safety workaround if Float printf formatting is disabled in IDE properties:
    int temp_whole = (int)tempC;
    int temp_dec = (int)((tempC - temp_whole) * 10);
    int curr_whole = (int)current;
    int curr_dec = (int)((current - curr_whole) * 10);

    sprintf(line1, "T:%d.%dC I:%d.%dA", temp_whole, temp_dec, curr_whole, curr_dec);

    int gas_whole = (int)gas_value;
    int gas_dec = (int)((gas_value - gas_whole) * 100);
    sprintf(line2, "Gas:%d.%02dV", gas_whole, gas_dec);

    lcd_clear();
    lcd_send_string(line1);
    lcd_set_cursor(1, 0);
    lcd_send_string(line2);

    HAL_Delay(1000);
  }
}

// ---- Corrected Polling Routine for Multichannel Sequential Scan ----
void Read_ADC_Values(void)
{
  // Read Channel 1 (Rank 1)
  HAL_ADC_Start(&hadc1);
  if (HAL_ADC_PollForConversion(&hadc1, 100) == HAL_OK) {
    adc_val_lm35 = HAL_ADC_GetValue(&hadc1);
  }
  HAL_ADC_Stop(&hadc1);

  // Read Channel 2 (Rank 2)
  HAL_ADC_Start(&hadc1);
  if (HAL_ADC_PollForConversion(&hadc1, 100) == HAL_OK) {
    adc_val_acs = HAL_ADC_GetValue(&hadc1);
  }
  HAL_ADC_Stop(&hadc1);

  // Read Channel 3 (Rank 3)
  HAL_ADC_Start(&hadc1);
  if (HAL_ADC_PollForConversion(&hadc1, 100) == HAL_OK) {
    adc_val_mq2 = HAL_ADC_GetValue(&hadc1);
  }
  HAL_ADC_Stop(&hadc1);
}

// ---------------- LCD I2C Functions ---------------- //
void lcd_send_cmd(char cmd)
{
  char data_u, data_l;
  uint8_t data_t[4];
  data_u = (cmd & 0xF0);
  data_l = ((cmd << 4) & 0xF0);

  // OR-ing with LCD_BACKLIGHT (0x08) keeps the backlight on pin high constantly
  data_t[0] = data_u | 0x0C | LCD_BACKLIGHT; // En=1, Rs=0
  data_t[1] = data_u | 0x08 | LCD_BACKLIGHT; // En=0, Rs=0
  data_t[2] = data_l | 0x0C | LCD_BACKLIGHT; // En=1, Rs=0
  data_t[3] = data_l | 0x08 | LCD_BACKLIGHT; // En=0, Rs=0
  HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDR, data_t, 4, 100);
}

void lcd_send_data(char data)
{
  char data_u, data_l;
  uint8_t data_t[4];
  data_u = (data & 0xF0);
  data_l = ((data << 4) & 0xF0);

  data_t[0] = data_u | 0x0D | LCD_BACKLIGHT; // En=1, Rs=1
  data_t[1] = data_u | 0x09 | LCD_BACKLIGHT; // En=0, Rs=1
  data_t[2] = data_l | 0x0D | LCD_BACKLIGHT; // En=1, Rs=1
  data_t[3] = data_l | 0x09 | LCD_BACKLIGHT; // En=0, Rs=1
  HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDR, data_t, 4, 100);
}

void lcd_init(void)
{
  HAL_Delay(50);
  lcd_send_cmd(0x30);
  HAL_Delay(5);
  lcd_send_cmd(0x30);
  HAL_Delay(1);
  lcd_send_cmd(0x30);
  HAL_Delay(10);
  lcd_send_cmd(0x20); // Force 4-bit mode
  HAL_Delay(10);

  lcd_send_cmd(0x28); // Function set
  lcd_send_cmd(0x0C); // Display on/off control
  lcd_send_cmd(0x06); // Entry mode set
  lcd_send_cmd(0x01); // Clear display
  HAL_Delay(2);
}

void lcd_send_string(char *str)
{
  while (*str) lcd_send_data(*str++);
}

void lcd_set_cursor(uint8_t row, uint8_t col)
{
  uint8_t addr = (row == 0) ? 0x80 + col : 0xC0 + col;
  lcd_send_cmd(addr);
}

void lcd_clear(void)
{
  lcd_send_cmd(0x01);
  HAL_Delay(2);
}
