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
#include "8bitdo_controller.h"
#include <bloopair/controllers/xbox_one_controller.h>

/*
 * The Ultimate 2C Wireless has the Xbox layout (A/B/X/Y, LB/RB, LT/RT, View/Menu/Home),
 * so its input is translated into the Xbox One button bits and the controller is exposed
 * as BLOOPAIR_CONTROLLER_XBOX_ONE. That way the existing Xbox default mapping, Koopair's
 * mapping screen and saved configurations work without any changes to Koopair or the loader.
 *
 * The extra L4/R4 bumpers have no Xbox equivalent and are not reported. They can still be
 * assigned to other buttons on the controller itself.
 */

static const uint32_t dpad_map[8] = {
    BTN(XBOX_ONE_BUTTON_UP),
    BTN(XBOX_ONE_BUTTON_UP)    | BTN(XBOX_ONE_BUTTON_RIGHT),
    BTN(XBOX_ONE_BUTTON_RIGHT),
    BTN(XBOX_ONE_BUTTON_RIGHT) | BTN(XBOX_ONE_BUTTON_DOWN),
    BTN(XBOX_ONE_BUTTON_DOWN),
    BTN(XBOX_ONE_BUTTON_DOWN)  | BTN(XBOX_ONE_BUTTON_LEFT),
    BTN(XBOX_ONE_BUTTON_LEFT),
    BTN(XBOX_ONE_BUTTON_LEFT)  | BTN(XBOX_ONE_BUTTON_UP),
};

static int16_t scaleBitDoStickAxis(uint8_t value)
{
    // The sticks rest at 0x7f, so 0x00 - 0xfe is mapped symmetrically and 0xff is treated like 0xfe
    if (value > BITDO_STICK_CENTER * 2) {
        value = BITDO_STICK_CENTER * 2;
    }

    return remapStickAxis(value, 0, BITDO_STICK_CENTER * 2);
}

void controllerData_8bitdo(Controller* controller, uint8_t* buf, uint16_t len)
{
    BloopairReportBuffer* rep = &controller->reportBuffer;

    if (len < BITDO_INPUT_REPORT_MIN_LEN) {
        return;
    }

    if (buf[0] != BITDO_INPUT_REPORT_ID_BT &&
        buf[0] != BITDO_INPUT_REPORT_ID_LEGACY &&
        buf[0] != BITDO_INPUT_REPORT_ID_USB) {
        DEBUG_PRINT("8BitDo: ignoring report %x len %u\n", buf[0], len);
        return;
    }

    uint8_t hat = buf[BITDO_OFFSET_HAT];
    uint8_t buttons0 = buf[BITDO_OFFSET_BUTTONS_0];
    uint8_t buttons1 = buf[BITDO_OFFSET_BUTTONS_1];

    rep->buttons = 0;

    if (hat < 8)
        rep->buttons |= dpad_map[hat];

    if (buttons0 & BITDO_BUTTON_A)
        rep->buttons |= BTN(XBOX_ONE_BUTTON_A);
    if (buttons0 & BITDO_BUTTON_B)
        rep->buttons |= BTN(XBOX_ONE_BUTTON_B);
    if (buttons0 & BITDO_BUTTON_X)
        rep->buttons |= BTN(XBOX_ONE_BUTTON_X);
    if (buttons0 & BITDO_BUTTON_Y)
        rep->buttons |= BTN(XBOX_ONE_BUTTON_Y);
    if (buttons0 & BITDO_BUTTON_LB)
        rep->buttons |= BTN(XBOX_ONE_TRIGGER_LB);
    if (buttons0 & BITDO_BUTTON_RB)
        rep->buttons |= BTN(XBOX_ONE_TRIGGER_RB);

    if (buttons1 & BITDO_BUTTON_VIEW)
        rep->buttons |= BTN(XBOX_ONE_BUTTON_VIEW);
    if (buttons1 & BITDO_BUTTON_MENU)
        rep->buttons |= BTN(XBOX_ONE_BUTTON_MENU);
    if (buttons1 & BITDO_BUTTON_HOME)
        rep->buttons |= BTN(XBOX_ONE_BUTTON_XBOX);
    if (buttons1 & BITDO_BUTTON_L3)
        rep->buttons |= BTN(XBOX_ONE_BUTTON_LSTICK);
    if (buttons1 & BITDO_BUTTON_R3)
        rep->buttons |= BTN(XBOX_ONE_BUTTON_RSTICK);

    if (buf[BITDO_OFFSET_LEFT_TRIGGER] > BITDO_TRIGGER_THRESHOLD)
        rep->buttons |= BTN(XBOX_ONE_TRIGGER_L);
    if (buf[BITDO_OFFSET_RIGHT_TRIGGER] > BITDO_TRIGGER_THRESHOLD)
        rep->buttons |= BTN(XBOX_ONE_TRIGGER_R);

    rep->left_stick_x = scaleBitDoStickAxis(buf[BITDO_OFFSET_LEFT_STICK_X]);
    rep->left_stick_y = scaleBitDoStickAxis(buf[BITDO_OFFSET_LEFT_STICK_Y]);
    rep->right_stick_x = scaleBitDoStickAxis(buf[BITDO_OFFSET_RIGHT_STICK_X]);
    rep->right_stick_y = scaleBitDoStickAxis(buf[BITDO_OFFSET_RIGHT_STICK_Y]);

    if (!controller->isReady) {
        controller->isReady = 1;
    }
}

void controllerDeinit_8bitdo(Controller* controller)
{
}

void controllerInit_8bitdo(Controller* controller)
{
    controller->setPlayerLed = NULL;
    // The controller doesn't support rumble in Bluetooth mode
    controller->rumble = NULL;
    controller->data = controllerData_8bitdo;
    controller->deinit = controllerDeinit_8bitdo;
    controller->update = NULL;

    // Updated through the BLE battery service
    controller->battery = 4;
    controller->isCharging = 0;

    controller->type = BLOOPAIR_CONTROLLER_XBOX_ONE;
    Configuration_GetAll(controller->type, controller->bda,
        &controller->commonConfig, &controller->mapping,
        &controller->customConfig, &controller->customConfigSize);
}
