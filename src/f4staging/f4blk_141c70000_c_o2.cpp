// src/f4staging/f4blk_141c70000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141c7c3b0
namespace f4m_141c7c3b0 {
// NiPSysVortexFieldModifier::ProcessClone (vtable slot 32): the clone takes the
// cloned field object when one was made, else keeps the original one.

struct NiObject;

void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
void FUN_141c65080(NiObject* self, void* cloning);

struct CloneMap {
    struct Entry {
        NiObject* key;
        NiObject* value;
        Entry* next;
    };

    bool Lookup(NiObject* k, NiObject*& v) const
    {
        uint32_t hash;
        FUN_141b10830(&hash, (uint64_t)k, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == k) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        Entry* e = result;
        bool ok = e != 0;
        if (ok)
            v = e->value;
        return ok;
    }

    uint32_t pad00;
    uint32_t capacity;  // +0x04
    uint64_t pad08;
    Entry* sentinel;    // +0x10
    uint64_t pad18;
    Entry* entries;     // +0x20
};

struct NiCloningProcess {
    void* pad00;
    CloneMap cloneMap;  // +0x08
};

struct NiPSysVortexFieldModifier {
    char pad00[0x30];
    NiObject* fieldObj; // +0x30
};

void FUN_141c7c3b0(NiPSysVortexFieldModifier* self, NiCloningProcess* cloning)
{
    FUN_141c65080((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    NiPSysVortexFieldModifier* dest = (NiPSysVortexFieldModifier*)clone;
    if (self->fieldObj) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->fieldObj, fieldClone);
        dest->fieldObj = cloned ? fieldClone : self->fieldObj;
    }
}
}   // namespace f4m_141c7c3b0

// @f4 0x141c7c4c0
namespace f4m_141c7c4c0 {
uint64_t FUN_141c80760();

extern unsigned char DAT_142e2cbe8[];
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

uint64_t FUN_141c7c4c0(uint64_t arg1)
{
    FUN_141c80760();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e2cbe8);
    const float value3 = DAT_145c08da0;
    *reinterpret_cast<float*>(arg1 + 0x50) = value3;
    const float value5 = DAT_145c08da4;
    *reinterpret_cast<float*>(arg1 + 0x54) = value5;
    const float value7 = DAT_145c08da8;
    *reinterpret_cast<float*>(arg1 + 0x58) = value7;
    return arg1;
}
}   // namespace f4m_141c7c4c0

// @f4 0x141c7cef0
namespace f4m_141c7cef0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c7bd40();

void FUN_141c7cef0(void)
{
    FUN_141c7bd40();
    return;
}
}   // namespace f4m_141c7cef0

// @f4 0x141c7cf10
namespace f4m_141c7cf10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c65250(void*, int);

void* FUN_141c7cf10(void* apArg1, int apArg2)
{
    FUN_141c65250(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c7cf10

// @f4 0x141c7cf70
namespace f4m_141c7cf70 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c338;

class NiPSysVortexFieldModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysVortexFieldModifier::GetRTTI() const
{
    return &DAT_145c0c338;
}
}   // namespace f4m_141c7cf70
