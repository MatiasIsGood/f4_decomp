// src/f4staging/f4blk_140100000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1401076a0
namespace f4m_1401076a0 {

class ScrapHeap;
class TESForm;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1401076a0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

namespace BSContainer {
// What a ForEach callback asks for next.  src: PC_PDB_2019 BSContainer::ForEachResult
enum ForEachResult {
    kStop,
    kContinue
};
}

// The reference-counted part of a reference.  src: PC_PDB_2019 BSHandleRefObject (base NiRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed object.  src: PC_PDB_2019 TESObjectREFR (BSHandleRefObject at 0x20, data.pObjectReference at 0xe0)
class TESObjectREFR {
public:
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    BSHandleRefObject kRefObject;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* pParentCell;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    TESForm* pObjectReference;
};

// Holds a reference to a TESObjectREFR.  src: PC_PDB_2019 NiPointer<TESObjectREFR>
class Unknown1401076a0RefPtr {
public:
    Unknown1401076a0RefPtr(TESObjectREFR* apObject) : m_pObject(apObject)
    {
        if (m_pObject) {
            m_pObject->kRefObject.IncRefCount();
        }
    }
    Unknown1401076a0RefPtr(const Unknown1401076a0RefPtr& arPointer) : m_pObject(arPointer.m_pObject)
    {
        TESObjectREFR* pObject = arPointer.m_pObject;
        if (pObject) {
            pObject->kRefObject.IncRefCount();
        }
        m_pObject = pObject;
    }
    ~Unknown1401076a0RefPtr()
    {
        if (m_pObject) {
            m_pObject->kRefObject.DecRefCount();
        }
    }
    TESObjectREFR* operator->() const { return m_pObject; }
    operator bool() const { return m_pObject != nullptr; }

    TESObjectREFR* m_pObject;
};

// A BSScrapArray<NiPointer<TESObjectREFR> >.
class Unknown1401076a0RefArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const Unknown1401076a0RefPtr& arItem)
    {
        Unknown1401076a0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(Unknown1401076a0RefPtr));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown1401076a0RefPtr*>(pBuffer) + index) Unknown1401076a0RefPtr(arItem);
        }
    }
};

// Collects every reference it is given.  src: PC_PDB_2019 (anonymous namespace)::CollectReferences
struct Unknown1401076a0Collect {
    BSContainer::ForEachResult operator()(const Unknown1401076a0RefPtr& aspRef) const
    {
        rReferences.Add(aspRef);
        return BSContainer::kContinue;
    }

    Unknown1401076a0RefArray& rReferences;
};

// Passes on the references whose base object is the one it looks for.
// src: PC_PDB_2019 (anonymous namespace)::FilterReferencesOfBaseObject<CollectReferences>
struct Unknown1401076a0Filter {
    // operator()  src: PC_PDB_2019 0x1401076a0
    BSContainer::ForEachResult FUN_1401076a0(TESObjectREFR* apRef) const;

    const TESForm* pBaseObject;
    const Unknown1401076a0Collect& rFunctor;
};

BSContainer::ForEachResult Unknown1401076a0Filter::FUN_1401076a0(TESObjectREFR* apRef) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Unknown1401076a0RefPtr spRef(apRef);
    if (spRef && spRef->pObjectReference == pBaseObject) {
        result = rFunctor(spRef);
    }
    return result;
}
}   // namespace f4m_1401076a0
