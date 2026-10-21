/* Configuration for ATK-RetroSeries-V1, based on the ESP32-S3.
 *
 * Hardware info: https://attaky.com/
 *
 * Adapted from Retro-Go's target templates (https://github.com/ducalex/retro-go),
 * which are GPL-2.0. The ATK-RetroSeries-V1 hardware configuration (pin maps, I2C
 * keymap, panel init) was filled in by Attaky, 2025-2026.
 * Licensed under the GNU General Public License v2.0 (see COPYING).
 */

// Target definition
#define RG_TARGET_NAME             "ATK-RetroSeries-V1"
#define RG_TARGET_ATK_RETROSERIES_V1_KEYMAP

// Storage
#define RG_STORAGE_ROOT             "/sd"
#define RG_STORAGE_SDSPI_HOST       SPI3_HOST
#define RG_STORAGE_SDSPI_SPEED      SDMMC_FREQ_DEFAULT
#define RG_STORAGE_FLASH_PARTITION  "vfs"

// Audio
#define RG_AUDIO_USE_INT_DAC        0   // 0 = Disable, 1 = GPIO25, 2 = GPIO26, 3 = Both
#define RG_AUDIO_USE_EXT_DAC        1   // 0 = Disable, 1 = Enable

#define RG_SCREEN_DRIVER            0   // 0 = ILI9341 but also works on ST7789 with below RG_SCREEN_INIT()
#define RG_SCREEN_HOST              SPI2_HOST
#define RG_SCREEN_SPEED             SPI_MASTER_FREQ_40M
#define RG_SCREEN_BACKLIGHT         1
#define RG_SCREEN_WIDTH             320
#define RG_SCREEN_HEIGHT            240
#define RG_SCREEN_ROTATE            2
#define RG_SCREEN_MARGIN_TOP        0
#define RG_SCREEN_MARGIN_BOTTOM     0
#define RG_SCREEN_MARGIN_LEFT       0
#define RG_SCREEN_MARGIN_RIGHT      0


#define RG_SCREEN_INIT()					\
    ILI9341_CMD(0x36, 0xA0);\
    ILI9341_CMD(0x3a, 0x05);\
    ILI9341_CMD(0x21); \
    ILI9341_CMD(0x2a, 0x00, 0x00, 0x00, 0xEF);           /* Display Function Control */\
    ILI9341_CMD(0x2b, 0x00, 0x00, 0x00, 0xef);           /* Display Function Control */\
    ILI9341_CMD(0xB2, 0x0c, 0x0c, 0x00, 0x33, 0x33);           /* Display Function Control */\
    ILI9341_CMD(0xB7, 0x35);           /* Display Function Control */\
    ILI9341_CMD(0xBb, 0x1f);           /* Display Function Control */\
    ILI9341_CMD(0xC0, 0x2c);                 /* Power control   //VRH[5:0] */\
    ILI9341_CMD(0xC2, 0x01); \
    ILI9341_CMD(0xC3, 0x12); \
    ILI9341_CMD(0xC4, 0x20); \
    ILI9341_CMD(0xC6, 0x0f); \
    ILI9341_CMD(0xd0, 0xa4,0xa1);\
    ILI9341_CMD(0xE0, 0xd0, 0x08, 0x11, 0x08, 0x0c, 0x15, 0x39, 0x33, 0x50, 0x36, 0x13, 0x14, 0x29, 0x2d);\
    ILI9341_CMD(0xE1, 0xd0, 0x08, 0x10, 0x08, 0x06, 0x06, 0x39, 0x44, 0x51, 0x0b, 0x16, 0x14, 0x2f, 0x31);

#define RG_GAMEPAD_I2C_MAP {\
    {RG_KEY_START,     (1<<7)},\
    {RG_KEY_R,     (1<<1)},\
    {RG_KEY_X,     (1<<2)},\
    {RG_KEY_Y,     (1<<5)},\
    {RG_KEY_A,     (1<<3)},\
    {RG_KEY_B,     (1<<4)},\
    {RG_KEY_DOWN,     (1<<10)},\
    {RG_KEY_LEFT,     (1<<12)},\
    {RG_KEY_RIGHT,     (1<<11)},\
    {RG_KEY_UP,     (1<<13)},\
    {RG_KEY_L,     (1<<14)},\
    {RG_KEY_MENU,     (1<<6)},\
    {RG_KEY_SELECT,     (1<<8)},\
    {RG_KEY_OPTION,     (1<<9)},\
}

#define KEY_OPTION                 GPIO_NUM_38

// Battery
// The I2C fuel-gauge chain in rg_input.c normalizes every supported gauge
// (MAX17048 / INA226 / INA219) to millivolts + percent before the macros run:
// raw_value = millivolts, raw_soc_value = percent.
#define RG_BATTERY_DRIVER           3
#define RG_BATTERY_CALC_PERCENT(raw) (raw)
#define RG_BATTERY_CALC_VOLTAGE(raw) ((raw) * 0.001f)

// I2C BUS
#define RG_I2C_DRIVER               0   // 0 = AW9523, 1 = PCA9539
#define RG_GPIO_I2C_SDA             GPIO_NUM_2
#define RG_GPIO_I2C_SCL             GPIO_NUM_1
#define AW9523_I2C_ADDR             0x59 

// SPI Display
#define RG_GPIO_LCD_MISO            GPIO_NUM_NC
#define RG_GPIO_LCD_MOSI            GPIO_NUM_13
#define RG_GPIO_LCD_CLK             GPIO_NUM_11
#define RG_GPIO_LCD_CS              GPIO_NUM_45
#define RG_GPIO_LCD_DC              GPIO_NUM_12
#define RG_GPIO_LCD_RST             GPIO_NUM_10
#define RG_GPIO_LCD_BCKL            GPIO_NUM_14

// SPI SD Card
#define RG_GPIO_SDSPI_MISO          GPIO_NUM_7
#define RG_GPIO_SDSPI_MOSI          GPIO_NUM_6
#define RG_GPIO_SDSPI_CLK           GPIO_NUM_5
#define RG_GPIO_SDSPI_CS           GPIO_NUM_8

// External I2S DAC
#define RG_GPIO_SND_I2S_BCK         17
#define RG_GPIO_SND_I2S_WS          21
#define RG_GPIO_SND_I2S_DATA        18

