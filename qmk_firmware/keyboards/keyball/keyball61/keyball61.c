/*
Copyright 2021 @Yowkees
Copyright 2022 MURAOKA Taro (aka KoRoN, @kaoriya)

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#include QMK_KEYBOARD_H

#include "lib/keyball/keyball.h"

//////////////////////////////////////////////////////////////////////////////
// RP2040はリセット直後にGPIOがフローティングになるため、
// SPLIT_HAND_MATRIX_GRIDで使うピンを起動直後にプルアップする
#ifdef MCU_RP
void board_init(void) {
    // SPLIT_HAND_MATRIX_GRIDピンのフローティング防止
    setPinInputHigh(F7);  // GP26
    setPinInputHigh(D7);  // GP6

    // COL_PINSのフローティング防止（全列）
    setPinInputHigh(F4);  // GP29
    setPinInputHigh(F5);  // GP28
    setPinInputHigh(F6);  // GP27
    // F7はすでに上で設定済み

    // ROW_PINSのフローティング防止
    setPinInputHigh(D4);  // GP4
    setPinInputHigh(C6);  // GP5
    setPinInputHigh(E6);  // GP7
    setPinInputHigh(B4);  // GP8
}
#endif

// clang-format off
matrix_row_t matrix_mask[MATRIX_ROWS] = {
    0b01110111,
    0b01110111,
    0b01110111,
    0b11110111,
    0b11110111,
    0b01110111,
    0b01110111,
    0b01110111,
    0b11110111,
    0b11110111,
};
// clang-format on

void keyball_on_adjust_layout(keyball_adjust_t v) {
#ifdef CONSOLE_ENABLE
    uprintf("isLeftHand=%u thisHand=%u\n", (uint8_t)isLeftHand, (uint8_t)(isLeftHand ? 0 : 1));
#endif
#ifdef RGBLIGHT_ENABLE
    // adjust RGBLIGHT's clipping and effect ranges
    uint8_t lednum_this = keyball.this_have_ball ? 34 : 37;
    uint8_t lednum_that = !keyball.that_enable ? 0 : keyball.that_have_ball ? 34 : 37;
    rgblight_set_clipping_range(is_keyboard_left() ? 0 : lednum_that, lednum_this);
    rgblight_set_effect_range(0, lednum_this + lednum_that);
#endif
}
