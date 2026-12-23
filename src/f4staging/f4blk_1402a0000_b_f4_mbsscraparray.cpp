// src/f4staging/f4blk_1402a0000_b_f4_mbsscraparray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1402abd90
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
namespace f4m_1402abd90 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS

void FUN_141b10d00(BSTArrayBase* pBase);
void FUN_141b10fc0(BSTArrayBase* pBase);
bool FUN_141b10d50(BSTArrayBase* pBase, const BSTArrayBase::IAllocatorFunctor& kFunctor, uint32_t uiCapacity,
                   uint32_t uiItemSize);



template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apItem) { pItem[0] = apItem; }

    T& operator*() const { return *pItem[0]; }
    BSTArrayIterator& operator++()
    {
        ++pItem[0];
        return *this;
    }
    bool operator!=(const BSTArrayIterator& kOther) const { return pItem[0] != kOther.pItem[0]; }

    T* pItem[1];
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    BSScrapArray(uint32_t auiReserve)
    {
        FUN_141b10d00(this);
        FUN_141b10d50(this, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiReserve, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (data) {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    bool empty() const { return size == 0; }
    T* GetData() const { return static_cast<T*>(data); }
    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(data)); }

    iterator end() { return iterator(!size ? 0 : static_cast<T*>(data) + size); }

};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (((uint32_t)_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject {};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class TESForm {
public:
    virtual ~TESForm();
    char pad08[0x20 - 0x08];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class HandleManager;

struct HandleEntry {
    uint32_t uiBits;   // age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;
};

extern HandleEntry DAT_1438cd030[];   // the handle table of the handle manager

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // @f4-second-body 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex) {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        } else {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class BSFixedString {
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    const char* pData;
};

extern BSFixedString DAT_1458e29a8;

class TESQuest;
class BGSRefCollectionAlias;

class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();
    virtual void V1();
    virtual void V2();
    virtual const BSFixedString& QType() const;
    virtual TESQuest* GetExternalQuest() const;

    BSFixedString aliasName;
    TESQuest* owningQuest;
    uint32_t aliasID;
    uint32_t flags;
    uint16_t fillType;
    char pad22[0x30 - 0x22];
    uint32_t uiExternalAliasID;
};

struct AddExternalRefs {
    AddExternalRefs(BSScrapArray<ObjectRefHandle>& arAdd) : paddrefA(&arAdd) {}
    BSScrapArray<ObjectRefHandle>* paddrefA;
};

struct SortOwnRefs {
    SortOwnRefs(BSScrapArray<ObjectRefHandle>& arAdd, BSScrapArray<ObjectRefHandle>& arRemove) : paddrefA(&arAdd), premoverefA(&arRemove) {}
    BSScrapArray<ObjectRefHandle>* paddrefA;
    BSScrapArray<ObjectRefHandle>* premoverefA;
};

class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacity;
    void* data;
};

class RefCollection_BSTArray : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase {
public:
    void FUN_1402ac600(AddExternalRefs& arFunctor);
    void FUN_1402ac560(SortOwnRefs& arFunctor);
    void ForEach(AddExternalRefs& arFunctor) { FUN_1402ac600(arFunctor); }
    void ForEach(SortOwnRefs& arFunctor) { FUN_1402ac560(arFunctor); }
};

class TESQuest {
public:
    friend class BGSRefCollectionAlias;

    void AddRefToCollectionAlias(const BGSRefCollectionAlias& arAlias, TESObjectREFR& arRef);
    void RemoveRefFromCollectionAlias(const BGSRefCollectionAlias& arAlias, TESObjectREFR& arRef);

    bool IsInitialized() const { return (cFlags & 1) != 0; }

    template <class F>
    void ForEachRefInCollection(uint32_t auiAliasID, F&& afunctor) const
    {
        uint32_t uiIndex = GetAliasIndex(auiAliasID);
        if (uiIndex != 0xffffffff) {
            BGSBaseAlias* pAlias = aliases[uiIndex];
            if (pAlias && pAlias->QType() == DAT_1458e29a8)
                refCollections[uiIndex].ForEach(afunctor);
        }
    }

private:
    uint32_t GetAliasIndex(uint32_t auiAliasID) const;

public:
    char pad00[0x70];
    BGSBaseAlias** aliases;
    char pad78[0xb8 - 0x78];
    RefCollection_BSTArray* refCollections;
    char padC0[0xf4 - 0xc0];
    uint8_t cFlags;
    char padF5[0x2d0 - 0xf5];
    void* pRunningInstance;
};

class BGSRefAlias : public BGSBaseAlias {};

class BGSRefCollectionAlias : public BGSRefAlias {
public:
    virtual void UpdateFromExternalAlias() const;

    char pad34[0x48 - 0x34];
    unsigned char ucMaxInitialCount;
};

// src: PC_PDB_2019 0x1402abd90
void BGSRefCollectionAlias::UpdateFromExternalAlias() const
{
    if (owningQuest && owningQuest->IsInitialized()) {
        TESQuest* pExternalQuest = GetExternalQuest();
        if (pExternalQuest && pExternalQuest->IsInitialized() && !pExternalQuest->pRunningInstance) {
            BSScrapArray<ObjectRefHandle> addrefA(16);
            pExternalQuest->ForEachRefInCollection(fillType == 5 ? uiExternalAliasID : 0xffffffff, AddExternalRefs(addrefA));

            BSScrapArray<ObjectRefHandle> removerefA(16);
            owningQuest->ForEachRefInCollection(aliasID, SortOwnRefs(addrefA, removerefA));

            if (!addrefA.empty() || !removerefA.empty()) {
            for (ObjectRefHandle href : removerefA) {
                NiPointer<TESObjectREFR> spremove;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(href, spremove);
                if (spremove)
                    owningQuest->RemoveRefFromCollectionAlias(*this, *spremove);
            }
            for (ObjectRefHandle href : addrefA) {
                NiPointer<TESObjectREFR> spadd;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(href, spadd);
                if (spadd)
                    owningQuest->AddRefToCollectionAlias(*this, *spadd);
            }
            }
        }
    }
}
}   // namespace f4m_1402abd90
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
