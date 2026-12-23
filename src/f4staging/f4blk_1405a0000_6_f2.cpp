// src/f4staging/f4blk_1405a0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1405a60f0
namespace f4m_1405a60f0 {
// An object with a timeout stamp at +0xf8; the stamp holds either a recent
// time value or the negative sentinel.  src: reasoned name
struct TimedObject {
    char pad00[0xf8];
    float stamp;  // +0xf8
};

// The current 1.0-scale value and the 300.0 limit used by the timeout test.
// src: reasoned name
extern "C" float DAT_145ac7a08;
extern "C" float DAT_14371bb10;

// The manager inspected by FUN_140dfe470.  src: reasoned name
extern "C" void* DAT_145aa4388;

extern "C" bool FUN_1405a5510(TimedObject* self);
extern "C" void* FUN_140dfe470(void* manager);

// Reports whether the object may act: the negative sentinel means never, a
// recent stamp means yes, and an expired one is checked against the manager.
// A failed check restamps the object so it stays disabled.  src: reasoned name
extern "C" bool FUN_1405a60f0(TimedObject* self)
{
    if (self->stamp == -3.4028234663852886e+38f)
        return false;

    if (!(FUN_1405a5510(self) && (DAT_145ac7a08 - self->stamp) < DAT_14371bb10)) {
        if (FUN_140dfe470(DAT_145aa4388) != NULL)
            return true;
        self->stamp = -3.4028234663852886e+38f;
        return false;
    }
    return true;
}
}   // namespace f4m_1405a60f0
