// src/f4staging/f4blk_140380000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1403800d0
namespace f4m_1403800d0 {
// Formats the object into the supplied result record.
void FUN_140385790(void* object, void* result);

// A single boolean result slot, zero-initialized before the formatter runs.
struct ResultRecord {
    bool ready;
};

class SomeClass {
public:
    void FUN_1403800d0();
};

void SomeClass::FUN_1403800d0() {
    ResultRecord result = {};
    FUN_140385790(this, &result);
}
}   // namespace f4m_1403800d0

// @f4 0x140380320
namespace f4m_140380320 {
template <class T>
struct BSTArray
{
    T* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
};

struct TESObjectREFR;
struct BGSLocation;
struct Object5;

struct VTable13
{
    void* pad0[0x0d];
    void* vf13;
};

struct TESObjectREFR
{
    VTable13* vtable;
    uint8_t pad8[0xc];
    int m14;
    uint8_t pad18[0xe8];
    void* m100;
};

struct BGSLocation
{
    VTable13* vtable;
    uint8_t pad8[0xb0];
    BSTArray<uint32_t> NewUnloadedRefsA;
    uint8_t padd0[0x38];
    volatile int iLoadedCount;
};

struct Object5
{
    uint8_t pad0[0xb8];
    BSTArray<uint32_t> NewUnloadedRefsA;
    uint8_t padd0[0x38];
    volatile int iLoadedCount;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142c4a948[];
extern void* DAT_1458d0888;
BGSLocation* FUN_140090360(void*);
void FUN_140090390(void*, BGSLocation*);
unsigned char FUN_140153cc0(void*, void*);
void* FUN_14018bf80(void*, void*, void*);
void* FUN_14018c160(void*, void*, void*, bool);
void* FUN_140386680(void*, void*);
uint32_t FUN_141b10d80(void*, void*, uint32_t, uint32_t);

void FUN_140380320(BGSLocation* apThis, TESObjectREFR* apRef)
{
    StackObj20 tmp;
    uint32_t tmp2;
    if (apRef)
    {
        if (FUN_140153cc0(apRef, apRef) != 0)
        {
            Object5* result = (Object5*)FUN_140090360(*(void**)((uint8_t*)apRef + 0x100));
            uint32_t value = *(uint32_t*)((uint8_t*)apRef + 0x14);
            BSTArray<uint32_t>* arr = &apThis->NewUnloadedRefsA;
            tmp.m0 = DAT_142c4a948;
            tmp.m8 = arr;
            auto t2 = arr->capacity;
            uint32_t index = FUN_141b10d80((uint8_t*)arr + 0x10, &tmp, t2, 4);
            uint32_t* dst = arr->data + index;
            if (dst != 0)
                *dst = value;
            FUN_140090390(*(void**)((uint8_t*)apRef + 0x100), apThis);
            ((void (__fastcall *)(TESObjectREFR*, int))apRef->vtable->vf13)(apRef, 0x40000000);
            auto t1 = apThis->vtable->vf13;
            ((void (__fastcall *)(BGSLocation*, int))t1)(apThis, 0x20000000);
            if ((apThis->iLoadedCount) != 0)
                FUN_14018bf80(DAT_1458d0888, apRef, apThis);
            if (result != 0)
            {
                tmp2 = *(uint32_t*)((uint8_t*)apRef + 0x14);
                FUN_140386680(&result->NewUnloadedRefsA, &tmp2);
                if (result->iLoadedCount != 0)
                    FUN_14018c160(DAT_1458d0888, apRef, result, false);
            }
        }
    }
}
}   // namespace f4m_140380320

// @f4 0x140380450
namespace f4m_140380450 {
// src: PC_PDB_2019 0x140380450
// BGSLocation::AddNewSpecialRef

class BGSLocation;
class BGSLocationRefType;
class ExtraDataList;
class TESObjectREFR;

template <class First, class Second>
struct BSTTuple
{
    First first;
    Second second;
};

struct Ctx_140383b40
{
    TESObjectREFR* ref;
    bool* removed;
};

class Array_140383b40
{
public:
    void ForEachRemovable(Ctx_140383b40& ctx, bool remove);
};

template <class T, class Allocator>
class BSTArray : public Array_140383b40
{
public:
    Allocator allocator;
    BSTArrayBase base;
    T* data;
};

class TESForm
{
public:
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void vf7() = 0;
    virtual void vf8() = 0;
    virtual void vf9() = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual void vf12() = 0;
    virtual void SetModified(uint32_t flags) = 0;

    bool IsCreated() const;

    unsigned char pad0[0x0c];
    uint32_t uiFileOffset;
    unsigned char pad1[0x08];
};

class TESObjectREFR : public TESForm
{
public:
    BGSLocationRefType* GetFirstLocationRefType() const;

    unsigned char pad2[0xe0];
    ExtraDataList* spExtraList;
};

class ExtraDataList
{
public:
    BGSLocation* GetLocation() const;
    void SetLocation(BGSLocation* location);
    void AddLocationRefType(BGSLocationRefType* type);
};

typedef BSTTuple<BGSLocationRefType*, uint32_t> SpecialRefData;

template <class T, class Allocator>
uint32_t AddUnique(BSTArray<T, Allocator>& array, const T& value);

class BGSLocation : public TESForm
{
public:
    void AddNewSpecialRef(TESObjectREFR* apRef, BGSLocationRefType* apLRT);

    unsigned char pad3[0xb0];
    BSTArray<SpecialRefData, BSTArrayHeapAllocator> NewSpecialRefsA;
};

// src: PC_PDB_2019 0x140380450
void BGSLocation::AddNewSpecialRef(TESObjectREFR* apRef, BGSLocationRefType* apLRT)
{
    if (!apRef)
        return;
    if (!apRef->IsCreated())
        return;

    BGSLocation* loc = apRef->spExtraList->GetLocation();
    if (loc && apRef->GetFirstLocationRefType())
    {
        bool bremoved = false;
        Ctx_140383b40 ctx = {apRef, &bremoved};
        loc->NewSpecialRefsA.ForEachRemovable(ctx, true);
        if (bremoved && (loc != this || !apLRT))
            loc->SetModified(0x10000000);
    }

    if (apLRT)
    {
        SpecialRefData newdata = {apLRT, apRef->uiFileOffset};
        AddUnique<SpecialRefData>(NewSpecialRefsA, newdata);
        SetModified(0x10000000);
        apRef->spExtraList->AddLocationRefType(apLRT);
        apRef->spExtraList->SetLocation(this);
        apRef->SetModified(0x40000000);
    }
}
}   // namespace f4m_140380450

// @f4 0x140380570
namespace f4m_140380570 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    bool IsCreated() const;

    char cTESForm[0x20];
};

class BGSLocation;

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BGSLocation* GetLocation() const;
};

// src: PC_PDB_2019 (TESObjectREFR: its extra data list at 0x100)
class TESObjectREFR : public TESForm
{
public:
    char cTESObjectREFR[0x100 - sizeof(TESForm)];
    ExtraDataList* pExtraList;   // 0x100
};

enum
{
    FORM_TYPE_LOCATION = 107,   // 'LCTN'
};

// src: PC_PDB_2019 (TESDataHandler: the form arrays by type at 0x68)
class TESDataHandler
{
public:
    // Calls the functor for each set form of a type until it stops.
    template <class F>
    __forceinline void ForEachFormOfType(int aeType, F& arFunc)
    {
        const BSTArray<TESForm*>& kForms = pFormArrayA[aeType];
        for (BSTArray<TESForm*>::const_iterator it = kForms.begin(), itEnd = kForms.end(); it != itEnd; ++it)
        {
            if (*it && arFunc(*it) == BSContainer::Stop)
                break;
        }
    }

    char cTESDataHandler[0x68];
    BSTArray<TESForm*> pFormArrayA[159];
};

extern TESDataHandler* DAT_1458cf080;    // TESDataHandler::pinstanceS

// The lambda in BGSLocation.cpp that drops a new reference from the locations it does not belong to.
class lambda_140383260
{
public:
    lambda_140383260(BGSLocation*& arpLocation, TESObjectREFR& arRef) : rpLocation(arpLocation), rRef(arRef) {}
    BSContainer::ForEachResult FUN_140383260(TESForm* apForm) const;
    __forceinline BSContainer::ForEachResult operator()(TESForm* apForm) const { return FUN_140383260(apForm); }

    BGSLocation*& rpLocation;
    TESObjectREFR& rRef;
};

// src: PC_PDB_2019 (BGSLocation)
class BGSLocation : public TESForm
{
public:
    static void RemoveNewRefFromInvalidLocations(TESObjectREFR& arRef);
};

// src: PC_PDB_2019 0x140380570
void BGSLocation::RemoveNewRefFromInvalidLocations(TESObjectREFR& arRef)
{
    if (arRef.IsCreated())
    {
        BGSLocation* pvalidloc = arRef.pExtraList->GetLocation();
        lambda_140383260* pkRemove = &lambda_140383260(pvalidloc, arRef);
        DAT_1458cf080->ForEachFormOfType(FORM_TYPE_LOCATION, *pkRemove);
    }
}
}   // namespace f4m_140380570

// @f4 0x140380820
namespace f4m_140380820 {
extern uint8_t DAT_1459d6538;

struct HashEntry {
    uint32_t key;
    uint32_t first;
    uint32_t second;
    uint32_t unk0C;
    HashEntry* next;
    uint64_t unk18;
};

extern HashEntry* DAT_1436e8d68;
extern uint32_t DAT_1436e8d4c;
extern HashEntry* DAT_1436e8d58;

struct Pair {
    uint32_t first;
    uint32_t second;
};

void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140382bb0(uint32_t key, Pair* value);

bool FUN_140380820(uint32_t key)
{
    uint32_t keyCopy = key;
    Pair value;
    value.first = 0;
    value.second = 0;
    FUN_141b10930(&DAT_1459d6538);
    uint32_t hash;
    FUN_141b107a0(&hash, keyCopy, 0);
    HashEntry* found = 0;
    HashEntry* entry = 0;
    if (DAT_1436e8d68)
        entry = (HashEntry*)((uint8_t*)DAT_1436e8d68 + (size_t)((DAT_1436e8d4c - 1) & hash) * 0x18);
    if (entry && entry->next) {
        do {
            if (entry->key == keyCopy) {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != DAT_1436e8d58);
    }
    bool ok = found != 0;
    if (ok) {
        value.first = found->first;
        value.second = found->second;
    }
    FUN_141b10bf0(&DAT_1459d6538);
    if (ok)
        return FUN_140382bb0(keyCopy, &value);
    return false;
}
}   // namespace f4m_140380820

// @f4 0x140380900
namespace f4m_140380900 {
extern unsigned char DAT_1436e8d4c[];
extern unsigned char DAT_1436e8d58[];
extern unsigned char DAT_1436e8d68[];
extern unsigned char DAT_1459d6538[];
void FUN_141b107a0(__int64, int, int);
void FUN_141b10930(__int64);
unsigned char FUN_141b10bf0(__int64, __int64, __int64);

bool FUN_140380900(int a0)
{
    unsigned int v1003;
    __int64 v1004;
    __int64 v1005;
    unsigned int v1020;
    __int64 v1019;
    
    unsigned int v1021;
    __int64 v1035;
    __int64 v1038;
    __int64 v1036;
    unsigned int v1037;
    
    int v_lh0;
    __int64 v1039;
    __int64 v1040;
    
    __int64 v1042;
    __int64 v1043;
    unsigned char v1044;
    __int64 v1045;
    unsigned char v1050;
    unsigned int v1059;
    unsigned char v1060;
    unsigned int v1061;
    unsigned char v1064;
    __int64 t6;
    __int64 t7;
    v1003 = (unsigned int)((unsigned int)(a0));
    v1004 = (__int64)((__int64)DAT_1459d6538);
    v1005 = (unsigned int)((unsigned int)0);
    FUN_141b10930((__int64)(v1004));
    v1019 = (__int64)((__int64)&v_lh0);
    v1020 = (unsigned int)((unsigned int)0);
    v1021 = (unsigned int)(v1003);
    FUN_141b107a0((__int64)(v1019), (int)((int)(v1021)), (int)((int)(v1020)));
    v1035 = (__int64)((__int64)(*(__int64*)DAT_1436e8d68));
    v1036 = (unsigned int)((unsigned int)(v1005));
    if (v1035 != (__int64)0) {
        __int64 v1041;
        v1037 = (unsigned int)((int)(*(int*)DAT_1436e8d4c));
        v1038 = (unsigned int)(v_lh0);
        v1039 = (unsigned int)(v1037 - (unsigned int)1);
        v1040 = (__int64)(v1039 & v1038);
        t6 = (__int64)(v1040 << (int)1);
        v1041 = (__int64)(v1040 + t6);
        t7 = (__int64)(v1041 << (int)3);
        v1042 = (__int64)(v1035 + t7);
        if (v1042 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1042) + 16) != v1005) {
                v1043 = (__int64)((__int64)(*(__int64*)DAT_1436e8d58));
                L140380960:;
                if ((int)*(int*)((char*)(v1042)) != (int)(v1003)) {
                    v1042 = (__int64)(*(__int64*)((char*)(v1042) + 16));
                    if (v1042 == (__int64)0) goto L140380977;
                    if (v1042 != v1043) goto L140380960;
                    goto L140380977;
                }
                v1036 = (__int64)(v1042);
            }
        }
    }
    L140380977:;
    v1044 = (unsigned char)(v1036 != (__int64)0);
    if (v1044 != (unsigned char)0) {
        v1005 = (unsigned int)(*(int*)((char*)(v1036) + 4));
    }
    v1045 = (__int64)((__int64)DAT_1459d6538);
    v1050 = (unsigned char)FUN_141b10bf0((__int64)(v1045), (__int64)(v1036), (__int64)(v1035));
    if (v1044 != (unsigned char)0) {
        v1059 = (unsigned int)((unsigned int)(v1005) >> (unsigned char)2);
        v1060 = (unsigned char)((unsigned char)(v1059) & (unsigned char)1);
        v1061 = (unsigned int)(v1060);
        return (bool)(((__int64)((int)(v1061))) != 0);
    }
    v1064 = (unsigned char)((unsigned char)0);
    return ((__int64)(v1064)) != 0;
}
}   // namespace f4m_140380900

// @f4 0x1403809c0
namespace f4m_1403809c0 {
void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);

class LookupTable;
class LookupValue;
extern LookupTable DAT_1436e8d48;
extern BSSpinLock DAT_1459d6538;
bool FUN_140389fb0(LookupTable* table, const uint32_t& key, LookupValue* value);

// src: locked hash lookup by a 32-bit key; the callee copies the mapped value on a hit.
bool FindLockedMapValue(uint32_t key, LookupValue* value)
{
    FUN_141b10930(&DAT_1459d6538);
    bool found = FUN_140389fb0(&DAT_1436e8d48, key, value);
    FUN_141b10bf0(&DAT_1459d6538);
    return found;
}
}   // namespace f4m_1403809c0

// @f4 0x140380cd0
namespace f4m_140380cd0 {
// src: PC_PDB_2019 0x140380cd0
// BGSLocation::SetRefMetaDataFlag

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiKey, unsigned int uiSeed);
}

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

struct SpecialRefMetaData
{
    enum FLAG
    {
        kFlag_0 = 0,
        kFlag_1 = 1
    };

    unsigned int uiFlags;       // 0x00
    unsigned int uiUnknown04;   // 0x04
};

struct SpecialRefMetaDataEntry
{
    unsigned int             uiRefID;      // 0x00
    SpecialRefMetaData       value;        // 0x04
    unsigned int             uiUnknown0C;  // 0x0C
    SpecialRefMetaDataEntry* pNext;        // 0x10
};

class SpecialRefMetaDataMap
{
public:
    unsigned int             uiUnknown00;   // 0x00
    unsigned int             uiCapacity;    // 0x04
    unsigned int             uiUnknown08;   // 0x08
    unsigned int             uiUnknown0C;   // 0x0C
    SpecialRefMetaDataEntry* pChainEnd;     // 0x10
    unsigned int             uiUnknown18;   // 0x18
    unsigned int             uiUnknown1C;   // 0x1C
    SpecialRefMetaDataEntry* pTable;        // 0x20
};

extern SpecialRefMetaDataMap DAT_1436e8d48;
extern BSReadWriteLock DAT_1459d6538;

class BGSLocation
{
public:
    static bool IsRefDisabled(unsigned int auiRefID);
    static void SetRefMetaData(unsigned int auiRefID, const SpecialRefMetaData& arMetaData);
    static void SetRefMetaDataFlag(unsigned int auiRefID, SpecialRefMetaData::FLAG aeFlag, bool abVal);
};

void BGSLocation::SetRefMetaDataFlag(unsigned int auiRefID, SpecialRefMetaData::FLAG aeFlag, bool abVal)
{
    unsigned int uiFlags = 0;
    SpecialRefMetaData metadata;

    metadata.uiUnknown04 = 0;

    DAT_1459d6538.LockForRead();

    unsigned int uiCRC;
    BSCRC32::GenerateCRC(uiCRC, auiRefID, 0);

    SpecialRefMetaDataEntry* pEntry = 0;
    SpecialRefMetaDataEntry* pBucket = DAT_1436e8d48.pTable;
    if (pBucket)
    {
        pBucket += uiCRC & (DAT_1436e8d48.uiCapacity - 1);
        if (pBucket && pBucket->pNext)
        {
            do
            {
                if (pBucket->uiRefID == auiRefID)
                {
                    pEntry = pBucket;
                    break;
                }
                pBucket = pBucket->pNext;
            }
            while (pBucket && pBucket != DAT_1436e8d48.pChainEnd);
        }
    }

    bool bFound = pEntry != 0;
    if (bFound)
    {
        uiFlags = pEntry->value.uiFlags;
        metadata.uiUnknown04 = pEntry->value.uiUnknown04;
    }

    DAT_1459d6538.UnlockRead();

    if (abVal)
        uiFlags |= 1 << aeFlag;
    else
        uiFlags &= ~(1 << aeFlag);

    metadata.uiFlags = uiFlags;

    if (!bFound && aeFlag != 1)
    {
        if (BGSLocation::IsRefDisabled(auiRefID))
            uiFlags |= 2;
        else
            uiFlags &= ~2u;

        metadata.uiFlags = uiFlags;
    }

    BGSLocation::SetRefMetaData(auiRefID, metadata);
}
}   // namespace f4m_140380cd0

// @f4 0x140380de0
namespace f4m_140380de0 {
extern unsigned char g_1436e8d4c[];
extern unsigned char g_1436e8d58[];
extern unsigned char g_1436e8d68[];
extern unsigned char g_1459d6538[];
unsigned char FUN_140380600(int);
void FUN_140380be0(int, __int64);
void FUN_141b107a0(__int64, int, int);
void FUN_141b10930(__int64);
void FUN_141b10bf0(__int64, __int64, __int64);

void FUN_140380de0(int a0, int a1)
{
    unsigned int v1006;
    __int64 v1007;
    __int64 v1008;
    unsigned int v1009;
    struct { int f0; int f4; } v_lh2;
    unsigned int v1010;
    __int64 v1024;
    unsigned int v1025;
    unsigned int v1026;
    __int64 v1040;
    __int64 v1041;
    unsigned int v1042;
    __int64 v1043;
    int v_lh0;
    __int64 v1044;
    __int64 v1045;
    __int64 v1046;
    __int64 v1047;
    __int64 v1048;
    unsigned char v1049;
    __int64 v1050;
    unsigned int v1064;
    unsigned char v1069;
    unsigned int v1078;
    __int64 v1079;
    unsigned int v1080;
    __int64 t6;
    __int64 t7;
    v1006 = (unsigned int)((unsigned int)(a0));
    v1007 = (unsigned int)((unsigned int)0);
    v1008 = (__int64)((__int64)g_1459d6538);
    v1009 = (unsigned int)((unsigned int)(a1));
    v_lh2.f0 = (int)((unsigned int)(v1007));
    v1010 = (unsigned int)((unsigned int)(v1007));
    FUN_141b10930((__int64)(v1008));
    v1024 = (__int64)((__int64)&v_lh0);
    v1025 = (unsigned int)((unsigned int)0);
    v1026 = (unsigned int)(v1006);
    FUN_141b107a0((__int64)(v1024), (int)((int)(v1026)), (int)((int)(v1025)));
    v1040 = (__int64)((__int64)(*(__int64*)g_1436e8d68));
    v1041 = (unsigned int)((unsigned int)(v1007));
    if (v1040 != (__int64)0) {
        v1042 = (unsigned int)((int)(*(int*)g_1436e8d4c));
        v1043 = (unsigned int)(v_lh0);
        v1044 = (unsigned int)(v1042 - (unsigned int)1);
        v1045 = (__int64)(v1044 & v1043);
        t6 = (__int64)(v1045 << (int)1);
        v1046 = (__int64)(v1045 + t6);
        t7 = (__int64)(v1046 << (int)3);
        v1047 = (__int64)(v1040 + t7);
        if (v1047 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1047) + 16) != v1007) {
                v1048 = (__int64)((__int64)(*(__int64*)g_1436e8d58));
                L140380e52:;
                if ((int)*(int*)((char*)(v1047)) != (int)(v1006)) {
                    v1047 = (__int64)(*(__int64*)((char*)(v1047) + 16));
                    if (v1047 == (__int64)0) goto L140380e69;
                    if (v1047 != v1048) goto L140380e52;
                    goto L140380e69;
                }
                v1041 = (__int64)(v1047);
            }
        }
    }
    L140380e69:;
    v1049 = (unsigned char)(v1041 != (__int64)0);
    if (v1049 != (unsigned char)0) {
        v1007 = (unsigned int)(*(int*)((char*)(v1041) + 4));
        v1010 = (unsigned int)(*(int*)((char*)(v1041) + 8));
        v_lh2.f0 = (int)((unsigned int)(v1007));
    }
    v1050 = (__int64)((__int64)g_1459d6538);
    FUN_141b10bf0((__int64)(v1050), (__int64)(v1040), (__int64)(v1041));
    if (v1010 != v1009) {
        v_lh2.f4 = (int)(v1009);
        if (v1049 == (unsigned char)0) {
            v1064 = (unsigned int)(v1006);
            v1069 = (unsigned char)FUN_140380600((int)((int)(v1064)));
            if (v1069 != (unsigned char)0) {
                v1078 = (unsigned int)((unsigned int)(v1007) | (unsigned int)2);
            } else {
                v1078 = (unsigned int)((unsigned int)(v1007) & (unsigned int)(-3));
            }
            v_lh2.f0 = (int)(v1078);
        }
        v1079 = (__int64)((__int64)&v_lh2);
        v1080 = (unsigned int)(v1006);
        FUN_140380be0((int)((int)(v1080)), (__int64)(v1079));
    }
    return;
}
}   // namespace f4m_140380de0

// @f4 0x140380ee0
namespace f4m_140380ee0 {
struct ChainNode_140380ee0 {
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint64_t unk18;      
    uint64_t unk20;      
    uint64_t unk28;      
    uint64_t unk30;      
    uint64_t unk38;      
    uint64_t unk40;      
    uint64_t unk48;      
    ChainNode_140380ee0* next;      
    void* value;                    
};

ChainNode_140380ee0* FUN_14040eff0(void* owner);

void* FUN_140380ee0(void* owner)
{
    void* result = nullptr;
    if (owner != nullptr)
    {
        ChainNode_140380ee0* node = FUN_14040eff0(owner);
        while (node != nullptr && result == nullptr)
        {
            result = node->value;
            node = node->next;
        }
    }
    return result;
}
}   // namespace f4m_140380ee0

// @f4 0x140380f20
#pragma push_macro("BGSLocation_140380f20")
#pragma push_macro("BSPointerHandle_140380f20")
#pragma push_macro("BSUntypedPointerHandle_140380f20")
namespace f4m_140380f20 {
// addr: 0x140380f20
// src: reasoned from PC_PDB_2019 0x140380f20
// BGSLocation::SetPluginLocData: keeps the plugin-supplied location data of one reference.
// A non-zero location id stores reference to location in the plugin location table,
// id 0 removes the reference from it.

#define BGSLocation_140380f20 BGSLocation
#define BSUntypedPointerHandle_140380f20 BSUntypedPointerHandle
#define BSPointerHandle_140380f20 BSPointerHandle

// The memory context of the current thread; the table work below runs in context 0x68.
extern __declspec(thread) unsigned int DAT_146a8c9c0;

class TESObjectREFR;

// A raw pointer handle: the index into the engine's reference table plus a tag.
template <int A, int B>
class BSUntypedPointerHandle_140380f20
{
public:
    unsigned int m_uiHandle;   // +0x00
};

// A typed wrapper around one of those handles, passed by address.
template <class T, class H>
class BSPointerHandle_140380f20 : public H
{
public:
    BSPointerHandle_140380f20(const BSPointerHandle_140380f20& arOther);
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiValue, unsigned int auiSeed) throw();
}

// The lookup table that keeps one value per reference.
struct ScatterTable_140380f20
{
    uint8_t unk00[0x40];
};

extern ScatterTable_140380f20 DAT_1436e8c88;   // the table itself
extern void* DAT_1436e8ca8;                     // the free-entry sentinel of the table

struct NoOpPreviousValueFunctor_140380f20
{
    uint8_t unk00;
};

typedef BSPointerHandle_140380f20<TESObjectREFR, BSUntypedPointerHandle_140380f20<21, 5> > Handle_140380f20;

extern "C" bool FUN_140386ba0(ScatterTable_140380f20& arTable, void* apEntry, unsigned int auiHash,
                              const Handle_140380f20& akKey, const unsigned int& auiValue,
                              NoOpPreviousValueFunctor_140380f20& arFunctor) throw();
extern "C" void FUN_14038b660(ScatterTable_140380f20& arTable) throw();
extern "C" bool FUN_140384150(ScatterTable_140380f20& arTable, void* apEntry, unsigned int auiHash,
                              const Handle_140380f20& akKey, unsigned int& arValue) throw();

// Sets the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext_140380f20
{
public:
    explicit ScopedMemoryContext_140380f20(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext_140380f20() { DAT_146a8c9c0 = uiPrevious; }

private:
    unsigned int uiPrevious;
};

// Store one reference in the table, rehashing while it is full.
static inline void InsertLocData_140380f20(ScatterTable_140380f20& arTable, unsigned int auiHash,
                                           const Handle_140380f20& akKey, const unsigned int& auiValue)
{
    NoOpPreviousValueFunctor_140380f20 kFunctor;
    while (!FUN_140386ba0(arTable, DAT_1436e8ca8, auiHash, akKey, auiValue, kFunctor))
        FUN_14038b660(arTable);
}

// Drop the reference from the table; the value slot is handed over for the removed entry.
static inline void RemoveLocData_140380f20(ScatterTable_140380f20& arTable, unsigned int auiHash,
                                           const Handle_140380f20& akKey, unsigned int& arValue)
{
    FUN_140384150(arTable, DAT_1436e8ca8, auiHash, akKey, arValue);
}

class BGSLocation_140380f20
{
public:
    static void SetPluginLocData(Handle_140380f20 ahRef, unsigned int auiLocID);
};

void BGSLocation_140380f20::SetPluginLocData(Handle_140380f20 ahRef, unsigned int auiLocID)
{
    ScopedMemoryContext_140380f20 kContext(0x68);

    if (auiLocID)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, ahRef.m_uiHandle, 0);
        InsertLocData_140380f20(DAT_1436e8c88, uiHash, ahRef, auiLocID);
    }
    else
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, ahRef.m_uiHandle, 0);
        RemoveLocData_140380f20(DAT_1436e8c88, uiHash, ahRef, auiLocID);
    }
}
}   // namespace f4m_140380f20
#pragma pop_macro("BGSLocation_140380f20")
#pragma pop_macro("BSPointerHandle_140380f20")
#pragma pop_macro("BSUntypedPointerHandle_140380f20")
