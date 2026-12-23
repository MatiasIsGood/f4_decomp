// src/f4staging/f4blk_140490000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x14049c000
namespace f4m_14049c000 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry {
    uint32_t key;
    void* value;
    UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry* FUN_14049c000(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry* UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry::FUN_14049c000(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_14049c000

// @f4 0x14049c050
namespace f4m_14049c050 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BGSLocation*>: one slot of the hash table.
struct UintBGSLocationEntry {
    uint32_t key;
    void* value;
    UintBGSLocationEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBGSLocationEntry* FUN_14049c050(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBGSLocationEntry* UintBGSLocationEntry::FUN_14049c050(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_14049c050

// @f4 0x14049c0a0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14049c0a0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESWorldSpace;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<TESWorldSpace, 74>* FUN_14049c0a0(ConcreteFormFactory<TESWorldSpace, 74>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESWorldSpace, 74>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14049c0a0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14049c110
namespace f4m_14049c110 {
void FUN_14049dd30(void* map);
void FUN_141b3d920(void* storage);
extern const void* const DAT_142c8a918[];
extern const void* const DAT_142c8a8d8[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapTESFileTESWorldSpaceOFFSET_DATA; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapTESFileTESWorldSpaceOFFSET_DATA(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c8a918;
    FUN_14049dd30(object);
    *static_cast<const void* const**>(object) = DAT_142c8a8d8;
    FUN_14049dd30(object);
    FUN_141b3d920(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14049c110

// @f4 0x14049c190
namespace f4m_14049c190 {
void FUN_14049dd30(void* map);
void FUN_141b3d920(void* storage);
extern const void* const DAT_142c8a8d8[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapBaseDFALLNiTMapItemTESFileTESWorldSpaceOFFSET_DATATESFileTESWorldSpaceOFFSET_DATA; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapBaseDFALLNiTMapItemTESFileTESWorldSpaceOFFSET_DATATESFileTESWorldSpaceOFFSET_DATA(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c8a8d8;
    FUN_14049dd30(object);
    FUN_141b3d920(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14049c190

// @f4 0x14049c200
namespace f4m_14049c200 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1407c1640(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14049c200(void* object, uint32_t flags)
{
    FUN_1407c1640(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14049c200

// @f4 0x14049c260
namespace f4m_14049c260 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14049b570(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14049c260(void* object, uint32_t flags)
{
    FUN_14049b570(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14049c260

// @f4 0x14049c2c0
namespace f4m_14049c2c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140490540(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14049c2c0(void* object, uint32_t flags)
{
    FUN_140490540(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14049c2c0

// @f4 0x14049c320
namespace f4m_14049c320 {
// The allocator a scrap array hands to BSTArrayBase.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    uint32_t m_uiUnused00;  // +0x00
    uint32_t m_uiUnused04;  // +0x04
};

// One stored pair of pointers.  src: reasoned name
struct ScrapPair
{
    void* first;   // +0x00
    void* second;  // +0x08
};

// A record array allocated from the scrap heap.  src: reasoned name
class ScrapPairArray : public BSScrapArrayAllocator
{
public:
    ScrapPair* m_pItems;    // +0x08
    uint32_t m_uiCapacity;  // +0x10
    uint32_t m_uiUnused14;  // +0x14
    BSTArrayBase m_base;    // +0x18
};

// Appends a copy of one pair and returns its index, or -1 when the array cannot grow.
// src: reasoned name
uint32_t ScrapPairArray_Add(ScrapPairArray* self, const ScrapPair* aValue)
{
    uint32_t capacity = self->m_uiCapacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(self);
    uint32_t slot = self->m_base.AddUninitialized(allocator, capacity, sizeof(ScrapPair));
    if (slot != 0xFFFFFFFF)
    {
        ScrapPair* element = &self->m_pItems[slot];
        if (element)
            *element = *aValue;
    }
    return slot;
}
}   // namespace f4m_14049c320

// @f4 0x14049c390
namespace f4m_14049c390 {
struct Anonymous_namespace_WorldSkyCellSaveData;  // `anonymous_namespace'::WorldSkyCellSaveData
class ScrapHeap;

// BSTArray<`anonymous_namespace'::WorldSkyCellSaveData, BSScrapArrayAllocator>
struct Anonymous_namespace_WorldSkyCellSaveDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_WorldSkyCellSaveDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(`anonymous_namespace'::WorldSkyCellSaveData) */);
}
}   // namespace f4m_14049c390

// @f4 0x14049c3d0
namespace f4m_14049c3d0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<int, TESObjectCELL*>: one slot of the hash table.
struct IntTESObjectCELLEntry {
    uint32_t key;
    void* value;
    IntTESObjectCELLEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<int, TESObjectCELL*>>
struct IntTESObjectCELLEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_14049c3d0(uint32_t count);
};

// Allocates the entry block for count entries.
void* IntTESObjectCELLEntryAllocator::FUN_14049c3d0(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(IntTESObjectCELLEntry), 0, false);
}
}   // namespace f4m_14049c3d0

// @f4 0x14049c420
namespace f4m_14049c420 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BSSimpleList<TESObjectREFR*>*>: one slot of the hash table.
struct UintBSSimpleListTESObjectREFREntry {
    uint32_t key;
    void* value;
    UintBSSimpleListTESObjectREFREntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BSSimpleList<TESObjectREFR*>*>>
struct UintBSSimpleListTESObjectREFREntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_14049c420(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBSSimpleListTESObjectREFREntryAllocator::FUN_14049c420(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(UintBSSimpleListTESObjectREFREntry), 0, false);
}
}   // namespace f4m_14049c420

// @f4 0x14049c470
namespace f4m_14049c470 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry {
    uint32_t key;
    void* value;
    UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>*>>
struct UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_14049c470(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntryAllocator::FUN_14049c470(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(UintBSTArrayNiPointerTESObjectREFRBSTArrayHeapAllocatorEntry), 0, false);
}
}   // namespace f4m_14049c470

// @f4 0x14049c4c0
namespace f4m_14049c4c0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BGSLocation*>: one slot of the hash table.
struct UintBGSLocationEntry {
    uint32_t key;
    void* value;
    UintBGSLocationEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BGSLocation*>>
struct UintBGSLocationEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_14049c4c0(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBGSLocationEntryAllocator::FUN_14049c4c0(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(UintBGSLocationEntry), 0, false);
}
}   // namespace f4m_14049c4c0

// @f4 0x14049c510
namespace f4m_14049c510 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_14049c510()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, 24, 0, false);
}
}   // namespace f4m_14049c510

// @f4 0x14049c690
namespace f4m_14049c690 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14049c690(bool enable);
};

void NiCamera::FUN_14049c690(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14049c690

// @f4 0x14049c6c0
namespace f4m_14049c6c0 {
// Array whose storage lives behind an allocator header.
struct ScrapArray
{
    void* allocator;    // 0x00
    void* data;         // 0x08
    uint32_t capacity;  // 0x10
    uint32_t pad14;
    uint32_t size;      // 0x18

    void FUN_14049c6c0(bool freeMemory);
};

void FUN_141b114b0(ScrapArray* array);

// Empties the array, releasing its block first when asked to.
void ScrapArray::FUN_14049c6c0(bool freeMemory)
{
    if (data)
    {
        if (freeMemory)
            FUN_141b114b0(this);
        size = 0;
    }
}
}   // namespace f4m_14049c6c0

// @f4 0x14049c720
namespace f4m_14049c720 {
class WorldSpaceOffsetMap
{
public:
    void FUN_14049c720();
};

void WorldSpaceOffsetMap::FUN_14049c720()
{
}
}   // namespace f4m_14049c720

// @f4 0x14049c730
namespace f4m_14049c730 {
struct Arr { void* p0; void* data; };
struct Rec { void* f0; uint32_t f8; uint8_t unknownc[4]; };
// Zeroes count 16-byte records starting at data[index].
void FUN_14049c730(Arr* arr, uint32_t index, uint32_t count)
{
    Rec* p = (Rec*)((char*)arr->data + (size_t)index * 16);
    for (uint32_t i = 0; i < count; ++i) {
        if (p) {
            p->f0 = 0;
            p->f8 = 0;
        }
        p = (Rec*)((char*)p + 0x10);
    }
}
}   // namespace f4m_14049c730

// @f4 0x14049c760
namespace f4m_14049c760 {
void FUN_14049c760(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        int value = *(int*)apArg3;
        *(int*)apArg1 = value;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace f4m_14049c760

// @f4 0x14049c780
namespace f4m_14049c780 {
void FUN_14049c780(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        int value = *(int*)apArg3;
        *(int*)apArg1 = value;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace f4m_14049c780

// @f4 0x14049c7a0
namespace f4m_14049c7a0 {
void FUN_14049c7a0(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        int value = *(int*)apArg3;
        *(int*)apArg1 = value;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace f4m_14049c7a0

// @f4 0x14049c7c0
namespace f4m_14049c7c0 {
void FUN_14049c7c0(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        int value = *(int*)apArg3;
        *(int*)apArg1 = value;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace f4m_14049c7c0

// @f4 0x14049c7e0
namespace f4m_14049c7e0 {
class MemoryManager;
class TESWorldSpace;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESWorldSpace* FUN_1404902c0(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESWorldSpace, static_cast<ENUM_FORM_ID>(74)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESWorldSpace* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESWorldSpace* ConcreteFormFactory<TESWorldSpace, static_cast<ENUM_FORM_ID>(74)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x2d0;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_1404902c0(storage);
    }
    return nullptr;
}
}   // namespace f4m_14049c7e0

// @f4 0x14049c830
namespace f4m_14049c830 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14049c830(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14049c830

// @f4 0x14049c870
namespace f4m_14049c870 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14049c870(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14049c870

// @f4 0x14049c8b0
namespace f4m_14049c8b0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14049c8b0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14049c8b0

// @f4 0x14049c8f0
namespace f4m_14049c8f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14049c8f0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14049c8f0

// @f4 0x14049c930
namespace f4m_14049c930 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14049c930(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14049c930

// @f4 0x14049c970
namespace f4m_14049c970 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_14049c970_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_14049c970(void* self, FUN_14049c970_Struct* ptr)
{
    ptr->unk10 = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
}
}   // namespace f4m_14049c970

// @f4 0x14049cb60
namespace f4m_14049cb60 {
// One entry of the hash map: key, value, chain link.
struct Entry14049cb60 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry14049cb60* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable14049cb60 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry14049cb60* sentinel;   // 10 (end of chain)

    Entry14049cb60* FUN_14049cb60(Entry14049cb60* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry14049cb60* ScatterTable14049cb60::FUN_14049cb60(Entry14049cb60* entries, uint32_t hash, const uint32_t& key)
{
    Entry14049cb60* result = NULL;
    if (entries != NULL)
    {
        Entry14049cb60* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_14049cb60

// @f4 0x14049cbc0
namespace f4m_14049cbc0 {
struct Form;

struct FormEntry
{
    uint32_t formId;
    Form* form;
    FormEntry* next;
};

struct FormTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    FormEntry* chainEnd;
};

FormEntry* FUN_14049cbc0(const FormTable* table, FormEntry* entries, uint32_t hash, const uint32_t& formId)
{
    FormEntry* result = 0;
    if (entries)
    {
        const size_t index = static_cast<size_t>(table->capacity - 1) & hash;
        FormEntry* entry = entries + index;
        if (entry && entry->next)
        {
            const uint32_t requested = formId;
            do
            {
                if (entry->formId == requested)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    return result;
}
}   // namespace f4m_14049cbc0

// @f4 0x14049cc20
namespace f4m_14049cc20 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_14049cc20(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_14049cc20(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_14049cc20

// @f4 0x14049cc80
namespace f4m_14049cc80 {
struct HashNode
{
    HashNode* next;
    void* key;
    void* value;
};

class HashMap
{
public:
    virtual ~HashMap();
    virtual uint32_t Hash(void* key);
    virtual bool KeysEqual(void* key, void* nodeKey);

    uint64_t unk08;
    HashNode** buckets;

    bool FUN_14049cc80(void* key, void** outValue);
};

bool HashMap::FUN_14049cc80(void* key, void** outValue)
{
    uint32_t index = Hash(key);
    for (HashNode* node = buckets[index]; node; node = node->next) {
        if (KeysEqual(key, node->key)) {
            *outValue = node->value;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14049cc80

// @f4 0x14049cd00
namespace f4m_14049cd00 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool FUN_14049cd00(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace f4m_14049cd00

// @f4 0x14049cd90
namespace f4m_14049cd90 {
void FUN_141b107a0(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_14049cd90
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_14049cd90* next;
};

struct HashMap_14049cd90
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_14049cd90* sentinel;
    uint64_t unk18;
    HashMapEntry_14049cd90* entries;
};

bool FUN_14049cd90(const HashMap_14049cd90* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, a_key, 0);

    const HashMapEntry_14049cd90* found = 0;
    if (a_map->entries) {
        const HashMapEntry_14049cd90* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_14049cd90

// @f4 0x14049ce20
namespace f4m_14049ce20 {
void FUN_141b107a0(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_14049ce20
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_14049ce20* next;
};

struct HashMap_14049ce20
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_14049ce20* sentinel;
    uint64_t unk18;
    HashMapEntry_14049ce20* entries;
};

bool FUN_14049ce20(const HashMap_14049ce20* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, a_key, 0);

    const HashMapEntry_14049ce20* found = 0;
    if (a_map->entries) {
        const HashMapEntry_14049ce20* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_14049ce20

// @f4 0x14049cf00
namespace f4m_14049cf00 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESWorldSpace factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESWorldSpaceFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x4a);
}
}   // namespace f4m_14049cf00

// @f4 0x14049cf10
namespace f4m_14049cf10 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14049cf10(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14049cf10

// @f4 0x14049cf20
namespace f4m_14049cf20 {
struct Obj {
    char m_pad_0x0[0x2c8];
    void* m_value;
};

void* FUN_14049cf20(Obj* self) { return self->m_value; }
}   // namespace f4m_14049cf20

// @f4 0x14049cf30
namespace f4m_14049cf30 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's member at +0x8.  src: reasoned name
struct Part {
    char unknown000[0x8];
    Member member;
};

// An object with an optional part at +0x2c8.  src: reasoned name
struct Owner {
    char unknown000[0x2c8];
    Part* part;

    Member* FUN_14049cf30() const;
};

// The part's member, or the default when there is no part.
Member* Owner::FUN_14049cf30() const
{
    return part ? &part->member : 0;
}
}   // namespace f4m_14049cf30

// @f4 0x14049cf50
namespace f4m_14049cf50 {
// BSTScatterTableEntry<int, TESObjectCELL*>: one slot of the hash table.
struct IntTESObjectCELLEntry {
    uint32_t key;
    void* value;
    IntTESObjectCELLEntry* next;
};

// BSTScatterTableKernel for keys int and values TESObjectCELL*: the counts of a hash table.
struct IntTESObjectCELLEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    IntTESObjectCELLEntry* FUN_14049cf50(IntTESObjectCELLEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
IntTESObjectCELLEntry* IntTESObjectCELLEntryKernel::FUN_14049cf50(IntTESObjectCELLEntry* entries)
{
    IntTESObjectCELLEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14049cf50

// @f4 0x14049cfb0
namespace f4m_14049cfb0 {
// BSTScatterTableEntry<uint, BSSimpleList<TESObjectREFR*>*>: one slot of the hash table.
struct UintBSSimpleListTESObjectREFREntry {
    uint32_t key;
    void* value;
    UintBSSimpleListTESObjectREFREntry* next;
};

// BSTScatterTableKernel for keys uint and values BSSimpleList<TESObjectREFR*>*: the counts of a hash table.
struct UintBSSimpleListTESObjectREFREntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSSimpleListTESObjectREFREntry* FUN_14049cfb0(UintBSSimpleListTESObjectREFREntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSSimpleListTESObjectREFREntry* UintBSSimpleListTESObjectREFREntryKernel::FUN_14049cfb0(UintBSSimpleListTESObjectREFREntry* entries)
{
    UintBSSimpleListTESObjectREFREntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14049cfb0
