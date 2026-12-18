#ifndef _HANLDERS_H_
#define _HANLDERS_H_

#include <stdint.h>
#include "common_types.h"

#include "handlers/ds3.h"
#include "handlers/ds4.h"
#include "handlers/ds5.h"
#include "handlers/smx.h"
#include "handlers/xinput_handler.h"
#include "handlers/keyboard.h"
#include "handlers/mouse.h"
#include "handlers/icedragon.h"
#include "handlers/switch_pro.h"
#include "handlers/ltek.h"
#include "handlers/dforce.h"
#include "handlers/infinitas.h"
#include "handlers/generic_softmat.h"
#include "handlers/dual_ps2.h"
#include "handlers/zuiki.h"
#include "handlers/santroller.h"
#include "handlers/b2l.h"
#include "handlers/ddr_grandprix.h"
#include "handlers/arduinokey.h"
#include "handlers/hori.h"
#include "handlers/teensy.h"
#include "handlers/yuancon.h"

#define HANDLER_OUTPUTREPORT_REPEAT_TIME_US (1000 * 1000)

typedef enum
{
    HANDLER_NONE = 0x00,

    HANDLER_DS3,
    HANDLER_DS4,
    HANDLER_DS5,

    HANDLER_SNEK,
    HANDLER_STAC,
    HANDLER_FUSION_HID,

    HANDLER_KEY,
    HANDLER_MOUSE,

    HANDLER_SMX,
    HANDLER_SWITCH_PRO,

    HANDLER_LTEK,
    HANDLER_DFORCE,

    HANDLER_SOFTMAT,
    HANDLER_DUAL_PS2,

    HANDLER_ZUIKI,

    HANDLER_XINPUT,

    HANDLER_SANTROLLER,
    HANDLER_B2L,
    HANDLER_B2LV2,
    HANDLER_B2LV3,
    HANDLER_STAC2,

    HANDLER_DDR_GRANDPRIX,
    HANDLER_INFINITAS,

    HANDLER_ARDUINOKEY,

    HANDLER_HORI_POKKENWIIU,
    HANDLER_TEENSY,
    HANDLER_PADUEX_U,
    HANDLER_TASSA_BOARD,

} handler_type;

handler_type determine_handler(uint8_t dev_addr);

void handlers_task();

void hat_to_local(hid_hat_t hat);
hid_hat_t local_to_hat();

#endif