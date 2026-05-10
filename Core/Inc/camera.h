#ifndef __CAMERA_H
#define __CAMERA_H

#ifdef __cplusplus
 extern "C" {
#endif

#include <stdint.h>

/**
  * @brief  Camera driver structure definition
  */
typedef struct
{
  void     (*Init)(uint16_t, uint32_t);
  uint16_t (*ReadID)(uint16_t);
  void     (*Config)(uint16_t, uint32_t, uint8_t, uint32_t);
}CAMERA_DrvTypeDef;

/**
  * @brief  Camera Resolutions
  */
#define CAMERA_R160x120                 ((uint32_t)0x0000)  /* QQVGA */
#define CAMERA_R320x240                 ((uint32_t)0x0100)  /* QVGA  */
#define CAMERA_R480x272                 ((uint32_t)0x0200)  /* 480x272 */
#define CAMERA_R640x480                 ((uint32_t)0x0300)  /* VGA   */

/**
  * @brief  Camera Features
  */
#define CAMERA_CONTRAST_BRIGHTNESS      0x00
#define CAMERA_BLACK_WHITE              0x01
#define CAMERA_COLOR_EFFECT             0x02

/**
  * @brief  Camera Black & White Modes
  */
#define CAMERA_BLACK_WHITE_NORMAL       0x00
#define CAMERA_BLACK_WHITE_BW           0x01
#define CAMERA_BLACK_WHITE_NEGATIVE     0x02
#define CAMERA_BLACK_WHITE_BW_NEGATIVE  0x03

/**
  * @brief  Camera Color Effects
  */
#define CAMERA_COLOR_EFFECT_NONE        0x00
#define CAMERA_COLOR_EFFECT_BLUE        0x01
#define CAMERA_COLOR_EFFECT_GREEN       0x02
#define CAMERA_COLOR_EFFECT_RED         0x03
#define CAMERA_COLOR_EFFECT_ANTIQUE     0x04

/**
  * @brief  Camera Brightness Levels
  */
#define CAMERA_BRIGHTNESS_LEVEL0        0x00
#define CAMERA_BRIGHTNESS_LEVEL1        0x01
#define CAMERA_BRIGHTNESS_LEVEL2        0x02
#define CAMERA_BRIGHTNESS_LEVEL3        0x03
#define CAMERA_BRIGHTNESS_LEVEL4        0x04

/**
  * @brief  Camera Contrast Levels
  */
#define CAMERA_CONTRAST_LEVEL0          0x00
#define CAMERA_CONTRAST_LEVEL1          0x01
#define CAMERA_CONTRAST_LEVEL2          0x02
#define CAMERA_CONTRAST_LEVEL3          0x03
#define CAMERA_CONTRAST_LEVEL4          0x04

#ifdef __cplusplus
}
#endif

#endif /* __CAMERA_H */
