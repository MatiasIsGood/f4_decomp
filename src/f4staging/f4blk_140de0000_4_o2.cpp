// src/f4staging/f4blk_140de0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x140de4000
namespace f4m_140de4000 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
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
void FUN_140de4000(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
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
}   // namespace f4m_140de4000

// @f4 0x140de4120
namespace f4m_140de4120 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct Item_140de4120 {
    void* str;
    uint64_t val;
    ~Item_140de4120() {
        FUN_141b41e60(this);
    }
};

struct Page_140de4120 {
    Item_140de4120 items[32];
    Page_140de4120* next;
};

struct ChunkQueue_140de4120 {
    uint64_t unk00;
    Page_140de4120* head;
    Page_140de4120** tailNext;
    Page_140de4120* tail;
    Page_140de4120* freeList;
    Item_140de4120* headPtr;
    Item_140de4120* curItem;
    uint32_t count;

    void PopFrontPage(Page_140de4120* cur, Page_140de4120* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        FUN_141b138c0(this, cur);
        head = next;
    }

    ~ChunkQueue_140de4120();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_140de4120::~ChunkQueue_140de4120() {
    while (count != 0) {
        curItem->~Item_140de4120();
        Page_140de4120* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_140de4120* next = freeList->next;
        FUN_141b138c0(this, freeList);
        freeList = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_140de4120

// @f4 0x140de4240
namespace f4m_140de4240 {
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct RefBase_140de4240 {
    virtual ~RefBase_140de4240();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

struct TargetObj_140de4240 {
    uint8_t pad[0x20];
    RefBase_140de4240 ref;
};

struct Item_140de4240 {
    TargetObj_140de4240* ptr;

    ~Item_140de4240() {
        TargetObj_140de4240* p = ptr;
        if (p) {
            p->ref.DecRef();
        }
    }
};

struct Page_140de4240 {
    Item_140de4240 items[32];
    Page_140de4240* next;
};

struct ChunkQueue_140de4240 {
    uint64_t unk00;
    Page_140de4240* head;
    Page_140de4240** tailNext;
    Page_140de4240* tail;
    Page_140de4240* freeList;
    Item_140de4240* headPtr;
    Item_140de4240* curItem;
    uint32_t count;

    void PopFrontPage(Page_140de4240* cur, Page_140de4240* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        FUN_141b138c0(this, cur);
        head = next;
    }

    ~ChunkQueue_140de4240();
};

// Releases remaining handle-ref items and frees active and free-list pages.
// src: reasoned name
ChunkQueue_140de4240::~ChunkQueue_140de4240() {
    while (count != 0) {
        curItem->~Item_140de4240();
        Page_140de4240* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_140de4240* next = freeList->next;
        FUN_141b138c0(this, freeList);
        freeList = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_140de4240

// @f4 0x140de4380
namespace f4m_140de4380 {
extern "C" void FUN_141b14580(void* alloc, void* page);
extern "C" void FUN_141b13890(void* q);

struct Page_140de4380 {
    uint32_t items[32];
    Page_140de4380* next;
};

struct ChunkQueue_140de4380 {
    void* alloc;
    Page_140de4380* head;
    Page_140de4380** tailNext;
    Page_140de4380* tail;
    Page_140de4380* freeList;
    uint32_t* headPtr;
    uint32_t* curItem;
    uint32_t count;

    void PopFrontPage(Page_140de4380* cur, Page_140de4380* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        FUN_141b14580(alloc, cur);
        head = next;
    }

    ~ChunkQueue_140de4380();
};

// Drains remaining uint32 items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_140de4380::~ChunkQueue_140de4380() {
    while (count != 0) {
        Page_140de4380* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_140de4380* next = freeList->next;
        FUN_141b14580(alloc, freeList);
        freeList = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_140de4380

// @f4 0x140de44b0
namespace f4m_140de44b0 {
void FUN_140de95d0(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_140de44b0(void* apArg1)
{
    FUN_140de95d0(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_140de44b0

// @f4 0x140de44f0
namespace f4m_140de44f0 {
// Destroys a hash table with sixteen inline entries: each used entry's key and value go to a do-nothing functor and the
// entry is marked free, then the counters are reset and the table pointer cleared.
// Names from the PDB (src: PDB 1.10.155): the counters, the table pointer, the value type and the do-nothing functor.
// The table and its entry are private stand-ins (the game's are instances of the BSTScatterTableBase and
// BSTScatterTableEntry templates, src: PDB 1.10.155), with offset names for what this function does not touch.

template <class T> struct BSTFreeListElem;   // src: PDB 1.10.155
struct RawMessageHandlerWrapperType;         // src: PDB 1.10.155

typedef BSTFreeListElem<RawMessageHandlerWrapperType>* HandlerNode;

struct ScatterTableEntry
{
    uint32_t           key;
    HandlerNode        value;
    ScatterTableEntry* next;
};

class StaticScatterTable
{
public:
    ~StaticScatterTable();

    // NoOpFunctor (src: PDB 1.10.155)
    static void FUN_140dec570(const uint32_t& key, HandlerNode const& value);

    uint8_t            unknown000[0x4];
    uint32_t           uiSize;       // 04
    uint32_t           uiFree;       // 08
    uint32_t           uiLastFree;   // 0C
    uint8_t            unknown010[0x188];
    ScatterTableEntry* pTable;       // 198
};

StaticScatterTable::~StaticScatterTable()
{
    if (pTable)
    {
        ScatterTableEntry* entry = pTable;
        for (uint32_t count = uiSize; count; )
        {
            --count;
            if (entry->next)
            {
                FUN_140dec570(entry->key, entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        uiSize = 0;
        uiFree = 0;
        pTable = 0;
        uiLastFree = 0;
    }
    else
    {
        uiSize = 0;
        uiFree = 0;
        uiLastFree = 0;
    }
}
}   // namespace f4m_140de44f0

// @f4 0x140de4580
namespace f4m_140de4580 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x8.  src: reasoned name
struct Holder {
    char unknown000[0x8];
    RefObject* object;

    void FUN_140de4580();
};

void FUN_141b41e60(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_140de4580()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_141b41e60(this);
}
}   // namespace f4m_140de4580

// @f4 0x140de4600
namespace f4m_140de4600 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void FUN_140de4600();
};

void FUN_141b11be0(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::FUN_140de4600()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        FUN_141b11be0(this);
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_140de4600

// @f4 0x140de46a0
namespace f4m_140de46a0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140de46a0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        uint32_t result3 = (*reinterpret_cast<uint32_t (***)(char*)>(value1))[3](value1);
        if (result3 == 0) {
            char* value4 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
        return;
    }
}
}   // namespace f4m_140de46a0

// @f4 0x140de4720
namespace f4m_140de4720 {
struct MemoryManager;

struct RefCounted
{
    long refCount;
};

struct Reference
{
    uint8_t unknown000[8];
    RefCounted* object;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

extern "C" long _InterlockedDecrement(long* addend);

void FUN_14249c4f0(RefCounted* object);
void FUN_141b0f450(MemoryManager* pool, int* state);
void FUN_141b0f2e0(MemoryManager* pool, void* object, int flags);

void FUN_140de4720(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            FUN_14249c4f0(object);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, object, 0);
        }
    }
}
}   // namespace f4m_140de4720

// @f4 0x140de4780
namespace f4m_140de4780 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140de4780(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        uint32_t result3 = (*reinterpret_cast<uint32_t (***)(char*)>(value1))[3](value1);
        if (result3 == 0) {
            char* value4 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
        return;
    }
}
}   // namespace f4m_140de4780

// @f4 0x140de47e0
namespace f4m_140de47e0 {
void FUN_141b41e60(char*);
extern char DAT_142d40188[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140de47e0(char* p0)
{
    FUN_141b41e60((p0 + 0x18));
    FUN_141b41e60((p0 + 0x10));
    *reinterpret_cast<char**>(p0) = DAT_142d40188;
}
}   // namespace f4m_140de47e0

// @f4 0x140de4960
namespace f4m_140de4960 {
extern "C" void FUN_141b114b0(void* sub);
extern "C" void FUN_141b10fc0(void* field);

// src: reasoned name
struct Sub
{
    uint8_t  m_auGap00[8];
    void*    m_pField8;    // 0x08
    uint8_t  m_auGap10[8];
    uint32_t m_uField18;   // 0x18
};

// src: reasoned name
struct Self
{
    uint8_t m_auGap00[0x20];
    Sub     m_kSub;  // 0x20
};

// src: reasoned name
void FUN_140de4960(Self* self)
{
    Sub* sub = &self->m_kSub;
    if (sub->m_pField8)
    {
        FUN_141b114b0(sub);
        sub->m_uField18 = 0;
    }
    FUN_141b10fc0(&sub->m_uField18);
}
}   // namespace f4m_140de4960

// @f4 0x140de49a0
namespace f4m_140de49a0 {
// Reference slot released by the shared ref-counted release routine.
struct RefSlot
{
    void* pointer;   // +0x00
};

// Object holding two released slots at +0x08 and +0x10.
struct RefSlotHolder
{
    void*   unk00;    // +0x00
    RefSlot first;    // +0x08
    RefSlot second;   // +0x10
};

void FUN_141b41e60(RefSlot* slot);

// Releases both held references, the second one in tail position.
void FUN_140de49a0(RefSlotHolder* self)
{
    FUN_141b41e60(&self->second);
    return FUN_141b41e60(&self->first);
}
}   // namespace f4m_140de49a0

// @f4 0x140de4a50
namespace f4m_140de4a50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_14249c4f0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140de4a50(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            FUN_14249c4f0(value1);
            int value4 = DAT_1438cce00;
            if (value4 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_140de4a50

// @f4 0x140de4ae0
namespace f4m_140de4ae0 {
void FUN_140de44f0(char*);
extern char DAT_142d40f10[];
extern char* DAT_145ac6b70;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140de4ae0(char* p0)
{
    DAT_145ac6b70 = 0;
    FUN_140de44f0((p0 + 0x220));
    *reinterpret_cast<char**>(p0) = DAT_142d40f10;
}
}   // namespace f4m_140de4ae0

// @f4 0x140de4b20
namespace f4m_140de4b20 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void FUN_141b10fc0(BSTArrayBase* apThis);
void FUN_141b11250(BSTArrayHeapAllocator* apThis);

void FUN_140de4b20(char* apThis)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	if (pArray->kAlloc.data)
	{
		pArray->kAlloc.Deallocate();
		pArray->kBase.size = 0;
	}
	FUN_141b10fc0(&pArray->kBase);
	FUN_141b11250(&pArray->kAlloc);
}
}   // namespace f4m_140de4b20

// @f4 0x140de4b60
namespace f4m_140de4b60 {
class Counted
{
public:
    virtual void unknown000();
    virtual void unknown008();

    long refCount;
};

struct CountedHolder
{
    uint8_t unknown000[0x20];
    Counted counted;
};

struct Object
{
    uint8_t unknown000[8];
    CountedHolder* second;
    CountedHolder* first;
};

static inline void DecRefCount(Counted* counted)
{
    if ((_InterlockedDecrement(&counted->refCount) & 0x3ff) == 0)
        counted->unknown008();
}

void FUN_140de4b60(Object* object)
{
    CountedHolder* first = object->first;
    if (first != NULL)
        DecRefCount(&first->counted);
    CountedHolder* second = object->second;
    if (second != NULL)
        DecRefCount(&second->counted);
}
}   // namespace f4m_140de4b60

// @f4 0x140de4c10
namespace f4m_140de4c10 {
extern void FUN_141b41e60(void* elem);
extern void FUN_141b10fc0(void* base);
extern void FUN_141b11250(void* alloc);

void FUN_140de4c10(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_141b41e60(data);
                data += 0x8;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    FUN_141b10fc0(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_141b11250(self);
}
}   // namespace f4m_140de4c10

// @f4 0x140de4df0
namespace f4m_140de4df0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140de4df0(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, bytes, 16, true);
}
}   // namespace f4m_140de4df0

// @f4 0x140de4e40
namespace f4m_140de4e40 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140de4e40(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, bytes, 16, true);
}
}   // namespace f4m_140de4e40

// @f4 0x140de4e90
namespace f4m_140de4e90 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140de4e90(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, bytes, 16, true);
}
}   // namespace f4m_140de4e90

// @f4 0x140de4ef0
namespace f4m_140de4ef0 {
class RefCounted_140de4ef0
{
public:
    virtual void* Destroy(uint32_t flags);
    uint32_t refCount;              // 0x08
};

struct SmartPtr_FUN_140de4ef0
{
    SmartPtr_FUN_140de4ef0* FUN_140de4ef0(SmartPtr_FUN_140de4ef0* other);

    RefCounted_140de4ef0* object;
};

SmartPtr_FUN_140de4ef0* SmartPtr_FUN_140de4ef0::FUN_140de4ef0(SmartPtr_FUN_140de4ef0* other)
{
    RefCounted_140de4ef0* newObj = other->object;
    RefCounted_140de4ef0* old = object;
    if (newObj != old)
    {
        if (newObj)
            _InterlockedIncrement((long*)&newObj->refCount);
        object = newObj;
        if (old && _InterlockedDecrement((long*)&old->refCount) == 0)
            old->Destroy(1);
    }
    return this;
}
}   // namespace f4m_140de4ef0

// @f4 0x140de4f30
namespace f4m_140de4f30 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted140de4f30 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer140de4f30 {
    RefCounted140de4f30* object;

    SmartPointer140de4f30* FUN_140de4f30(const SmartPointer140de4f30& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer140de4f30* SmartPointer140de4f30::FUN_140de4f30(const SmartPointer140de4f30& other)
{
    RefCounted140de4f30* newObject = other.object;
    RefCounted140de4f30* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_140de4f30

// @f4 0x140de4f70
namespace f4m_140de4f70 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_140de4f70(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_140de4f70(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140de4f70

// @f4 0x140de4fb0
namespace f4m_140de4fb0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_140de4fb0(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_140de4fb0(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140de4fb0

// @f4 0x140de4ff0
namespace f4m_140de4ff0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_140de4ff0(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_140de4ff0(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140de4ff0
