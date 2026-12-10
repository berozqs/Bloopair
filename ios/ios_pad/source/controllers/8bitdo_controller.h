/*
 *   Copyright (C) 2026 Bloopair contributors
 *
 *   This program is free software: you can redistribute it and/or modify
 *   it under the terms of the GNU General Public License as published by
 *   the Free Software Foundation, either version 2 of the License, or
 *   (at your option) any later version.
 *
 *   This program is distributed in the hope that it will be useful,
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *   GNU General Public License for more details.
 *
 *   You should have received a copy of the GNU General Public License
 *   along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */
#pragma once
#include <controllers.h>

/*
 * 8BitDo Ultimate 2C Wireless in Bluetooth (BLE) mode, VID 0x2dc8 / PID 0x301b.
 *
 * The input report layout is the one SDL's HIDAPI 8BitDo driver uses for this
 * controller over Bluetooth (HIDAPI_Driver8BitDo_HandleStatePacket):
 *
 *   [0]    report id (0x01, 0x03 or 0x04)
 *   [1]    d-pad hat (0 = up, clockwise up to 7 = up-left, anything else = centered)
 *   [2]    left stick X  (0x00 - 0xff, centered at 0x7f)
 *   [3]    left stick Y  (0x00 = up)
 *   [4]    right stick X
 *   [5]    right stick Y (0x00 = up)
 *   [6]    right trigger (0x00 - 0xff)
 *   [7]    left trigger  (0x00 - 0xff)
 *   [8]    A 0x01, B 0x02, L4 0x04, X 0x08, Y 0x10, R4 0x20, LB 0x40, RB 0x80
 *   [9]    View 0x04, Menu 0x08, Home 0x10, L3 0x20, R3 0x40
 *
 * This matches the controller's HID report map (report 1: hat, X/Y/Z/Rz, accelerator/brake,
 * 16 buttons, battery) and was verified on hardware. Buttons 9/10 (0x01/0x02 in byte [9]) are
 * digital versions of the triggers and are ignored in favor of the analog values.
 *
 * Raw bytes are read instead of using bitfields, so the layout doesn't depend
 * on the endianness of the IOP.
 */

#define BITDO_INPUT_REPORT_ID_BT        0x01
#define BITDO_INPUT_REPORT_ID_LEGACY    0x03
#define BITDO_INPUT_REPORT_ID_USB       0x04

#define BITDO_INPUT_REPORT_MIN_LEN      10

#define BITDO_OFFSET_HAT                1
#define BITDO_OFFSET_LEFT_STICK_X       2
#define BITDO_OFFSET_LEFT_STICK_Y       3
#define BITDO_OFFSET_RIGHT_STICK_X      4
#define BITDO_OFFSET_RIGHT_STICK_Y      5
#define BITDO_OFFSET_RIGHT_TRIGGER      6
#define BITDO_OFFSET_LEFT_TRIGGER       7
#define BITDO_OFFSET_BUTTONS_0          8
#define BITDO_OFFSET_BUTTONS_1          9

// BITDO_OFFSET_BUTTONS_0
#define BITDO_BUTTON_A                  0x01
#define BITDO_BUTTON_B                  0x02
#define BITDO_BUTTON_L4                 0x04
#define BITDO_BUTTON_X                  0x08
#define BITDO_BUTTON_Y                  0x10
#define BITDO_BUTTON_R4                 0x20
#define BITDO_BUTTON_LB                 0x40
#define BITDO_BUTTON_RB                 0x80

// BITDO_OFFSET_BUTTONS_1
#define BITDO_BUTTON_VIEW               0x04
#define BITDO_BUTTON_MENU               0x08
#define BITDO_BUTTON_HOME               0x10
#define BITDO_BUTTON_L3                 0x20
#define BITDO_BUTTON_R3                 0x40

#define BITDO_STICK_CENTER              0x7f
// Analog trigger value above which the trigger counts as pressed
#define BITDO_TRIGGER_THRESHOLD         0x20
