// src/f4staging/f4blk_140020000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x140022110
namespace f4m_140022110 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool zeroed);
void FUN_141b0f450(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void FUN_140022110(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_140022110

// @f4 0x1400221b0
namespace f4m_1400221b0 {
struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkMovementMessageUpdateRequestImmediate*));
}
}   // namespace f4m_1400221b0

// @f4 0x1400221f0
namespace f4m_1400221f0 {
struct BGSProcedureRangeExecState_WaypointRecord;  // BGSProcedureRangeExecState::WaypointRecord

// BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>
struct BGSProcedureRangeExecState_WaypointRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSProcedureRangeExecState_WaypointRecordArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 28  /* sizeof(BGSProcedureRangeExecState::WaypointRecord) */);
}
}   // namespace f4m_1400221f0

// @f4 0x140022230
namespace f4m_140022230 {
struct BSPointerHandleActorBSUntypedPointerHandle215;  // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPointerHandleActorBSUntypedPointerHandle215Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace f4m_140022230

// @f4 0x140022270
namespace f4m_140022270 {
extern "C" {
    void FUN_141b41e60();
    __declspec(dllimport) int memcpy_s(void* dest, uint64_t destSize, const void* src, uint64_t count);
}

void FUN_140022270(char* dst, char* src, uint32_t count)
{
    FUN_141b41e60();
    memcpy_s(dst, 0x10, src + (uint64_t)count * 16, 0x10);
    uint32_t idx = count + 1;
    *(uint64_t*)(dst + 0x10) = *(uint64_t*)(src + (uint64_t)idx * 8 + 0x40);
}
}   // namespace f4m_140022270

// @f4 0x1400222d0
namespace f4m_1400222d0 {
class PinnedArrayAllocator;
void FUN_141b10ff0(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_1400222d0();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_1400222d0()
{
    FUN_141b10ff0(allocator);
}
}   // namespace f4m_1400222d0

// @f4 0x1400222e0
namespace f4m_1400222e0 {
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

// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, RangeFollowerInfo*>: one slot of the hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry {
    uint32_t key;
    void* value;
    BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, RangeFollowerInfo*>>
struct BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_1400222e0(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntryAllocator::FUN_1400222e0(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry), 0, false);
}
}   // namespace f4m_1400222e0

// @f4 0x140022330
namespace f4m_140022330 {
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

// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, RangeLeaderInfo*>: one slot of the hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry {
    uint32_t key;
    void* value;
    BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, RangeLeaderInfo*>>
struct BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_140022330(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntryAllocator::FUN_140022330(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry), 0, false);
}
}   // namespace f4m_140022330

// @f4 0x1400224a0
namespace f4m_1400224a0 {
// Returns the read position of a paged buffer: at the end of the current page, the start of the next page when
// there is one; otherwise the current position with its owner.

struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x100 && page->next)
            where = page->next->data;
        return where;
    }

    Position FUN_1400224a0() const;

    unsigned char unknown000[8];
    void* owner;
    unsigned char unknown010[8];
    Page* page;
    unsigned char unknown020[8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::FUN_1400224a0() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_1400224a0

// @f4 0x1400225e0
namespace f4m_1400225e0 {
struct BGSProcedureRangeExecState_WaypointRecord;  // BGSProcedureRangeExecState::WaypointRecord

// BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>
struct BGSProcedureRangeExecState_WaypointRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSProcedureRangeExecState_WaypointRecordArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400225e0

// @f4 0x140022610
namespace f4m_140022610 {
struct BSPointerHandleActorBSUntypedPointerHandle215;  // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPointerHandleActorBSUntypedPointerHandle215Array::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140022610

// @f4 0x140022640
namespace f4m_140022640 {
// Reference-counted object with a virtual destructor.
class RefObject_140022640 {
public:
    virtual ~RefObject_140022640() throw();

    volatile long refCount;
};

struct DequeEntry_140022640 {
    RefObject_140022640* object;

    ~DequeEntry_140022640() throw() {
        RefObject_140022640* o = object;
        if (o && _InterlockedDecrement(&o->refCount) == 0)
            delete o;
    }
};

struct DequeBlock_140022640 {
    DequeEntry_140022640 entries[32];
    DequeBlock_140022640* next;
};

// Paged deque of entries (blocks of 32, spare blocks kept for reuse).
struct BlockDeque_140022640 {
    typedef DequeBlock_140022640 Block;

    void* allocator;
    Block* firstBlock;          // 0x08
    Block** lastLink;           // 0x10
    Block* lastBlock;           // 0x18
    Block* spareBlocks;         // 0x20
    DequeEntry_140022640* back; // 0x28
    DequeEntry_140022640* front;// 0x30
    uint32_t count;             // 0x38

    void FUN_141b138c0(Block* block) throw();
    void FUN_140022640(bool release);
};

void BlockDeque_140022640::FUN_140022640(bool release) {
    while (count != 0) {
        front->~DequeEntry_140022640();
        Block* first = firstBlock;
        ++front;
        if (front >= first->entries + 32) {
            Block* next = first->next;
            if (first == lastBlock) {
                back = 0;
                front = 0;
                lastLink = &firstBlock;
                lastBlock = 0;
            } else {
                front = next->entries;
            }
            if (release) {
                FUN_141b138c0(first);
            } else {
                first->next = spareBlocks;
                spareBlocks = firstBlock;
            }
            firstBlock = next;
        }
        --count;
    }

    while (firstBlock != 0) {
        Block* next = firstBlock->next;
        if (firstBlock == lastBlock) {
            back = 0;
            front = 0;
            lastLink = &firstBlock;
            lastBlock = 0;
        } else {
            front = next->entries;
        }
        if (release) {
            FUN_141b138c0(firstBlock);
        } else {
            firstBlock->next = spareBlocks;
            spareBlocks = firstBlock;
        }
        firstBlock = next;
    }

    lastBlock = 0;
    back = 0;
    front = 0;
    lastLink = &firstBlock;
    if (release) {
        while (spareBlocks != 0) {
            Block* next = spareBlocks->next;
            FUN_141b138c0(spareBlocks);
            spareBlocks = next;
        }
    }
}
}   // namespace f4m_140022640

// @f4 0x1400227d0
namespace f4m_1400227d0 {
extern "C" {
    void FUN_140025c40(void* self, uint32_t b);
}

struct S {
    uint64_t f0;
    uint64_t base;
    char pad[0x20];
    uint64_t cur;
    uint32_t count;
};

void FUN_1400227d0(S* self, uint8_t b)
{
    void* p = *(void**)self->cur;
    if (p) {
        if (_InterlockedDecrement((long*)((char*)p + 8)) == 0) {
            void** vt = *(void***)p;
            ((void(*)(void*, int))vt[0])(p, 1);
        }
    }
    uint64_t limit = self->base + 0x100;
    self->cur += 8;
    if (self->cur >= limit) FUN_140025c40(self, b);
    self->count--;
}
}   // namespace f4m_1400227d0

// @f4 0x140022830
namespace f4m_140022830 {
extern "C" {
    void FUN_14001c7c0(void*, void*, void*, bool);
    void FUN_141b137e0(void*, void*);
}

struct Node {
    char pad[0x40];
    Node* next;
};

struct S {
    uint32_t f0;
    char pad[4];
    Node* list;
    Node* head;
};

void FUN_140022830(S* self, bool flag)
{
    char tmp;
    FUN_14001c7c0(self, &self->list, &tmp, flag);
    if (flag) {
        Node* p = self->head;
        while (p) {
            Node* cur = p;
            p = p->next;
            FUN_141b137e0(self, cur);
        }
    }
    self->f0 = 0;
}
}   // namespace f4m_140022830

// @f4 0x140022890
namespace f4m_140022890 {
class Setting;
template <class T> class SettingCollection;

// src: RTTI and CommonLibF4, SettingCollection<Setting>::Close, slot 6.
extern "C" bool FUN_140022890(SettingCollection<Setting>*)
{
    return true;
}
}   // namespace f4m_140022890

// @f4 0x1400228a0
namespace f4m_1400228a0 {
// Does nothing (an empty override or callback).
void FUN_1400228a0()
{
}
}   // namespace f4m_1400228a0

// @f4 0x1400228b0
namespace f4m_1400228b0 {
// src: Fallout 4 1.10.163 disassembly
void InitializeArrayItems(BSTArrayHeapAllocator* allocator, uint32_t index, uint32_t count)
{
    uint32_t* item = static_cast<uint32_t*>(allocator->data) + index;
    if (count != 0) {
        uint64_t remaining = count;
        do {
            if (item)
                *item = 0;
            ++item;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_1400228b0

// @f4 0x1400228e0
namespace f4m_1400228e0 {
void FUN_1400228e0(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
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
}   // namespace f4m_1400228e0

// @f4 0x140022900
namespace f4m_140022900 {
void FUN_140022900(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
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
}   // namespace f4m_140022900

// @f4 0x1400229c0
namespace f4m_1400229c0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct VolU32_14000a8a0 {
    volatile uint32_t v;
};

struct HandleEntry_14000a8a0 {
    union {
        uint32_t uiEntryBits;
        struct {
            uint32_t uiNextFree : 21;
            uint32_t uiAge : 5;
            uint32_t bInUse : 1;
        };
    };
    uint32_t pad04;
    void* pObject;

    uint32_t GetAge() const { return uiAge << 21; }
    uint32_t GetNextFree() const { return uiEntryBits & 0x1FFFFFu; }
    void SetInUse() {
        uiEntryBits = (((uiEntryBits + 0x200000u) & 0x3E00000u) | (uiEntryBits & 0xFC1FFFFFu)) | 0x04000000u;
    }
};

struct BSHandleRefObject_14000a8a0 {
    uint8_t pad00[0x08];
    uint32_t uiRefCount;

    bool IsHandleValid() const { return ((uiRefCount >> 10) & 1) != 0; }
    uint32_t GetHandleEntryIndex() const { return uiRefCount >> 11; }
    void SetHandleEntryIndex(uint32_t idx) {
        uiRefCount &= 0x3FFu;
        uiRefCount |= (idx << 11) | 0x400u;
    }
};

struct Object_14000a8a0 {
    uint8_t pad00[0x20];
    BSHandleRefObject_14000a8a0 kRefObj;
};

struct BSPointerHandle_14000a8a0 {
    uint32_t uiHandle;
    BSPointerHandle_14000a8a0() : uiHandle(0) {}
    BSPointerHandle_14000a8a0(uint32_t idx, uint32_t age) : uiHandle(idx | age) {}
    bool operator==(const BSPointerHandle_14000a8a0& rhs) const { return uiHandle == rhs.uiHandle; }
    bool operator!=(const BSPointerHandle_14000a8a0& rhs) const { return uiHandle != rhs.uiHandle; }
};

extern "C" {
extern VolU32_14000a8a0 FUN_1438cd020;
extern uint32_t FUN_1438cd024;
extern uint8_t FUN_1438cd028[];
extern HandleEntry_14000a8a0 FUN_1438cd030[];
extern BSPointerHandle_14000a8a0 FUN_1438cce04;
void __fastcall FUN_141b109b0(void* lock);
void __fastcall FUN_141b10c00(void* lock);
void __fastcall FUN_14000a360(void** dst, BSHandleRefObject_14000a8a0* obj);
}

__forceinline BSPointerHandle_14000a8a0 GetHandle_14000a8a0(Object_14000a8a0* apObject) {
    BSPointerHandle_14000a8a0 h;
    if (apObject->kRefObj.IsHandleValid()) {
        uint32_t idx = apObject->kRefObj.GetHandleEntryIndex();
        h.uiHandle = FUN_1438cd030[idx].GetAge() | idx;
    }
    return h;
}

// Acquires or allocates a managed pointer handle for the target handle-ref object.
// src: PC_PDB_2019 0x1400229c0
BSPointerHandle_14000a8a0 __fastcall CreateHandle_1400229c0(Object_14000a8a0* apObject) {
    BSPointerHandle_14000a8a0 outHandle;
    if (apObject) {
        outHandle = GetHandle_14000a8a0(apObject);
        if (outHandle == FUN_1438cce04) {
            FUN_141b109b0(FUN_1438cd028);

            outHandle = GetHandle_14000a8a0(apObject);
            if (outHandle == FUN_1438cce04) {
                if (FUN_1438cd020.v == 0xFFFFFFFFu) {
                    outHandle.uiHandle = 0;
                } else {
                    HandleEntry_14000a8a0& entry = FUN_1438cd030[FUN_1438cd020.v];
                    entry.SetInUse();
                    uint32_t age = entry.GetAge();
                    outHandle.uiHandle = FUN_1438cd020.v | age;
                    FUN_14000a360(&entry.pObject, &apObject->kRefObj);
                    apObject->kRefObj.SetHandleEntryIndex(FUN_1438cd020.v);
                    uint32_t nextFree = FUN_1438cd030[FUN_1438cd020.v].GetNextFree();
                    if (nextFree == FUN_1438cd020.v) {
                        FUN_1438cd020.v = 0xFFFFFFFFu;
                        FUN_1438cd024 = 0xFFFFFFFFu;
                    } else {
                        FUN_1438cd020.v = nextFree;
                    }
                }
            }

            FUN_141b10c00(FUN_1438cd028);
        }
    }
    return outHandle;
}
}   // namespace f4m_1400229c0

// @f4 0x140022be0
namespace f4m_140022be0 {
void FUN_141b111f0(void*);

struct Object
{
    uint64_t pad0;
    void* vtable;
};

void FUN_140022be0(Object* apObject)
{
    FUN_141b111f0(apObject->vtable);
}
}   // namespace f4m_140022be0

// @f4 0x140022bf0
namespace f4m_140022bf0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);


void FUN_140022bf0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140022bf0

// @f4 0x140022c30
namespace f4m_140022c30 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);


void FUN_140022c30(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140022c30

// @f4 0x140022c70
namespace f4m_140022c70 {
void FUN_141b137e0(void* self);

struct Node {
    int f0;
    int count;
    char pad[8];
    Node* head;
    char pad2[0x28];
    void* f40;
    char pad3[0x20];
    int f68;
};

void FUN_140022c70(Node* self, Node* other, bool flag)
{
    if (flag) {
        FUN_141b137e0(self);
        self->count -= 4;
    } else {
        Node* old = self->head;
        other->f68 = 0;
        other->f40 = old;
        self->head = other;
    }
}
}   // namespace f4m_140022c70

// @f4 0x140022cb0
namespace f4m_140022cb0 {
class BGSProcedureRange
{
public:
    virtual ~BGSProcedureRange();
};

class BGSProcedureRangeCreator
{
public:
    void FUN_140022cb0(BGSProcedureRange* procedure);
};

void BGSProcedureRangeCreator::FUN_140022cb0(BGSProcedureRange* procedure)
{
    delete procedure;
}
}   // namespace f4m_140022cb0

// @f4 0x140022cd0
namespace f4m_140022cd0 {
void FUN_140022cd0(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace f4m_140022cd0

// @f4 0x140022ce0
namespace f4m_140022ce0 {
void FUN_140022ce0(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace f4m_140022ce0

// @f4 0x140022cf0
namespace f4m_140022cf0 {
// Does nothing (an empty override or callback).
void FUN_140022cf0()
{
}
}   // namespace f4m_140022cf0

// @f4 0x140022d00
namespace f4m_140022d00 {
// Does nothing (an empty override or callback).
void FUN_140022d00()
{
}
}   // namespace f4m_140022d00

// @f4 0x140022d10
namespace f4m_140022d10 {
// Does nothing (an empty override or callback).
void FUN_140022d10()
{
}
}   // namespace f4m_140022d10

// @f4 0x140022d20
namespace f4m_140022d20 {
struct Vec3_140022d20
{
    float x, y, z;
    float FUN_140022d20(const Vec3_140022d20* o) const;
    float Dot(const Vec3_140022d20& o) const { return y * o.y + x * o.x + z * o.z; }
    float DotR(const Vec3_140022d20& o) const { return o.y * y + o.x * x + o.z * z; }
};

float Vec3_140022d20::FUN_140022d20(const Vec3_140022d20* o) const
{
    return Dot(*o);
}
}   // namespace f4m_140022d20

// @f4 0x140022d50
namespace f4m_140022d50 {
struct Vec4
{
    float x;
    float y;
    float z;
    float w;
    float FUN_140022d50(Vec4* b);
};

float Vec4::FUN_140022d50(Vec4* b)
{
    __m128 t = _mm_mul_ps(_mm_load_ps((float*)this), _mm_load_ps((float*)b));
    __m128 u = _mm_shuffle_ps(t, t, 0x99);
    t = _mm_add_ss(t, u);
    u = _mm_shuffle_ps(u, u, 0x55);
    t = _mm_add_ss(t, u);
    return _mm_cvtss_f32(t);
}
}   // namespace f4m_140022d50

// @f4 0x140022d70
namespace f4m_140022d70 {
struct Item
{
    uint8_t unknown000[0x18];
};

struct Object
{
    uint8_t unknown000[0xc];
    uint32_t index;
    uint8_t unknown010[0x18];
    Item* unknown028;
};

struct OutputRange
{
    void* begin;
    void* end;
};

OutputRange* FUN_140022d70(Object* object, OutputRange* result)
{
    if (object->unknown028 != nullptr)
    {
        Item* item = &object->unknown028[object->index];
        result->begin = item;
        result->end = item;
        return result;
    }
    result->begin = nullptr;
    result->end = nullptr;
    return result;
}
}   // namespace f4m_140022d70

// @f4 0x140022da0
namespace f4m_140022da0 {
void** FUN_140022da0(char* apThis, void** apOut)
{
	char* pBase = *reinterpret_cast<char**>(apThis + 0x28);
	if (pBase)
	{
		char* pEnd = pBase + *reinterpret_cast<unsigned int*>(apThis + 0xc) * 24ull;
		apOut[0] = pEnd;
		apOut[1] = pEnd;
		return apOut;
	}
	apOut[0] = 0;
	apOut[1] = 0;
	return apOut;
}
}   // namespace f4m_140022da0

// @f4 0x140022dd0
namespace f4m_140022dd0 {
void** FUN_140022dd0(char* apThis, void** apOut)
{
	char* pBase = *reinterpret_cast<char**>(apThis + 0x28);
	if (pBase)
	{
		char* pEnd = pBase + *reinterpret_cast<unsigned int*>(apThis + 0xc) * 24ull;
		apOut[0] = pEnd;
		apOut[1] = pEnd;
		return apOut;
	}
	apOut[0] = 0;
	apOut[1] = 0;
	return apOut;
}
}   // namespace f4m_140022dd0

// @f4 0x140022e00
namespace f4m_140022e00 {
struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

struct PagedBuffer
{
    uint8_t unknown000[0x18];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;

    Position FUN_140022e00() const;
};

Position PagedBuffer::FUN_140022e00() const
{
    unsigned char* where = start;
    if (page && where >= page->data + 0x100 && page->next)
        where = page->next->data;
    return Position(where, 0);
}
}   // namespace f4m_140022e00

// @f4 0x140022e40
namespace f4m_140022e40 {
struct Item
{
    uint8_t unknown000[0x18];
};

struct Object
{
    uint8_t unknown000[0x4];
    uint32_t index;
    uint8_t unknown008[0x18];
    Item* unknown020;
};

struct OutputRange
{
    void* begin;
    void* end;
};

OutputRange* FUN_140022e40(Object* object, OutputRange* result)
{
    if (object->unknown020 != nullptr)
    {
        Item* item = &object->unknown020[object->index];
        result->begin = item;
        result->end = item;
        return result;
    }
    result->begin = nullptr;
    result->end = nullptr;
    return result;
}
}   // namespace f4m_140022e40

// @f4 0x140022e70
namespace f4m_140022e70 {
// src: PDB 1.10.155
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,
// RangeLeaderInfo *,BSTScatterTableDefaultKVStorage,
// BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,
// RangeLeaderInfo *,BSTScatterTableDefaultKVStorage> >,8> >::EndImpl

struct BSTScatterTableEntry_ActorHandle_RangeLeaderInfo { // src: PDB 1.10.155
    char data[0x18];
};

struct BSTScatterTableIterator_ActorHandle_RangeLeaderInfo { // src: PDB 1.10.155
    BSTScatterTableEntry_ActorHandle_RangeLeaderInfo* pCurr; // src: PDB 1.10.155
    BSTScatterTableEntry_ActorHandle_RangeLeaderInfo* pEnd;  // src: PDB 1.10.155
};

struct BSTScatterTableBase_ActorHandle_RangeLeaderInfo { // src: PDB 1.10.155
    char pad0[4];
    unsigned int uiSize;                                      // src: PDB 1.10.155
    char pad8[0x18];
    BSTScatterTableEntry_ActorHandle_RangeLeaderInfo* pTable; // src: PDB 1.10.155
};

BSTScatterTableIterator_ActorHandle_RangeLeaderInfo* FUN_140022e70(
    BSTScatterTableBase_ActorHandle_RangeLeaderInfo* aThis,
    BSTScatterTableIterator_ActorHandle_RangeLeaderInfo* result)
{
    BSTScatterTableEntry_ActorHandle_RangeLeaderInfo* pTable = aThis->pTable;
    if (pTable != nullptr) {
        BSTScatterTableEntry_ActorHandle_RangeLeaderInfo* end = &pTable[aThis->uiSize];
        result->pCurr = end;
        result->pEnd = end;
    } else {
        result->pCurr = nullptr;
        result->pEnd = nullptr;
    }
    return result;
}
}   // namespace f4m_140022e70

// @f4 0x140022ea0
namespace f4m_140022ea0 {
void** FUN_00000000(const uint8_t* self, void** result)
{
    typedef uint64_t Item[3];
    Item* items = *reinterpret_cast<Item* const*>(self + 0x20);
    if (items) {
        const uint32_t index = *reinterpret_cast<const uint32_t*>(self + 4);
        Item* end = items + index;
        result[0] = end;
        result[1] = end;
    } else {
        result[0] = nullptr;
        result[1] = nullptr;
    }
    return result;
}
}   // namespace f4m_140022ea0

// @f4 0x140022ed0
namespace f4m_140022ed0 {
extern "C" int FUN_1424b46f0(void* a, uint16_t b, void* c, void* d, void* e);

struct S {
    void* p0;
    uint16_t f8;
    char pad[6];
    int f10;
    char pad2[8];
};

bool FUN_140022ed0(void* unused, S* s, void* arg3, void* arg4)
{
    int r = FUN_1424b46f0(s->p0, s->f8, arg3, arg4, (char*)s + 0x18);
    s->f10 = r;
    return r != -1;
}
}   // namespace f4m_140022ed0

// @f4 0x140022f10
namespace f4m_140022f10 {
// FUN_140022f10: float getter at offset 0x20.
// src: reasoned â€” movss getter shape.
struct Self140022f10 {
    void* f00; void* f08; void* f10; void* f18;
    float value;
};
float FUN_140022f10(Self140022f10* self) { return self->value; }
}   // namespace f4m_140022f10

// @f4 0x140022f20
namespace f4m_140022f20 {
// Always false (a trivial override).
bool FUN_140022f20()
{
    return false;
}
}   // namespace f4m_140022f20

// @f4 0x140022f30
namespace f4m_140022f30 {
class MovementParameters;

float FUN_140022f30(const MovementParameters* parameters)
{
    const char* fields = reinterpret_cast<const char*>(parameters);
    return *reinterpret_cast<const float*>(fields + 0x28);
}
}   // namespace f4m_140022f30

// @f4 0x140022f40
namespace f4m_140022f40 {
struct Node
{
    uint32_t value;
    uint8_t unknown004[4];
    uint64_t next;
};

void FUN_140022f40(void* object, Node** node, uint32_t* valueOut, uint64_t* nextOut)
{
    if (*node != nullptr)
    {
        *valueOut = (*node)->value;
        uint64_t next = (*node)->next;
        *nextOut = next;
    }
}
}   // namespace f4m_140022f40

// @f4 0x140022f60
namespace f4m_140022f60 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1400230e0(void*);

void FUN_140022f60(Object* apArg1)
{
    FUN_1400230e0(&apArg1->m8);
}
}   // namespace f4m_140022f60

// @f4 0x140022f70
namespace f4m_140022f70 {
struct KeyValueNode {
    uint32_t key;
    void* value;
};
// src: reasoned — copies the current optional node's key and value.
void ReadOptionalKeyValue(void* context, KeyValueNode** node, uint32_t* key, void** value)
{
    (void)context;
    if (*node) {
        *key = (*node)->key;
        *value = (*node)->value;
    }
}
}   // namespace f4m_140022f70

// @f4 0x140022f90
namespace f4m_140022f90 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140023190(void*);

void FUN_140022f90(Object* apArg1)
{
    FUN_140023190(&apArg1->m8);
}
}   // namespace f4m_140022f90

// @f4 0x140022fa0
namespace f4m_140022fa0 {
extern "C" bool FUN_14001e290(void* a, void* b, void* c);

struct Holder {
    char pad[0x10];
    void* ptr;
};

bool FUN_140022fa0(Holder* self, void* arg2, void* arg3)
{
    void* local = arg3;
    void* p = self->ptr;
    if (p)
        return FUN_14001e290(p, arg2, &local);
    return false;
}
}   // namespace f4m_140022fa0

// @f4 0x140022fd0
namespace f4m_140022fd0 {
struct HashMapEntry
{
    uint32_t key;
    uint8_t unknown004[0xc];
    HashMapEntry* next;
};

struct HashMap
{
    uint8_t unknown000[0x4];
    uint32_t count;
    uint8_t unknown008[0x8];
    HashMapEntry* endMarker;
};

HashMapEntry* FUN_140022fd0(HashMap* map, HashMapEntry* buckets, uint32_t hash, uint32_t* key)
{
    HashMapEntry* result = NULL;
    if (buckets != NULL)
    {
        uint32_t mask = map->count - 1;
        HashMapEntry* entry = &buckets[mask & hash];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            }
            while (entry != NULL && entry != map->endMarker);
        }
    }
    return result;
}
}   // namespace f4m_140022fd0
