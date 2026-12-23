// src/f4staging/f4blk_1407b0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x1407bc050
namespace f4m_1407bc050 {
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt28_1407bc050(uintptr_t* root, uintptr_t* node) {
    uintptr_t* pivot = reinterpret_cast<uintptr_t*>(node[2]);
    const uintptr_t oldParentAndColor = node[5];
    const uintptr_t moved = pivot[3];
    pivot[3] = reinterpret_cast<uintptr_t>(node);
    node[5] = (node[5] & 1) | reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node[2] = moved;
    if (moved) {
        uintptr_t* child = reinterpret_cast<uintptr_t*>(moved);
        child[5] = (child[5] & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    const uintptr_t replacement = reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t original = reinterpret_cast<uintptr_t>(node);
    if (!parent) {
        *root = replacement;
    } else if (parent[3] == original) {
        parent[3] = replacement;
    } else {
        parent[2] = replacement;
    }
    pivot[5] = (pivot[5] & 1) | oldParent;
}
}   // namespace f4m_1407bc050

// @f4 0x1407bc0c0
namespace f4m_1407bc0c0 {
// Hands out a value.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void* Get() = 0;  // vtable +0x18
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void* FUN_1407bc0c0();
};

// The part's value, or null when there is no part.
void* Owner::FUN_1407bc0c0()
{
    return part ? part->Get() : 0;
}
}   // namespace f4m_1407bc0c0

// @f4 0x1407bc0e0
namespace f4m_1407bc0e0 {
// Returns the object it was handed unchanged.
void* FUN_1407bc0e0(void* object)
{
    return object;
}
}   // namespace f4m_1407bc0e0

// @f4 0x1407bc0f0
namespace f4m_1407bc0f0 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_1407bc0f0(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1407bc0f0

// @f4 0x1407bc1a0
namespace f4m_1407bc1a0 {
void FUN_141b6cfb0(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* FUN_1407bc1a0(void* apArg1)
{
    FUN_141b6cfb0(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace f4m_1407bc1a0

// @f4 0x1407bc200
namespace f4m_1407bc200 {
extern "C" void __fastcall FUN_141b6d0f0(void* p);
extern "C" void __fastcall FUN_1407bc270(void* p);
extern "C" uint8_t DAT_142d019f8[];

struct _1407bc200_Derived;
extern "C" _1407bc200_Derived* DAT_145a40070;

struct _1407bc200_Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    _1407bc200_Base0() { FUN_141b6d0f0(this); }
};

struct _1407bc200_Base1 {
    uint8_t pad[0x14280];
    _1407bc200_Base1() { FUN_1407bc270(this); }
};

struct _1407bc200_Base2 {
    uint64_t val;
};

struct _1407bc200_Derived : public _1407bc200_Base0, public _1407bc200_Base1, public _1407bc200_Base2 {
    // src: reasoned name
    _1407bc200_Derived();
};

_1407bc200_Derived::_1407bc200_Derived() {
    _1407bc200_Base2* b = (_1407bc200_Base2*)((char*)this + 0x14380);
    DAT_145a40070 = b ? (_1407bc200_Derived*)((char*)b - 0x14380) : 0;
    vtbl = DAT_142d019f8;
}
}   // namespace f4m_1407bc200

// @f4 0x1407bc270
namespace f4m_1407bc270 {
extern "C" {
void* FUN_141b7db90(uint64_t size);
void* FUN_142936d38(void* dst, int val, uint64_t size);
void FUN_1407bc630(void* streamer);
}

namespace BSResource {

struct VolInt_1407bc270 {
    volatile uint32_t v;
    explicit VolInt_1407bc270(uint32_t x) : v(x) {}
};

struct Queue_1407bc270 {
    uint32_t uiLock;
    uint32_t pad04;
    void* pHead;
    void** ppTail;
    Queue_1407bc270() : uiLock(0), pHead(0), ppTail(&pHead) {}
};

struct REntryCache_1407bc270 {
    VolInt_1407bc270 kLock;
    uint32_t pad04;
    void* ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiMinCap;
    uint32_t uiMaxLoad;

    REntryCache_1407bc270() : kLock(VolInt_1407bc270(0).v) {
        void* tbl = FUN_141b7db90(0x200);
        ppTable = tbl;
        uiCapacity = 0x40;
        uiTombstones = 0;
        uiCount = 0;
        uiMinCap = 0x10;
        uiMaxLoad = 0;
        FUN_142936d38(tbl, 0, 0x200);
    }
};

struct Streamer_1407bc270 {
    uint8_t raw[0x13500];
    Streamer_1407bc270() { FUN_1407bc630(this); }
};

struct EntryDBBase_1407bc270 {
    void* p0;
    uint32_t ui8;
    uint8_t bC;
    uint8_t pad0d[0x73];
    REntryCache_1407bc270 kCache;
    uint8_t padA8[0x58];
    Streamer_1407bc270 kStreamer;
    Queue_1407bc270 aQueues[128];
    uint32_t uiCur;

    EntryDBBase_1407bc270();
};

// Initializes the resource entry database, hash table, streamer, and release queues.
// src: PC_PDB_2019 0x1407bc270
EntryDBBase_1407bc270::EntryDBBase_1407bc270()
    : p0(0), ui8(8), bC(0), uiCur(0)
{
}

} // namespace BSResource
}   // namespace f4m_1407bc270

// @f4 0x1407bc370
namespace f4m_1407bc370 {
void FUN_1407bc390(void* apThis);

void* FUN_1407bc370(void* apThis)
{
	FUN_1407bc390(apThis);
	return apThis;
}
}   // namespace f4m_1407bc370

// @f4 0x1407bc390
namespace f4m_1407bc390 {
struct _1407bc390_Entry {
    int64_t f00;
    int64_t f08;
    uint64_t f10[6];
    _1407bc390_Entry() : f00(-1), f08(-1) {
        f10[0] = 0;
        f10[1] = 0;
        f10[2] = 0;
        f10[3] = 0;
        f10[4] = 0;
        f10[5] = 0;
    }
};

struct _1407bc390_Ring {
    void* buf[1024];
    volatile long f10000;
    uint8_t pad0[0x7c];
    volatile long f10080;
    uint8_t pad1[0x7c];
    volatile long f10100;
    uint8_t pad2[0x7c];
    volatile long f10180;
    uint8_t pad3[0x7c];

    _1407bc390_Ring() {
        memset(buf, 0, sizeof(buf));
        f10000 = 0;
        f10100 = 0;
        f10080 = 0;
        f10180 = 0;
    }
};

extern "C" void FUN_1407bd7d0(_1407bc390_Ring* r, _1407bc390_Entry* e);

struct LockFreeEntryMap_1407bc390 {
    _1407bc390_Entry entries[512];
    _1407bc390_Ring ring1;
    _1407bc390_Ring ring2;

    LockFreeEntryMap_1407bc390();
};

// Initializes the lock-free entry map and enqueues all 512 free entries.
// src: reasoned name
LockFreeEntryMap_1407bc390::LockFreeEntryMap_1407bc390() {
    for (int i = 0; i < 512; ++i) {
        FUN_1407bd7d0(&ring2, &entries[i]);
    }
}
}   // namespace f4m_1407bc390

// @f4 0x1407bc570
namespace f4m_1407bc570 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x2000];
    uint32_t count2000;
    char unknown2004[0x7c];
    uint32_t count2080;
    char unknown2084[0x7c];
    uint32_t count2100;
    char unknown2104[0x7c];
    uint32_t count2180;

    Buffers* FUN_1407bc570();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::FUN_1407bc570()
{
    memset(data, 0, sizeof(data));
    count2000 = 0;
    count2100 = 0;
    count2080 = 0;
    count2180 = 0;
    return this;
}
}   // namespace f4m_1407bc570

// @f4 0x1407bc5b0
namespace f4m_1407bc5b0 {
void* FUN_141b7db90(uint64_t size);

// src: reasoned name
struct CounterInit {
    volatile uint32_t value;
    CounterInit(uint32_t v) : value(v) {}
};
// A counter shared between threads.  src: reasoned name
struct Counter {
    volatile uint32_t value;
    Counter(const CounterInit& init) : value(init.value) {}
};
// A table of 0x40 eight-byte slots.  src: reasoned name
struct SlotTable1407bc5b0 {
    Counter counter;
    void** slots;
    uint32_t capacity;
    uint32_t unknown014;
    uint32_t count;
    uint32_t growBy;
    uint32_t unknown020;

    SlotTable1407bc5b0();
};

SlotTable1407bc5b0::SlotTable1407bc5b0()
    : counter(CounterInit(0))
{
    slots = (void**)FUN_141b7db90(0x200);
    capacity = 0x40;
    unknown014 = 0;
    count = 0;
    growBy = 0x10;
    unknown020 = 0;
    memset(slots, 0, 0x200);
}
}   // namespace f4m_1407bc5b0

// @f4 0x1407bc630
namespace f4m_1407bc630 {
class BGSTerrainChunk;class BGSTerrainNode;class NiTexture;
template<class T> class NiPointer;
class BSFixedString {public: BSFixedString();const char* data;};
namespace BSResource {
template<class Traits> class EntryDB;
template<class Traits,class DB> struct EntryDBTraits {struct CArgs {typename Traits::ArgsType UserArgs;BSFixedString NameText;};};
template<class Data,class Args> class Entry;
template<class EntryType,class DB> class RHandleType {public: RHandleType():pEntry(0){} EntryType* pEntry;};
}
namespace BSTextureDB {struct DBTraits;}
namespace BGSBtrDB {
struct DBTraits {
    struct ArgsType {
        ArgsType():pNode(0),iCellX(0),iCellY(0){}
        BGSTerrainNode* pNode;
        int iCellX,iCellY;
        BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,BSResource::EntryDB<BSTextureDB::DBTraits> > Diffuse,Normal;
    };
};
}
class LockFreeEntryMap_1407bc390 {public: LockFreeEntryMap_1407bc390();unsigned char queueState[0xc400];};
class BSNonReentrantSpinLock {public: BSNonReentrantSpinLock():uiLock(0){} unsigned int uiLock;};
extern unsigned int DAT_143749474;
namespace BSResource {
template<class Handle,int Capacity> struct StreamerTraits {
    struct __declspec(align(64)) StreamRequest {
        StreamRequest():KeyHigh(~0ULL),KeyLow(~0ULL),pLeft(0),pRight(0),ppRoot(0),ParentAndFlags(0),ppTable(0),pEntry(0){}
        uint64_t KeyHigh,KeyLow;
        StreamRequest* pLeft;StreamRequest* pRight;StreamRequest** ppRoot;
        uint64_t ParentAndFlags;
        StreamRequest** ppTable;
        void* pEntry;
    };
};
template<class T> class BSTAtomicValue {public: BSTAtomicValue(T a_value = 0):value(a_value){} T value;};
template<class Handle,int Capacity> class Streamer {
public:
    typedef typename StreamerTraits<Handle,Capacity>::StreamRequest StreamRequest;
    typedef EntryDBTraits<BGSBtrDB::DBTraits,EntryDB<BGSBtrDB::DBTraits> >::CArgs Args;
    Streamer();
    StreamRequest* pTableA[1024];
    LockFreeEntryMap_1407bc390 Queue;
    Args CArgsA[Capacity];
    BSNonReentrantSpinLock SchedProtect;
    StreamRequest RescheduleSearchRequest;
    BSTAtomicValue<unsigned int> IDGen;
    StreamRequest* pRoot;StreamRequest* pLowest;StreamRequest* pTombstone;
    unsigned int TableActive;
};
// src: PC_PDB_2019 0x1407bc630
template<> Streamer<RHandleType<Entry<BGSTerrainChunk*,EntryDBTraits<BGSBtrDB::DBTraits,EntryDB<BGSBtrDB::DBTraits> >::CArgs>,EntryDB<BGSBtrDB::DBTraits> >,512>::Streamer() {
    pRoot=0;
    pTombstone=reinterpret_cast<StreamRequest*>(&DAT_143749474);
    pLowest=0;
    TableActive=0;
    RescheduleSearchRequest.KeyHigh=0;
    RescheduleSearchRequest.KeyLow=0;
    memset(pTableA,0,sizeof(pTableA));
}
}
}   // namespace f4m_1407bc630

// @f4 0x1407bc750
namespace f4m_1407bc750 {
// Copies a record from the source into the destination, detaching the source's
// two owned pointers as it goes.

extern "C" void* FUN_141b41d70(void* destination, const void* source);

struct SourceRecord {
    void* first;         // +0x00
    uint32_t field08;    // +0x08
    uint32_t field0C;    // +0x0c
    void* ownedA;        // +0x10  transferred and cleared in the source
    void* ownedB;        // +0x18  transferred and cleared in the source
};

struct TargetRecord {
    void* first;         // +0x00
    uint32_t field08;    // +0x08
    uint32_t field0C;    // +0x0c
    void* ownedA;        // +0x10
    void* ownedB;        // +0x18
    void* handle;        // +0x20  filled by the handle-copy call
};

TargetRecord* FUN_1407bc750(TargetRecord* self, const void* sourceHandle, SourceRecord* src)
{
    self->first = src->first;
    self->field08 = src->field08;
    self->field0C = src->field0C;

    void* a = src->ownedA;
    src->ownedA = nullptr;
    self->ownedA = a;

    void* b = src->ownedB;
    src->ownedB = nullptr;
    self->ownedB = b;

    FUN_141b41d70(&self->handle, sourceHandle);
    return self;
}
}   // namespace f4m_1407bc750

// @f4 0x1407bc7a0
namespace f4m_1407bc7a0 {
// BSFixedString copy construction.  // src: PDB 1.10.155
void FUN_141b41d70(BSFixedString* dst, const BSFixedString* src);

// Query arguments for a terrain chunk entry.
struct CArgs
{
    void* pNode;        // BGSTerrainNode*
    int iCellX;
    int iCellY;
    void* Diffuse;      // texture entry handle
    void* Normal;       // texture entry handle
    BSFixedString NameText;
};

// BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs copy constructor  // src: PDB 1.10.155
CArgs* FUN_1407bc7a0(CArgs* self, CArgs* rhs)
{
    self->pNode = rhs->pNode;
    self->iCellX = rhs->iCellX;
    self->iCellY = rhs->iCellY;
    void* diffuse = rhs->Diffuse;
    rhs->Diffuse = nullptr;
    self->Diffuse = diffuse;
    void* normal = rhs->Normal;
    rhs->Normal = nullptr;
    self->Normal = normal;
    FUN_141b41d70(&self->NameText, &rhs->NameText);
    return self;
}
}   // namespace f4m_1407bc7a0

// @f4 0x1407bc7f0
namespace f4m_1407bc7f0 {
struct Object;

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	Member20_Object k20;
};

void FUN_141b41ca0(void*);

Object* FUN_1407bc7f0(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	FUN_141b41ca0(&apThis->k20);
	return apThis;
}
}   // namespace f4m_1407bc7f0

// @f4 0x1407bc8d0
namespace f4m_1407bc8d0 {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);
void FUN_141b13890(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    FUN_141b138c0(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void FUN_1407bc8d0(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    FUN_141b13890(arena);
}
}   // namespace f4m_1407bc8d0

// @f4 0x1407bca30
namespace f4m_1407bca30 {
extern const void* DAT_142d019f8[];
extern void* DAT_145a40070;
extern void FUN_1407be240(void* database);
extern void FUN_1407bb9d0(void* queue, void** database);
extern void FUN_141b41e60(void* string);
extern void FUN_1407bcc70(void* entry);
extern void FUN_1407bdbc0(void* entries);
extern void FUN_141b7dbe0(void* allocation);
extern void FUN_141b6d1a0(void* database);
struct BtrDatabaseEntry { void* key; void* resource; void* owner; void* state; void* name; };
// src: RTTI BSResource::EntryDB<BGSBtrDB::DBTraits>; reasoned destructor name.
void DestroyBtrResourceEntryDatabase(void* database)
{
    char* state = static_cast<char*>(database) + 0x100;
    *static_cast<const void**>(database) = DAT_142d019f8;
    FUN_1407be240(state);
    {
    void* context = state;
    unsigned __int64 remaining = 128;
    do {
        FUN_1407bb9d0(state + 0x13600, &context);
    } while (--remaining);
    }
    DAT_145a40070 = 0;
    BtrDatabaseEntry* entry = reinterpret_cast<BtrDatabaseEntry*>(state + 0x13500);
    for (int index = 511; index >= 0; --index) {
        --entry;
        FUN_141b41e60(&entry->name);
        FUN_1407bcc70(entry);
    }
    FUN_1407bdbc0(state + 0x80);
    FUN_141b7dbe0(*reinterpret_cast<void**>(state + 0x88));
    FUN_141b6d1a0(database);
}
}   // namespace f4m_1407bca30

// @f4 0x1407bcaf0
namespace f4m_1407bcaf0 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_1407bcc70(void* self);
extern "C" void FUN_1407bdbc0(void* self);
extern "C" void FUN_141b7dbe0(void* self);

struct Cls_1407bcaf0 {
    uint8_t unk00[0x80];
    uint8_t unk80[8];
    void* unk88;
};

extern "C" void FUN_1407bcaf0(Cls_1407bcaf0* self)
{
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x13500;
    int edi = 0x1ff;
    do {
        rbx -= 0x28;
        FUN_141b41e60(rbx + 0x20);
        FUN_1407bcc70(rbx);
        --edi;
    } while (edi >= 0);
    FUN_1407bdbc0(reinterpret_cast<uint8_t*>(self) + 0x80);
    void* rcx = self->unk88;
    FUN_141b7dbe0(rcx);
}
}   // namespace f4m_1407bcaf0

// @f4 0x1407bcba0
namespace f4m_1407bcba0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void FUN_1407bdbc0(NiAVObject* object);
void FUN_141b7dbe0(void* unk8);

void FUN_1407bcba0(NiAVObject* object)
{
    FUN_1407bdbc0(object);
    FUN_141b7dbe0(object->unk8);
}
}   // namespace f4m_1407bcba0

// @f4 0x1407bcbc0
namespace f4m_1407bcbc0 {
struct EntryNode_1407bcbc0 {
    uint64_t fields[4];
};

extern "C" bool FUN_141b6e100(EntryNode_1407bcbc0* apEntry);
extern "C" void FUN_14010b510(void* apQueue, EntryNode_1407bcbc0* apEntry);

struct QueueSlot_1407bcbc0 {
    EntryNode_1407bcbc0* pHead;
    EntryNode_1407bcbc0** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1407bcbc0* apEntry) {
        FUN_14010b510(this, apEntry);
    }
};

struct BucketQueue_1407bcbc0 {
    QueueSlot_1407bcbc0 Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1407bcbc0* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_1407bcbc0 {
    uint64_t aHeader[9952];
    BucketQueue_1407bcbc0 ReleaseQueue;
};

extern "C" EntryDBMgr_1407bcbc0* DAT_145a40070;

struct RHandle_1407bcbc0 {
    EntryNode_1407bcbc0* pEntry;
    ~RHandle_1407bcbc0();
};

// src: PC_PDB_2019 0x1407bcbc0
RHandle_1407bcbc0::~RHandle_1407bcbc0() {
    EntryNode_1407bcbc0* entry = pEntry;
    if (entry) {
        EntryDBMgr_1407bcbc0* db = DAT_145a40070;
        if (FUN_141b6e100(entry)) {
            db->ReleaseQueue.Push(entry);
        }
    }
}
}   // namespace f4m_1407bcbc0

// @f4 0x1407bcc20
namespace f4m_1407bcc20 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_1407bcc70(void* self);

extern "C" void FUN_1407bcc20(uint8_t* self)
{
    uint8_t* p = self + 0x13400;
    int count = 0x1ff;
    do {
        p -= 0x28;
        FUN_141b41e60(p + 0x20);
        FUN_1407bcc70(p);
        --count;
    } while (count >= 0);
}
}   // namespace f4m_1407bcc20

// @f4 0x1407bcd20
namespace f4m_1407bcd20 {
struct Object {
    uint8_t pad0[0x20];
    uintptr_t vtable;
};

void FUN_141b41e60(Object* obj);
void FUN_1407bcc70(Object* obj);

void FUN_1407bcd20(Object* obj)
{
    FUN_141b41e60(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x20));
    FUN_1407bcc70(obj);
}
}   // namespace f4m_1407bcd20

// @f4 0x1407bcd70
namespace f4m_1407bcd70 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_1407bcd70(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1407bcd70

// @f4 0x1407bcdb0
namespace f4m_1407bcdb0 {
// src: PC_PDB_2019 0x1407bcdb0

class BGSTerrainChunk;
namespace BGSBtrDB { struct DBTraits {}; }

namespace BSResource {

struct EntryBase {
    uint32_t uiNameFile;
    uint32_t uiNameExt;
    uint32_t uiNameDir;
    uint32_t uiCtrl;
    void* pStream;
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <class T, class CArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    T Data;
    uint32_t UserFlags;
};

template <class EntryT>
class EntryQueue {
public:
    void Push(EntryT* apEntry);
    EntryT* pHead;
    EntryT** ppTail;
    uint64_t uiLock;
};

template <class EntryT, uint32_t N>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[N];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (N - 1U);
        Buckets[s & (N - 1U)].Push(apEntry);
    }
};

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

struct StreamerSlot16 {
    uint64_t aWords[2];
};

class IEntryDB {
public:
    virtual ~IEntryDB();
    StreamerSlot16 aNotifyState[15];
    uint64_t uiNotifyTail;
};

template <class Traits>
class EntryDB : public IEntryDB {
public:
    typedef Entry<BGSTerrainChunk*, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[4960];
    EntryBucketQueue<EntryType, 128> ReleaseQueue;
};

template <class EntryT, class DB>
class RHandleType {
public:
    mutable EntryT* pEntry;
    RHandleType& operator=(EntryT* apRhs);
    RHandleType& operator=(const RHandleType& arRhs);
};

} // namespace BSResource

extern "C" BSResource::EntryDB<BGSBtrDB::DBTraits>* DAT_145a40070;

namespace BSResource {

template <>
RHandleType<
    Entry<BGSTerrainChunk*, EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits> >::CArgs>,
    EntryDB<BGSBtrDB::DBTraits>
>& RHandleType<
    Entry<BGSTerrainChunk*, EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits> >::CArgs>,
    EntryDB<BGSBtrDB::DBTraits>
>::operator=(Entry<BGSTerrainChunk*, EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits> >::CArgs>* apRhs) {
    typedef Entry<BGSTerrainChunk*, EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits> >::CArgs> EntryT;
    EntryT* old = pEntry;
    if (apRhs != old) {
        pEntry = apRhs;
        if (old) {
            EntryDB<BGSBtrDB::DBTraits>* db = DAT_145a40070;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace f4m_1407bcdb0

// @f4 0x1407bce30
namespace f4m_1407bce30 {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x8];
};

struct Member18_Arg1
{
	char data[0x8];
};

struct Member20_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	Member10_Arg1 k10;
	Member18_Arg1 k18;
	Member20_Arg1 k20;
};

struct Member10_Object
{
	char data[0x8];
};

struct Member18_Object
{
	char data[0x8];
};

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	Member10_Object k10;
	Member18_Object k18;
	Member20_Object k20;
};

void FUN_1407ab2b0(void*, void*);
void FUN_141b41ed0(void*, void*);

Object* FUN_1407bce30(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	FUN_1407ab2b0(&apThis->k10, &apArg1->k10);
	FUN_1407ab2b0(&apThis->k18, &apArg1->k18);
	FUN_141b41ed0(&apThis->k20, &apArg1->k20);
	return apThis;
}
}   // namespace f4m_1407bce30
