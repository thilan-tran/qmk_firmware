// keymap.c
// ========
// Layers and mappings for walletburner/neuron:draco.

#include QMK_KEYBOARD_H

enum layers {
    _QWERTY,
    _NUMS_PUNCT,
    _SYMBOLS,
    _SMORGASBORD,
    _GAMER,
    _GAMER2
};

enum custom_keycodes {
    ALT_TAB = SAFE_RANGE,
    SAL_TAB,
    NXT_TAB,
    PRV_TAB,
    NXT_DSK,
    PRV_DSK
};

// Modtap
#define KC_LCES MT(MOD_LCTL, KC_ESC)

// Layer activations
#define KC_NMBS LT(_NUMS_PUNCT, KC_BSPC)
#define KC_SMSP LT(_SYMBOLS, KC_SPC)
#define KC_SMBD MO(_SMORGASBORD)
#define KC_TGMR TG(_GAMER)
#define KC_GMR2 MO(_GAMER2)

// Media volume (use Plexamp shortcuts to avoid changing system volume)
#define KC_VLUP LCTL(LALT(KC_UP))
#define KC_VLDN LCTL(LALT(KC_DOWN))

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    [_QWERTY] = LAYOUT(
        KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_BSPC,
        KC_LCES, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    KC_H,    KC_J,    KC_K,    KC_L,    KC_ENT,
        KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SCLN,
                 KC_LGUI, KC_SMBD,          KC_NMBS, KC_SMSP, KC_SMSP,                   KC_RALT, KC_RGUI
    ),

    [_GAMER] = LAYOUT(
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
                 KC_LALT, KC_GMR2,          KC_SPC,  KC_SPC,  KC_BSPC,                   _______, _______
    ),

    [_GAMER2] = LAYOUT(
        _______, KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    _______,
        _______, SAL_TAB, PRV_TAB, NXT_TAB, ALT_TAB, _______, KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, _______,
        _______, KC_HOME, PRV_DSK, NXT_DSK, KC_END,  _______, KC_VLDN, KC_VLUP, KC_MPRV, KC_MNXT, _______,
                 _______, _______,          _______, _______, _______,                   KC_TGMR, _______
    ),

    [_NUMS_PUNCT] = LAYOUT(
        KC_TILD, KC_EXLM, KC_AT,   KC_HASH, KC_DLR,  KC_PERC, KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, KC_DQUO,
        KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,
        _______, _______, _______, _______, _______, _______, _______, _______, KC_SLSH, KC_QUES, KC_QUOT,
                 _______, _______,          _______, _______, _______,                   _______, _______
    ),

    [_SYMBOLS] = LAYOUT(
        _______, _______, _______, _______, _______, KC_LCBR, KC_RCBR, KC_UNDS, KC_PLUS, KC_PIPE, _______, KC_DEL,
        _______, _______, _______, _______, _______, KC_LBRC, KC_RBRC, KC_MINS, KC_EQL,  KC_BSLS, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
                 _______, _______,          KC_DEL,  _______, _______,                   _______, _______
    ),

    [_SMORGASBORD] = LAYOUT(
        _______, KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,
        _______, SAL_TAB, PRV_TAB, NXT_TAB, ALT_TAB, _______, KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, KC_F12,
        _______, KC_HOME, PRV_DSK, NXT_DSK, KC_END,  _______, KC_VLDN, KC_VLUP, KC_MPRV, KC_MNXT, CG_TOGG,
                 _______, _______,          KC_MPLY, KC_MPLY, KC_MPLY,                   KC_TGMR, RESET
    )

};

// Custom keycodes
// ===============
// Enable "super" nav functionality.

bool is_alt_tab_active = false;
bool is_ctrl_tab_active = false;
bool is_desktop_switch_active = false;

void matrix_scan_user(void) {
    if (!IS_LAYER_ON(_SMORGASBORD) && !IS_LAYER_ON(_GAMER2)) {
        if (is_alt_tab_active) {
            unregister_code(KC_LALT);
            is_alt_tab_active = false;
        }
        if (is_ctrl_tab_active) {
            unregister_code(KC_LCTL);
            is_ctrl_tab_active = false;
        }
        if (is_desktop_switch_active) {
            unregister_code(KC_LGUI);
            is_desktop_switch_active = false;
        }
    }
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed) {
        switch (keycode) {
                case ALT_TAB:
                case SAL_TAB:
                    if (is_ctrl_tab_active) {
                        is_ctrl_tab_active = false;
                        unregister_code(KC_LCTL);
                    }
                    if (is_desktop_switch_active) {
                        is_desktop_switch_active = false;
                        unregister_code(KC_LGUI);
                    }
                    if (!is_alt_tab_active) {
                        is_alt_tab_active = true;
                        register_code(KC_LALT);
                    }
                    keycode == ALT_TAB ? tap_code16(KC_TAB) : tap_code16(S(KC_TAB));
                    return false;
                case NXT_TAB:
                case PRV_TAB:
                    if (is_alt_tab_active) {
                        is_alt_tab_active = false;
                        unregister_code(KC_LALT);
                    }
                    if (is_desktop_switch_active) {
                        is_desktop_switch_active = false;
                        unregister_code(KC_LGUI);
                    }
                    if (!is_ctrl_tab_active) {
                        is_ctrl_tab_active = true;
                        register_code(KC_LCTL);
                    }
                    keycode == NXT_TAB ? tap_code16(KC_TAB) : tap_code16(S(KC_TAB));
                    return false;
                case NXT_DSK:
                case PRV_DSK:
                    if (is_alt_tab_active) {
                        is_alt_tab_active = false;
                        unregister_code(KC_LALT);
                    }
                    if (is_ctrl_tab_active) {
                        is_ctrl_tab_active = false;
                        unregister_code(KC_LCTL);
                    }
                    if (!is_desktop_switch_active) {
                        is_desktop_switch_active = true;
                        register_code(KC_LGUI);
                    }
                    keycode == NXT_DSK ? tap_code16(C(KC_RGHT)) : tap_code16(C(KC_LEFT));
                    return false;
                default:
                    if (IS_LAYER_ON(_SMORGASBORD) || IS_LAYER_ON(_GAMER2)) {
                        if (is_alt_tab_active) {
                            unregister_code(KC_LALT);
                            is_alt_tab_active = false;
                        }
                        if (is_ctrl_tab_active) {
                            unregister_code(KC_LCTL);
                            is_ctrl_tab_active = false;
                        }
                        if (is_desktop_switch_active) {
                            unregister_code(KC_LGUI);
                            is_desktop_switch_active = false;
                        }
                    }
        }
    }

    return true;
}
