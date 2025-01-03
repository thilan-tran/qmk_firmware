#include QMK_KEYBOARD_H

enum layers{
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
    PRV_DSK,
};

// Layer activations
#define KC_NMBS LT(_NUMS_PUNCT, KC_BSPC)
#define KC_SYSP LT(_SYMBOLS, KC_SPC)
#define KC_SMSN LT(_SMORGASBORD, KC_SCLN)
#define KC_TGMR TG(_GAMER)
#define KC_GMR2 LT(_GAMER2, KC_SCLN)

// QAZ layer taps
#define KC_CA LCTL_T(KC_A)
#define KC_CL LCTL_T(KC_L)
#define KC_SZ LSFT_T(KC_Z)
#define KC_SDOT LSFT_T(KC_DOT)
#define KC_SHME LSFT_T(KC_HOME)

// Media volume (use Plexamp shortcuts to avoid changing system volume)
#define KC_VLUP LCTL(LALT(KC_UP))
#define KC_VLDN LCTL(LALT(KC_DOWN))

// Tap Dance
enum td_keycodes {
    TD_Q_ESC
};

qk_tap_dance_action_t tap_dance_actions[] = {
    [TD_Q_ESC] = ACTION_TAP_DANCE_DOUBLE(KC_Q, KC_ESC)
};

#define KC_QESC TD(TD_Q_ESC)

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [_QWERTY] = LAYOUT(
  //,-----------------------------------------------------------------------------------------.
      KC_QESC,    KC_W,    KC_E,    KC_R,    KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,
  //|--------+--------+--------+--------+--------|--------+--------+--------+--------+--------|
        KC_CA,    KC_S,    KC_D,    KC_F,    KC_G,    KC_H,    KC_J,    KC_K,     KC_CL,
  //|--------+--------+--------+--------+--------|--------+--------+--------+--------+--------|
        KC_SZ,    KC_X,    KC_C,    KC_V,    KC_B,    KC_N,    KC_M, KC_COMM,     KC_SDOT,
  //|--------+--------+--------+--------+--------|--------+--------+--------+--------+--------|
      _______, KC_LGUI, KC_SMSN,          KC_NMBS,          KC_SYSP,  KC_ENT, KC_RALT, _______
  //`-----------------------------------------------------------------------------------------'
  ),

  [_GAMER] = LAYOUT(
  //,-----------------------------------------------------------------------------------------.
         KC_Q, _______, _______, _______, _______, _______, _______, _______, _______, _______,
  //|--------+--------+--------+--------+--------|--------+--------+--------+--------+--------|
      _______, _______, _______, _______, _______, _______, _______, _______,   _______,
  //|--------+--------+--------+--------+--------|--------+--------+--------+--------+--------|
      _______, _______, _______, _______, _______, _______, _______, _______,   _______,
  //|--------+--------+--------+--------+--------|--------+--------+--------+--------+--------|
      _______, _______, KC_GMR2,           KC_SPC,          KC_BSPC, _______, _______, _______
  //`-----------------------------------------------------------------------------------------'
  ),

  [_GAMER2] = LAYOUT(
  //,-----------------------------------------------------------------------------------------.
         KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,
  //|--------+--------+--------+--------+--------|--------+--------+--------+--------+--------|
       KC_TAB, PRV_TAB, NXT_TAB, ALT_TAB, KC_TGMR, KC_LEFT, KC_DOWN,   KC_UP,     KC_RGHT,
  //|--------+--------+--------+--------+--------|--------+--------+--------+--------+--------|
       KC_ESC, PRV_DSK, NXT_DSK,  KC_END, _______, KC_VLDN, KC_VLUP, KC_MPRV,     KC_MNXT,
  //|--------+--------+--------+--------+--------|--------+--------+--------+--------+--------|
      _______, KC_LCTL, _______,          KC_MPLY,          KC_MPLY, KC_RALT, _______, _______
  //`-----------------------------------------------------------------------------------------'
  ),

  [_NUMS_PUNCT] = LAYOUT(
  //,-----------------------------------------------------------------------------------------.
      KC_EXLM,   KC_AT, KC_HASH,  KC_DLR, KC_PERC, KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN,
  //|--------+--------+--------+--------+--------|--------+--------+--------+--------+--------|
         KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,     KC_9,
  //|--------+--------+--------+--------+--------|--------+--------+--------+--------+--------|
      KC_TILD,  KC_GRV, _______, _______, _______, _______,    KC_0, KC_QUOT,     KC_DQUO,
  //|--------+--------+--------+--------+--------|--------+--------+--------+--------+--------|
      _______, _______, _______,          _______,           KC_TAB, _______, _______, _______
  //`-----------------------------------------------------------------------------------------'
  ),

  [_SYMBOLS] = LAYOUT(
  //,-----------------------------------------------------------------------------------------.
      _______, _______, _______, _______, KC_LCBR, KC_RCBR, KC_UNDS, KC_PLUS, KC_PIPE, KC_QUES,
  //|--------+--------+--------+--------+--------|--------+--------+--------+--------+--------|
      _______, _______, _______, _______, KC_LBRC, KC_RBRC, KC_MINS,  KC_EQL,   KC_BSLS,
  //|--------+--------+--------+--------+--------|--------+--------+--------+--------+--------|
      _______, _______, _______, _______, _______, _______, KC_SLSH, KC_SCLN,   KC_COLN,
  //|--------+--------+--------+--------+--------|--------+--------+--------+--------+--------|
      _______, _______, _______,           KC_TAB,          _______, _______, _______, _______
  //`-----------------------------------------------------------------------------------------'
  ),

  [_SMORGASBORD] = LAYOUT(
  //,-----------------------------------------------------------------------------------------.
        KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,
  //|--------+--------+--------+--------+--------|--------+--------+--------+--------+--------|
      SAL_TAB, PRV_TAB, NXT_TAB, ALT_TAB, KC_TGMR, KC_LEFT, KC_DOWN,   KC_UP,     KC_RGHT,
  //|--------+--------+--------+--------+--------|--------+--------+--------+--------+--------|
      KC_SHME, PRV_DSK, NXT_DSK,  KC_END, _______, KC_VLDN, KC_VLUP, KC_MPRV,     KC_MNXT,
  //|--------+--------+--------+--------+--------|--------+--------+--------+--------+--------|
      _______, KC_LCTL, _______,          KC_MPLY,          KC_MPLY, KC_RALT,   RESET, _______
  //`-----------------------------------------------------------------------------------------'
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
