// src/f4staging/f4blk_1409d0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"

// @f4 0x1409d03b0
namespace f4m_1409d03b0 {
class VisitedItem;

void FUN_140011500(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t FUN_1409d03b0(VisitedItem* const& item)
{
    FUN_140011500(item);
    return 1;
}
}   // namespace f4m_1409d03b0

// @f4 0x1409d03e0
namespace f4m_1409d03e0 {
class VisitedItem;

void FUN_1400115b0(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t FUN_1409d03e0(VisitedItem* const& item)
{
    FUN_1400115b0(item);
    return 1;
}
}   // namespace f4m_1409d03e0

// @f4 0x1409d0430
namespace f4m_1409d0430 {
extern "C" void* FUN_14006b1f0();
extern "C" uint64_t DAT_145a5f5d0;
extern "C" uint64_t DAT_145a5f5d8;
extern "C" uint64_t DAT_145a5f5e0;
extern "C" uint64_t DAT_145a5f5e8;
extern "C" uint64_t DAT_145a5f5f0;
extern "C" uint64_t DAT_145a5f5f8;

extern "C" void FUN_1409d0430()
{
    uint8_t* p = reinterpret_cast<uint8_t*>(FUN_14006b1f0());
    DAT_145a5f5d0 = *reinterpret_cast<uint64_t*>(p + 0x198);
    p = reinterpret_cast<uint8_t*>(FUN_14006b1f0());
    DAT_145a5f5d8 = *reinterpret_cast<uint64_t*>(p + 0x1A0);
    p = reinterpret_cast<uint8_t*>(FUN_14006b1f0());
    DAT_145a5f5e0 = *reinterpret_cast<uint64_t*>(p + 0x1A8);
    p = reinterpret_cast<uint8_t*>(FUN_14006b1f0());
    DAT_145a5f5e8 = *reinterpret_cast<uint64_t*>(p + 0x1B0);
    p = reinterpret_cast<uint8_t*>(FUN_14006b1f0());
    DAT_145a5f5f0 = *reinterpret_cast<uint64_t*>(p + 0x1B8);
    p = reinterpret_cast<uint8_t*>(FUN_14006b1f0());
    DAT_145a5f5f8 = *reinterpret_cast<uint64_t*>(p + 0x1C0);
}
}   // namespace f4m_1409d0430

// @f4 0x1409d04c0
namespace f4m_1409d04c0 {
// Match test for the inventory search of the power armor code: the same form, or two forms of the same type.
bool FUN_1409d04c0(const TESForm* first, const TESForm* second)
{
    return first == second || (first && second && first->cFormType == second->cFormType);
}
}   // namespace f4m_1409d04c0

// @f4 0x1409d04f0
namespace f4m_1409d04f0 {
// Same code as 0x14042f280 (matched). Original name unknown.
bool FUN_1409d04f0(const void* left, const void* right)
{
    return left == right;
}
}   // namespace f4m_1409d04f0

// @f4 0x1409d0500
namespace f4m_1409d0500 {
class TESForm;

namespace BGSTypedFormValuePair
{
    union SharedVal
    {
        unsigned int i;
        float f;
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* ptr) : current(ptr) {}
        const T* operator->() const { return current; }
        const_iterator& operator++()
        {
            ++current;
            return *this;
        }
        bool operator!=(const const_iterator& other) const { return current != other.current; }

        const T* current;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : (const T*)data); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : (const T*)data + size); }
};

typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> DamageTypeArray;

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    unsigned int uiRefCount;
};

class TESObjectARMO
{
public:
    class InstanceData : public TBO_InstanceData
    {
    public:
        void* pEnchantments;
        void* pMaterialSwapA;
        void* pBlockBashData;
        void* pKeywords;
        DamageTypeArray* pDamageTypesA;
        DamageTypeArray* pActorValuesA;
        float fWeight;
        float fColorRemappingIndex;
        unsigned int uiValue;
        unsigned int uiHealth;
        unsigned int eStaggerRating;
        unsigned short usRating;
        unsigned short usIndex;
    };

    unsigned short GetArmorRating(const InstanceData* apData) const { return apData ? apData->usRating : data.usRating; }

    unsigned char pad000[0x250];
    InstanceData data;
};

class HitData
{
public:
    unsigned char pad00[0x88];
    DamageTypeArray* pDamageTypesA;
};

// `anonymous namespace'::GetArmorDamageResistance (PowerArmor.cpp): the armor rating of the armor instance
// plus its resistance to each damage type of the hit.
// src: PC_PDB_2019 0x1409d0500
float FUN_1409d0500(const HitData& arHitData, TESObjectARMO& arArmorObj, const TESObjectARMO::InstanceData& arArmorInstance)
{
    float fResistance = arArmorObj.GetArmorRating(&arArmorInstance);
    if (const DamageTypeArray* pHitTypes = arHitData.pDamageTypesA)
    {
        DamageTypeArray::const_iterator pHit = pHitTypes->begin();
        DamageTypeArray::const_iterator pHitEnd = pHitTypes->end();
        for (; pHit != pHitEnd; ++pHit)
        {
            TESForm* pDamageType = pHit->first;
            if (const DamageTypeArray* pResistTypes = arArmorInstance.pDamageTypesA)
            {
                DamageTypeArray::const_iterator pResist = pResistTypes->begin();
                DamageTypeArray::const_iterator pResistEnd = pResistTypes->end();
                for (; pResist != pResistEnd; ++pResist)
                {
                    bool bContinue = true;   // ForEach-style result: stop after the first matching entry
                    if (pDamageType == pResist->first)
                    {
                        fResistance += pResist->second.i;
                        bContinue = false;
                    }
                    if (!bContinue)
                        break;
                }
            }
        }
    }
    return fResistance;
}
}   // namespace f4m_1409d0500

// @f4 0x1409d05b0
namespace f4m_1409d05b0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1409d05b0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1409d05b0

// @f4 0x1409d0640
namespace f4m_1409d0640 {
class StandIn {
public:
    void* ptr1;
    void* ptr2;
    void* ptr3;
};

void* FUN_1409d0640(void* rcx, void* rdx, void* r8, void* r9)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->ptr1 = rdx;
    obj->ptr2 = r8;
    obj->ptr3 = r9;
    return rcx;
}
}   // namespace f4m_1409d0640

// @f4 0x1409d0660
namespace f4m_1409d0660 {
// src: reasoned name. A visitor adding a count to a float total when it meets the wanted object.
struct CountAdder {
    void** wanted;  // 00
    float* total;   // 08
    bool* found;    // 10
};

// src: reasoned name (one instance of a visitor template). For the wanted object, adds the count to the total and
// marks it found; asks for the next object until found.
bool FUN_1409d0660(CountAdder* adder, void* object, uint32_t count)
{
    if (*adder->wanted == object) {
        *adder->total += static_cast<float>(count);
        *adder->found = true;
    }
    return *adder->found == false;
}
}   // namespace f4m_1409d0660

// @f4 0x1409d0ae0
namespace f4m_1409d0ae0 {
struct SubObj
{
    virtual void vf0();
    virtual bool vf1(void*, bool);
};

extern "C" void* FUN_1401e2a10();
unsigned char FUN_140332ea0(__int64, __int64, int);
int FUN_1409db6b0(__int64, __int64);

int FUN_1409d0ae0(__int64 self, __int64 item)
{
    int result;
    struct { __int64 q[5]; } lframe;
    __int64 obj;
    __declspec(align(16)) __int64 parmorObj;
    unsigned char ok1;
    unsigned int zero;
    __int64 p0;
    __int64 vtbl;
    __int64 avInfo;
    __int64 armor;
    unsigned char ok2;
    __int64 f8;
    __int64 framePtr;
    int uistackcount;
    __int64 f16;
    __int64 armorAddr;
    __int64 countAddr;
    __int64 f24;

    obj = *(__int64*)item;
    if (obj != 0) {
        if (*(unsigned char*)((char*)obj + 26) == 29) {
            parmorObj = obj;
            ok1 = ((SubObj*)((char*)parmorObj + 528))->vf1(FUN_1401e2a10(), false);
            if (ok1 != 0) {
                p0 = *(__int64*)((char*)self);
                zero = 0;
                vtbl = *(__int64*)((char*)p0);
                avInfo = *(__int64*)((char*)vtbl + 256);
                armor = parmorObj;
                ok2 = FUN_140332ea0(armor, avInfo, (int)zero);
                if (ok2 != 0) {
                    f8 = *(__int64*)((char*)self + 8);
                    framePtr = (__int64)&lframe;
                    uistackcount = 0;
                    *(__int64*)((char*)&lframe) = f8;
                    f16 = *(__int64*)((char*)self + 16);
                    *(__int64*)((char*)&lframe + 8) = f16;
                    armorAddr = (__int64)&parmorObj;
                    *(__int64*)((char*)&lframe + 16) = armorAddr;
                    countAddr = (__int64)&uistackcount;
                    *(__int64*)((char*)&lframe + 24) = countAddr;
                    f24 = *(__int64*)((char*)self + 24);
                    *(__int64*)((char*)&lframe + 32) = f24;

                    FUN_1409db6b0(item, framePtr);
                    result = 0;
                    goto exit_fn;
                }
            }
        }
    }
    result = 1;
exit_fn:
    return result;
}
}   // namespace f4m_1409d0ae0
