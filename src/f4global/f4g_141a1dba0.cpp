#include "f4_common.h"
#include <string.h>

namespace hkbInternal {
namespace hks {
class BytecodeWriter;
}
}
namespace hkbInternal {
namespace hks {
class BytecodeWriter {
protected:
    void dumpInt(int);
    void dumpBlock(void const *, unsigned __int64);
    void dumpHeader();
};
}
}

extern const char DAT_142df4050[];
extern uint8_t DAT_142df6914;
extern uint8_t DAT_142df699c;

inline int IsLittle(uint8_t *self)
{
    if (*(int *)(self + 0x1c) == 0) {
        return 1;
    }
    return 0;
}

// src: PC_PDB_2019 0x141a1dba0
void hkbInternal::hks::BytecodeWriter::dumpHeader()
{
    uint8_t *self = (uint8_t *)this;
    char h[14];

    memcpy(h, DAT_142df4050, 4);
    h[4] = 0x51;
    h[5] = 0x0e;
    h[6] = IsLittle(self);
    h[7] = 4;
    h[8] = 8;
    h[9] = 4;
    h[10] = 4;
    h[11] = 0;
    h[12] = 3;
    h[13] = *(int *)(*(int64_t *)(*(int64_t *)self + 0x10) + 0x1c0) != 0;
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpBlock((void const *)((uint8_t *)h), 0xe);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(0xd);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(0);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(5);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpBlock((void const *)(&DAT_142df6914), 5);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(1);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(9);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpBlock((void const *)((uint8_t *)("TBOOLEAN")), 9);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(2);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(0xf);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpBlock((void const *)((uint8_t *)("TLIGHTUSERDATA")), 0xf);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(3);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(8);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpBlock((void const *)((uint8_t *)("TNUMBER")), 8);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(4);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(8);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpBlock((void const *)((uint8_t *)("TSTRING")), 8);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(5);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(7);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpBlock((void const *)((uint8_t *)("TTABLE")), 7);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(6);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(10);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpBlock((void const *)((uint8_t *)("TFUNCTION")), 10);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(7);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(10);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpBlock((void const *)((uint8_t *)("TUSERDATA")), 10);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(8);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(8);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpBlock((void const *)((uint8_t *)("TTHREAD")), 8);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(9);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(0xb);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpBlock((void const *)((uint8_t *)("TIFUNCTION")), 0xb);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(10);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(0xb);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpBlock((void const *)((uint8_t *)("TCFUNCTION")), 0xb);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(0xb);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(6);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpBlock((void const *)(&DAT_142df699c), 6);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(0xc);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpInt(8);
    ((::hkbInternal::hks::BytecodeWriter *)(self))->dumpBlock((void const *)((uint8_t *)("TSTRUCT")), 8);
    return;
}
