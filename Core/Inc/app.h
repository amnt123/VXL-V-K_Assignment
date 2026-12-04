#ifndef CO3009_APP_H
#define CO3009_APP_H

#include <stdbool.h>
#include "global.h"

bool app_start(void); /* after SCH_Init, before enabling TIM2 */
void app_enter(Mode mode);

#endif
