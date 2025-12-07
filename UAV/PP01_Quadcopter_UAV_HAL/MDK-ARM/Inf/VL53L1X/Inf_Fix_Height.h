#ifndef __INF_FIX_HEIGHT_H__
#define __INF_FIX_HEIGHT_H__

#include "vl53l1_platform.h"
#include "VL53L1X_api.h"
#include "vl53l1_types.h"
#include "VL53L1X_calibration.h"

void Inf_Fix_Height_Init(void);

void Inf_Fix_Height_Get_Distance(uint16_t *distance);

#endif /* __INF_FIX_HEIGHT_H__ */
