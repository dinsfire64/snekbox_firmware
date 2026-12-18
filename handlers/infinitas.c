#include "infinitas.h"

static char phoenixwan_prod_string[] = "Controller INF&BMS";
static char yuancon_prod_string[] = "YuanCon";

bool isPhoenixWan = false;
bool isYuanCon = false;

bool is_INFINITAS(uint8_t dev_addr)
{
    uint16_t vid, pid;
    tuh_vid_pid_get(dev_addr, &vid, &pid);

    bool isInf = (vid == INFINITAS_VID && pid == INFINITAS_PID);

    isPhoenixWan = false;
    isYuanCon = false;

    if (isInf)
    {
        // since a lot of controllers use the konami vid/pid for this controller
        // use string comparison to find specific ones.
        isPhoenixWan = strcmp(current_device.product_str, phoenixwan_prod_string) == 0;
        isYuanCon = strcmp(current_device.product_str, yuancon_prod_string) == 0;
    }

    return isInf;
}

static bool have_previous_x = false;
static uint16_t previous_x;
static uint8_t encoder_position = 128;

// helper method to convert the signed encoder value * 100 counts into my local unsigned axis_rx value.
static uint8_t yuancon_encoder_position(int16_t x)
{
    uint16_t current_x = (uint16_t)x;

    if (have_previous_x)
    {
        // Subtract modulo 65536, then interpret the shortest signed change.
        int32_t change = (uint16_t)(current_x - previous_x);
        if (change >= 32768)
            change -= 65536;

        if (change % 100 == 0)
            encoder_position += change / 100;
        // An irregular change, such as the firmware resetting its count,
        // establishes a new baseline without creating a false click.
    }

    previous_x = current_x;
    have_previous_x = true;
    return encoder_position;
}

void processINFINITAS(uint8_t const *report, uint16_t len)
{
    if (isYuanCon && len == sizeof(YuanConInputReport))
    {
        YuanConInputReport new_YUANCON_state = {0};
        memcpy(&new_YUANCON_state, report, sizeof(new_YUANCON_state));

        reset_report();

        input_report.short_report.controller_type = SPECIAL_CONTROLLER_IIDX;

        // store the analog turn table value here
        // ps2 code will turn it into up/down.
        input_report.short_report.axis_rx = yuancon_encoder_position(new_YUANCON_state.X);

        input_report.short_report.btn_west = new_YUANCON_state.B1;
        input_report.short_report.l1 = new_YUANCON_state.B2;
        input_report.short_report.btn_south = new_YUANCON_state.B3;
        input_report.short_report.r1 = new_YUANCON_state.B4;
        input_report.short_report.btn_east = new_YUANCON_state.B5;
        input_report.short_report.l2 = new_YUANCON_state.B6;
        input_report.short_report.dpad_left = new_YUANCON_state.B7;

        input_report.short_report.start = new_YUANCON_state.B8;
        input_report.short_report.select = new_YUANCON_state.B10;
    }
    if (isPhoenixWan && len == sizeof(PHOENIXWAN_report_t))
    {
        // no report id.
        PHOENIXWAN_report_t new_PHOENIXWAN_state = {0};
        memcpy(&new_PHOENIXWAN_state, report, sizeof(new_PHOENIXWAN_state));

        reset_report();

        input_report.short_report.controller_type = SPECIAL_CONTROLLER_IIDX;

        // store the analog turn table value here
        // ps2 code will turn it into up/down.
        input_report.short_report.axis_rx = new_PHOENIXWAN_state.turntable;

        input_report.short_report.btn_west = new_PHOENIXWAN_state.B1;
        input_report.short_report.l1 = new_PHOENIXWAN_state.B2;
        input_report.short_report.btn_south = new_PHOENIXWAN_state.B3;
        input_report.short_report.r1 = new_PHOENIXWAN_state.B4;
        input_report.short_report.btn_east = new_PHOENIXWAN_state.B5;
        input_report.short_report.l2 = new_PHOENIXWAN_state.B6;
        input_report.short_report.dpad_left = new_PHOENIXWAN_state.B7;

        input_report.short_report.start = new_PHOENIXWAN_state.E1;
        input_report.short_report.select = new_PHOENIXWAN_state.E2;
    }
    else if (len == sizeof(INFINITAS_report_t) && report[0] == INFINITAS_REPORT_ID)
    {
        INFINITAS_report_t new_INFINITAS_state = {0};
        memcpy(&new_INFINITAS_state, report, sizeof(new_INFINITAS_state));

        reset_report();

        input_report.short_report.controller_type = SPECIAL_CONTROLLER_IIDX;

        // store the analog turn table value here
        // ps2 code will turn it into up/down.
        input_report.short_report.axis_rx = new_INFINITAS_state.iidx_turntable;

        input_report.short_report.btn_west = new_INFINITAS_state.iidx_btn_01;
        input_report.short_report.l1 = new_INFINITAS_state.iidx_btn_02;
        input_report.short_report.btn_south = new_INFINITAS_state.iidx_btn_03;
        input_report.short_report.r1 = new_INFINITAS_state.iidx_btn_04;
        input_report.short_report.btn_east = new_INFINITAS_state.iidx_btn_05;
        input_report.short_report.l2 = new_INFINITAS_state.iidx_btn_06;
        input_report.short_report.dpad_left = new_INFINITAS_state.iidx_btn_07;

        input_report.short_report.start = new_INFINITAS_state.iidx_btn_start;
        input_report.short_report.select = new_INFINITAS_state.iidx_btn_select;

        // debugging/testing
        // input_report.short_report.l2 = new_INFINITAS_state.iidx_turntable_cw;
        // input_report.short_report.l1 = new_INFINITAS_state.iidx_turntable_ccw;
    }
}
