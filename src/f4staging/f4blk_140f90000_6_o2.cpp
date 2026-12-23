// src/f4staging/f4blk_140f90000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x140f960d0
namespace f4m_140f960d0 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern void* DAT_145b02e50;

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void** FUN_1416269a0(void* element);
int FUN_140f93d30(void* visitor, void* element);

struct ContextSave_FUN_140f960d0
{
    explicit ContextSave_FUN_140f960d0(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct LockGuard_FUN_140f960d0
{
    explicit LockGuard_FUN_140f960d0(BSSpinLock* l) : lock(l) { FUN_1400244d0(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_FUN_140f960d0
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void FUN_140f960d0(Owner_FUN_140f960d0* owner, void** visitor)
{
    ContextSave_FUN_140f960d0 save(0x73);
    LockGuard_FUN_140f960d0 guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *FUN_1416269a0(*slot) == DAT_145b02e50)
            result = FUN_140f93d30(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace f4m_140f960d0

// @f4 0x140f96260
namespace f4m_140f96260 {
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;  // 00
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* singleton, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// An intrusively reference-counted object with a virtual destructor.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();

    volatile long refCount;  // 08
};

// Smart pointer that releases its object when the last reference goes away.
struct RefCountedPtr_140f96260
{
    RefCountedObject* object;

    ~RefCountedPtr_140f96260()
    {
        RefCountedObject* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0) {
            delete current;
        }
    }
};

// One slot of a hash table keyed by string.
struct HashEntry
{
    BSFixedString key;    // 00
    RefCountedPtr_140f96260 value;  // 08
    HashEntry* next;      // 10
};

typedef void (*HashEntryVisitor)(HashEntry* entry, RefCountedPtr_140f96260* value);

// String-keyed hash table of reference-counted objects.
struct HashTable
{
    uint32_t pad00;       // 00
    uint32_t capacity;    // 04
    uint32_t free;        // 08
    uint32_t good;        // 0C
    HashEntry* sentinel;  // 10
    uint64_t pad18;       // 18
    HashEntry* entries;   // 20
};

// Destroys every used slot (after handing it to the visitor) and optionally releases the slot storage.
void FUN_140f96260(HashTable* table, HashEntryVisitor visitor, bool release)
{
    HashEntry* entry = table->entries;
    if (entry) {
        uint32_t count = table->capacity;
        while (count) {
            --count;
            if (entry->next) {
                visitor(entry, &entry->value);
                RefCountedObject* object = entry->value.object;
                entry->next = 0;
                if (object && _InterlockedDecrement(&object->refCount) == 0) {
                    delete object;
                }
                entry->key.~BSFixedString();
            }
            ++entry;
        }
        if (release) {
            HashEntry* storage = table->entries;
            GetMemoryManager().Deallocate(storage, false);
            table->capacity = 0;
            table->entries = 0;
        }
    } else {
        table->capacity = 0;
    }
    table->free = table->capacity;
    table->good = table->capacity;
}
}   // namespace f4m_140f96260

// @f4 0x140f96350
namespace f4m_140f96350 {
struct SubGraphData;
struct SubgraphHandle;
struct BSTObjectArenaScrapAlloc;

template <class T, class Allocator, unsigned ChunkSize> class BSTObjectArena {
public:
    bool empty() const { return size == 0; }

private:
    char beforeSize[0x38];
    uint32_t size;
};

typedef BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32> SubgraphDataArena;
typedef BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32> SubgraphHandleArena;

class AIProcess;
class TESRace;

class Actor {
public:
    TESRace* GetRace() const
    {
        return dispatch->getRace(this);
    }

    AIProcess* GetCurrentProcess() const { return pCurrentProcess; }

private:
    struct Dispatch {
        const void* precedingEntries[145];
        TESRace* (*getRace)(const Actor*);
    };

    const Dispatch* dispatch;
    char beforeCurrentProcess[0x300 - sizeof(const Dispatch*)];
    AIProcess* pCurrentProcess;
};

enum IO_TASK_PRIORITY;
class BSAnimationGraphManager;

namespace BGSAnimationSystemUtils {
    template <class Handles>
    bool RequestAnimationSubGraph(const Actor& actor, const BSAnimationGraphManager& manager,
        const SubgraphDataArena& subgraphs, const IO_TASK_PRIORITY& priority, Handles& handles);
}

struct SubgraphRequest {
    const SubgraphDataArena& subgraphs;
    AIProcess* process;
    SubgraphHandleArena& handles;
    IO_TASK_PRIORITY priority;
    bool visitedGraph;
    bool attachedSubgraph;
};

struct SubgraphGraphVisitor {
    SubgraphRequest& request;
};

extern "C" void FUN_140f95b30(const BSAnimationGraphManager* manager, const SubgraphGraphVisitor& visitor);

// src: PC_PDB_2019 0x140f96350
template <>
bool BGSAnimationSystemUtils::RequestAnimationSubGraph<SubgraphHandleArena>(const Actor& actor,
    const BSAnimationGraphManager& manager, const SubgraphDataArena& subgraphs,
    const IO_TASK_PRIORITY& priority, SubgraphHandleArena& handles)
{
    if (!actor.GetRace() || subgraphs.empty())
        return false;

    SubgraphRequest request = { subgraphs, actor.GetCurrentProcess(), handles, priority, false, false };
    const SubgraphGraphVisitor visitor = { request };
    FUN_140f95b30(&manager, visitor);
    return request.attachedSubgraph;
}
}   // namespace f4m_140f96350

// @f4 0x140f963f0
namespace f4m_140f963f0 {
struct SearchList
{
	uint8_t  unk00[0x38];
	uint32_t count;  // 38
};

struct SearchContext
{
	SearchList* list;     // 00
	void*       owner;    // 08
	void*       extra;    // 10
	uint32_t    handle;   // 18
	bool        visited;  // 1C
	bool        found;    // 1D
};

struct SearchFunctor
{
	SearchContext* context;
};

void FUN_140f95c50(void* a_root, SearchFunctor& a_functor);

class SearchOwner
{
public:
	virtual void Unk000();
	virtual void Unk001();
	virtual void Unk002();
	virtual void Unk003();
	virtual void Unk004();
	virtual void Unk005();
	virtual void Unk006();
	virtual void Unk007();
	virtual void Unk008();
	virtual void Unk009();
	virtual void Unk00A();
	virtual void Unk00B();
	virtual void Unk00C();
	virtual void Unk00D();
	virtual void Unk00E();
	virtual void Unk00F();
	virtual void Unk010();
	virtual void Unk011();
	virtual void Unk012();
	virtual void Unk013();
	virtual void Unk014();
	virtual void Unk015();
	virtual void Unk016();
	virtual void Unk017();
	virtual void Unk018();
	virtual void Unk019();
	virtual void Unk01A();
	virtual void Unk01B();
	virtual void Unk01C();
	virtual void Unk01D();
	virtual void Unk01E();
	virtual void Unk01F();
	virtual void Unk020();
	virtual void Unk021();
	virtual void Unk022();
	virtual void Unk023();
	virtual void Unk024();
	virtual void Unk025();
	virtual void Unk026();
	virtual void Unk027();
	virtual void Unk028();
	virtual void Unk029();
	virtual void Unk02A();
	virtual void Unk02B();
	virtual void Unk02C();
	virtual void Unk02D();
	virtual void Unk02E();
	virtual void Unk02F();
	virtual void Unk030();
	virtual void Unk031();
	virtual void Unk032();
	virtual void Unk033();
	virtual void Unk034();
	virtual void Unk035();
	virtual void Unk036();
	virtual void Unk037();
	virtual void Unk038();
	virtual void Unk039();
	virtual void Unk03A();
	virtual void Unk03B();
	virtual void Unk03C();
	virtual void Unk03D();
	virtual void Unk03E();
	virtual void Unk03F();
	virtual void Unk040();
	virtual void Unk041();
	virtual void Unk042();
	virtual void Unk043();
	virtual void Unk044();
	virtual void Unk045();
	virtual void Unk046();
	virtual void Unk047();
	virtual void Unk048();
	virtual void Unk049();
	virtual void Unk04A();
	virtual void Unk04B();
	virtual void Unk04C();
	virtual void Unk04D();
	virtual void Unk04E();
	virtual void Unk04F();
	virtual void Unk050();
	virtual void Unk051();
	virtual void Unk052();
	virtual void Unk053();
	virtual void Unk054();
	virtual void Unk055();
	virtual void Unk056();
	virtual void Unk057();
	virtual void Unk058();
	virtual void Unk059();
	virtual void Unk05A();
	virtual void Unk05B();
	virtual void Unk05C();
	virtual void Unk05D();
	virtual void Unk05E();
	virtual void Unk05F();
	virtual void Unk060();
	virtual void Unk061();
	virtual void Unk062();
	virtual void Unk063();
	virtual void Unk064();
	virtual void Unk065();
	virtual void Unk066();
	virtual void Unk067();
	virtual void Unk068();
	virtual void Unk069();
	virtual void Unk06A();
	virtual void Unk06B();
	virtual void Unk06C();
	virtual void Unk06D();
	virtual void Unk06E();
	virtual void Unk06F();
	virtual void Unk070();
	virtual void Unk071();
	virtual void Unk072();
	virtual void Unk073();
	virtual void Unk074();
	virtual void Unk075();
	virtual void Unk076();
	virtual void Unk077();
	virtual void Unk078();
	virtual void Unk079();
	virtual void Unk07A();
	virtual void Unk07B();
	virtual void Unk07C();
	virtual void Unk07D();
	virtual void Unk07E();
	virtual void Unk07F();
	virtual void Unk080();
	virtual void Unk081();
	virtual void Unk082();
	virtual void Unk083();
	virtual void Unk084();
	virtual void Unk085();
	virtual void Unk086();
	virtual void Unk087();
	virtual void Unk088();
	virtual void Unk089();
	virtual void Unk08A();
	virtual void Unk08B();
	virtual void Unk08C();
	virtual void Unk08D();
	virtual void Unk08E();
	virtual void Unk08F();
	virtual void Unk090();
	virtual void* Unk091();  // 488

	bool FUN_140f963f0(void* a_root, SearchList* a_list, const uint32_t* a_handle, void* a_extra);

	uint8_t unk008[0x2F8];
	void*   unk300;  // 300
};

bool SearchOwner::FUN_140f963f0(void* a_root, SearchList* a_list, const uint32_t* a_handle, void* a_extra)
{
	if (!Unk091() || !a_list->count)
		return false;
	SearchContext context = { a_list, unk300, a_extra, *a_handle, false, false };
	SearchFunctor functor = { &context };
	FUN_140f95c50(a_root, functor);
	return context.found;
}
}   // namespace f4m_140f963f0

// @f4 0x140f966d0
namespace f4m_140f966d0 {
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

void* FUN_140f966d0(void* apArg1)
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
}   // namespace f4m_140f966d0

// @f4 0x140f96710
namespace f4m_140f96710 {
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

void* FUN_140f96710(void* apArg1)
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
}   // namespace f4m_140f96710

// @f4 0x140f96750
namespace f4m_140f96750 {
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

void* FUN_140f96750(void* apArg1)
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
}   // namespace f4m_140f96750

// @f4 0x140f96a30
namespace f4m_140f96a30 {
void FUN_141b41e40(void* dest, const void* source); // copies a fixed string

// src: reasoned
struct Entry_140f96a30
{
    Entry_140f96a30(const Entry_140f96a30& other);

    uint8_t name[8]; // 0x00
    bool    flag;    // 0x08
    void*   data;    // 0x10
};

// Copy constructor.
Entry_140f96a30::Entry_140f96a30(const Entry_140f96a30& other)
{
    FUN_141b41e40(name, other.name);
    flag = other.flag;
    data = other.data;
}
}   // namespace f4m_140f96a30

// @f4 0x140f96a70
namespace f4m_140f96a70 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_140f96a70 {
    void* unk00;
    uint8_t unk08;
    uint64_t unk10;
};

extern "C" BSFixedString_140f96a70* FUN_140f96a70(BSFixedString_140f96a70* self, const BSFixedString_140f96a70* other)
{
    FUN_141b41d70(self, other);
    self->unk08 = other->unk08;
    self->unk10 = other->unk10;
    return self;
}
}   // namespace f4m_140f96a70

// @f4 0x140f96ab0
namespace f4m_140f96ab0 {
struct Part_141b41d70
{
    void* a;
};

Part_141b41d70* FUN_141b41d70(Part_141b41d70* self, const Part_141b41d70* src);

struct Entry_140f96ab0
{
    Part_141b41d70 name;    // 0x00
    uint8_t flag;           // 0x08
    uint64_t value;         // 0x10
};

Entry_140f96ab0* FUN_140f96ab0(Entry_140f96ab0* self, const Entry_140f96ab0* src, const uint64_t* value)
{
    FUN_141b41d70(&self->name, &src->name);
    self->flag = src->flag;
    self->value = *value;
    return self;
}
}   // namespace f4m_140f96ab0

// @f4 0x140f96af0
namespace f4m_140f96af0 {
extern "C" {
    void FUN_141b41e40(void* self);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint8_t unk_field_8;
};

struct SourceObject {
    uint64_t unk_field_0;
    uint8_t unk_field_8;
};

TargetObject* FUN_140f96af0(TargetObject* self, SourceObject* src) {
    FUN_141b41e40(self);
    uint8_t val = src->unk_field_8;
    self->unk_field_8 = val;
    return self;
}
}   // namespace f4m_140f96af0

// @f4 0x140f96b20
namespace f4m_140f96b20 {
uint64_t FUN_141b41d70();

uint64_t FUN_140f96b20(uint64_t arg1, uint64_t arg2)
{
    FUN_141b41d70();
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg2 + 0x8);
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = static_cast<uint8_t>(static_cast<uint32_t>(value2));
    return arg1;
}
}   // namespace f4m_140f96b20

// @f4 0x140f96b50
namespace f4m_140f96b50 {
extern "C" {
    void FUN_141b41d70(void* this_ptr);
}

struct BSFixedString {
    uint64_t unk_field_0;
    uint8_t unk_field_8;
};

BSFixedString* FUN_140f96b50(BSFixedString* self, void* arg_rdx, const BSFixedString* source) {
    FUN_141b41d70(self);
    uint8_t val = static_cast<uint8_t>(source->unk_field_0 & 0xFF);
    self->unk_field_8 = val;
    return self;
}
}   // namespace f4m_140f96b50

// @f4 0x140f96c80
namespace f4m_140f96c80 {
uint64_t FUN_141b41d70(uint64_t, uint64_t);

uint64_t FUN_140f96c80(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg4;
    FUN_141b41d70((arg1 + 8), arg2);
    FUN_141b41d70(arg1 + 0x10, arg3);
    return arg1;
}
}   // namespace f4m_140f96c80

// @f4 0x140f96cc0
namespace f4m_140f96cc0 {
// The limb IK modifier utility's virtual table.
extern const void* const DAT_142d51528[];

struct UtilityBase
{
    const void* const* vtable; // 0x00
};

struct UtilityPart
{
    uint64_t unk00;
};

// A limb IK modifier utility: the part singled out by the shared instance pointer follows the base.
struct LimbIKUtility_140f96cc0
{
    UtilityBase base;          // 0x00
    UtilityPart part;          // 0x08
    uint64_t unk10;
};

extern LimbIKUtility_140f96cc0* DAT_145ad6910;

void FUN_141701a40(UtilityBase* base);

LimbIKUtility_140f96cc0* FUN_140f96cc0(LimbIKUtility_140f96cc0* object)
{
    FUN_141701a40(&object->base);
    UtilityPart* part = &object->part;
    DAT_145ad6910 = part ? (LimbIKUtility_140f96cc0*)(part - 1) : 0;
    object->base.vtable = DAT_142d51528;
    return object;
}
}   // namespace f4m_140f96cc0

// @f4 0x140f96e60
namespace f4m_140f96e60 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct Item_140f96e60 { void* str; uint64_t pad08[2]; ~Item_140f96e60() { FUN_141b41e60(this); } };
struct Page_140f96e60 { Item_140f96e60 items[32]; Page_140f96e60* next; };
struct ChunkQueue_140f96e60 {
    uint64_t unk00; Page_140f96e60* head; Page_140f96e60** tailNext; Page_140f96e60* tail;
    Page_140f96e60* freeList; Item_140f96e60* headPtr; Item_140f96e60* curItem; uint32_t count;
    void PopFrontPage(Page_140f96e60* cur, Page_140f96e60* next) {
        if (cur == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        FUN_141b138c0(this, cur); head = next;
    }
    ~ChunkQueue_140f96e60();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_140f96e60::~ChunkQueue_140f96e60() {
    while (count != 0) { curItem->~Item_140f96e60(); Page_140f96e60* cur = head; ++curItem; if (curItem >= &cur->items[32]) PopFrontPage(cur, cur->next); --count; }
    while (head != NULL) { PopFrontPage(head, head->next); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page_140f96e60* next = freeList->next; FUN_141b138c0(this, freeList); freeList = next; }
    FUN_141b13890(this);
}
}   // namespace f4m_140f96e60

// @f4 0x140f96f80
namespace f4m_140f96f80 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct FixedStr_140f96f80 { void* s; ~FixedStr_140f96f80() { FUN_141b41e60(this); } };
struct Item_140f96f80 { FixedStr_140f96f80 a; FixedStr_140f96f80 b; uint64_t pad[2]; };
struct Page_140f96f80 { Item_140f96f80 items[32]; Page_140f96f80* next; };
struct ChunkQueue_140f96f80 {
    uint64_t unk00; Page_140f96f80* head; Page_140f96f80** tailNext; Page_140f96f80* tail;
    Page_140f96f80* freeList; Item_140f96f80* headPtr; Item_140f96f80* curItem; uint32_t count;
    void PopFrontPage(Page_140f96f80* cur, Page_140f96f80* next) {
        if (cur == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        FUN_141b138c0(this, cur); head = next;
    }
    ~ChunkQueue_140f96f80();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_140f96f80::~ChunkQueue_140f96f80() {
    while (count != 0) { curItem->~Item_140f96f80(); Page_140f96f80* cur = head; ++curItem; if (curItem >= &cur->items[32]) PopFrontPage(cur, cur->next); --count; }
    while (head != NULL) { PopFrontPage(head, head->next); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page_140f96f80* next = freeList->next; FUN_141b138c0(this, freeList); freeList = next; }
    FUN_141b13890(this);
}
}   // namespace f4m_140f96f80
