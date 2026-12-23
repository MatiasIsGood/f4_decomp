// src/f4staging/f4blk_141130000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14113bf40
namespace f4m_14113bf40 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
};

void FUN_14108bbf0(unsigned __int64, unsigned __int64);

void FUN_14113bf40(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_14108bbf0(auiArg1, apThis->u0);
	FUN_14108bbf0(auiArg1, apThis->u8);
	FUN_14108bbf0(auiArg1, apThis->u10);
	FUN_14108bbf0(auiArg1, apThis->u18);
	FUN_14108bbf0(auiArg1, apThis->u20);
}
}   // namespace f4m_14113bf40

// @f4 0x14113bfa0
namespace f4m_14113bfa0 {
extern "C" void FUN_14113ac00(void* self);
extern "C" void* FUN_14108b190(void* self);

struct RefCounted_14113bfa0 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls_14113bfa0 {
    uint8_t unk00[0x10];
    void* unk10;
    void* unk18;
    void* unk20;
};

static inline void AssignRef_14113bfa0(void** slot, void* ptr)
{
    void* old = *slot;
    if (old != ptr) {
        if (ptr != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_14113bfa0*>(ptr)->refCount);
        }
        *slot = ptr;
        if (old != nullptr) {
            long val = _InterlockedDecrement(&reinterpret_cast<RefCounted_14113bfa0*>(old)->refCount);
            if (val == 0) {
                void** vtbl = *reinterpret_cast<void***>(old);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(old);
            }
        }
    }
}

extern "C" void FUN_14113bfa0(Cls_14113bfa0* self, void* arg)
{
    FUN_14113ac00(self);
    void* p1 = FUN_14108b190(arg);
    AssignRef_14113bfa0(&self->unk10, p1);
    void* p2 = FUN_14108b190(arg);
    AssignRef_14113bfa0(&self->unk18, p2);
    void* p3 = FUN_14108b190(arg);
    AssignRef_14113bfa0(&self->unk20, p3);
}
}   // namespace f4m_14113bfa0
