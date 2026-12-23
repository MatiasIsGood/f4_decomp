// src/f4staging/f4blk_1403f0000_d_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1403fdc80
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1403fdc80 {
#define BSTARRAY_SPECIAL_MEMBERS

class TESBoundObject : public TESForm {};
class ContainerItemExtra;
struct ContainerObject {
    int i_count;
    TESBoundObject* pObj;
    ContainerItemExtra* pItemExtra;
};
class TESContainer : public BaseFormComponent {
public:
    ContainerObject** pContainerObjectsA;
    unsigned uiNumContainerObjects;
};
extern BaseFormComponent* FUN_140154b60(TESForm*, unsigned);

class BSTSmallArrayHeapAllocatorCore {
public:
    unsigned capacity : 31;
    unsigned local : 1;
    void Deallocate();
};
class SmallStackAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    union { void* heap; unsigned stackIDs[4]; };
    SmallStackAllocator() { capacity = 0; local = 1; }
};
class StackArray : public SmallStackAllocator, public BSTArrayBase {
public:
    ~StackArray() {
        if (local || heap) { Deallocate(); size = 0; }
    }
};
class ExtraDataList {
public:
    ExtraDataList();
    ~ExtraDataList();
    long uiRefCount;
    char extraListData[0x24];
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size,0,false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory,false); }
};
template<class T> struct BSTSmartPointerIntrusiveRefCount {};
template<class T, template<class> class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& rhs) : pObject(rhs.pObject) {
        if (pObject) _InterlockedIncrement(&pObject->uiRefCount);
    }
    ~BSTSmartPointer() {
        if (pObject && !_InterlockedDecrement(&pObject->uiRefCount)) delete pObject;
    }
    BSTSmartPointer& operator=(T* rhs) {
        if (pObject != rhs) {
            if (rhs) _InterlockedIncrement(&rhs->uiRefCount);
            if (pObject && !_InterlockedDecrement(&pObject->uiRefCount)) delete pObject;
            pObject = rhs;
        }
        return *this;
    }
    T* pObject;
};
class ContainerItemExtra {
public:
    bool IsDefault() const;
    void AddToExtraDataList(BSTSmartPointer<ExtraDataList> aspExtra, TESBoundObject* apBaseObject) const;
};
class TESObjectREFR;
class ObjectRefHandle {
public:
    unsigned bits;
};
struct INSTANCE_FILTER;
class TESObjectREFR : public TESForm {
public:
    struct RemoveItemData {
        StackArray StackData;
        TESBoundObject* pObject;
        int iCount;
        unsigned eReason;
        TESObjectREFR* pOtherContainer;
        const NiPoint3* pDropLoc;
        const NiPoint3* pRotate;
        RemoveItemData(TESBoundObject* object, int count)
            : pObject(object), iCount(count), eReason(0), pOtherContainer(0), pDropLoc(0), pRotate(0) {}
    };
    virtual void slot74();
    virtual void slot75();
    virtual void slot76();
    virtual void slot77();
    virtual void slot78();
    virtual void slot79();
    virtual void slot80();
    virtual void slot81();
    virtual void slot82();
    virtual void slot83();
    virtual void slot84();
    virtual void slot85();
    virtual void slot86();
    virtual void slot87();
    virtual void slot88();
    virtual void slot89();
    virtual void slot90();
    virtual void slot91();
    virtual void slot92();
    virtual void slot93();
    virtual void slot94();
    virtual void slot95();
    virtual void slot96();
    virtual void slot97();
    virtual void slot98();
    virtual void slot99();
    virtual void slot100();
    virtual void slot101();
    virtual void slot102();
    virtual void slot103();
    virtual void slot104();
    virtual void slot105();
    virtual void slot106();
    virtual void slot107();
    virtual void slot108();
    virtual ObjectRefHandle RemoveItem(RemoveItemData& arData);
    char referenceData[0xc0];
    TESBoundObject* pObjectReference;
    void AddInventoryItem(TESBoundObject*, BSTSmartPointer<ExtraDataList>, unsigned, TESObjectREFR*, const INSTANCE_FILTER*, const TESObjectREFR*);
    void InitFromContainerExtra() throw();
};

// src: PC_PDB_2019 0x1403fdc80
void TESObjectREFR::InitFromContainerExtra() throw() {
    unsigned count = 0;
    TESContainer* container = pObjectReference ? static_cast<TESContainer*>(FUN_140154b60(pObjectReference, 0x544e4343)) : 0;
    ContainerObject** entries;
    if (container) {
        count = container->uiNumContainerObjects;
        entries = container->pContainerObjectsA;
    } else {
        entries = 0;
    }
    for (unsigned i = 0; i < count; ++i) {
        ContainerObject* entry = entries[i];
        if (entry->pObj && entry->pObj->cFormType != 0x38 && entry->pItemExtra && !entry->pItemExtra->IsDefault()) {
            RemoveItemData data(entry->pObj, entry->i_count);
            RemoveItem(data);
            BSTSmartPointer<ExtraDataList> extra;
            extra = new ExtraDataList;
            entry->pItemExtra->AddToExtraDataList(extra, entry->pObj);
            AddInventoryItem(entry->pObj, extra, entry->i_count, 0, 0, 0);
        }
    }
}
}   // namespace f4m_1403fdc80
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
