#pragma once

/* Serial settings */
#define SERIAL_USART_FULL_DUPLEX
#define SERIAL_USART_TX_PIN GP0
#define SERIAL_USART_RX_PIN GP1
#define SPLIT_HAND_PIN      GP29
#define SPLIT_LAYER_STATE_ENABLE
#define SPLIT_WPM_ENABLE
#define SPLIT_WATCHDOG_ENABLE

#ifdef OLED_ENABLE
#    define I2C1_SCL_PIN GP3
#    define I2C1_SDA_PIN GP2
#    define OLED_BRIGHTNESS 128
#    define SPLIT_MODS_ENABLE
#    define SPLIT_ACTIVITY_ENABLE
#    define SPLIT_LED_STATE_ENABLE
// Both halves apply the same timeout using synchronized activity timestamps.
#    define OLED_TIMEOUT 0
#endif

#define RGBLIGHT_LED_COUNT 2
#define RGBLED_SPLIT {1, 1}
#define RGBLIGHT_SLEEP
#define RGBLIGHT_LAYERS
#define RGBLIGHT_MAX_LAYERS 5

#define TAP_CODE_DELAY 1
