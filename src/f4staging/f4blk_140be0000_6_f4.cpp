// src/f4staging/f4blk_140be0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"

// @f4 0x140be6270
namespace f4m_140be6270 {
// Under the object's spin lock, clears the pending flag and runs the update helper.

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct Owner_140b30820_140be6270 {
    uint64_t unk00;
    uint8_t unk08;
    bool pending;
    uint16_t unk0A;
    BSSpinLock lock;
};

void FUN_140be5da0(Owner_140b30820_140be6270* self);

struct Locker_140b30820_140be6270 {
    Locker_140b30820_140be6270(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~Locker_140b30820_140be6270()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

void FUN_140be6270(Owner_140b30820_140be6270* self)
{
    Locker_140b30820_140be6270 locker(&self->lock);
    if (self->pending) {
        self->pending = false;
    }
    FUN_140be5da0(self);
}
}   // namespace f4m_140be6270

// @f4 0x140be6330
namespace f4m_140be6330 {
namespace Scaleform {

class SysAllocPaged;
class AllocInfo;

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from (set by
// Scaleform::MemoryHeap::CreateRootHeapMH).  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* DAT_146577eb0;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI (class key)
class UIMessage;

// A menu.  src: RTTI (class key)
class IMenu {
};

// src: RTTI (class key)
class VATSMenu : public IMenu {
public:
    // VATSMenu::VATSMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    VATSMenu* FUN_140bd3a50(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
namespace VATSMenuPrivate {
extern char* VATSMenuName;
}

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a VATSMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<VATSMenu, &VATSMenuPrivate::VATSMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = DAT_146577eb0->Alloc(0xF0);  // sizeof(VATSMenu)
    if (memory) {
        return static_cast<VATSMenu*>(memory)->FUN_140bd3a50(message);
    }
    return 0;
}
}   // namespace f4m_140be6330

// @f4 0x140be6580
namespace f4m_140be6580 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        const unsigned newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }

protected:
    long refCount;
};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

class NiAVObject : public NiRefObject {};

class TESForm {
protected:
    virtual ~TESForm();
    unsigned char formData[0x18];
};
class BGSBodyPart;
namespace ActionPoints { enum Action : int; }
namespace VATSMenuPrivate {
    struct ActionInfo {
        NiPointer<TESObjectREFR> spTarget;
        const BGSBodyPart* pPart;
        NiPointer<NiAVObject> spAimObj;
        ActionPoints::Action eAction;
        unsigned uiNumRoundsToFire, uiLoadedAmmoCount;
        float fActionPointCost, fChanceToHit, fDamageMult;
        bool bAttackSuccess, bCritical;
    };
}

class BSTSmallArrayHeapAllocatorCore {
protected:
    unsigned uiAllocSize : 31;
    unsigned uiUsingInternalBuffer : 1;
    union {
        void* heap;
        unsigned char local[8];
    } Buffer;
    void* GetData() { return uiUsingInternalBuffer ? Buffer.local : Buffer.heap; }
};
extern void FUN_141b11be0(BSTSmallArrayHeapAllocatorCore *self);
extern void FUN_141b10fc0(BSTArrayBase* self);
template<unsigned Bytes> class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
    unsigned char remainingInlineStorage[Bytes - 8];
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }

};

template<class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {};

typedef BSTSmallArray<VATSMenuPrivate::ActionInfo, 3> ActionList;
template<>
class BSTArray<ActionList, BSTSmallArrayHeapAllocator<2944> > : public BSTSmallArrayHeapAllocator<2944>, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

typedef BSTArray<ActionList, BSTSmallArrayHeapAllocator<2944> > ActionListArray;

// src: PC_PDB_2019 0x140be6580
void ActionListArray::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    ActionList* next = static_cast<ActionList*>(GetData()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next) {
        if (next->GetData()) {
            using VATSMenuPrivate::ActionInfo;
            const unsigned count = next->size;
            ActionInfo* action = next->GetData();
            for (unsigned j = 0; j < count; ++j, ++action)
                action->~ActionInfo();
            FUN_141b11be0(next);
            next->size = 0;
        }
        FUN_141b10fc0(next);
        next->~ActionList();
    }
}
}   // namespace f4m_140be6580
