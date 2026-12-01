#include QMK_KEYBOARD_H

enum layers{
  _QWERTY,
  _NUMS_PUNCT,
  _SYMBOLS,
  _SMORGASBORD
};

enum custom_keycodes {
    ALT_TAB = SAFE_RANGE,
    SAL_TAB,
    NXT_TAB,
    PRV_TAB,
    NXT_DSK,
    PRV_DSK,
};

// Layer activations
#define KC_NMBS LT(_NUMS_PUNCT, KC_BSPC)
#define KC_SMSP LT(_SYMBOLS, KC_SPC)
#define KC_SMBD MO(_SMORGASBORD)

// QAZ layer taps
#define KC_CA LCTL_T(KC_A)
#define KC_CCLN LCTL_T(KC_SCLN)
#define KC_SZ LSFT_T(KC_Z)
#define KC_SDOT LSFT_T(KC_DOT)

// Media volume (use Plexamp shortcuts to avoid changing system volume)
#define KC_VLUP LCTL(LALT(KC_UP))
#define KC_VLDN LCTL(LALT(KC_DOWN))

// Tap Dance
enum td_keycodes {
    TD_Q_ESC,
    TD_Q_TAB,
    TD_CA_ESC
};

typedef enum {
    TD_UNKNOWN,
    TD_SINGLE_TAP,
    TD_SINGLE_HOLD,
    TD_DOUBLE_SINGLE_TAP
} td_state_t;
static td_state_t td_state;

td_state_t cur_dance(qk_tap_dance_state_t *state);
void caesc_finished(qk_tap_dance_state_t *state, void *user_data);
void caesc_reset(qk_tap_dance_state_t *state, void *user_data);

qk_tap_dance_action_t tap_dance_actions[] = {
    [TD_Q_ESC] = ACTION_TAP_DANCE_DOUBLE(KC_Q, KC_ESC),
    [TD_Q_TAB] = ACTION_TAP_DANCE_DOUBLE(KC_Q, KC_TAB),
    [TD_CA_ESC] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, caesc_finished, caesc_reset)
};

#define KC_QESC TD(TD_Q_ESC)
#define KC_QTAB TD(TD_Q_TAB)
#define KC_SAES TD(TD_CA_ESC)

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [_QWERTY] = LAYOUT_split_space(

    KC_QESC, KC_W,    KC_E,    KC_R,    KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,
    KC_CA,   KC_S,    KC_D,    KC_F,    KC_G,    KC_H,    KC_J,    KC_K,    KC_L,    KC_CCLN,
    KC_SZ,   KC_X,    KC_C,    KC_V,    KC_B,    KC_N,    KC_M,    KC_COMM, KC_SDOT,
    XXXXXXX, KC_LGUI, KC_SMBD,          KC_NMBS, KC_SMSP,          KC_ENT,  KC_RALT, XXXXXXX

  ),
  [_NUMS_PUNCT] = LAYOUT_split_space(

    KC_EXLM, KC_AT,   KC_HASH, KC_DLR,  KC_PERC, KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN,
    KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,
    KC_TILD, KC_GRV,  _______, _______, _______, _______, _______, KC_QUOT, KC_DQUO,
    XXXXXXX, _______, _______,          _______, KC_TAB,           _______, _______,  XXXXXXX

  ),
  [_SYMBOLS] = LAYOUT_split_space(

    _______, _______, _______, _______, KC_LCBR, KC_RCBR, KC_UNDS, KC_PLUS, KC_PIPE, KC_QUES,
    _______, _______, _______, _______, KC_LBRC, KC_RBRC, KC_MINS, KC_EQL,  KC_BSLS, KC_SLSH,
    _______, _______, _______, _______, _______, _______, _______, _______, _______,
    XXXXXXX, _______, _______,          KC_TAB, _______,          _______, _______,  XXXXXXX

  ),
  [_SMORGASBORD] = LAYOUT_split_space(

    KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,
    SAL_TAB, PRV_TAB, NXT_TAB, ALT_TAB, _______, KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, KC_F11,
    KC_HOME, PRV_DSK, NXT_DSK, KC_END,  KC_VLDN, KC_VLUP, KC_MPRV, KC_MNXT, _______,
    XXXXXXX, KC_LCTL, _______,          KC_MPLY, KC_MPLY,          KC_RSFT, RESET,   XXXXXXX

  )
};

// Custom keycodes
// ===============
// Enable "super" nav functionality.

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

// Tap Dance
// ===============

td_state_t cur_dance(qk_tap_dance_state_t *state) {
    if (state->count == 1) {
        return state->interrupted || !state->pressed ? TD_SINGLE_TAP : TD_SINGLE_HOLD;
    }
    if (state->count == 2) {
        return TD_DOUBLE_SINGLE_TAP;
    }
    return TD_UNKNOWN;
}

void caesc_finished(qk_tap_dance_state_t *state, void *user_data) {
    td_state = cur_dance(state);
    switch (td_state) {
            case TD_SINGLE_TAP:
                register_code16(KC_A);
                break;
            case TD_SINGLE_HOLD:
                register_mods(MOD_BIT(KC_LCTL));
                break;
            case TD_DOUBLE_SINGLE_TAP:
                register_code16(KC_ESC);
                break;
            default:
                break;
    }
}

void caesc_reset(qk_tap_dance_state_t *state, void *user_data) {
    switch (td_state) {
            case TD_SINGLE_TAP:
                unregister_code16(KC_A);
                break;
            case TD_SINGLE_HOLD:
                unregister_mods(MOD_BIT(KC_LCTL));
                break;
            case TD_DOUBLE_SINGLE_TAP:
                unregister_code16(KC_ESC);
                break;
            default:
                break;
    }
}
