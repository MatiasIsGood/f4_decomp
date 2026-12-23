// src/f4staging/f4blk_1412f0000_3_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x1412f3800
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1412f3800 {
#define BSTARRAY_SPECIAL_MEMBERS

class TESForm;

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}

namespace BSScript {
class Object {
public:
    ~Object();
    void IncRef();
    uint32_t DecRef();
};
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            arOther.pPtr->IncRef();
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (arOther.pPtr != pPtr) {
            T* pOld = pPtr;
            T* pNew = arOther.pPtr;
            if (pNew)
                pNew->IncRef();
            pPtr = pNew;
            if (pOld) {
                if (pOld->DecRef() == 0)
                    DeleteRefCounted(pOld);
            }
        }
        return *this;
    }
    const BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr) {
            T* pOld = pPtr;
            if (apPtr)
                apPtr->IncRef();
            pPtr = apPtr;
            if (pOld) {
                if (pOld->DecRef() == 0)
                    DeleteRefCounted(pOld);
            }
        }
        return *this;
    }
    ~BSTSmartPointer()
    {
        if (pPtr) {
            if (pPtr->DecRef() == 0)
                DeleteRefCounted(pPtr);
        }
    }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    operator bool() const { return pPtr != 0; }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }

    T* pPtr;
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

inline void DeleteRefCounted(BSScript::Object* apObject)
{
    apObject->~Object();
    MemoryManager::Instance().Deallocate(apObject, false);
}

// Q14: stand-in for BSTArray<HitFilter>
class FilterArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Q14: stand-in for GameScript::`anonymous namespace'::HitFilterSet
class HitFilterSet {
public:
    HitFilterSet() : uiRefCount(0) {}

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    // AddFilter
    void FUN_1412ece70(unsigned __int64 auiAggressor, const TESForm* apSource, const TESForm* apProjectile, int aiPowerFilter,
                       int aiSneakFilter, int aiBashFilter, int aiBlockFilter, bool abMatch);
    // the compiler-generated scalar deleting destructor
    void* FUN_1413013b0(uint32_t auiFlags);

    uint32_t uiRefCount;
    FilterArray kFilters;
};

inline void DeleteRefCounted(HitFilterSet* apSet)
{
    apSet->FUN_1413013b0(1);
}

typedef BSTSmartPointer<HitFilterSet, BSTSmartPointerIntrusiveRefCount> FilterSetPtr;

extern const uint32_t DAT_14380b520;

// The table's hash policy reads the key object itself as a 64-bit value (not the smart pointer's member): only this
// form leaves the original's unused byte slot in the caller's frame (frame 0x60, pvalue at rsp+0x30)
inline uint32_t HashKey(const ObjectPtr& arKey)
{
    uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
    return uiHash;
}

// Q14: stand-in for the scatter table of BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<HitFilterSet>>
class FilterSetTable {
public:
    struct Entry {
        Entry(const ObjectPtr& arKey, const FilterSetPtr& arValue, Entry* apNext) : kKey(arKey), kValue(arValue), pNext(apNext) {}

        ObjectPtr kKey;
        FilterSetPtr kValue;
        Entry* pNext;
    };
    struct NoOpPreviousValueFunctor {
        void operator()(const FilterSetPtr&) const {}
    };

    // BSTScatterTableKernel::SetAt
    bool FUN_1412fc050(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue, NoOpPreviousValueFunctor& arFunctor);
    // BSTScatterTableKernel::ConstructEntry
    static void FUN_141301e80(Entry* apEntry, Entry* apNext, const ObjectPtr& arKey, const FilterSetPtr& arValue);
    // BSTScatterTableKernel::GetNewEntry
    Entry* FUN_141302e20(Entry* apEntries);
    // BSTScatterTableBase::Rehash
    void FUN_141303930();

    Entry* GetAt(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey) const
    {
        Entry* pFound = 0;
        if (apEntries) {
            Entry* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    __forceinline bool GetAtImpl(const ObjectPtr& arKey, FilterSetPtr& arValue) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
        const Entry* pEntry = GetAt(pEntries, uiHash, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    // The hash is a by-value parameter here: that keeps it in a register across the Rehash loop
    __forceinline void SetAtHash(uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue)
    {
        NoOpPreviousValueFunctor functor;
        while (!FUN_1412fc050(pEntries, auiHash, arKey, arValue, functor))
            FUN_141303930();
    }
    __forceinline void SetAtImpl(const ObjectPtr& arKey, const FilterSetPtr& arValue)
    {
        SetAtHash(HashKey(arKey), arKey, arValue);
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const Entry* pSentinel;
    void* unk18;
    Entry* pEntries;
};

// @f4-second-body 0x141301e80
inline void FilterSetTable::FUN_141301e80(Entry* apEntry, Entry* apNext, const ObjectPtr& arKey, const FilterSetPtr& arValue)
{
    new (apEntry) Entry(arKey, arValue, apNext);
}

// @f4-second-body 0x1412fc200
inline bool FilterSetTable::FUN_1412fc050(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue, NoOpPreviousValueFunctor& arFunctor)
{
    if (!apEntries)
        return false;
    Entry* pEntry = &apEntries[auiHash & (uiSize - 1)];
    if (!pEntry->pNext) {
        FUN_141301e80(pEntry, const_cast<Entry*>(pSentinel), arKey, arValue);
        --uiFree;
        return true;
    }
    Entry* pFound = pEntry;
    do {
        if (pFound->kKey == arKey) {
            arFunctor(pFound->kValue);
            pFound->kValue = arValue;
            return true;
        }
        pFound = pFound->pNext;
    } while (pFound != pSentinel);
    Entry* pNew = FUN_141302e20(apEntries);
    if (pNew) {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(pEntry->kKey.pPtr), 0);
        Entry* pHome = &apEntries[uiHash & (uiSize - 1)];
        if (pEntry == pHome) {
            FUN_141301e80(pNew, pEntry->pNext, arKey, arValue);
            pEntry->pNext = pNew;
        } else {
            while (pHome->pNext != pEntry)
                pHome = pHome->pNext;
            memcpy_s(pNew, sizeof(Entry), pEntry, sizeof(Entry));
            pHome->pNext = pNew;
            FUN_141301e80(pEntry, const_cast<Entry*>(pSentinel), arKey, arValue);
        }
        return true;
    }
    return false;
}

// Q14: stand-in for that hash map, with only the two calls this function has inline
class FilterSetMap {
public:
    __forceinline bool GetAt(const ObjectPtr& arKey, FilterSetPtr& arValue) const { return kTable.GetAtImpl(arKey, arValue); }
    void SetAt(const ObjectPtr& arKey, const FilterSetPtr& arValue) { kTable.SetAtImpl(arKey, arValue); }

    void* unk00;
    FilterSetTable kTable;
};

// Q14: stand-in for the closure of HitRegistrationList's register call
struct AddFilterFunctor {
    __forceinline void operator()(HitFilterSet& arSet) const
    {
        arSet.FUN_1412ece70(rAggressor, rSource, rProjectile, rPowerFilter, rSneakFilter, rBashFilter, rBlockFilter, rMatch);
    }

    const unsigned __int64& rAggressor;
    const TESForm* const& rSource;
    const TESForm* const& rProjectile;
    const int& rPowerFilter;
    const int& rSneakFilter;
    const int& rBashFilter;
    const int& rBlockFilter;
    const bool& rMatch;
};

// src: PC_PDB_2019 0x1412f3800
void FUN_1412f3800(FilterSetMap& arMap, const ObjectPtr& arKeyToAdd, const AddFilterFunctor& aFunctor)
{
    FilterSetPtr pvalue;
    if (!arMap.GetAt(arKeyToAdd, pvalue) || !pvalue) {
        pvalue = new HitFilterSet;
        arMap.SetAt(arKeyToAdd, pvalue);
    }
    aFunctor(*pvalue);
}
}   // namespace f4m_1412f3800
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1412f3a10
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1412f3a10 {
#define BSTARRAY_SPECIAL_MEMBERS

class TESForm;

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}

namespace BSScript {
class Object {
public:
    ~Object();
    void IncRef();
    uint32_t DecRef();
};
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            arOther.pPtr->IncRef();
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (arOther.pPtr != pPtr) {
            T* pOld = pPtr;
            T* pNew = arOther.pPtr;
            if (pNew)
                pNew->IncRef();
            pPtr = pNew;
            if (pOld) {
                if (pOld->DecRef() == 0)
                    DeleteRefCounted(pOld);
            }
        }
        return *this;
    }
    const BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr) {
            T* pOld = pPtr;
            if (apPtr)
                apPtr->IncRef();
            pPtr = apPtr;
            if (pOld) {
                if (pOld->DecRef() == 0)
                    DeleteRefCounted(pOld);
            }
        }
        return *this;
    }
    ~BSTSmartPointer()
    {
        if (pPtr) {
            if (pPtr->DecRef() == 0)
                DeleteRefCounted(pPtr);
        }
    }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    operator bool() const { return pPtr != 0; }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }

    T* pPtr;
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

inline void DeleteRefCounted(BSScript::Object* apObject)
{
    apObject->~Object();
    MemoryManager::Instance().Deallocate(apObject, false);
}

// Q14: stand-in for BSTArray<MagicEffectApplyFilter>
class FilterArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Q14: stand-in for GameScript::`anonymous namespace'::MagicEffectApplyFilterSet
class MagicEffectApplyFilterSet {
public:
    MagicEffectApplyFilterSet() : uiRefCount(0) {}

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    // AddFilter
    void FUN_1412eda80(unsigned __int64 auiCaster, const TESForm* apEffect, bool abMatch);
    // the compiler-generated scalar deleting destructor
    void* FUN_1413014b0(uint32_t auiFlags);

    uint32_t uiRefCount;
    FilterArray kFilters;
};

inline void DeleteRefCounted(MagicEffectApplyFilterSet* apSet)
{
    apSet->FUN_1413014b0(1);
}

typedef BSTSmartPointer<MagicEffectApplyFilterSet, BSTSmartPointerIntrusiveRefCount> FilterSetPtr;

extern const uint32_t DAT_14380b520;

// The table's hash policy reads the key object itself as a 64-bit value (not the smart pointer's member): only this
// form leaves the original's unused byte slot in the caller's frame (frame 0x60, pvalue at rsp+0x30)
inline uint32_t HashKey(const ObjectPtr& arKey)
{
    uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
    return uiHash;
}

// Q14: stand-in for the scatter table of BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<MagicEffectApplyFilterSet>>
class FilterSetTable {
public:
    struct Entry {
        Entry(const ObjectPtr& arKey, const FilterSetPtr& arValue, Entry* apNext) : kKey(arKey), kValue(arValue), pNext(apNext) {}

        ObjectPtr kKey;
        FilterSetPtr kValue;
        Entry* pNext;
    };
    struct NoOpPreviousValueFunctor {
        void operator()(const FilterSetPtr&) const {}
    };

    // BSTScatterTableKernel::SetAt
    bool FUN_1412fc200(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue, NoOpPreviousValueFunctor& arFunctor);
    // BSTScatterTableKernel::ConstructEntry
    static void FUN_141301e80(Entry* apEntry, Entry* apNext, const ObjectPtr& arKey, const FilterSetPtr& arValue);
    // BSTScatterTableKernel::GetNewEntry
    Entry* FUN_141302e20(Entry* apEntries);
    // BSTScatterTableBase::Rehash
    void FUN_141303a40();

    Entry* GetAt(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey) const
    {
        Entry* pFound = 0;
        if (apEntries) {
            Entry* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    __forceinline bool GetAtImpl(const ObjectPtr& arKey, FilterSetPtr& arValue) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
        const Entry* pEntry = GetAt(pEntries, uiHash, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    // The hash is a by-value parameter here: that keeps it in a register across the Rehash loop
    __forceinline void SetAtHash(uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue)
    {
        NoOpPreviousValueFunctor functor;
        while (!FUN_1412fc200(pEntries, auiHash, arKey, arValue, functor))
            FUN_141303a40();
    }
    __forceinline void SetAtImpl(const ObjectPtr& arKey, const FilterSetPtr& arValue)
    {
        SetAtHash(HashKey(arKey), arKey, arValue);
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const Entry* pSentinel;
    void* unk18;
    Entry* pEntries;
};

// @f4-second-body 0x141301e80
inline void FilterSetTable::FUN_141301e80(Entry* apEntry, Entry* apNext, const ObjectPtr& arKey, const FilterSetPtr& arValue)
{
    new (apEntry) Entry(arKey, arValue, apNext);
}

// @f4-second-body 0x1412fc200
inline bool FilterSetTable::FUN_1412fc200(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue, NoOpPreviousValueFunctor& arFunctor)
{
    if (!apEntries)
        return false;
    Entry* pEntry = &apEntries[auiHash & (uiSize - 1)];
    if (!pEntry->pNext) {
        FUN_141301e80(pEntry, const_cast<Entry*>(pSentinel), arKey, arValue);
        --uiFree;
        return true;
    }
    Entry* pFound = pEntry;
    do {
        if (pFound->kKey == arKey) {
            arFunctor(pFound->kValue);
            pFound->kValue = arValue;
            return true;
        }
        pFound = pFound->pNext;
    } while (pFound != pSentinel);
    Entry* pNew = FUN_141302e20(apEntries);
    if (pNew) {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(pEntry->kKey.pPtr), 0);
        Entry* pHome = &apEntries[uiHash & (uiSize - 1)];
        if (pEntry == pHome) {
            FUN_141301e80(pNew, pEntry->pNext, arKey, arValue);
            pEntry->pNext = pNew;
        } else {
            while (pHome->pNext != pEntry)
                pHome = pHome->pNext;
            memcpy_s(pNew, sizeof(Entry), pEntry, sizeof(Entry));
            pHome->pNext = pNew;
            FUN_141301e80(pEntry, const_cast<Entry*>(pSentinel), arKey, arValue);
        }
        return true;
    }
    return false;
}

// Q14: stand-in for that hash map, with only the two calls this function has inline
class FilterSetMap {
public:
    __forceinline bool GetAt(const ObjectPtr& arKey, FilterSetPtr& arValue) const { return kTable.GetAtImpl(arKey, arValue); }
    void SetAt(const ObjectPtr& arKey, const FilterSetPtr& arValue) { kTable.SetAtImpl(arKey, arValue); }

    void* unk00;
    FilterSetTable kTable;
};

// Q14: stand-in for the closure of MagicEffectApplyRegistrationList's register call
struct AddFilterFunctor {
    void operator()(MagicEffectApplyFilterSet& arSet) const { arSet.FUN_1412eda80(rCaster, rEffect, rMatch); }

    const unsigned __int64& rCaster;
    const TESForm* const& rEffect;
    const bool& rMatch;
};

// src: PC_PDB_2019 0x1412f3a10
void FUN_1412f3a10(FilterSetMap& arMap, const ObjectPtr& arKeyToAdd, const AddFilterFunctor& aFunctor)
{
    FilterSetPtr pvalue;
    if (!arMap.GetAt(arKeyToAdd, pvalue) || !pvalue) {
        pvalue = new MagicEffectApplyFilterSet;
        arMap.SetAt(arKeyToAdd, pvalue);
    }
    aFunctor(*pvalue);
}
}   // namespace f4m_1412f3a10
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
