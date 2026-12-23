// src/f4staging/f4blk_140bf0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140bff920
namespace f4m_140bff920 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140bff920Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESForm;
class TESBoundObject;
class NiAVObject;
class TESObjectREFR;

// A 2D point.  src: PC_PDB_2019 (layout)
struct NiPoint2 {
    float x;
    float y;
};

// The 3D model of an inventory item.  src: PC_PDB_2019 BaseLoadedInventoryModel (layout), f4decomp_symbols.json
// (copy constructor); 16-byte aligned (its tuples are 96 bytes with the second member at 80).
struct __declspec(align(16)) BaseLoadedInventoryModel {
    BaseLoadedInventoryModel(const BaseLoadedInventoryModel& other);

    TESForm* spItemBase;
    TESBoundObject* pModelObj;
    NiAVObject* spModel;
    NiPoint2 PanMinima;
    NiPoint2 PanMaxima;
    float fInitialDistance;
    float fBoundRadius;
    float HorizontalBound;
    float VerticalBound;
    float VerticalBoundOffset;
};

// A workshop menu item's model and its place in the menu.  src: PC_PDB_2019 DisplayItemModel (layout)
struct DisplayItemModel : BaseLoadedInventoryModel {
    float fItemRotation;
    uint32_t uiUniqueIndex;
    uint16_t uiColumn;
    uint16_t uiIndex;
    uint16_t uiRow;
};

// A BSTTuple<DisplayItemModel, TESObjectREFR*>.  src: PC_PDB_2019 (layout)
struct Unknown140bff920Tuple {
    DisplayItemModel First;
    TESObjectREFR* Second;
};

// A BSTArray<BSTTuple<DisplayItemModel, TESObjectREFR*>, BSTArrayHeapAllocator>.
class Unknown140bff920Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // BSTArray<BSTTuple<DisplayItemModel, TESObjectREFR*> >::Add  src: PC_PDB_2019 0x140bff920
    uint32_t FUN_140bff920(const Unknown140bff920Tuple& aValue);
};

// Appends a copy of aValue; returns its index, or -1 when the array cannot grow.
uint32_t Unknown140bff920Array::FUN_140bff920(const Unknown140bff920Tuple& aValue)
{
    Unknown140bff920Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown140bff920Tuple));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<Unknown140bff920Tuple*>(data) + index) Unknown140bff920Tuple(aValue);
    }
    return index;
}

}   // namespace f4m_140bff920

// @f4 0x140bffcc0
namespace f4m_140bffcc0 {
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
class WorkshopMenu : public IMenu {
public:
    // WorkshopMenu::WorkshopMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    WorkshopMenu* FUN_140bede90(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pWorkshopMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a WorkshopMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<WorkshopMenu, &g_pWorkshopMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = DAT_146577eb0->Alloc(0x440);  // sizeof(WorkshopMenu)
    if (memory) {
        return static_cast<WorkshopMenu*>(memory)->FUN_140bede90(message);
    }
    return 0;
}
}   // namespace f4m_140bffcc0
