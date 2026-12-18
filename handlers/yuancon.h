#ifndef _YUANCON_H_
#define _YUANCON_H_

#include <stdint.h>

#include "tusb.h"

#include "common_types.h"

#define PADUEX_U_VID 0x4D47
#define PADUEX_U_PID 0x5772

#define TASSA_BOARD_VID 0x5F73
#define TASSA_BOARD_PID 0x0011

#define TASSA_REPORT_ID 0x02

#pragma pack(push, 1)

typedef struct
{
    uint8_t __axis_y;  // Axis Y (Unused)
    uint8_t __axis_x;  // Axis X (Unused)
    uint8_t __axis_ry; // Axis RY (Unused)
    uint8_t __axis_rx; // Axis RX (Unused)
    uint8_t __axis_rz; // Axis RZ (Unused)
    uint8_t __axis_z;  // Axis Z (Unused)

    uint8_t __b1 : 1;             // Button 1 (Unused)
    uint8_t up : 1;               // Button 2
    uint8_t __b3 : 1;             // Button 3 (Unused)
    uint8_t right : 1;            // Button 4
    uint8_t __b5 : 1;             // Button 5 (Unused)
    uint8_t down : 1;             // Button 6
    uint8_t __b7 : 1;             // Button 7 (Unused)
    uint8_t left : 1;             // Button 8
    uint32_t __buttons_rest : 24; // Buttons 9-32 (Unused)

    uint8_t __hat : 4; // Hat switch (Unused)

    uint8_t __padding : 4; // Padding
} paduex_u_hid_report_t;

typedef struct
{
    uint8_t report_id;

    uint8_t button_1 : 1;
    uint8_t button_2 : 1;
    uint8_t button_3 : 1;
    uint8_t button_4 : 1;
    uint8_t button_5 : 1;
    uint8_t button_6 : 1;
    uint8_t button_7 : 1;
    uint8_t button_8 : 1;

    uint8_t button_9 : 1;
    uint8_t button_10 : 1;
    uint8_t button_11 : 1;
    uint8_t button_12 : 1;
    uint8_t button_13 : 1;
    uint8_t __buttons_14_16 : 3;

    uint8_t __buttons_17_21 : 5;
    uint8_t __padding_1 : 3;
    uint8_t __padding_2;
    uint8_t __axis_x;
    uint8_t __axis_y;
} tassa_board_hid_report_t;

#pragma pack(pop)

bool is_PADUEX_U(uint8_t dev_addr);
bool is_TASSA_BOARD(uint8_t dev_addr);

void processPADUEX_U(uint8_t const *report, uint16_t len);
void processTASSA_BOARD(uint8_t const *report, uint16_t len);

#endif
