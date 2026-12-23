// src/f4staging/f4blk_140c10000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140c17e10
namespace f4m_140c17e10 {
namespace BSStringPool
{
    struct Entry;
}

// src: PC_PDB_2019 (BSFixedStringCS: one pool entry pointer)
class BSFixedStringCS
{
public:
    BSStringPool::Entry* pData;   // 00
};

typedef BSFixedStringCS BSFixedString;

// src: RTTI (PipboyValue)
class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void SetDirty();   // slot 5: marks the value changed for the next Pipboy update

    char unk08[0x18 - 0x08];
};

// src: RTTI (PipboyPrimitiveValue<T>)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    void SetValue(T aValue)
    {
        if (Value != aValue)
        {
            Value = aValue;
            SetDirty();
        }
    }

    T Value;   // 18
};

// src: RTTI (PipboyObject, reduced)
class PipboyObject : public PipboyValue
{
public:
};

PipboyPrimitiveValue<int>* FUN_140b9aea0(PipboyObject* apObject, const BSFixedString& aName);     // PipboyObject::GetPrimitiveMember<int>
PipboyPrimitiveValue<float>* FUN_140b9bf90(PipboyObject* apObject, const BSFixedString& aName);   // PipboyObject::GetPrimitiveMember<float>

namespace PipboyInventoryUtils
{
    enum COMPARISON_DIFF
    {
    };

    COMPARISON_DIFF GetComparisonDiff(float afItemValue, float afCompareValue);
}

// `anonymous namespace'::GetItemCardEntry
PipboyObject* FUN_140c12e60(PipboyObject* apItemObj, const BSFixedStringCS& aValueID);

// static Pipboy member names: the value, its difference and the difference rating
extern const BSFixedString DAT_145a693a8;
extern const BSFixedString DAT_145a69390;
extern const BSFixedString DAT_145a69398;

namespace
{
    template <class T>
    void SetComparisonDifference(const BSFixedStringCS& aValueID, PipboyObject* apItemObj, PipboyObject* apCompareObj);

    // src: PC_PDB_2019 0x140c17e10
    template <>
    void SetComparisonDifference<int>(const BSFixedStringCS& aValueID, PipboyObject* apItemObj, PipboyObject* apCompareObj)
    {
        PipboyObject* pItemEntry = FUN_140c12e60(apItemObj, aValueID);
        if (pItemEntry)
        {
            PipboyObject* pCompareEntry = FUN_140c12e60(apCompareObj, aValueID);
            float fItemValue = (float)FUN_140b9aea0(pItemEntry, DAT_145a693a8)->Value;
            float fCompareValue = pCompareEntry ? (float)FUN_140b9aea0(pCompareEntry, DAT_145a693a8)->Value : 0.0f;
            PipboyPrimitiveValue<float>* pDiff = FUN_140b9bf90(pItemEntry, DAT_145a69390);
            PipboyPrimitiveValue<int>* pDiffRating = FUN_140b9aea0(pItemEntry, DAT_145a69398);
            if (pDiff && pDiffRating)
            {
                pDiff->SetValue(fItemValue - fCompareValue);
                pDiffRating->SetValue(PipboyInventoryUtils::GetComparisonDiff(fItemValue, fCompareValue));
            }
        }
    }
}
}   // namespace f4m_140c17e10

// @f4 0x140c17f10
namespace f4m_140c17f10 {
extern void* FUN_140c12e60(void* a, void* b);
extern void* FUN_140b9bf90(void* a, void* b);
extern void* FUN_140b9aea0(void* a, void* b);
extern int FUN_140c0b750(float a, float b);

extern int DAT_145a693a8;
extern int DAT_145a69390;
extern int DAT_145a69398;

struct VObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};

// FUN_140c17f10: 248 bytes. src: reasoned from disassembly.
void FUN_140c17f10(void* arg1, void* arg2, void* arg3) {
    void* p = FUN_140c12e60(arg2, arg1);
    if (!p) {
        return;
    }

    void* q = FUN_140c12e60(arg3, arg1);

    void* r = FUN_140b9bf90(p, &DAT_145a693a8);
    float xmm7 = *(float*)((char*)r + 0x18);

    float xmm6;
    if (q) {
        void* s = FUN_140b9bf90(q, &DAT_145a693a8);
        xmm6 = *(float*)((char*)s + 0x18);
    } else {
        xmm6 = 0.0f;
    }

    void* u = FUN_140b9bf90(p, &DAT_145a69390);
    void* w = FUN_140b9aea0(p, &DAT_145a69398);

    if (!u) {
        return;
    }
    if (!w) {
        return;
    }

    float diff = xmm7 - xmm6;
    float* pu = (float*)((char*)u + 0x18);
    if (diff != *pu) {
        *pu = diff;
        reinterpret_cast<VObj*>(u)->v5();
    }

    int rv = FUN_140c0b750(xmm7, xmm6);
    int* pw = (int*)((char*)w + 0x18);
    if (*pw != rv) {
        *pw = rv;
        reinterpret_cast<VObj*>(w)->v5();
    }
}
}   // namespace f4m_140c17f10
