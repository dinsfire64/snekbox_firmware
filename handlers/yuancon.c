#include "yuancon.h"

bool is_PADUEX_U(uint8_t dev_addr)
{
    uint16_t vid, pid;
    tuh_vid_pid_get(dev_addr, &vid, &pid);

    return (vid == PADUEX_U_VID && pid == PADUEX_U_PID);
}

void processPADUEX_U(uint8_t const *report, uint16_t len)
{
    if (len >= sizeof(paduex_u_hid_report_t))
    {
        // No report ID for this device
        paduex_u_hid_report_t paduex_state = {0};
        memcpy(&paduex_state, report, sizeof(paduex_state));
        reset_report();

        input_report.short_report.dpad_up = paduex_state.up;
        input_report.short_report.dpad_right = paduex_state.right;
        input_report.short_report.dpad_down = paduex_state.down;
        input_report.short_report.dpad_left = paduex_state.left;
    }
}

bool is_TASSA_BOARD(uint8_t dev_addr)
{
    uint16_t vid, pid;
    tuh_vid_pid_get(dev_addr, &vid, &pid);

    return (vid == TASSA_BOARD_VID && pid == TASSA_BOARD_PID);
}

void processTASSA_BOARD(uint8_t const *report, uint16_t len)
{
    if (len < sizeof(tassa_board_hid_report_t) || report[0] != TASSA_REPORT_ID)
    {
        return;
    }

    tassa_board_hid_report_t buttons = {0};
    memcpy(&buttons, report, sizeof(buttons));
    reset_report();

    // Pop'n buttons 1-9:
    input_report.short_report.controller_type = SPECIAL_CONTROLLER_POPN;

    // 1 -> 9 (1 is bottom left, alternating down up down up)
    // see: https://www2.gvsu.edu/brittedg/pnmcontroller.pdf
    // triangle, circle, r1, cross, l1, square, r2, up dpad, l2

    input_report.short_report.btn_north = buttons.button_1;
    input_report.short_report.btn_east = buttons.button_2;
    input_report.short_report.r1 = buttons.button_3;
    input_report.short_report.btn_south = buttons.button_4;
    input_report.short_report.l1 = buttons.button_5;
    input_report.short_report.btn_west = buttons.button_6;
    input_report.short_report.r2 = buttons.button_7;
    input_report.short_report.dpad_up = buttons.button_8;
    input_report.short_report.l2 = buttons.button_9;

    // Pop-Kun 10/11 and side buttons 12/13 act as Start/Select.
    input_report.short_report.start = buttons.button_10 || buttons.button_12;
    input_report.short_report.select = buttons.button_11 || buttons.button_13;
}
