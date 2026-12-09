/**
 * @file board_ex_module.c
 * @brief Board-level extension modules (display / camera) for AC792N_Develop_Board.
 *
 * @copyright Copyright (c) 2021-2026 Tuya Inc. All Rights Reserved.
 */

#include "tal_api.h"
#include "board_ex_module.h"

#if defined(ENABLE_MIPI_DSI) && (ENABLE_MIPI_DSI == 1)
static OPERATE_RET __board_register_display(void)
{
    TDD_DISP_MIPI_BOARD_IO_T io;

    memset(&io, 0, sizeof(io));
    io.reset.pin            = BOARD_LCD_RESET_PIN;
    io.reset.active_level   = BOARD_LCD_RESET_ACTIVE_LEVEL;
    io.power.pin            = BOARD_LCD_POWER_PIN;
    io.power.active_level   = TUYA_GPIO_LEVEL_LOW;
    io.bl.type              = TUYA_DISP_BL_TP_GPIO;
    io.bl.gpio.pin          = BOARD_LCD_BL_PIN;
    io.bl.gpio.active_level = BOARD_LCD_BL_ACTIVE_LEVEL;
    io.rotation             = TUYA_DISPLAY_ROTATION_0;
    io.is_swap              = false;
    io.input_decompress     = false;
    io.power_owned_by_tdd   = false;

    return tdd_disp_mipi_st7701s_register((char *)DISPLAY_NAME, &io);
}
#endif

#if defined(ENABLE_MIPI_CSI) && (ENABLE_MIPI_CSI == 1)
static OPERATE_RET __board_register_camera(void)
{
    TDD_CAMERA_MIPI_CSI_CFG_T cam_cfg = {
        .board_cfg = TUYA_MIPI_CSI_BOARD_CFG_INIT_DEFAULT,
        .sensor_cfg =
            {
                .width  = BOARD_CAM_WIDTH,
                .height = BOARD_CAM_HEIGHT,
                .fps    = BOARD_CAM_FPS,
                .format = TUYA_FRAME_FMT_UNKNOWN,
            },
        .max_width          = BOARD_CAM_MAX_WIDTH,
        .max_height         = BOARD_CAM_MAX_HEIGHT,
        .max_fps            = BOARD_CAM_MAX_FPS,
        .supported_raw_fmts = TDL_CAMERA_FMT_YUV422,
        .supported_enc_fmts = 0,
        .allow_dual_stream  = false,
        .pull_fmt           = TUYA_FRAME_FMT_YUV420,
    };

    return tdd_camera_mipi_csi_register((char *)CAMERA_NAME, &cam_cfg);
}
#endif

#if 0
#if defined(ENABLE_DVP) && (ENABLE_DVP == 1)
static OPERATE_RET __board_register_dvp_camera(void)
{
    TDD_DVP_SR_CFG_T dvp_cfg = {
        .usr_cfg =
            {
                .pwr = {.pin = TUYA_GPIO_NUM_MAX},
                .rst = {.pin = TUYA_GPIO_NUM_MAX},
                .i2c = {.port = TUYA_I2C_NUM_MAX, .clk = TUYA_GPIO_NUM_MAX, .sda = TUYA_GPIO_NUM_MAX},
                .clk = 24000000,
            },
        .max_fps    = 30,
        .max_width  = 1280,
        .max_height = 800,
        .fmt        = TUYA_FRAME_FMT_YUV422,
    };
    TDD_DVP_SR_INTFS_T dvp_intfs = {0};

    return tdl_camera_dvp_device_register((char *)CAMERA_NAME, &dvp_cfg, &dvp_intfs);
}
#endif
#endif

OPERATE_RET board_register_ex_module(void)
{
    OPERATE_RET ret = OPRT_OK;

#if defined(ENABLE_MIPI_DSI) && (ENABLE_MIPI_DSI == 1)
    ret = __board_register_display();
    if (ret != OPRT_OK) {
        return ret;
    }
#endif

#if defined(ENABLE_MIPI_CSI) && (ENABLE_MIPI_CSI == 1)
    ret = __board_register_camera();
    if (ret != OPRT_OK) {
        return ret;
    }
#endif

#if 0
#if defined(ENABLE_DVP) && (ENABLE_DVP == 1)
    ret = __board_register_dvp_camera();
    if (ret != OPRT_OK) {
        return ret;
    }
#endif
#endif

    return ret;
}
