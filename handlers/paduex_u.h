#ifndef _PADUEX_U_H_
#define _PADUEX_U_H_

#include <stdint.h>

#include "tusb.h"

#include "common_types.h"

#define PADUEX_U_VID 0x4D47
#define PADUEX_U_PID 0x5772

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

#pragma pack(pop)

bool is_PADUEX_U(uint8_t dev_addr);

void processPADUEX_U(uint8_t const *report, uint16_t len);

#endif
