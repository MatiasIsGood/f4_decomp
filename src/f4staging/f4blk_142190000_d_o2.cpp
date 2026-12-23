// src/f4staging/f4blk_142190000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14219d4b0
namespace f4m_14219d4b0 {

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        double dValue;
        char m_bytes[16];
    };

    Value& operator=(const Value& arOther)
    {
        Flags = arOther.Flags;
        Bonus = arOther.Bonus;
        value = arOther.value;
        return *this;
    }

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct ResultStack
{
    unsigned char m_pad_0000[0x40];         // +0x00
    Value* pCurrent;                        // +0x40
};

struct FunctionOwner
{
    unsigned char m_pad_0000[0x80];         // +0x00
    ResultStack* m_pResultStack;            // +0x80
};

namespace Instances
{
class FunctionBase
{
public:
    void RetrieveResult(Value& result) const;

    unsigned char m_pad_0000[0x28];         // +0x00
    FunctionOwner* m_pOwner;                // +0x28
};
}
}
}
}

extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x14219d4b0
void Scaleform::GFx::AS3::Instances::FunctionBase::RetrieveResult(Scaleform::GFx::AS3::Value& result) const
{
    Scaleform::GFx::AS3::ResultStack* pStack = m_pOwner->m_pResultStack;
    if ((result.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(result.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&result);
        else
            FUN_1420c6890(&result);
    }
    Value* pValue = pStack->pCurrent;
    result = *pValue;
    pStack->pCurrent--;
}
}   // namespace f4m_14219d4b0

// @f4 0x14219db40
namespace f4m_14219db40 {
extern double DAT_142ec3a88;
extern double DAT_142c68010;

double FUN_142937abc(double value);
double FUN_142937ac2(double value, double divisor);

double FUN_14219db40(double hours)
{
    double result = FUN_142937ac2(FUN_142937abc(hours / DAT_142c68010), DAT_142ec3a88);

    if (0.0 > result)
        result += DAT_142ec3a88;

    return result;
}
}   // namespace f4m_14219db40

// @f4 0x14219db80
namespace f4m_14219db80 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void FUN_1421613a0(Object*, void*, void*);

void FUN_14219db80(Object* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    tmp.m0 = apArg2;
    void* value = apArg1->m8;
    tmp.m8 = apArg3;
    FUN_1421613a0(apArg1, value, &tmp);
}
}   // namespace f4m_14219db80

// @f4 0x14219dbb0
namespace f4m_14219dbb0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void FUN_1420c6790(void*, Object*);

void* FUN_14219dbb0(Object3* apArg1, Object* apArg2)
{
    if ((void*)apArg2 != (void*)apArg1)
    {
        if (apArg2->m0 != 0)
        {
            apArg2->m0->m20 = (apArg2->m0->m20 + 1) & 0x8fbfffff;
        }
        if (apArg1->m0 != 0)
        {
            if ((((unsigned __int64)apArg1->m0) & 1) != 0)
            {
                apArg1->m0 = (Object4*)((uint8_t*)apArg1->m0 - 1);
            }
            else
            {
                if ((apArg1->m0->m20 & 0x3fffff) != 0)
                {
                    void* value3 = apArg1->m0;
                    apArg1->m0->m20 = apArg1->m0->m20 - 1;
                    FUN_1420c6790(value3, apArg2);
                }
            }
        }
        apArg1->m0 = (Object4*)apArg2->m0;
    }
    return apArg1;
}
}   // namespace f4m_14219dbb0

// @f4 0x14219dc20
namespace f4m_14219dc20 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void* FUN_1420c6790(void*, Object*);

void* FUN_14219dc20(Object3* apArg1, Object* apArg2)
{
    if ((void*)apArg2 != (void*)apArg1)
    {
        if (apArg2->m0 != 0)
        {
            apArg2->m0->m20 = (apArg2->m0->m20 + 1) & 0x8fbfffff;
        }
        if (apArg1->m0 != 0)
        {
            if ((((unsigned __int64)apArg1->m0) & 1) != 0)
            {
                apArg1->m0 = (Object4*)((uint8_t*)apArg1->m0 - 1);
            }
            else
            {
                if ((apArg1->m0->m20 & 0x3fffff) != 0)
                {
                    void* value3 = apArg1->m0;
                    apArg1->m0->m20 = apArg1->m0->m20 - 1;
                    FUN_1420c6790(value3, apArg2);
                }
            }
        }
        apArg1->m0 = (Object4*)apArg2->m0;
    }
    return apArg1;
}
}   // namespace f4m_14219dc20

// @f4 0x14219dc90
namespace f4m_14219dc90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void FUN_1420c6790(void*, Object*);

void* FUN_14219dc90(Object3* apArg1, Object* apArg2)
{
    if ((void*)apArg2 != (void*)apArg1)
    {
        if (apArg2->m0 != 0)
        {
            apArg2->m0->m20 = (apArg2->m0->m20 + 1) & 0x8fbfffff;
        }
        if (apArg1->m0 != 0)
        {
            if ((((unsigned __int64)apArg1->m0) & 1) != 0)
            {
                apArg1->m0 = (Object4*)((uint8_t*)apArg1->m0 - 1);
            }
            else
            {
                if ((apArg1->m0->m20 & 0x3fffff) != 0)
                {
                    void* value3 = apArg1->m0;
                    apArg1->m0->m20 = apArg1->m0->m20 - 1;
                    FUN_1420c6790(value3, apArg2);
                }
            }
        }
        apArg1->m0 = (Object4*)apArg2->m0;
    }
    return apArg1;
}
}   // namespace f4m_14219dc90

// @f4 0x14219dd00
namespace f4m_14219dd00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void FUN_1420c6790(void*, Object*);

void* FUN_14219dd00(Object3* apArg1, Object* apArg2)
{
    if ((void*)apArg2 != (void*)apArg1)
    {
        if (apArg2->m0 != 0)
        {
            apArg2->m0->m20 = (apArg2->m0->m20 + 1) & 0x8fbfffff;
        }
        if (apArg1->m0 != 0)
        {
            if ((((unsigned __int64)apArg1->m0) & 1) != 0)
            {
                apArg1->m0 = (Object4*)((uint8_t*)apArg1->m0 - 1);
            }
            else
            {
                if ((apArg1->m0->m20 & 0x3fffff) != 0)
                {
                    void* value3 = apArg1->m0;
                    apArg1->m0->m20 = apArg1->m0->m20 - 1;
                    FUN_1420c6790(value3, apArg2);
                }
            }
        }
        apArg1->m0 = (Object4*)apArg2->m0;
    }
    return apArg1;
}
}   // namespace f4m_14219dd00

// @f4 0x14219dd70
namespace f4m_14219dd70 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    void Assign(const Value& other);

    uint32_t Flags;
    uint64_t Bonus;
    uint64_t valueLow;
    uint64_t valueHigh;
};

namespace Impl {

struct SparseValueArray {
    Value* data;
    uint64_t size;
    uint64_t capacity;
    uint64_t allocatorState;
};

struct SparseValueTable {
    uint64_t entryCount;
};

struct SparseValueHash {
    SparseValueTable* table;
    void* heap;
};

struct SparseHashNodeRef {
    const uint64_t* key;
    const Value* value;
};

class SparseArray {
public:
    void Set(uint64_t ind, const Value& v);
    void Resize(uint64_t count);

private:
    void Optimize();

    uint64_t Length;
    uint64_t ValueHLowInd;
    uint64_t ValueHHighInd;
    Value DefaultValue;
    SparseValueArray ValueA;
    SparseValueHash ValueH;
};

void FUN_1420c2820(SparseValueArray* self, const Value& v);
void FUN_1421613a0(SparseValueHash* self, void* heap, const SparseHashNodeRef* ref);

// src: PC_PDB_2019 0x14219dd70
void SparseArray::Set(uint64_t ind, const Value& v)
{
    if (ind >= Length)
        Resize(ind + 1);

    if (ind < ValueA.size) {
        ValueA.data[ind].Assign(v);
    } else if (ind == ValueA.size) {
        FUN_1420c2820(&ValueA, v);
        Optimize();
    } else {
        SparseHashNodeRef ref = { &ind, &v };
        FUN_1421613a0(&ValueH, ValueH.heap, &ref);
        if (ind < ValueHLowInd || (ValueH.table && ValueH.table->entryCount == 1))
            ValueHLowInd = ind;
        if (ind > ValueHHighInd)
            ValueHHighInd = ind;
    }
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14219dd70

// @f4 0x14219dea0
namespace f4m_14219dea0 {
// Empty stub: returns immediately without touching any state.
void FUN_14219dea0() {
}
}   // namespace f4m_14219dea0
