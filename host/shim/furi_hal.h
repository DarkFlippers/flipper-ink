#pragma once
#include <stdbool.h>
#define FuriHalRtcFlagHandOrient 0
static inline bool furi_hal_rtc_is_flag_set(int flag) {
    (void)flag;
    return false;
}
