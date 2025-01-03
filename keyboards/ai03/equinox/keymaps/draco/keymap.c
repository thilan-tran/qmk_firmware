// keymap.c
// ========
// Layers and mappings for equinox/rev1:draco.

#include QMK_KEYBOARD_H

/*  Equinox Layout
    ==============

    K000, K001, K002, K003, K004, K005, K006, K007, K008, K009, K010, K011, \
    K100, K101, K102, K103, K104, K105, K106, K107, K108, K109, K110, K111, \
    K200, K201, K202, K203, K204, K205, K206, K207, K208, K209, K210, K211, \
    K300, K301, K302,     K304,       K306,       K308,   K309, K310, K311  \
*/

enum layers {
    _QWERTY,
    _NUMS_PUNCT,
    _SYMBOLS,
    _SMORGASBORD,
};

enum custom_keycodes {
    ALT_TAB = SAFE_RANGE,
    SAL_TAB,
    NXT_TAB,
    PRV_TAB,
    NXT_DSK,
    PRV_DSK,
};

// Modtap
#define KC_LCES MT(MOD_LCTL, KC_ESC)

// Layer activations
#define KC_SMBD MO(_SMORGASBORD)
#define KC_NAV  MO(_FULLNAV)
#define KC_NMBS LT(_NUMS_PUNCT, KC_BSPC)
#define KC_NMTB LT(_NUMS_PUNCT, KC_TAB)
#define KC_SMSP LT(_SYMBOLS, KC_SPC)

// Media volume (use Plexamp shortcuts to avoid changing system volume)
#define KC_VLUP LCTL(LALT(KC_UP))
#define KC_VLDN LCTL(LALT(KC_DOWN))

// Tap dance
enum {
    TD_LAYER_PLAY
};
#define KC_LPLY TD(TD_LAYER_PLAY)
#define LPLY_LAYER _SMORGASBORD

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    // Base
    [_QWERTY] = LAYOUT_all(

    KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_BSPC,
    KC_LCES, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_ENT,
    KC_LSFT, KC_SLSH, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_RSFT,
    KC_LGUI, XXXXXXX, KC_LALT,          KC_NMBS,          KC_SMBD,          KC_SMSP, KC_RALT, XXXXXXX, KC_RGUI

    ),

    // Numbers and punctuation
    [_NUMS_PUNCT] = LAYOUT_all(

    KC_TILD, KC_EXLM, KC_AT,   KC_HASH, KC_DLR,  KC_PERC, KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, KC_DQUO,
    KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_QUOT,
    _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, KC_SLSH, KC_QUES,
    _______, XXXXXXX, _______,          _______,          _______,          _______, _______, XXXXXXX, _______

    ),

    // Programming symbols
    [_SYMBOLS] = LAYOUT_all(

    KC_TILD, _______, _______, _______, _______, KC_LCBR, KC_RCBR, KC_UNDS, KC_PLUS, KC_PIPE, _______, _______,
    KC_GRV,  _______, _______, _______, _______, KC_LBRC, KC_RBRC, KC_MINS, KC_EQL,  KC_BSLS, _______, _______,
    _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
    _______, XXXXXXX, _______,          _______,          _______,          _______, _______, XXXXXXX, _______

    ),

    // Smorgasbord layout of FN, nav, media controls
    [_SMORGASBORD] = LAYOUT_all(

    _______, KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_DEL,
    _______, SAL_TAB, PRV_TAB, NXT_TAB, ALT_TAB, _______, KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, _______, KC_F11,
    _______, _______, _______, PRV_DSK, NXT_DSK, _______, _______, KC_VLDN, KC_VLUP, KC_MPRV, KC_MNXT, KC_F12,
    _______, XXXXXXX, _______,          KC_MPLY,          _______,          KC_MPLY, _______, XXXXXXX, _______

    ),
};

// Custom keycodes
// ===============

bool is_alt_tab_active = false;
bool is_ctrl_tab_active = false;
bool is_desktop_switch_active = false;

void matrix_scan_user(void) {
    if (!IS_LAYER_ON(_SMORGASBORD)) {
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
                    if (IS_LAYER_ON(_SMORGASBORD)) {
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

// Tap dance
// =========

typedef enum {
    SINGLE_TAP,
    DOUBLE_TAP,
    HOLD,
    OTHER
} td_state_t;
static td_state_t td_state = OTHER;

uint8_t cur_dance(qk_tap_dance_state_t* state);
void layer_play_finished(qk_tap_dance_state_t* state, void* user_data);
void layer_play_reset(qk_tap_dance_state_t* state, void* user_data);

qk_tap_dance_action_t tap_dance_actions[] = {
    [TD_LAYER_PLAY] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, layer_play_finished, layer_play_reset)
};

uint8_t cur_dance(qk_tap_dance_state_t* state) {
    if (state->count == 1) {
        if (state->interrupted || !state->pressed) {
            return SINGLE_TAP;
        }
        return HOLD;
    }
    if (state->count == 2) {
        return DOUBLE_TAP;
    }

    return OTHER;
}

void layer_play_finished(qk_tap_dance_state_t* state, void* user_data) {
    td_state = cur_dance(state);
    switch (td_state) {
            case SINGLE_TAP:
                break;
            case HOLD:
                layer_on(LPLY_LAYER);
                break;
            case DOUBLE_TAP:
                tap_code(KC_MPLY);
                break;
            case OTHER:
                break;
    }
}

void layer_play_reset(qk_tap_dance_state_t* state, void* user_data) {
    switch (td_state) {
            case SINGLE_TAP:
                break;
            case HOLD:
                layer_off(LPLY_LAYER);
                break;
            case DOUBLE_TAP:
                break;
            case OTHER:
                break;
    }
}
