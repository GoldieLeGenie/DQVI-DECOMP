#ifndef RTC_INTERNAL_H
#define RTC_INTERNAL_H

#include <nitro/types.h>
#include <nitro/rtc.h>

BOOL func_020103ec(void); /* read the raw time (PXI command 0x12) */
BOOL func_020103f8(void); /* write the raw status 2 (PXI command 0x27) */
u32  func_02010424(const RTCDate* date); /* day of the week */

#endif
