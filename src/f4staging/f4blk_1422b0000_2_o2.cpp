// src/f4staging/f4blk_1422b0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422b21b0
namespace f4m_1422b21b0 {
struct RefCounted_1422b9bd0;

struct Variant_1422b21b0
{
    int32_t bits;        
    uint64_t value;      
    uint64_t extra;      

    inline void Release();
};

struct Owner_1422b21b0
{
    uint8_t unk00[8];    
    uint8_t flag;        
    uint8_t unk09[7];    
    uint8_t* resource;   
    uint8_t unk18[8];    
    uint32_t count;      
};

struct Object_1422b21b0
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint32_t refCount;   
};

Object_1422b21b0* FUN_14205fb80(Variant_1422b21b0* out, uint32_t id, uint8_t* resource);
void FUN_1420d87c0(uint8_t* resource, Object_1422b21b0* buffer);
void FUN_1421aca00(RefCounted_1422b9bd0*);
Variant_1422b21b0* FUN_1420be580(uint8_t* array, Variant_1422b21b0* out);
void FUN_142080fd0(void* target, Variant_1422b21b0* variant);
void FUN_1420c6b30(Variant_1422b21b0* variant);
void FUN_1420c6890(Variant_1422b21b0* variant);

inline void Variant_1422b21b0::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            FUN_1420c6b30(this);
        else
            FUN_1420c6890(this);
    }
}

void FUN_1422b21b0(Owner_1422b21b0* owner, void* target)
{
    Variant_1422b21b0 variant;

    if (owner->flag != 0) {
        uint8_t* resource = owner->resource;
        Object_1422b21b0* buffer = FUN_14205fb80(&variant, 0x466, resource);
        FUN_1420d87c0(resource, buffer);
        Object_1422b21b0* held = (Object_1422b21b0*)variant.value;
        if (--held->refCount == 0)
            FUN_1421aca00((RefCounted_1422b9bd0*)held);
    }

    if (owner->flag == 0 && owner->count > 0) {
        Variant_1422b21b0* result = FUN_1420be580(owner->unk18, &variant);
        FUN_142080fd0(target, result);
        variant.Release();
    }
}
}   // namespace f4m_1422b21b0

// @f4 0x1422b2260
namespace f4m_1422b2260 {
// The index range the safe quick sorts take by value: 16 bytes, copied into a stack temporary.
struct SortRange
{
    int Begin;          // 0x00
    int End;            // 0x04
    int Extra0;         // 0x08
    int Extra1;         // 0x0c
};

// The array the sort runs on.
class SortArray
{
public:
    void*            Data;      // 0x00
    unsigned __int64 Size;      // 0x08
};

// The sliced sort behind the thunk (its address is its identity).
void FUN_1422b23a0(void* pArray, unsigned __int64 iBegin, unsigned __int64 iCount, SortRange range);

// src: PC_PDB_2019 0x1422b2260
void FUN_1422b2260(SortArray& array, SortRange range)
{
    FUN_1422b23a0(&array, 0, array.Size, range);
}
}   // namespace f4m_1422b2260

// @f4 0x1422b2290
namespace f4m_1422b2290 {
// The index range the safe quick sorts take by value: 16 bytes, copied into a stack temporary.
struct SortRange
{
    int Begin;          // 0x00
    int End;            // 0x04
    int Extra0;         // 0x08
    int Extra1;         // 0x0c
};

// The array the sort runs on.
class SortArray
{
public:
    void*            Data;      // 0x00
    unsigned __int64 Size;      // 0x08
};

// The sliced sort behind the thunk (its address is its identity).
void FUN_1422b2660(void* pArray, unsigned __int64 iBegin, unsigned __int64 iCount, SortRange range);

// src: PC_PDB_2019 0x1422b2290
void FUN_1422b2260(SortArray& array, SortRange range)
{
    FUN_1422b2660(&array, 0, array.Size, range);
}
}   // namespace f4m_1422b2290

// @f4 0x1422b22c0
namespace f4m_1422b22c0 {
// The index range the safe quick sorts take by value: 16 bytes, copied into a stack temporary.
struct SortRange
{
    int Begin;          // 0x00
    int End;            // 0x04
    int Extra0;         // 0x08
    int Extra1;         // 0x0c
};

// The array the sort runs on.
class SortArray
{
public:
    void*            Data;      // 0x00
    unsigned __int64 Size;      // 0x08
};

// The sliced sort behind the thunk (its address is its identity).
void FUN_1422b2920(void* pArray, unsigned __int64 iBegin, unsigned __int64 iCount, SortRange range);

// src: PC_PDB_2019 0x1422b22c0
void FUN_1422b22c0(SortArray& array, SortRange range)
{
    FUN_1422b2920(&array, 0, array.Size, range);
}
}   // namespace f4m_1422b22c0

// @f4 0x1422b22f0
namespace f4m_1422b22f0 {
// src: PC_PDB_2019 0x1422b22f0

struct CompareValuePtr
{
    void* Vm;
    void* Func;
};

struct ArrayDH
{
    void* data;
    __int64 last;
};

bool FUN_1422b2be0(ArrayDH& arr, __int64 first, __int64 last, CompareValuePtr less);

bool FUN_1422b22f0(ArrayDH& arr, CompareValuePtr less)
{
    return FUN_1422b2be0(arr, 0, arr.last, less);
}
}   // namespace f4m_1422b22f0

// @f4 0x1422b2320
namespace f4m_1422b2320 {
// src: PC_PDB_2019 0x1422b2320

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct Value {};
struct VM {};

struct VectorBase {
    struct CompareValuePtr {
        VM& Vm;
        const Value& Func;
    };
};

} // namespace AS3

template <class T, int S, class P>
struct ArrayDH {
    void* data;
    size_t last;
};

} // namespace GFx

namespace Alg {

} // namespace Alg
} // namespace Scaleform

// Sorts the whole array with the given comparison object.
bool FUN_1422b2ea0(Scaleform::GFx::ArrayDH<const Scaleform::GFx::AS3::Value*, 2, int>& arr,
                   size_t first, size_t last,
                   Scaleform::GFx::AS3::VectorBase::CompareValuePtr less);

bool FUN_1422b2320(Scaleform::GFx::ArrayDH<const Scaleform::GFx::AS3::Value*, 2, int>& arr,
                   Scaleform::GFx::AS3::VectorBase::CompareValuePtr less)
{
    return FUN_1422b2ea0(arr, 0, arr.last, less);
}
}   // namespace f4m_1422b2320

// @f4 0x1422b2350
namespace f4m_1422b2350 {
struct Tag {};

struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void FUN_1422b3180(Object*, int, void*, int);

void FUN_1422b2350(Object* apArg1, unsigned char apArg2, Tag)
{
    FUN_1422b3180(apArg1, 0, apArg1->m8, apArg2);
}
}   // namespace f4m_1422b2350

// @f4 0x1422b2370
namespace f4m_1422b2370 {
struct StackObj30
{
    unsigned short m0; // +0x0
    unsigned char m2; // +0x2
};

struct Object;
struct Object2;

struct Object
{
    unsigned short m0; // +0x0
    unsigned char m2; // +0x2
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void FUN_1422b3560(Object2*, int, void*, void*);

void FUN_1422b2370(Object2* apArg1, Object* apArg2)
{
    StackObj30 tmp;
    void* value = apArg1->m8;
    tmp.m0 = apArg2->m0;
    tmp.m2 = apArg2->m2;
    FUN_1422b3560(apArg1, 0, value, &tmp);
}
}   // namespace f4m_1422b2370
