#include "paduex_u.h"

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
