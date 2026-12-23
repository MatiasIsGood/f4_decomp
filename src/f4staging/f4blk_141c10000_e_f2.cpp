// src/f4staging/f4blk_141c10000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141c1e130
namespace f4m_141c1e130 {
class ScaleHolder {
public:
    bool IsScaleSet();

    uint8_t pad0[0x18];
    float scale;
    uint8_t pad1c[0x4];
    void* owner;
};

bool ScaleHolder::IsScaleSet()
{
    if (owner != nullptr)
    {
        return false;
    }
    if (-3.402823466e+38f == scale)
    {
        return false;
    }
    return true;
}
}   // namespace f4m_141c1e130

// @f4 0x141c1e160
namespace f4m_141c1e160 {
extern float DAT_142e1f30c;


inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

struct KeyData_141c1e160
{
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
    char pad0c[4];
    uint32_t count;             // 0x10
    char pad14[4];
    char* keys;                 // 0x18
    uint32_t keyType;           // 0x20
    uint8_t keySize;            // 0x24
};

struct DataPtr_141c1e160
{
    KeyData_141c1e160* p;
    void Reset()
    {
        KeyData_141c1e160* old = p;
        p = 0;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
};

struct Interpolator_141c1e160
{
    char pad00[0x18];
    float value;                // 0x18
    char pad1c[4];
    DataPtr_141c1e160 data;     // 0x20
};

void FUN_141c1e160(Interpolator_141c1e160* self)
{
    KeyData_141c1e160* data = self->data.p;
    if (!data)
        return;
    uint32_t count = data->count;
    uint32_t type = data->keyType;
    uint8_t size = data->keySize;
    char* keys = data->keys;
    if (count == 0)
    {
        self->data.Reset();
        self->value = DAT_142e1f30c;
        return;
    }
    float first = *(float*)(keys + 4);
    if (count != 1)
    {
        if (((type - 1) & ~4u) != 0)
            return;
        bool same = true;
        uint32_t i = 1;
        do
        {
            if (i >= count)
                break;
            if (first != *(float*)(keys + size * i + 4))
                same = false;
            ++i;
        } while (same);
        if (!same)
            return;
    }
    self->data.Reset();
    self->value = first;
}
}   // namespace f4m_141c1e160

// @f4 0x141c1e4d0
namespace f4m_141c1e4d0 {
uint8_t FUN_141c1e4d0(uint64_t arg1, float arg2)
{
    const float value1 = *reinterpret_cast<const float*>(arg1 + 0x10);
    if (!(arg2 == value1)) {
        return 1;
    } else {
        return 0;
    }
}
}   // namespace f4m_141c1e4d0

// @f4 0x141c1eea0
namespace f4m_141c1eea0 {
// src: modding community (Gamebryo NiObject: IsEqual is vtable slot 31)
class NiColorData {
public:
    virtual ~NiColorData();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual bool IsEqual(NiColorData* other);
};

// src: RTTI (.?AVNiColorInterpolator@@); fields from this function, names from the modding community (Gamebryo)
class NiColorInterpolator {
public:
    virtual ~NiColorInterpolator();

    void* unk08;
    void* unk10;
    float r;  // 18
    float g;  // 1C
    float b;  // 20
    float a;  // 24

    NiColorData* keyData; // 28
};

bool FUN_141c2c9c0(NiColorInterpolator* interpolator, NiColorInterpolator* other);  // NiKeyBasedInterpolator::IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiColorInterpolator) and RTTI. Equal when the
// base is equal, the constant colour matches and both hold equal key data or neither holds any.
bool IsEqual(NiColorInterpolator* interpolator, NiColorInterpolator* other)
{
    if (!FUN_141c2c9c0(interpolator, other) || interpolator->r != other->r ||
        interpolator->g != other->g ||
        interpolator->b != other->b ||
        interpolator->a != other->a) {
        return false;
    }
    if ((interpolator->keyData && !other->keyData) || (!interpolator->keyData && other->keyData)) {
        return false;
    }
    if (interpolator->keyData && !interpolator->keyData->IsEqual(other->keyData)) {
        return false;
    }
    return true;
}
}   // namespace f4m_141c1eea0
