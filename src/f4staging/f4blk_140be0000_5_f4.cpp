// src/f4staging/f4blk_140be0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <intrin.h>

// @f4 0x140be59c0
namespace f4m_140be59c0 {
// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// The allocator of a BSTSmallArray: a heap block or N bytes of local storage.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    union {
        void* heap;
        uint8_t local[N];
    };
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2944> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142d28068[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2944> >, its vtable set by hand.
struct Unknown140be59c0Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019 BSTArray (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray(const BSTArray& aSource);
};

// A BSTArray with local storage for N items.  src: PC_PDB_2019 BSTSmallArray
template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {
};

class TESObjectREFR;
class BGSBodyPart;
class NiAVObject;

namespace VATSMenuPrivate {

// One VATS action entry (56 bytes).  src: PC_PDB_2019 VATSMenuPrivate::ActionInfo
struct ActionInfo {
    TESObjectREFR* spTarget;
    const BGSBodyPart* pPart;
    NiAVObject* spAimObj;
    uint32_t eAction;
    uint32_t uiNumRoundsToFire;
    uint32_t uiLoadedAmmoCount;
    float fActionPointCost;
    float fChanceToHit;
    float fDamageMult;
    bool bAttackSuccess;
    bool bCritical;
};

} // namespace VATSMenuPrivate

typedef BSTSmallArray<VATSMenuPrivate::ActionInfo, 3> Unknown140be59c0Item;

// BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo,3>, BSTSmallArrayHeapAllocator<2944> >.  src: PC_PDB_2019 (layout)
class Unknown140be59c0Array : public BSTSmallArrayHeapAllocator<2944>, public BSTArrayBase {
public:
    Unknown140be59c0Item* GetData()
    {
        Unknown140be59c0Item* pData;
        if (capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<Unknown140be59c0Item*>(&local);
        } else {
            pData = static_cast<Unknown140be59c0Item*>(heap);
        }
        return pData;
    }

    // BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo,3>, BSTSmallArrayHeapAllocator<2944> >::Add.
    // src: PC_PDB_2019 0x140be59c0
    uint32_t FUN_140be59c0(const Unknown140be59c0Item& aValue);
};

uint32_t Unknown140be59c0Array::FUN_140be59c0(const Unknown140be59c0Item& aValue)
{
    Unknown140be59c0Functor functor;
    functor.vtable = DAT_142d28068;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacityAndFlag & 0x7fffffff, sizeof(Unknown140be59c0Item));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (GetData() + index) Unknown140be59c0Item(aValue);
    }
    return index;
}
}   // namespace f4m_140be59c0

// @f4 0x140be5f20
namespace f4m_140be5f20 {
// src: PC_PDB_2019 0x140be5f20
// void BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168> >::Clear(bool abFreeMemory)
// (Game/Interface/Menus/VATSMenu.cpp): releases each action's references and, when asked, frees the storage.

// src: modding community (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;   // 08
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

namespace VATSMenuPrivate {

// src: PC_PDB_2019 (VATSMenuPrivate::ActionInfo, reduced)
struct ActionInfo
{
    NiPointer<TESObjectREFR> spTarget;   // 00
    void* pAction;                       // 08
    NiPointer<NiRefObject> spEffect;     // 10
    char unk18[0x38 - 0x18];
};

}   // namespace VATSMenuPrivate

template void BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168> >::Clear(bool abFreeMemory);
}   // namespace f4m_140be5f20
