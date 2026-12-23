// src/f4staging/f4blk_141260000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1412698d0
namespace f4m_1412698d0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1412698d0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();

namespace InventoryInterface {

class Handle;

}

// InventoryInterface::Handle::Handle(const Handle&).  src: PC_PDB_2019 0x1401a3480
void FUN_1401a3480(InventoryInterface::Handle* handle, const InventoryInterface::Handle& aruiCopy);

namespace InventoryInterface {

// A counted handle to an inventory item.  src: PC_PDB_2019 InventoryInterface::Handle
class Handle {
public:
    Handle(const Handle& aruiCopy) { FUN_1401a3480(this, aruiCopy); }

    uint32_t uiHandle;
};

}

// The allocator of a BSTSmallArray with room for 8 bytes in place: the top bit of the capacity word says the items
// are in the local buffer.  src: PC_PDB_2019 BSTSmallArrayHeapAllocator<8>
struct Unknown1412698d0Allocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint16_t localData[4];
    };
};

// A BSTSmallArray<unsigned short, 4>.  src: PC_PDB_2019 BSTSmallArray<unsigned short,4>
class Unknown1412698d0SmallArray {
public:
    Unknown1412698d0SmallArray(const Unknown1412698d0SmallArray& aRHS)
    {
        allocator.capacity = 0x80000000;
        FUN_141b10d00(&base);
        aRHS.FUN_140a97480(*this);
    }

    // BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> >::CopyTo  src: f4decomp_symbols.json
    bool FUN_140a97480(Unknown1412698d0SmallArray& arCopy) const;

    Unknown1412698d0Allocator allocator;
    BSTArrayBase base;
};

// An inventory item shown by a menu and its stack indices.  src: PC_PDB_2019 InventoryUserUIInterfaceEntry
struct InventoryUserUIInterfaceEntry {
    InventoryInterface::Handle hInvHandle;
    Unknown1412698d0SmallArray usStackIndexA;
};

static_assert(sizeof(InventoryUserUIInterfaceEntry) == 32, "InventoryUserUIInterfaceEntry");

// A BSScrapArray<InventoryUserUIInterfaceEntry>.
class Unknown1412698d0Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // Appends a copy of the entry and returns its index, or -1 when the array could not grow.
    // src: PC_PDB_2019 0x1412698d0 (BSTArray<InventoryUserUIInterfaceEntry,BSScrapArrayAllocator>::Add)
    uint32_t FUN_1412698d0(const InventoryUserUIInterfaceEntry& aValue);
};

uint32_t Unknown1412698d0Array::FUN_1412698d0(const InventoryUserUIInterfaceEntry& aValue)
{
    Unknown1412698d0Functor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(InventoryUserUIInterfaceEntry));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<InventoryUserUIInterfaceEntry*>(data) + index) InventoryUserUIInterfaceEntry(aValue);
    }
    return index;
}
}   // namespace f4m_1412698d0

// @f4 0x141269a60
namespace f4m_141269a60 {
// src: PC_PDB_2019 0x141269a60
// void BSTArray<InventoryUserUIInterfaceEntry, BSScrapArrayAllocator>::Clear(bool abFreeMemory)
// (Game/Interface/Menus/ContainerMenu.cpp): destroys the entries (small array, then inventory handle) and, when
// asked, frees the scrap storage.

// BSTArrayBase destructor (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator
{
public:
    void* GetBuffer() const { return pData; }
    void Deallocate();

    void* pScrapHeap;       // 00
    void* pData;            // 08
    unsigned int uiCapacity;// 10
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
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
    }

    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

namespace InventoryInterface {

// src: PC_PDB_2019 (InventoryInterface::Handle; its destructor is FUN_1401a3530)
struct Handle
{
    ~Handle() { FUN_1401a3530(); }
    void FUN_1401a3530();

    uint32_t uiID;
};

}   // namespace InventoryInterface

// src: PC_PDB_2019 (InventoryUserUIInterfaceEntry, reduced)
struct InventoryUserUIInterfaceEntry
{
    InventoryInterface::Handle hItem;           // 00
    BSTSmallArray<unsigned short, 4> StacksA;   // 08
};

template void BSTArray<InventoryUserUIInterfaceEntry, BSScrapArrayAllocator>::Clear(bool abFreeMemory);
}   // namespace f4m_141269a60

// @f4 0x141269b10
namespace f4m_141269b10 {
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
class ContainerMenu : public IMenu {
public:
    // ContainerMenu::ContainerMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    ContainerMenu* FUN_141263750(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pContainerMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a ContainerMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<ContainerMenu, &g_pContainerMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = DAT_146577eb0->Alloc(0x440);  // sizeof(ContainerMenu)
    if (memory) {
        return static_cast<ContainerMenu*>(memory)->FUN_141263750(message);
    }
    return 0;
}
}   // namespace f4m_141269b10

// @f4 0x141269ba0
namespace f4m_141269ba0 {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};

extern void FUN_141b10fc0(BSTArrayBase*);

template<class T, unsigned N>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        T stack[N];
        T* heap;
    };
    T* GetBuffer() { return local ? stack : heap; }
    void FUN_141b11be0();
};

template<class T, unsigned N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>, public BSTArrayBase {
public:
    ~BSTSmallArray()
    {
        if (this->GetBuffer()) {
            this->FUN_141b11be0();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

class InventoryInterface {
public:
    class Handle {
        unsigned uiID;
        void FUN_1401a3530();
    public:
        ~Handle() { FUN_1401a3530(); }
    };
};

class InventoryUserUIInterfaceEntry {
    InventoryInterface::Handle hInvHandle;
    BSTSmallArray<unsigned short, 4> usStackIndexA;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x141269ba0
void BSTArray<InventoryUserUIInterfaceEntry, BSScrapArrayAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    InventoryUserUIInterfaceEntry* next = static_cast<InventoryUserUIInterfaceEntry*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~InventoryUserUIInterfaceEntry();
}
}   // namespace f4m_141269ba0
