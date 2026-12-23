// src/f4staging/f4blk_140810000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1408170b0
namespace f4m_1408170b0 {
class BSFixedString_FUN_141b41d70
{
public:
    BSFixedString_FUN_141b41d70(const BSFixedString_FUN_141b41d70& other) throw();
    const char* data;
};

struct Record_1408170b0
{
    __m128 a;                               // 0x00
    __m128 b;                               // 0x10
    __m128 c;                               // 0x20
    __m128 d;                               // 0x30
    uint32_t e;                             // 0x40
    BSFixedString_FUN_141b41d70 name;       // 0x48
};

Record_1408170b0* FUN_141b41d70(BSFixedString_FUN_141b41d70* self, const BSFixedString_FUN_141b41d70* src);

Record_1408170b0* FUN_1408170b0(Record_1408170b0* self, const Record_1408170b0* o)
{
    _mm_store_ps((float*)&self->a, _mm_load_ps((float*)&o->a));
    _mm_store_ps((float*)&self->b, _mm_load_ps((float*)&o->b));
    _mm_store_ps((float*)&self->c, _mm_load_ps((float*)&o->c));
    ((float*)&self->d)[3] = 1.0f;
    _mm_store_ps((float*)&self->d, _mm_load_ps((float*)&o->d));
    self->e = o->e; FUN_141b41d70(&self->name,&o->name); return self;
}
}   // namespace f4m_1408170b0

// @f4 0x140817100
namespace f4m_140817100 {
class BSFixedString;

class BGSSynchronizedAnimationManager
{
public:
    struct SceneEventData;
};

template <class T1, class T2>
struct BSTTuple;

template <unsigned int ALIGN>
struct BSTObjectArenaHeapAlignAlloc
{
};

template <unsigned int ALIGN>
struct BSTObjectArenaScrapAlignAlloc
{
    void* pAllocator;
};

template <class T, class Alloc, unsigned int PAGE>
class BSTObjectArena : public Alloc
{
public:
    struct Page;

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

struct Sentinel_140817100;
extern Sentinel_140817100 DAT_14374bc00;   // deadbeef (scatter-table end-of-list sentinel)

// BSTHashMap<BSFixedString,SceneEventData&,BSTDefaultScatterTable>
#pragma pack(push, 4)
struct HashMap_140817100
{
    HashMap_140817100() : uiSize(0), uiFreeCount(0), uiFreeOffset(0), pSentinel(&DAT_14374bc00), pTable(0) {}

    char pad00[0x0c];
    unsigned int uiSize;                // 0x0c
    unsigned int uiFreeCount;           // 0x10
    unsigned int uiFreeOffset;          // 0x14
    Sentinel_140817100* pSentinel;      // 0x18
    char pad20[8];
    void* pTable;                       // 0x28
};
#pragma pack(pop)

typedef BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData> SceneTuple_140817100;
typedef BSTObjectArena<SceneTuple_140817100, BSTObjectArenaScrapAlignAlloc<16>, 32> ScrapArena_140817100;
typedef BSTObjectArena<SceneTuple_140817100, BSTObjectArenaHeapAlignAlloc<16>, 32> HeapArena_140817100;

class SyncData;

// stand-ins for the two [this] lambdas passed to BSTObjectArena::ForEach (callees bound by address)
struct AddEntryFn_140817100 { SyncData* pThis; };
struct BuildLookupFn_140817100 { SyncData* pThis; };

void FUN_1408152b0(const ScrapArena_140817100* arena, AddEntryFn_140817100* fn);
void FUN_1408151a0(HeapArena_140817100* arena, BuildLookupFn_140817100* fn);

class SyncData
{
public:
    SyncData(const ScrapArena_140817100& arEventToSceneDataM);

    HeapArena_140817100 EventToSceneDataM;          // 0x00
    HashMap_140817100 EventToSceneDataLookup;       // 0x38
    unsigned int EventToSceneCRC;                   // 0x68
};

// src: PC_PDB_2019 0x140817100
SyncData::SyncData(const ScrapArena_140817100& arEventToSceneDataM)
{
    {
        AddEntryFn_140817100 addEntry = { this };
        FUN_1408152b0(&arEventToSceneDataM, &addEntry);
    }
    {
        BuildLookupFn_140817100 buildLookup = { this };
        FUN_1408151a0(&EventToSceneDataM, &buildLookup);
    }
}
}   // namespace f4m_140817100

// @f4 0x1408171b0
namespace f4m_1408171b0 {
struct BSTEventSourceBSTransformDeltaEvent;  // BSTEventSource<BSTransformDeltaEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSource<BSTransformDeltaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSourceBSTransformDeltaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1408171b0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSourceBSTransformDeltaEventPtrArray::FUN_1408171b0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1408171b0

// @f4 0x1408171f0
namespace f4m_1408171f0 {
void FUN_140819040(void*, unsigned char);
void FUN_141b10fc0(unsigned char*);
void FUN_141b11790(void*);

void FUN_1408171f0(void* apArg1)
{
    FUN_140819040(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    FUN_141b11790(apArg1);
}
}   // namespace f4m_1408171f0

// @f4 0x140817220
namespace f4m_140817220 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void FUN_140817220();
};

void FUN_141b11be0(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::FUN_140817220()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        FUN_141b11be0(this);
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_140817220

// @f4 0x140817260
namespace f4m_140817260 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// An object kept alive by an intrusive reference count.
struct RefCountedItem_140817260 {
    virtual ~RefCountedItem_140817260();

    long refCount;  // 08
};

// A BSTArray of reference-counted pointers.
struct RefCountedItemArray_140817260 {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void FUN_140817260(RefCountedItemArray_140817260* array)
{
    RefCountedItem_140817260** items = static_cast<RefCountedItem_140817260**>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        if (count) {
            for (uint64_t i = count; i != 0; --i) {
                RefCountedItem_140817260* item = *items;
                if (item && _InterlockedDecrement(&item->refCount) == 0) {
                    delete item;
                }
                ++items;
            }
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}
}   // namespace f4m_140817260

// @f4 0x1408173d0
namespace f4m_1408173d0 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b14580(void* alloc, void* page);
extern "C" void FUN_141b13890(void* q);

struct FixedStr_1408173d0 { void* s; ~FixedStr_1408173d0() { FUN_141b41e60(this); } };
struct Item_1408173d0 { uint8_t pad00[0x58]; FixedStr_1408173d0 str; };
struct Page_1408173d0 { Item_1408173d0 items[32]; Page_1408173d0* next; };
struct ChunkQueue_1408173d0 {
    void* alloc; Page_1408173d0* head; Page_1408173d0** tailNext; Page_1408173d0* tail;
    Page_1408173d0* freeList; Item_1408173d0* headPtr; Item_1408173d0* curItem; uint32_t count;
    void PopFrontPage(Page_1408173d0* cur, Page_1408173d0* next) {
        if (cur == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        FUN_141b14580(alloc, cur); head = next;
    }
    ~ChunkQueue_1408173d0();
};

// Destroys remaining items and releases active and free-list pages to the pool allocator.
// src: reasoned name
ChunkQueue_1408173d0::~ChunkQueue_1408173d0() {
    while (count != 0) { curItem->~Item_1408173d0(); Page_1408173d0* cur = head; ++curItem; if (curItem >= &cur->items[32]) PopFrontPage(cur, cur->next); --count; }
    while (head != NULL) { PopFrontPage(head, head->next); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page_1408173d0* next = freeList->next; FUN_141b14580(alloc, freeList); freeList = next; }
    FUN_141b13890(this);
}
}   // namespace f4m_1408173d0

// @f4 0x140817630
namespace f4m_140817630 {
void FUN_140819590(void*, unsigned char);
void FUN_141b13890(void*);

void FUN_140817630(void* apArg1)
{
    FUN_140819590(apArg1, 1);
    FUN_141b13890(apArg1);
}
}   // namespace f4m_140817630

// @f4 0x140817690
namespace f4m_140817690 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_14081a590(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_140817690(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_14081a590(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140817690

// @f4 0x140817750
namespace f4m_140817750 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_14081a5a0(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_140817750(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_14081a5a0(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140817750

// @f4 0x140817810
namespace f4m_140817810 {
// One chained hash-table slot.
struct HashEntry_140817810
{
    void* key;        // 00
    void* value;      // 08
    HashEntry_140817810* next;  // 10
};

// The table: bucket array at 0x20.
struct HashTable_140817810
{
    int unk00;
    uint32_t count;    // 04
    uint32_t limit;    // 08
    uint32_t unk0C;    // 0C
    void* end;         // 10
    int unk18;
    HashEntry_140817810* buckets;  // 20
};

extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_14081a5b0(HashEntry_140817810* entry, void* value);
void FUN_141b41e60(HashEntry_140817810* entry);
void FUN_141b0f450(void* global, void* flag);
void FUN_141b0f2e0(void* global, void* block, int mode);

// Releases every node of the table and frees its bucket array.
void FUN_140817810(HashTable_140817810* table)
{
    HashEntry_140817810* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->next != 0)
            {
                FUN_14081a5b0(entry, entry->value);
                entry->next = 0;
                FUN_141b41e60(entry);
            }
            ++entry;
        }
        entry = table->buckets;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, entry, 0);
        table->count = 0;
        table->limit = 0;
        table->buckets = 0;
        table->unk0C = 0;
    }
    else
    {
        table->count = 0;
        table->limit = 0;
        table->unk0C = 0;
    }
}
}   // namespace f4m_140817810

// @f4 0x1408179f0
namespace f4m_1408179f0 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void FUN_1408179f0();
};

void FUN_141b11be0(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::FUN_1408179f0()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        FUN_141b11be0(this);
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_1408179f0

// @f4 0x140817a60
namespace f4m_140817a60 {
// src: reasoned name. The object being torn down, seen as the members its destructor visits.
struct MemberChain_140817a60 {
    char unk0[0x58];  // 0
    char part58[8];    // 58
};

void FUN_141b41e60(void* part);  // destroys one member
void FUN_141b41e60(MemberChain_140817a60* object);  // the rest of the teardown (base part)

// src: reasoned name (a destructor body, written out as a free function). Destroys the members in reverse order
// of declaration, then runs the base part's teardown.
void FUN_140817a60(MemberChain_140817a60* object)
{
    FUN_141b41e60(object->part58);
    FUN_141b41e60(object);
}
}   // namespace f4m_140817a60

// @f4 0x140817a80
namespace f4m_140817a80 {
struct HashEntry_140817810;

struct Object_140817a80
{
    void* data;                              
};

struct HeapArray_140817a80
{
    BSTArrayHeapAllocator allocator;         
    BSTArrayBase base;                       
};

struct OwnerObject_140817a80
{
    uint64_t unk00[32];                      
    Object_140817a80 firstString;       
    uint64_t unk108;                         
    HeapArray_140817a80 array;               
    Object_140817a80 secondString;      
};
void FUN_141b41e60(HashEntry_140817810*);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

static inline void ClearArray_140817a80(HeapArray_140817a80* array)
{
    if (array->allocator.data)
    {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
}

void FUN_140817a80(OwnerObject_140817a80* self)
{
    FUN_141b41e60((HashEntry_140817810*)&self->secondString);
    ClearArray_140817a80(&self->array);
    FUN_141b10fc0(&self->array.base);
    FUN_141b11250(&self->array.allocator);
    FUN_141b41e60((HashEntry_140817810*)&self->firstString);
}
}   // namespace f4m_140817a80

// @f4 0x140817b20
namespace f4m_140817b20 {
// src: reasoned name. The fields this function touches.
struct Record_140817b20 {
    char unk0[0x40];
    void* part;  // 40
};

void FUN_140817810(void* part);  // works on the part
void FUN_140819340(Record_140817b20* record, bool flag);  // the follow-up

// src: reasoned name. Works on the part at +0x40, then runs 0x140819340 with true.
void FUN_140817b20(Record_140817b20* record)
{
    FUN_140817810(&record->part);
    FUN_140819340(record, true);
}
}   // namespace f4m_140817b20

// @f4 0x140817b60
namespace f4m_140817b60 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_140817b60(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_140817b60(RefObject* other)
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
}   // namespace f4m_140817b60

// @f4 0x140817bd0
namespace f4m_140817bd0 {
struct NameString {
    void FUN_141b41ed0(const NameString& other);

    const char* data;
};

struct Channel {
    void AssignReversed(const Channel& other) {
        uint32_t newType = other.type;
        float newZ = other.z;
        float newY = other.y;
        float newX = other.x;
        type = newType;
        x = newX;
        y = newY;
        z = newZ;
    }

    void Assign(const Channel& other) {
        uint32_t newType = other.type;
        float newX = other.x;
        float newY = other.y;
        float newZ = other.z;
        type = newType;
        x = newX;
        y = newY;
        z = newZ;
    }

    uint32_t type;
    float x;
    float y;
    float z;
};

struct EffectSetting {
    EffectSetting& FUN_140817bd0(const EffectSetting& other);

    Channel channels[3];
    uint32_t values[5];
    uint32_t unk44;
    NameString name;
};

// Copies the setting.
EffectSetting& EffectSetting::FUN_140817bd0(const EffectSetting& other) {
    channels[0].AssignReversed(other.channels[0]);
    channels[1].Assign(other.channels[1]);
    channels[2].Assign(other.channels[2]);
    for (int i = 0; i < 5; ++i) {
        values[i] = other.values[i];
    }
    name.FUN_141b41ed0(other.name);
    return *this;
}
}   // namespace f4m_140817bd0

// @f4 0x140817f70
namespace f4m_140817f70 {
extern "C" void FUN_140817810(void* self);
extern "C" void FUN_140819340(void* self, bool flag);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" int FUN_140817f70(void* a1, void* a2, void* a3)
{
    if (a3 != nullptr) {
        FUN_140817810(reinterpret_cast<uint8_t*>(a3) + 0x40);
        FUN_140819340(a3, true);
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, a3, false);
    }
    return 1;
}
}   // namespace f4m_140817f70

// @f4 0x140817fd0
namespace f4m_140817fd0 {
struct Info_140817fd0
{
    void* type;                 // 0x00
};

extern void* DAT_145b02e50;

Info_140817fd0* FUN_1416269a0(void* object);
int FUN_140818090(void* context, void* object);

// Visitor step: objects whose info has type DAT_145b02e50 are handled by FUN_140818090; the walk continues otherwise.
int FUN_140817fd0(void** context, void** object)
{
    int result = 1;
    if (*object) {
        Info_140817fd0* info = FUN_1416269a0(*object);
        if (info->type == DAT_145b02e50)
            result = FUN_140818090(*context, *object);
    }
    return result;
}
}   // namespace f4m_140817fd0
