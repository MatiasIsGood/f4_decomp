// src/f4staging/f4blk_140650000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1406599a0
namespace f4m_1406599a0 {
struct RefObj {
    virtual void Unused() = 0;
    virtual void DeleteThis() = 0;
    uint32_t refCount;
};

struct NullRef {
    RefObj* p;
    NullRef() : p(0) {}
};

class SunBase_FUN_140658b80 {
public:
    SunBase_FUN_140658b80();
    virtual ~SunBase_FUN_140658b80();
};

static inline void Release(RefObj*& slot)
{
    RefObj* old = slot;
    if (old) {
        slot = 0;
        uint32_t n = _InterlockedDecrement((long*)&old->refCount);
        if (n == 0)
            old->DeleteThis();
    }
}

class Sun : public SunBase_FUN_140658b80 {
public:
    Sun();
    virtual ~Sun();

    RefObj* texture08;
    NullRef unk10;
    NullRef unk18;
    NullRef unk20;
    NullRef unk28;
    NullRef unk30;
    NullRef unk38;
    NullRef unk40;
    uint32_t unk48;
    uint8_t unk4c;
    NullRef unk50;
};

Sun::Sun()

{
    Release(texture08);
    Release(unk10.p);
    Release(unk18.p);
    Release(unk20.p);
    Release(unk28.p);
    Release(unk30.p);
    Release(unk38.p);
    Release(unk40.p);
    unk48 = 0;
    unk4c = 0;
}
}   // namespace f4m_1406599a0
