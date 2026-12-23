// src/f4staging/f4blk_140110000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>

// @f4 0x140112530
namespace f4m_140112530 {
class EventTarget;
class EventSource;
struct EventManager {
    uint8_t unk00[0x58];
    EventTarget* override;
};

extern EventManager* DAT_145aa4288;
void FUN_1403ba3c0(EventTarget* target, void* sender, float value, void* data, float weight, void* extra, void* context);
EventSource* FUN_1400f7a80(EventManager* manager);
void FUN_140497b20(EventSource* source, void* sender, float value, void* data, float weight, void* extra, void* context);

// Forwards the event to the manager's override target when one is set, otherwise to its current source.
void FUN_140112530(void* unused, void* sender, float value, void* data, float weight, void* extra, void* context) {
    EventManager* manager = DAT_145aa4288;
    if (manager->override) {
        FUN_1403ba3c0(manager->override, sender, value, data, weight, extra, context);
    } else if (FUN_1400f7a80(manager)) {
        FUN_140497b20(FUN_1400f7a80(DAT_145aa4288), sender, value, data, weight, extra, context);
    }
}
}   // namespace f4m_140112530

// @f4 0x1401125e0
namespace f4m_1401125e0 {
struct Obj {
    uint8_t pad0[0x40];
    uint8_t flags;
    uint8_t pad41[0x87];
    void* handler;
};

void FUN_140497b20(void* h, void* c, float d, void* e, float f, void* g, void* hh);
void FUN_1403ba850(void* o, void* c, float d, void* e, float f, void* g, void* hh);

void FUN_1401125e0(void* a, Obj* b, void* c, float d, void* e, float f, void* g, void* h)
{
    if (b) {
        if (g) {
            if (!(b->flags & 1)) {
                if (b->handler) {
                    FUN_140497b20(b->handler, c, d, e, f, g, h);
                }
            } else {
                FUN_1403ba850(b, c, d, e, f, g, h);
            }
        }
    }
}
}   // namespace f4m_1401125e0

// @f4 0x140112670
namespace f4m_140112670 {
struct ImpactEffectTarget
{
    char pad00[0x40];
    uint8_t flags;
};

struct ImpactEffectOwner
{
    char pad00[0xb8];
    ImpactEffectTarget* effectTarget;
    char padC0[0x10];
    char position[0x10];
};

void* FUN_14040f290(ImpactEffectOwner* owner);
void FUN_1403ba3c0(ImpactEffectTarget* target, void* position, float scale, void* data, float time, void* extraA, void* extraB);
void FUN_140497b20(void* handler, void* position, float scale, void* data, float time, void* extraA, void* extraB);

// src: reasoned name (forwards an effect to the owner's enabled target, or to its fallback handler)
void ForwardImpactEffect(void* self, ImpactEffectOwner* owner, float scale, void* data, float time, void* extraA, void* extraB)
{
    if (!owner)
        return;
    ImpactEffectTarget* target = owner->effectTarget;
    if (target && !(target->flags & 1))
        target = 0;
    void* handler = FUN_14040f290(owner);
    if (target)
        FUN_1403ba3c0(target, owner->position, scale, data, time, extraA, extraB);
    else if (handler)
        FUN_140497b20(handler, owner->position, scale, data, time, extraA, extraB);
}
}   // namespace f4m_140112670

// @f4 0x140112760
namespace f4m_140112760 {
// One array of pointers per category (24 bytes: items, capacity, size).
struct ItemArray140112760 {
    void** items;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
    uint32_t unk14;
};

struct Owner140112760 {
    uint8_t unk00[0x68];
    ItemArray140112760 arrays[1];
};

// The item at the index in the category's array, or nothing past its end.
void* FUN_140112760(Owner140112760* owner, uint8_t category, uint32_t index)
{
    if (index < owner->arrays[category].size)
        return owner->arrays[category].items[index];
    return nullptr;
}
}   // namespace f4m_140112760

// @f4 0x140112790
namespace f4m_140112790 {
struct GroupedReferenceArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase elements;
};

// src: reasoned first-match lookup within an indexed group of reference arrays.
uint32_t FindGroupedReferenceIndex(const void *owner, uint8_t group,
                                  const void *value) {
  const GroupedReferenceArray *array =
      reinterpret_cast<const GroupedReferenceArray *>(
          static_cast<const uint8_t *>(owner) + 0x68) +
      group;
  uint32_t found = static_cast<uint32_t>(-1);
  uint32_t count = array->elements.size;
  for (uint32_t index = 0; index < count; ++index) {
    if (found != static_cast<uint32_t>(-1))
      break;
    void *const *entries = static_cast<void *const *>(array->allocator.data);
    if (entries[index] == value)
      found = index;
  }
  return found;
}
}   // namespace f4m_140112790

// @f4 0x1401127e0
namespace f4m_1401127e0 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct GroupSet {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    PointerArray groups[2];

    void FUN_1401127e0(uint8_t index, void* item);
};

void GroupSet::FUN_1401127e0(uint8_t index, void* item)
{
    PointerArray* arr = &groups[index];
    uint32_t found = 0xffffffff;
    uint32_t i = 0;
    if (arr->size) {
        size_t off = i;
        for (; i < arr->size && found == 0xffffffff; ++i, off += 8) {
            if (*(void**)((uint8_t*)arr->data + off) == item)
                found = i;
        }
    }
    if (found != 0xffffffff) {
        uint32_t count = 1;
        uint32_t remaining = arr->size - found - 1;
        if (remaining < count)
            count = remaining;
        arr->MoveItems(arr->data, found, arr->size - count, count, 8);
        --arr->size;
    }
}
}   // namespace f4m_1401127e0

// @f4 0x140112890
namespace f4m_140112890 {
struct FUN_140112890_Entry
{
    uint32_t value;
    uint8_t  unk04[0x14];
};

// Reasoned: the value of entry i (24-byte entries at 0x78).
struct FUN_140112890_Table
{
    uint32_t FUN_140112890(uint8_t index) const;

    uint8_t             unk00[0x78];
    FUN_140112890_Entry entries[1]; // 0x78
};

uint32_t FUN_140112890_Table::FUN_140112890(uint8_t index) const
{
    return entries[index].value;
}
}   // namespace f4m_140112890

// @f4 0x1401128b0
namespace f4m_1401128b0 {
// Does nothing (an empty override or callback).
void FUN_1401128b0()
{
}
}   // namespace f4m_1401128b0

// @f4 0x1401128c0
namespace f4m_1401128c0 {
struct Owner_1401128c0
{
    char pad00[0xf78];
    void** items;           // 0xf78
    uint8_t padf80[2];
    uint16_t count;         // 0xf82

    void* FUN_1401128c0(uint32_t index);
};

void* Owner_1401128c0::FUN_1401128c0(uint32_t index)
{
    if (index >= count)
        return 0;
    return items[index];
}
}   // namespace f4m_1401128c0

// @f4 0x1401129f0
namespace f4m_1401129f0 {
extern unsigned DAT_1467347b4;                 // _tls_index
extern __declspec(thread) int DAT_146a8c9c0;   // current node tag

// src: PDB 1.10.155
struct BGSAddonNode
{
    uint8_t pad0[0xa8];
    uint32_t iIndex; // 0xa8
};

// src: PDB 1.10.155
struct AddonNodeArray
{
    void* vftable;          // 0x00
    BGSAddonNode** m_pBase; // 0x08
    uint16_t m_usMaxSize;   // 0x10
    uint16_t m_usSize;      // 0x12
    uint16_t m_usESize;     // 0x14
    uint16_t m_usGrowBy;    // 0x16
};

// src: PDB 1.10.155
struct TESDataHandler
{
    uint8_t pad0[0xf70];
    AddonNodeArray arrayAddonNodes; // 0xf70
};

// Saves the current node tag for the scope and marks a removal.  // src: PDB 1.10.155
struct NodeTagScope
{
    int saved;
    NodeTagScope() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x62; }
    ~NodeTagScope() { DAT_146a8c9c0 = saved; }
};

// TESDataHandler::RemoveAddonNode  // src: PDB 1.10.155
void FUN_1401129f0(TESDataHandler* self, BGSAddonNode* apAddonNode)
{
    if (apAddonNode == nullptr)
        return;

    NodeTagScope scope;

    AddonNodeArray& nodes = self->arrayAddonNodes;
    uint32_t iIndex = apAddonNode->iIndex;
    if (iIndex < nodes.m_usSize)
    {
        BGSAddonNode** base = nodes.m_pBase;
        BGSAddonNode** slot = base + iIndex;
        BGSAddonNode* removed = *slot;
        *slot = nullptr;
        if (removed != nullptr)
            --nodes.m_usESize;
        unsigned int last = (uint16_t)(nodes.m_usSize - 1);
        if (iIndex == last)
            nodes.m_usSize = (uint16_t)last;
    }

    DAT_146a8c9c0 = scope.saved;
}
}   // namespace f4m_1401129f0

// @f4 0x140112a80
namespace f4m_140112a80 {
extern "C" {
extern unsigned DAT_1467347b4;                 // _tls_index  // src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];           // MemoryManager cbuffer  // src: PDB 1.10.155
extern unsigned DAT_1438cce00;                  // MemoryManager uiinitFence  // src: PDB 1.10.155
extern __declspec(thread) int DAT_146a8c9c0;    // per-thread cell tag  // src: PDB 1.10.155
}

// TESObjectCELL vtable order  // src: PDB 1.10.155
struct TESObjectCELL
{
    virtual void* dtr_BaseFormComponent(int flags) = 0; // +0x000 slot 0
    virtual void v01() = 0;                             // +0x008
    virtual void v02() = 0;                             // +0x010
    virtual void v03() = 0;                             // +0x018
    virtual void v04() = 0;                             // +0x020
    virtual void v05() = 0;                             // +0x028
    virtual void v06() = 0;                             // +0x030
    virtual void v07() = 0;                             // +0x038
    virtual void v08() = 0;                             // +0x040
    virtual void v09() = 0;                             // +0x048
    virtual void v10() = 0;                             // +0x050
    virtual void v11() = 0;                             // +0x058
    virtual void v12() = 0;                             // +0x060
    virtual void v13() = 0;                             // +0x068
    virtual void v14() = 0;                             // +0x070
    virtual void v15() = 0;                             // +0x078
    virtual void v16() = 0;                             // +0x080
    virtual void v17() = 0;                             // +0x088
    virtual void v18() = 0;                             // +0x090
    virtual void v19() = 0;                             // +0x098
    virtual void v20() = 0;                             // +0x0a0
    virtual void v21() = 0;                             // +0x0a8
    virtual void v22() = 0;                             // +0x0b0
    virtual void v23() = 0;                             // +0x0b8
    virtual void v24() = 0;                             // +0x0c0
    virtual void v25() = 0;                             // +0x0c8
    virtual void v26() = 0;                             // +0x0d0
    virtual void v27() = 0;                             // +0x0d8
    virtual void v28() = 0;                             // +0x0e0
    virtual void v29() = 0;                             // +0x0e8
    virtual void v30() = 0;                             // +0x0f0
    virtual void v31() = 0;                             // +0x0f8
    virtual void v32() = 0;                             // +0x100
    virtual void v33() = 0;                             // +0x108
    virtual void v34() = 0;                             // +0x110
    virtual void v35() = 0;                             // +0x118
    virtual void v36() = 0;                             // +0x120
    virtual void v37() = 0;                             // +0x128
    virtual void v38() = 0;                             // +0x130
    virtual void v39() = 0;                             // +0x138
    virtual void v40() = 0;                             // +0x140
    virtual void v41() = 0;                             // +0x148
    virtual void v42() = 0;                             // +0x150
    virtual void v43() = 0;                             // +0x158
    virtual void v44() = 0;                             // +0x160
    virtual void v45() = 0;                             // +0x168
    virtual void v46() = 0;                             // +0x170
    virtual void v47() = 0;                             // +0x178
    virtual void v48() = 0;                             // +0x180
    virtual void v49() = 0;                             // +0x188
    virtual void v50() = 0;                             // +0x190
    virtual void v51() = 0;                             // +0x198
    virtual void v52() = 0;                             // +0x1a0
    virtual void v53() = 0;                             // +0x1a8
    virtual void v54() = 0;                             // +0x1b0
    virtual void v55() = 0;                             // +0x1b8
    virtual void v56() = 0;                             // +0x1c0
    virtual void v57() = 0;                             // +0x1c8
    virtual void v58() = 0;                             // +0x1d0
    virtual void SetFormEditorID(const char* editorID) = 0; // +0x1d8 slot 59

    char pad08[0x38];
    unsigned short sCellFlags; // +0x40
};

struct TESWorldSpace; // src: PDB 1.10.155

// src: PDB 1.10.155
struct TESDataHandler
{
    TESObjectCELL* NewCell(const char* apName, int aiX, int aiY, TESWorldSpace* apWorldSpace);
};

void FUN_141b0f450(void* cbuffer, unsigned* initFence);                          // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* FUN_141b0efd0(void* cbuffer, size_t size, unsigned int align, bool zeroed); // MemoryManager::Allocate        // src: PDB 1.10.155
TESObjectCELL* FUN_1403acbd0(TESObjectCELL* cell);                                // TESObjectCELL::TESObjectCELL    // src: PDB 1.10.155
void FUN_1403b5540(TESObjectCELL* cell, bool interior);                           // TESObjectCELL::SetInterior      // src: PDB 1.10.155
void FUN_1403aff30(TESObjectCELL* cell);                                          // TESObjectCELL::CreateCellData   // src: PDB 1.10.155
void FUN_1403b1120(TESObjectCELL* cell, int x, int y);                            // TESObjectCELL::SetDataCoord     // src: PDB 1.10.155
bool FUN_140493f20(TESWorldSpace* worldSpace, TESObjectCELL* cell);               // TESWorldSpace::AddCell          // src: PDB 1.10.155
void FUN_140152bc0(TESObjectCELL* cell);                                          // TESForm::InitItem               // src: PDB 1.10.155
void FUN_1403be470(TESObjectCELL* cell, bool hasTempData);                        // TESObjectCELL::SetHasTempData   // src: PDB 1.10.155

// Saves the thread-local cell tag on construction; the caller restores it when done.  // src: PDB 1.10.155
struct CellTagScope
{
    int saved;
    CellTagScope(int tag) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = tag; }
};

// TESDataHandler::NewCell  // src: PC_PDB_2019 0x140112a80
TESObjectCELL* TESDataHandler::NewCell(const char* apName, int aiX, int aiY, TESWorldSpace* apWorldSpace)
{
    if (apWorldSpace == nullptr)
        return nullptr;

    CellTagScope scope(0x67);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    TESObjectCELL* allocated = (TESObjectCELL*)FUN_141b0efd0(DAT_1438cc980, 0xF0, 0, false);
    TESObjectCELL* cell;
    if (allocated != nullptr)
        cell = FUN_1403acbd0(allocated);
    else
        cell = nullptr;

    if (apName != nullptr)
        cell->SetFormEditorID(apName);
    FUN_1403b5540(cell, false);
    cell->sCellFlags |= 2;
    FUN_1403aff30(cell);
    FUN_1403b1120(cell, aiX, aiY);

    if (!FUN_140493f20(apWorldSpace, cell))
    {
        cell->dtr_BaseFormComponent(1);
        cell = nullptr;
    }
    else
    {
        FUN_140152bc0(cell);
        FUN_1403be470(cell, true);
    }

    DAT_146a8c9c0 = scope.saved;
    return cell;
}
}   // namespace f4m_140112a80

// @f4 0x140112cf0
namespace f4m_140112cf0 {
struct Object_140112cf0
{
    uint16_t FUN_140112cf0() const;

    uint8_t unk00[0xF6C];
    uint16_t value; // 0xF6C
};

// Returns the field at 0xF6C.
uint16_t Object_140112cf0::FUN_140112cf0() const
{
    return value;
}
}   // namespace f4m_140112cf0

// @f4 0x140112d00
namespace f4m_140112d00 {
extern "C" void FUN_140127b50(void* self);

extern "C" void* FUN_140112d00(void* self, uint32_t index)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_140127b50(p + 0xF58);
    void** table = *reinterpret_cast<void***>(p + 0xF60);
    return table[index];
}
}   // namespace f4m_140112d00

// @f4 0x140112d40
namespace f4m_140112d40 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class T> class NiTMallocInterface;

template <class T, class Allocator> class NiTArray
{
public:
    virtual ~NiTArray();
    void Compact();

    unsigned int GetEffectiveSize() const { return m_usESize; }
    T GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    void SetAt(unsigned int uiIndex, const T& arElement)
    {
        if (uiIndex >= m_usSize)
        {
            m_usSize = (unsigned short)(uiIndex + 1);
            if (arElement)
                ++m_usESize;
        }
        else if (arElement)
        {
            if (!m_pBase[uiIndex])
                ++m_usESize;
        }
        else if (m_pBase[uiIndex])
        {
            --m_usESize;
        }
        m_pBase[uiIndex] = arElement;
    }

    T* m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};

template <class T> class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {};

class TESObjectCELL
{
public:
    // Editor ID of the cell (the name is a guess); this build keeps no editor IDs, so it is empty.
    const char* GetEditorID() const { return ""; }
};

class TESForm;
class TESObjectList;
class TESRegionList;
struct BGSHotloadCompletedEvent;
template <class Event> class BSTEventSink;

template <class Event>
class BSTEventSource
{
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};

class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>,
                       public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer>
{
public:
    void SortInteriorCells();

    TESObjectList* pObjectList;
    // One form array for each of the 159 form types.
    BSTArray<TESForm*> pFormArrayA[159];
    TESRegionList* pRegionList;
    NiTPrimitiveArray<TESObjectCELL*> arrayInteriorCells;
};

// src: PC_PDB_2019 0x140112d40
// Selection sort of the interior cells by editor ID.
void TESDataHandler::SortInteriorCells()
{
    arrayInteriorCells.Compact();
    int iCount = arrayInteriorCells.GetEffectiveSize();
    for (int i = 0; i < iCount - 1; ++i)
    {
        TESObjectCELL* pFirst = arrayInteriorCells.GetAt(i);
        TESObjectCELL* pLowest = pFirst;
        int iLowest = i;
        for (int j = i + 1; j < iCount; ++j)
        {
            TESObjectCELL* pCell = arrayInteriorCells.GetAt(j);
            if (pLowest)
            {
                if (pCell && _stricmp(pCell->GetEditorID(), pLowest->GetEditorID()) < 0)
                {
                    pLowest = pCell;
                    iLowest = j;
                }
            }
            else
            {
                pLowest = pCell;
                iLowest = j;
            }
        }
        if (pLowest && pLowest != pFirst)
        {
            arrayInteriorCells.SetAt(i, pLowest);
            arrayInteriorCells.SetAt(iLowest, pFirst);
        }
    }
}
}   // namespace f4m_140112d40

// @f4 0x140112f40
namespace f4m_140112f40 {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A worldspace.  src: RTTI
class TESWorldSpace {
public:
    // TESWorldSpace::GetCellCount  // src: modding community (Buffout 4 PDB)
    uint32_t FUN_140493f10();
};

// Holds every form the game loaded.  src: modding community (Buffout 4 PDB)
class TESDataHandler {
public:
    // TESDataHandler::GetCellCount  // src: modding community (Buffout 4 PDB)
    uint32_t GetCellCount();

    uint8_t pad000[0x758];  // src: reasoned (the worldspaces start at +0x758)
    PointerArray<TESWorldSpace> worldSpaces;
    uint8_t pad770[0x7fc];  // src: reasoned (the interior cell count is at +0xf6c)
    uint16_t interiorCellCount;
};

// The interior cells plus the cells of every worldspace.
uint32_t TESDataHandler::GetCellCount()
{
    uint32_t count = interiorCellCount;
    for (TESWorldSpace* worldSpace : worldSpaces) {
        if (worldSpace) {
            count += worldSpace->FUN_140493f10();
        }
    }
    return count;
}
}   // namespace f4m_140112f40
