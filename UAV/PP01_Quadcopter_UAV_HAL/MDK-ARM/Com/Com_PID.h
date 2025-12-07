#ifndef __COM_PID_H__
#define __COM_PID_H__

#include "Com_Types.h"

void Com_PID_Calculate(PID_Struct *pid, float dt);

void Com_PID_Cascade(PID_Struct *outter, PID_Struct *inner, float dt);

#endif /* __COM_PID_H__ */
