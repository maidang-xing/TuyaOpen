/**
 * @file board_ex_module.h
 * @brief Board-level extension modules (display / touch / camera) for AC79_DevKitBoard.
 *
 * @copyright Copyright (c) 2021-2026 Tuya Inc. All Rights Reserved.
 */

#ifndef __AC79_BOARD_EX_MODULE_H__
#define __AC79_BOARD_EX_MODULE_H__

#include "tuya_cloud_types.h"

#if defined(ENABLE_MCU8080) && (ENABLE_MCU8080 == 1) && defined(ENABLE_DISPLAY) && (ENABLE_DISPLAY == 1)
#include "tdd_disp_ili9488.h"

#define JIELI_8080_DISPLAY_NAME   "display"
#define JIELI_8080_DISPLAY_WIDTH  320
#define JIELI_8080_DISPLAY_HEIGHT 480
#define JIELI_8080_TE_PIN         TUYA_GPIO_NUM_32
#endif

#if defined(ENABLE_TP) && (ENABLE_TP == 1)
#include "tdd_tp_ft6336.h"
#include "tdd_tp_gt911.h"

#if defined(JIELI_BOARD_TP_RST_SHARED_WITH_LCD) && (JIELI_BOARD_TP_RST_SHARED_WITH_LCD == 1)
#define JIELI_TP_RST_PIN TUYA_GPIO_NUM_MAX
#else
#define JIELI_TP_RST_PIN ((TUYA_GPIO_NUM_E)JIELI_BOARD_TP_RST_PIN)
#endif

#if defined(JIELI_BOARD_TP_SWAP_XY) && (JIELI_BOARD_TP_SWAP_XY == 1)
#define JIELI_TP_SWAP_XY 1
#else
#define JIELI_TP_SWAP_XY 0
#endif

#if defined(JIELI_BOARD_TP_MIRROR_X) && (JIELI_BOARD_TP_MIRROR_X == 1)
#define JIELI_TP_MIRROR_X 1
#else
#define JIELI_TP_MIRROR_X 0
#endif

#if defined(JIELI_BOARD_TP_MIRROR_Y) && (JIELI_BOARD_TP_MIRROR_Y == 1)
#define JIELI_TP_MIRROR_Y 1
#else
#define JIELI_TP_MIRROR_Y 0
#endif
#endif

#if defined(JIELI_BOARD_CAMERA_GC2145) && (JIELI_BOARD_CAMERA_GC2145 == 1)
#include "tdd_camera_dvp.h"
#include "tdd_camera_gc2145.h"

#define JIELI_CAMERA_DEV_NAME "camera"
#define JIELI_CAMERA_ASC      "GC2145 on J1 (DVP)"
#elif defined(JIELI_BOARD_CAMERA_GC0310) && (JIELI_BOARD_CAMERA_GC0310 == 1)
#include "tdd_camera_dvp.h"
#include "tdd_camera_gc0310_spi.h"

#define JIELI_CAMERA_DEV_NAME "camera"
#define JIELI_CAMERA_ASC      "GC0310 on J4 (SPI)"
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Register optional display, touch, and camera modules for AC79_DevKitBoard.
 * @return OPRT_OK on success, or error code.
 */
OPERATE_RET board_register_ex_module(void);

#ifdef __cplusplus
}
#endif

#endif /* __AC79_BOARD_EX_MODULE_H__ */
