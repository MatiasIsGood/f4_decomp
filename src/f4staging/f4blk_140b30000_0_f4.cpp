// src/f4staging/f4blk_140b30000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140b304c0
namespace f4m_140b304c0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class DynamicMemoryManagementPol;

// The engine's string.  src: PC_PDB_2019 (BSStringT<char,-1,DynamicMemoryManagementPol>)
template <class T, int MaxLength, class Policy>
class BSStringT {
public:
    BSStringT(const BSStringT& aCopy) : pString(nullptr), sLen(0), sMaxLen(0) { Set(aCopy.c_str(), 0); }

    const T* c_str() const { return pString ? pString : ""; }
    bool Set(const T* apString, size_t aMaxLength);

    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: PC_PDB_2019 (ExamineMenu)
class ExamineMenu {
public:
    // One line of a mod's property list.  src: PC_PDB_2019 ExamineMenu::PropertyModInfo
    struct PropertyModInfo {
        PropertyModInfo(const PropertyModInfo& other);

        BSString Label;
        BSString Value;
        int32_t iValue;
        float fValue;
        float fMultBy;
        bool bMult;
    };
};

// A pair of values.  src: PC_PDB_2019 BSTTuple
template <class T1, class T2>
struct BSTTuple {
    T1 First;
    T2 Second;
};

typedef BSTTuple<BSString, ExamineMenu::PropertyModInfo> Unknown140b304c0Item;

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown140b304c0Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140b304c0Functor {
    const void* const* vtable;
    Unknown140b304c0Allocator* allocator;
};

// A BSTArray<BSTTuple<BSString, ExamineMenu::PropertyModInfo>, BSScrapArrayAllocator>.  src: PC_PDB_2019 (BSTArray layout)
struct Unknown140b304c0Array {
    // Appends a copy of aValue; returns its index, or -1 when the array cannot grow.
    // src: PC_PDB_2019 0x140b304c0 (BSTArray<BSTTuple<BSStringT,ExamineMenu::PropertyModInfo>,BSScrapArrayAllocator>::Add)
    uint32_t FUN_140b304c0(const Unknown140b304c0Item& aValue);

    Unknown140b304c0Allocator allocator;
    BSTArrayBase base;
};

uint32_t Unknown140b304c0Array::FUN_140b304c0(const Unknown140b304c0Item& aValue)
{
    Unknown140b304c0Functor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown140b304c0Item));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<Unknown140b304c0Item*>(allocator.data) + index) Unknown140b304c0Item(aValue);
    }
    return index;
}
}   // namespace f4m_140b304c0

// @f4 0x140b30820
namespace f4m_140b30820 {
// Under the object's spin lock, clears the pending flag and runs the update helper.

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct Owner_140b30820 {
    uint64_t unk00;
    uint8_t unk08;
    bool pending;
    uint16_t unk0A;
    BSSpinLock lock;
};

void FUN_140b306c0(Owner_140b30820* self);

struct Locker_140b30820 {
    Locker_140b30820(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~Locker_140b30820()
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

void FUN_140b30820(Owner_140b30820* self)
{
    Locker_140b30820 locker(&self->lock);
    if (self->pending) {
        self->pending = false;
    }
    FUN_140b306c0(self);
}
}   // namespace f4m_140b30820

// @f4 0x140b308a0
namespace f4m_140b308a0 {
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
class ExamineMenu : public IMenu {
public:
    // ExamineMenu::ExamineMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    ExamineMenu* FUN_140b176c0(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pExamineMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a ExamineMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<ExamineMenu, &g_pExamineMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = DAT_146577eb0->Alloc(0x810);  // sizeof(ExamineMenu)
    if (memory) {
        return static_cast<ExamineMenu*>(memory)->FUN_140b176c0(message);
    }
    return 0;
}
}   // namespace f4m_140b308a0

// @f4 0x140b30f10
namespace f4m_140b30f10 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct ValueEvent_140b30f10 {
    uint8_t value;
    bool valid;

    ValueEvent_140b30f10() : valid(false) {}
    explicit ValueEvent_140b30f10(uint8_t a_value) : value(a_value), valid(true) {}
};

struct ValueSink_140b30f10 {
    virtual ~ValueSink_140b30f10();
    virtual int ProcessEvent(const ValueEvent_140b30f10& event, void* source);
};

struct ValueSource_140b30f10 {
    uint64_t unk00;
    uint8_t value;
    bool hasValue;
    BSSpinLock lock;
};

struct LockScope_140b30f10 {
    BSSpinLock* lock;
    explicit LockScope_140b30f10(BSSpinLock* a_lock) : lock(a_lock) { FUN_1400244d0(lock, 0); }
    ~LockScope_140b30f10()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, (long)next, (long)count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

// Sends the source's current value (or an empty event when it has none) to one sink under the source's lock.
int FUN_140b30f10(ValueSource_140b30f10* self, ValueSink_140b30f10** sink)
{
    LockScope_140b30f10 guard(&self->lock);
    ValueSink_140b30f10* target = *sink;
    if (self->hasValue) {
        target->ProcessEvent(ValueEvent_140b30f10(self->value), 0);
    } else {
        target->ProcessEvent(ValueEvent_140b30f10(), 0);
    }
    return 0;
}
}   // namespace f4m_140b30f10
