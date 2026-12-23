// src/f4staging/f4blk_140b80000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140b819c0
namespace f4m_140b819c0 {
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
class PauseMenu : public IMenu {
public:
    // PauseMenu::PauseMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    PauseMenu* FUN_140b7e6d0(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pPauseMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a PauseMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<PauseMenu, &g_pPauseMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = DAT_146577eb0->Alloc(0x268);  // sizeof(PauseMenu)
    if (memory) {
        return static_cast<PauseMenu*>(memory)->FUN_140b7e6d0(message);
    }
    return 0;
}
}   // namespace f4m_140b819c0

// @f4 0x140b81e90
namespace f4m_140b81e90 {
// The engine's pooled string handle.  src: f4decomp_symbols.json
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const char* data;
};

// One saved holotape value.
struct HolotapeSaveData {
    BSFixedString key;
    BSFixedString value;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b81e90Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<HolotapeSaveData> on the heap allocator.
struct Unknown140b81e90Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    HolotapeSaveData* Data() const { return static_cast<HolotapeSaveData*>(data); }

    void Add(const HolotapeSaveData& item)
    {
        Unknown140b81e90Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(HolotapeSaveData));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (Data() + index) HolotapeSaveData(item);
        }
    }
};

// The singleton bases of the manager.  src: RTTI (BSTSingletonSDM, BSTSingletonSDMBase, BSTSDMTraits, BSTSingletonSDMOpStaticBuffer)
template <class T>
struct BSTSingletonSDMOpStaticBuffer {
};

template <class T, class Op>
struct BSTSDMTraits {
};

template <class Traits>
struct BSTSingletonSDMBase {
};

template <class T, template <class> class Op>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Op<T> > > {
    uint8_t unk00;
};

// Keeps the values the holotape programs saved.  src: PC_PDB_2019 0x140b81e90 (class layout)
class HolotapeDataManager : public BSTSingletonSDM<HolotapeDataManager, BSTSingletonSDMOpStaticBuffer> {
public:
    virtual ~HolotapeDataManager();

    void SetHolotapeData(const BSFixedString& astrKey, BSFixedString& val);

    Unknown140b81e90Array HolotapesDataA;
};

// Sets the value saved under astrKey, adding it when the key is new.  src: PC_PDB_2019 0x140b81e90
void HolotapeDataManager::SetHolotapeData(const BSFixedString& astrKey, BSFixedString& val)
{
    bool found = false;
    for (uint32_t index = 0; index < HolotapesDataA.size; ++index) {
        if (HolotapesDataA.Data()[index].key == astrKey) {
            HolotapesDataA.Data()[index].value = val;
            found = true;
            break;
        }
    }
    if (!found) {
        HolotapeSaveData saveData;
        saveData.key = astrKey;
        saveData.value = val;
        HolotapesDataA.Add(saveData);
    }
}
}   // namespace f4m_140b81e90
