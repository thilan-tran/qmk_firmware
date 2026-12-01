// config.h
// ========
// Additional QMK configuration for crkbd/draco.

#pragma once

// #define USE_MATRIX_I2C

#define MASTER_LEFT
// #define MASTER_RIGHT
// #define EE_HANDS

#define USE_SERIAL_PD2

// Timing for tap vs. hold.
#define TAPPING_TERM 150

// Enables rapid tap into hold on the same key.
#define TAPPING_FORCE_HOLD
// Prevent rollover from triggering mods.
#define IGNORE_MOD_TAP_INTERRUPT
// Apply mods even on short mod hold.
#define PERMISSIVE_HOLD

#ifdef RGBLIGHT_ENABLE
    #undef RGBLED_NUM
    #define RGBLIGHT_ANIMATIONS
    #define RGBLED_NUM 27
    #define RGBLIGHT_LIMIT_VAL 120
    #define RGBLIGHT_HUE_STEP 10
    #define RGBLIGHT_SAT_STEP 17
    #define RGBLIGHT_VAL_STEP 17
#endif

#define OLED_FONT_H "keyboards/crkbd/lib/glcdfont.c"
