// src/f4staging/f4blk_140000000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>

// @f4 0x140008ff0
namespace f4m_140008ff0 {
// src: PC_PDB_2019 0x140008ff0

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRefObject;
};

struct SmartPtr_14000ac90
{
    TESObjectREFR* pObject;
};

extern "C" bool FUN_14000ac90(const unsigned int* apHandle, SmartPtr_14000ac90& arSmartPtr);

class NiPoint3
{
public:
    float Length() const
    {
        return sqrtf(x * x + y * y + z * z);
    }

    float x;
    float y;
    float z;
};

class BGSPrimitive
{
public:
    uint64_t unk00;
    uint32_t unk08;
    NiPoint3 kRadii;
};

class BGSAIWorldLocationPrimitive
{
public:
    virtual float GetOuterBoundRadius() const;

    unsigned int hRef;
    BGSPrimitive* pPrim;
};

float BGSAIWorldLocationPrimitive::GetOuterBoundRadius() const
{
    SmartPtr_14000ac90 spref;
    spref.pObject = 0;
    FUN_14000ac90(&hRef, spref);
    TESObjectREFR* pRef = spref.pObject;
    if (pRef)
    {
        float fRadius = pPrim->kRadii.Length();
        pRef->handleRefObject.DecRefCount();
        return fRadius;
    }
    return 0.0f;
}
}   // namespace f4m_140008ff0
