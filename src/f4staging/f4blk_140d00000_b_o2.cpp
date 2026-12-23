// src/f4staging/f4blk_140d00000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x140d0b070
namespace f4m_140d0b070 {
uint64_t FUN_140cd9e40(uint32_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_140d0b070(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1);
    const uint64_t value3 = FUN_140cd9e40((static_cast<uint32_t>(value2) >> 6), arg2, arg3, arg4);
    return (static_cast<uint64_t>((static_cast<uint32_t>(value3) + static_cast<uint32_t>(value3))) + 9);
}
}   // namespace f4m_140d0b070

// @f4 0x140d0b0b0
namespace f4m_140d0b0b0 {
int FUN_140d0b0b0()
{
    return -1;
}
}   // namespace f4m_140d0b0b0

// @f4 0x140d0b0c0
namespace f4m_140d0b0c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x1f];
    unsigned char m8; // +0x8
};

void FUN_140cff550(void*);

void FUN_140d0b0c0(Object* apArg1)
{
    FUN_140cff550(&apArg1->m8);
}
}   // namespace f4m_140d0b0c0

// @f4 0x140d0b0d0
namespace f4m_140d0b0d0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140d0b0d0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint8_t value2 = *reinterpret_cast<uint8_t*>(value1);
    uint32_t value3 = value2 >> 6;
    return value3;
}
}   // namespace f4m_140d0b0d0

// @f4 0x140d0b0e0
namespace f4m_140d0b0e0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140d0b0e0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140d0b0e0

// @f4 0x140d0b0f0
namespace f4m_140d0b0f0 {
__int64 FUN_140d0b0f0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_140d0b0f0

// @f4 0x140d0b100
namespace f4m_140d0b100 {
struct ProfilerCategory_140d0b100
{
    const char* name;   
    uint32_t id;        
    uint32_t unk0c;     
};

ProfilerCategory_140d0b100* FUN_140d0b100(ProfilerCategory_140d0b100* category, uint32_t id)
{
    category->id = id;

    switch (id)
    {
    case 12:
        category->name = "Artificial Intelligence";
        category->unk0c = 0;
        break;
    case 13:
        category->name = "Pathfinding";
        category->unk0c = 12;
        break;
    case 14:
        category->name = "Combat AI";
        category->unk0c = 12;
        break;
    default:
        category->name = 0;
        category->unk0c = 0;
        break;
    }

    return category;
}
}   // namespace f4m_140d0b100

// @f4 0x140d0b160
namespace f4m_140d0b160 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

struct Part_140d0b160;
struct Holder_140d0b160;

extern Holder_140d0b160* DAT_145b673b8;

Part_140d0b160* FUN_141b3f430(void* memory);
Holder_140d0b160* FUN_141b3f930(void* memory, Part_140d0b160* part);
void FUN_141b3f360();

static inline Part_140d0b160* CreatePart_140d0b160()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 8, 0, false);
    return memory ? FUN_141b3f430(memory) : 0;
}

void FUN_140d0b160()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, false);
    DAT_145b673b8 = memory ? FUN_141b3f930(memory, CreatePart_140d0b160()) : 0;
    FUN_141b3f360();
}
}   // namespace f4m_140d0b160

// @f4 0x140d0b230
namespace f4m_140d0b230 {
void FUN_141b0edb0(void*, int, int);

void FUN_140d0b230(void* apArg1)
{
    FUN_141b0edb0(apArg1, 0x40000000, 0x400000);
}
}   // namespace f4m_140d0b230

// @f4 0x140d0b250
namespace f4m_140d0b250 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

class IMemoryHeap;

class MemoryManagerFields {
public:
    bool bInitialized;
    unsigned short iNumHeaps, iNumPhysicalHeaps;
    IMemoryHeap** ppHeaps;
    bool* pAllowOtherContextAllocs;
    IMemoryHeap* pHeapsByContextA[127];
    struct ThreadScrapHeap* pThreadScrapHeap;
    IMemoryHeap** ppPhysicalHeaps;
    IMemoryHeap* pBigAllocHeap;
    IMemoryHeap* pEmergencyHeap;
    class BSSmallBlockAllocator* pSmallBlockAllocator;
    struct CompactingStoreData* pCompactingStore;
    IMemoryHeap* pExternalHavokAllocator;
    bool bSpecialHeaps, bAllowPoolUse;
    unsigned iSysAllocBytes, iMallocBytes, iAlignmentForPools;
    unsigned iMainThreadMemoryProblemPassSignal;
};

struct VisibleActorArray : BSTArrayHeapAllocator, BSTArrayBase {};
class Main {
public:
    virtual ~Main();
    VisibleActorArray sortedVisibleHighActorsA;
    unsigned uiLocalMapRenderDelay;
    bool bQuitGame, bResetGame, bFullReset, bGameActive, bOnIdle, bReloadContent, bFreezeTime, bFreezeNextFrame;
    void* hWnd;
    void* hInstance;
    unsigned iThreadID;
};
extern Main* DAT_145aa4278;
class TES {
public:
    void CleanUpUnusedTextures(bool);
    bool ClearOldestBufferedCell();
    void PurgeBufferedCells();
};
extern TES* DAT_145aa4288;
class BSFaceGenManager { public: void UnloadAllCachedFaceGenData(); };
extern BSFaceGenManager* DAT_1458d0880;
namespace BSFaceGenDB { void FlushReleases(bool); }
namespace BGSCombinedCellGeometryDB { void PurgeCache(bool); }
namespace DeferredDeleter { void EnableDeferredDeleter(bool); void DeleteAll(); }
class NiObjectGarbage { public: static void ClearAll(bool); };
namespace BShkbHkxDB { void PurgeCache(bool); }
namespace BSTextureDB { void CacheClear(bool); }
class BSScaleformFileOpener { public: static void FlushReleases(bool); };
class bhkWorld { public: static void GarbageCollectHavokMemory(); };
extern void FUN_141b0e340(MemoryManager*);
extern void FUN_141b0e360(MemoryManager*, bool);
extern __declspec(thread) unsigned DAT_146a8c8bc;
extern __declspec(thread) unsigned DAT_146a8c8c0;


template<size_t StreamerBytes>
struct EntryDatabaseBase {
    void* pRootLocation;
    unsigned ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
    __declspec(align(128)) unsigned char ECache[128];
    unsigned char EStreamer[StreamerBytes];
    struct QueueStorage { void* firstBucketHead; } ReleaseQueue;
};
template<size_t StreamerBytes>
struct EntryDatabase {
    unsigned char entryInterface[208];
    EntryDatabaseBase<StreamerBytes> entries;
};
extern EntryDatabase<0x88500>* DAT_1458cd0a0;
extern void FUN_1400e78b0(EntryDatabaseBase<0x88500>::QueueStorage*, EntryDatabaseBase<0x88500>**);
extern EntryDatabase<0x22500>* DAT_145a1cc18;
extern void FUN_140d0c060(EntryDatabaseBase<0x22500>::QueueStorage*, EntryDatabaseBase<0x22500>**);
extern EntryDatabase<0x14500>* DAT_145a077c8;
extern void FUN_140d0be80(EntryDatabaseBase<0x14500>::QueueStorage*, EntryDatabaseBase<0x14500>**);
extern EntryDatabase<0x13500>* DAT_145a40070;
extern void FUN_140d0bca0(EntryDatabaseBase<0x13500>::QueueStorage*, EntryDatabaseBase<0x13500>**);
extern EntryDatabase<0x2500>* DAT_145a545b8;
extern void FUN_140d0bf70(EntryDatabaseBase<0x2500>::QueueStorage*, EntryDatabaseBase<0x2500>**);
extern EntryDatabase<0x2500>* DAT_1458d0790;
extern void FUN_140d0bd90(EntryDatabaseBase<0x2500>::QueueStorage*, EntryDatabaseBase<0x2500>**);

// src: PC_PDB_2019 0x140d0b250
unsigned FUN_140d0b250(MemoryManagerFields* manager, IMemoryHeap*, int aiMemoryPass, bool* apbAllowSystemAllocs)
{
    bool mainThread;
    if (DAT_145aa4278) {
        mainThread = GetCurrentThreadId() == DAT_145aa4278->iThreadID;
    } else {
        mainThread = true;
        aiMemoryPass = 6;
    }

    switch (aiMemoryPass) {
    case 0:
        DAT_146a8c8c0 = 0;
        if (mainThread)
            DAT_145aa4288->CleanUpUnusedTextures(false);
        break;
    case 2:
        DAT_1458d0880->UnloadAllCachedFaceGenData();
        BSFaceGenDB::FlushReleases(true);
        break;
    case 5: {
        BGSCombinedCellGeometryDB::PurgeCache(true);
        if (!mainThread)
            break;
        bool wasDisabled = (DAT_146a8c8bc & 1) == 0;
        DAT_146a8c8bc &= ~1u;
        DeferredDeleter::EnableDeferredDeleter(false);
        if (DAT_145aa4288->ClearOldestBufferedCell())
            aiMemoryPass = 4;
        else
            DAT_145aa4288->PurgeBufferedCells();
        DAT_145aa4288->CleanUpUnusedTextures(false);
        DeferredDeleter::EnableDeferredDeleter(true);
        if (!wasDisabled)
            DAT_146a8c8bc |= 1;
        else
            DAT_146a8c8bc &= ~1u;
    }
    case 4:
        if (hkMemoryRouter::getInstancePtr())
            DeferredDeleter::DeleteAll();
    case 3:
        if (hkMemoryRouter::getInstancePtr()) {
            NiObjectGarbage::ClearAll(true);
            {
                auto* database = &DAT_1458cd0a0->entries;
                auto* queue = &database->ReleaseQueue;
                for (size_t remaining = 512; remaining; --remaining)
                    FUN_1400e78b0(queue, &database);
            }
            BShkbHkxDB::PurgeCache(true);
            {
                auto* database = &DAT_145a1cc18->entries;
                auto* queue = &database->ReleaseQueue;
                for (size_t remaining = 128; remaining; --remaining)
                    FUN_140d0c060(queue, &database);
            }
            {
                auto* database = &DAT_145a077c8->entries;
                auto* queue = &database->ReleaseQueue;
                for (size_t remaining = 128; remaining; --remaining)
                    FUN_140d0be80(queue, &database);
            }
            {
                auto* database = &DAT_145a40070->entries;
                auto* queue = &database->ReleaseQueue;
                for (size_t remaining = 128; remaining; --remaining)
                    FUN_140d0bca0(queue, &database);
            }
        }
        BSFaceGenDB::FlushReleases(true);
        BSTextureDB::CacheClear(false);
        BSScaleformFileOpener::FlushReleases(true);
        {
            auto* database = &DAT_145a545b8->entries;
            auto* queue = &database->ReleaseQueue;
            for (size_t remaining = 128; remaining; --remaining)
                FUN_140d0bf70(queue, &database);
        }
        {
            auto* database = &DAT_1458d0790->entries;
            auto* queue = &database->ReleaseQueue;
            for (size_t remaining = 2; remaining; --remaining)
                FUN_140d0bd90(queue, &database);
        }
        bhkWorld::GarbageCollectHavokMemory();
        FUN_141b0e340(&MemoryManager::Instance());
        FUN_141b0e360(&MemoryManager::Instance(), false);
        break;
    case 6:
        if (!*apbAllowSystemAllocs) {
            *apbAllowSystemAllocs = true;
            break;
        }
    case 7:
        FUN_141b0e340(&MemoryManager::Instance());
        FUN_141b0e360(&MemoryManager::Instance(), false);
        if (!mainThread) {
            manager->iMainThreadMemoryProblemPassSignal = 5;
            if (DAT_146a8c8c0 < 5000) {
                Sleep(1);
                ++DAT_146a8c8c0;
                --aiMemoryPass;
            }
        }
        break;
    }
    return aiMemoryPass + 1;
}
}   // namespace f4m_140d0b250

// @f4 0x140d0b620
namespace f4m_140d0b620 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d0b620(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d0b620

// @f4 0x140d0b690
namespace f4m_140d0b690 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d0b690(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d0b690

// @f4 0x140d0b6f0
namespace f4m_140d0b6f0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d0b6f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d0b6f0

// @f4 0x140d0b770
namespace f4m_140d0b770 {
extern unsigned char* DAT_1458d08a0;
void FUN_1400f2d90(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d0b770(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_1400f2d90(DAT_1458d08a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d0b770

// @f4 0x140d0b7f0
namespace f4m_140d0b7f0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d0b7f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d0b7f0

// @f4 0x140d0b870
namespace f4m_140d0b870 {
struct Manager140d0b870 {
    char pad000[0x200];
    char handles[8];  // 200
};
extern Manager140d0b870* DAT_1458d08a8;
// Register (id, object) in the manager's handle table.
void FUN_1400f2bb0(void* handles, void* object, uint32_t id);

// Visitor: register each object under the visitor's id; always continue (returns 0 = keep going).
struct Visitor140d0b870 {
    uint32_t id;

    bool FUN_140d0b870(void* const* object);
};

bool Visitor140d0b870::FUN_140d0b870(void* const* object)
{
    if (*object != NULL)
    {
        FUN_1400f2bb0(DAT_1458d08a8->handles, *object, id);
    }
    return false;
}
}   // namespace f4m_140d0b870

// @f4 0x140d0b900
namespace f4m_140d0b900 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d0b900(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d0b900

// @f4 0x140d0b950
namespace f4m_140d0b950 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d0b950(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d0b950

// @f4 0x140d0b9d0
namespace f4m_140d0b9d0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140d0b9d0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140d0b9d0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140d0b9d0* DAT_1458d08a0;
// Queue an entry on the manager's pending list.
void FUN_1400ee940(void* list, Entry140d0b9d0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140d0b9d0(void* context, Entry140d0b9d0** item)
{
    EntryManager140d0b9d0* manager = DAT_1458d08a0;
    Entry140d0b9d0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400ee940(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140d0b9d0

// @f4 0x140d0ba20
namespace f4m_140d0ba20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void FUN_1400ee940(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d0ba20(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee940(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d0ba20

// @f4 0x140d0bb60
namespace f4m_140d0bb60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140d0bb60(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d0bb60

// @f4 0x140d0bb80
namespace f4m_140d0bb80 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140d0bb80(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d0bb80

// @f4 0x140d0bbd0
namespace f4m_140d0bbd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a8;

void FUN_1400ee8d0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d0bbd0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a8);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee8d0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d0bbd0

// @f4 0x140d0bc20
namespace f4m_140d0bc20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a8;

void FUN_1400ee8d0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d0bc20(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a8);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee8d0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d0bc20

// @f4 0x140d0bca0
namespace f4m_140d0bca0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void FUN_14010c390(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void FUN_140d0bca0(SlotRing* ring, Owner* owner)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        FUN_14010c390(owner->context, node, index);
    }
}
}   // namespace f4m_140d0bca0

// @f4 0x140d0bd90
namespace f4m_140d0bd90 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct Node140d0bd90 {
    uint8_t unk00[0x18];
    Node140d0bd90* next;
};

// One of the two message lists, with its own spin lock.
struct Bucket140d0bd90 {
    volatile long lock;
    uint32_t unk04;
    Node140d0bd90* head;
    Node140d0bd90** tail;
};

struct Queue140d0bd90 {
    Bucket140d0bd90 buckets[2];
    volatile long current;
};

struct Handler140d0bd90;

void FUN_1400124f0(Handler140d0bd90* handler, Node140d0bd90* node, uint32_t bucketIndex);

// Swaps the active list and hands every queued node of the old one to the handler.
void FUN_140d0bd90(Queue140d0bd90* queue, Handler140d0bd90** handler)
{
    uint32_t index;
    do {
        index = queue->current;
    } while (_InterlockedCompareExchange(&queue->current, (index - 1) & 1, index) != (long)index);

    Bucket140d0bd90* bucket = &queue->buckets[index];
    Node140d0bd90* node = nullptr;
    for (;;) {
        uint32_t spins = 0;
        if (_InterlockedCompareExchange(&bucket->lock, 1, 0) != 0) {
            do {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
            } while (_InterlockedCompareExchange(&bucket->lock, 1, 0) != 0);
        }
        _mm_mfence();
        bool found;
        Node140d0bd90* head = bucket->head;
        if (head) {
            node = head;
            bucket->head = head->next;
            head->next = nullptr;
            found = true;
            if (!bucket->head)
                bucket->tail = &bucket->head;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&bucket->lock, 0);
        if (!found)
            break;
        FUN_1400124f0(*handler, node, index);
    }
}
}   // namespace f4m_140d0bd90

// @f4 0x140d0be80
namespace f4m_140d0be80 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void FUN_14010c210(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void FUN_140d0be80(SlotRing* ring, Owner* owner)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        FUN_14010c210(owner->context, node, index);
    }
}
}   // namespace f4m_140d0be80

// @f4 0x140d0bf70
namespace f4m_140d0bf70 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void FUN_140005ae0(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void FUN_140d0bf70(SlotRing* ring, Owner* owner)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        FUN_140005ae0(owner->context, node, index);
    }
}
}   // namespace f4m_140d0bf70
