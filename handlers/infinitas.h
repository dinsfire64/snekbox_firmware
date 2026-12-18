#ifndef _INFINITAS_H_
#define _INFINITAS_H_

#include <stdint.h>

#include "tusb.h"

#include "common_types.h"

#define INFINITAS_VID 0x1ccf
#define INFINITAS_PID 0x8048

#define INFINITAS_REPORT_ID 0x01

// NOTE: sending a CONFIG_SET_PROTOCOL to the phoenixwan device kills the gamepad output.
// please ensure CFG_TUH_HID_SET_PROTOCOL_ON_ENUM is 0 in tusb_config.
// see: https://github.com/hathach/tinyusb/pull/3558

#pragma pack(push, 1)

// decoded using hidrdd
typedef struct
{
    uint8_t reportId;

    uint8_t iidx_btn_01 : 1;
    uint8_t iidx_btn_02 : 1;
    uint8_t iidx_btn_03 : 1;
    uint8_t iidx_btn_04 : 1;
    uint8_t iidx_btn_05 : 1;
    uint8_t iidx_btn_06 : 1;
    uint8_t iidx_btn_07 : 1;
    uint8_t : 1;

    uint8_t iidx_btn_start : 1;
    uint8_t iidx_btn_select : 1;
    uint8_t : 1;
    uint8_t : 1;
    uint8_t iidx_turntable_cw : 1;  // arcin feature
    uint8_t iidx_turntable_ccw : 1; // arcin feature
    uint8_t : 1;
    uint8_t : 1;

    uint8_t iidx_turntable;

    uint8_t GD_GamepadY;

} INFINITAS_report_t;

typedef struct
{
    // No REPORT ID byte
    uint8_t turntable;

    uint8_t : 8;

    uint8_t B1 : 1;
    uint8_t B2 : 1;
    uint8_t B3 : 1;
    uint8_t B4 : 1;
    uint8_t B5 : 1;
    uint8_t B6 : 1;
    uint8_t B7 : 1;
    uint8_t : 1;

    uint8_t E1 : 1;
    uint8_t E2 : 1;
    uint8_t E3 : 1;
    uint8_t E4 : 1;
    uint8_t : 1;
    uint8_t : 1;
    uint8_t : 1;
    uint8_t : 1;

    uint8_t : 8;

} PHOENIXWAN_report_t;

typedef struct
{
    uint8_t report_id;

    union {
        uint32_t buttons;

        struct
        {
            // player buttons
            uint32_t B1 : 1;
            uint32_t B2 : 1;
            uint32_t B3 : 1;
            uint32_t B4 : 1;
            uint32_t B5 : 1;
            uint32_t B6 : 1;
            uint32_t B7 : 1;

            // menu buttons
            uint32_t B8 : 1;
            uint32_t B9 : 1;
            uint32_t B10 : 1;

            // unmapped
            uint32_t B11 : 1;
            uint32_t B12 : 1;
            uint32_t B13 : 1;
            uint32_t B14 : 1;
            uint32_t B15 : 1;
            uint32_t B16 : 1;
            uint32_t B17 : 1;
            uint32_t B18 : 1;
            uint32_t B19 : 1;
            uint32_t B20 : 1;
            uint32_t B21 : 1;
            uint32_t B22 : 1;
            uint32_t B23 : 1;
            uint32_t B24 : 1;
            uint32_t B25 : 1;
            uint32_t B26 : 1;
            uint32_t B27 : 1;
            uint32_t B28 : 1;
            uint32_t B29 : 1;
            uint32_t B30 : 1;
            uint32_t B31 : 1;
            uint32_t B32 : 1;
        };
    };

    // turntable
    int16_t X;

    // unused
    int16_t Y;
    int16_t Rx;
    int16_t Ry;

    int8_t Z;
    int8_t Rz;

    uint8_t Hat1 : 4;
    uint8_t Hat2 : 4;

} YuanConInputReport;

_Static_assert(sizeof(YuanConInputReport) == 16, "Invalid YuanCon input report size");

#pragma pack(pop)

bool is_INFINITAS(uint8_t dev_addr);

void processINFINITAS(uint8_t const *report, uint16_t len);

#endif