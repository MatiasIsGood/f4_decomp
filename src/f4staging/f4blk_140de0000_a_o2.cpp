// src/f4staging/f4blk_140de0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x140dea020
namespace f4m_140dea020 {
class RefCounted
{
public:
    virtual void unknown000();
    virtual void unknown008();

    long refCount;
};

struct Inner
{
    uint8_t unknown000[0x20];
    RefCounted counted;
};

struct Object
{
    uint8_t unknown000[0x8];
    Inner** base;
    uint8_t unknown010[0x20];
    Inner** cursor;
    uint32_t count;
};

void FUN_140df2660(Object* object, bool flag);

void FUN_140dea020(Object* object, bool flag)
{
    Inner* inner = *object->cursor;
    if (inner != NULL)
    {
        RefCounted* counted = &inner->counted;
        if ((_InterlockedDecrement(&counted->refCount) & 0x3FF) == 0)
            counted->unknown008();
    }
    Inner** base = object->base;
    ++object->cursor;
    if (object->cursor >= base + 32)
        FUN_140df2660(object, flag);
    --object->count;
}
}   // namespace f4m_140dea020

// @f4 0x140dea090
namespace f4m_140dea090 {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b14580(void* block);
};

// The page allocator of an object arena: aligned pages from the scrap heap.  src: modding community (Buffout 4 PDB)
template <uint32_t ALIGN>
class BSTObjectArenaScrapAlignAlloc {
public:
    void Deallocate(void* block) { heap->FUN_141b14580(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// A stand-in for BGSBodyPartDefs::LIMB_ENUM (4 bytes, read from the page size).  src: reasoned
struct BGSBodyPartDefs_LIMB_ENUMItem {
    uint8_t bytes[0x4];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page (RemoveHeadPage,
// with the page's link address kept).  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BGSBodyPartDefs_LIMB_ENUMItem, BSTObjectArenaScrapAlignAlloc<16>, 32>::ClearFront(bool freePage)
{
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<BGSBodyPartDefs_LIMB_ENUMItem*>(link)) {
        Page* next = *link;
        if (page == last) {
            tail = &head;
            back = 0;
            front = 0;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePage) {
            Deallocate(page);
            head = next;
        } else {
            *link = freePages;
            freePages = head;
            head = next;
        }
    }
    --size;
}
}   // namespace f4m_140dea090

// @f4 0x140dea170
namespace f4m_140dea170 {
void* FUN_1405b4f00(void*);
void FUN_1405bdac0(void*, void*, void*);

void FUN_140dea170(void* object, void* object2)
{
    FUN_1405bdac0(object, object2, FUN_1405b4f00(object));
}
}   // namespace f4m_140dea170

// @f4 0x140dea210
namespace f4m_140dea210 {
struct RefCounted
{
    uint8_t unknown000[8];
    long refCount;
};

struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void FUN_141b41d70(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void FUN_140dea210(TargetObject* object, void* value, void* context, RefCounted** source)
{
    if (object == NULL)
        return;
    FUN_141b41d70(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement(&(*source)->refCount);
    object->unknown010 = value;
}
}   // namespace f4m_140dea210

// @f4 0x140dea260
namespace f4m_140dea260 {
class BSFixedString;
class FactoryManager_140dea260;

class FactoryCreator_140dea260
{
public:
    virtual ~FactoryCreator_140dea260();
    virtual void* Create();
};

FactoryManager_140dea260* FUN_14028a410();
FactoryCreator_140dea260* FUN_140deb200(FactoryManager_140dea260* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_140dea260(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_140dea260* creator = FUN_140deb200(FUN_14028a410(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_140dea260

// @f4 0x140dea300
namespace f4m_140dea300 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140dea300(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140dea300

// @f4 0x140dea360
namespace f4m_140dea360 {
void FUN_140de44f0(char*);
extern char DAT_142d40f10[];
extern char* DAT_145ac6b70;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140dea360(char* p0)
{
    DAT_145ac6b70 = 0;
    FUN_140de44f0((p0 + 0x220));
    *reinterpret_cast<char**>(p0) = DAT_142d40f10;
}
}   // namespace f4m_140dea360

// @f4 0x140dea3e0
namespace f4m_140dea3e0 {
// Does nothing (an empty override or callback).
void FUN_140dea3e0()
{
}
}   // namespace f4m_140dea3e0

// @f4 0x140dea3f0
namespace f4m_140dea3f0 {
// Does nothing (an empty override or callback).
void FUN_140dea3f0()
{
}
}   // namespace f4m_140dea3f0

// @f4 0x140dea400
namespace f4m_140dea400 {
// Does nothing (an empty override or callback).
void FUN_140dea400()
{
}
}   // namespace f4m_140dea400

// @f4 0x140dea410
namespace f4m_140dea410 {
// Does nothing (an empty override or callback).
void FUN_140dea410()
{
}
}   // namespace f4m_140dea410

// @f4 0x140dea420
namespace f4m_140dea420 {
// Does nothing (an empty override or callback).
void FUN_140dea420()
{
}
}   // namespace f4m_140dea420

// @f4 0x140dea430
namespace f4m_140dea430 {
// Does nothing (an empty override or callback).
void FUN_140dea430()
{
}
}   // namespace f4m_140dea430

// @f4 0x140dea440
namespace f4m_140dea440 {
// Does nothing (an empty override or callback).
void FUN_140dea440()
{
}
}   // namespace f4m_140dea440

// @f4 0x140dea450
namespace f4m_140dea450 {
// Does nothing (an empty override or callback).
void FUN_140dea450()
{
}
}   // namespace f4m_140dea450

// @f4 0x140dea460
namespace f4m_140dea460 {
// Does nothing (an empty override or callback).
void FUN_140dea460()
{
}
}   // namespace f4m_140dea460

// @f4 0x140dea470
namespace f4m_140dea470 {
// Does nothing (an empty override or callback).
void FUN_140dea470()
{
}
}   // namespace f4m_140dea470

// @f4 0x140dea480
namespace f4m_140dea480 {
// Does nothing (an empty override or callback).
void FUN_140dea480()
{
}
}   // namespace f4m_140dea480

// @f4 0x140dea490
namespace f4m_140dea490 {
// Does nothing (an empty override or callback).
void FUN_140dea490()
{
}
}   // namespace f4m_140dea490

// @f4 0x140dea4a0
namespace f4m_140dea4a0 {
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
    T* ptr;
};

template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

typedef BSTTuple<BSPathingRequest*, BSTSmartPointer<BSPathingRequest> > RequestEntry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140dea4a0
void BSTArray<RequestEntry, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    RequestEntry* first = static_cast<RequestEntry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~RequestEntry();
}
}   // namespace f4m_140dea4a0

// @f4 0x140dea4f0
namespace f4m_140dea4f0 {
// src: reasoned name. Destroys a run of 16-byte entries of a scrap-allocator array (data at +8): each entry's
// intrusive smart pointer (+8) drops its reference, and the last reference destroys and frees the object.

extern int DAT_1438cce00;               // MemoryManager singleton init state
extern MemoryManager DAT_1438cc980;     // MemoryManager singleton
void FUN_141b0f450(MemoryManager* singleton, int* state);

struct SharedData;
void FUN_14249c4f0(SharedData* data) throw();   // ~SharedData

struct SharedData
{
    ~SharedData() { FUN_14249c4f0(this); }
    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(block, false);
    }

    long refCount;   // 00
};

template <class T>
struct BSTSmartPointer
{
    ~BSTSmartPointer()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    T* ptr;
};

struct Entry
{
    void* key;                            // 00
    BSTSmartPointer<SharedData> data;     // 08
};

struct EntryScrapArray
{
    void DestroyItems(uint32_t index, uint32_t count);

    void* heap;     // 00
    Entry* data;    // 08
};

void EntryScrapArray::DestroyItems(uint32_t index, uint32_t count)
{
    Entry* item = data + index;
    for (uint32_t i = 0; i < count; ++i) {
        item->~Entry();
        ++item;
    }
}
}   // namespace f4m_140dea4f0

// @f4 0x140dea580
namespace f4m_140dea580 {
class IMovementPlayIdleResult {
public:
    virtual ~IMovementPlayIdleResult();
    virtual void GetResult() = 0;
    virtual unsigned IncRef() = 0;
    virtual unsigned DecRef() = 0;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        T* previous = pPtr;
        if (previous && previous->DecRef() == 0)
            delete previous;
    }
    T* pPtr;
};

template <class Key, class Value>
struct BSTTuple {
    Key first;
    Value second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

typedef BSTTuple<IMovementPlayIdleResult*, BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> > IdleEntry;

template <>
// src: PC_PDB_2019 0x140dea580
void BSTArray<IdleEntry, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    IdleEntry* first = static_cast<IdleEntry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~IdleEntry();
}
}   // namespace f4m_140dea580

// @f4 0x140dea610
namespace f4m_140dea610 {
class TESBoundObject;
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};

class BGSObjectInstance {
public:
    TESBoundObject* object;
    TBO_InstanceData* instanceData;

    ~BGSObjectInstance()
    {
        TBO_InstanceData* instance = instanceData;
        if (instance && _InterlockedDecrement(&instance->refCount) == 0)
            delete instance;
    }
};

class ScrapHeap;
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140dea610
void BSTArray<BGSObjectInstance, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    BGSObjectInstance* first = static_cast<BGSObjectInstance*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~BGSObjectInstance();
}
}   // namespace f4m_140dea610

// @f4 0x140dea660
namespace f4m_140dea660 {
struct RefObjectA_140dea660
{
    virtual void Destroy(uint32_t flags) throw();
    volatile long refCount;     // 0x08
};

struct RefObjectB_140dea660
{
    virtual void Unknown00() throw();
    virtual void Release() throw();
    volatile long refCount;     // 0x08
};

struct PtrA_140dea660
{
    RefObjectA_140dea660* object;
    ~PtrA_140dea660() throw()
    {
        RefObjectA_140dea660* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Destroy(1);
    }
};

struct PtrB_140dea660
{
    RefObjectB_140dea660* object;
    ~PtrB_140dea660() throw()
    {
        RefObjectB_140dea660* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Release();
    }
};

struct Element_140dea660
{
    uint64_t pad00;
    PtrA_140dea660 first;       // 0x08
    uint64_t pad10[2];
    PtrB_140dea660 second;      // 0x20
};

struct Array_140dea660
{
    uint64_t pad00;
    Element_140dea660* data;    // 0x08

    void FUN_140dea660(uint32_t first, uint32_t count);
};

void Array_140dea660::FUN_140dea660(uint32_t first, uint32_t count)
{
    Element_140dea660* element = &data[first];
    for (uint32_t i = 0; i < count; ++i)
        element[i].~Element_140dea660();
}
}   // namespace f4m_140dea660

// @f4 0x140dea870
namespace f4m_140dea870 {
struct Object;

struct Object
{
    float unknown000;
    float unknown004;
    float unknown008;
    float unknown00c;
};

float FUN_142936c7a(float);
float FUN_142936c80(float);

void FUN_140dea870(Object* object, float amount)
{
    float scale;

    scale = FUN_142936c80(amount * 0.5f);
    object->unknown00c = scale;
    scale = FUN_142936c7a(amount * 0.5f);
    object->unknown004 = 0.0f;
    object->unknown008 = 0.0f;
    object->unknown000 = scale;
}
}   // namespace f4m_140dea870

// @f4 0x140dea8d0
namespace f4m_140dea8d0 {
extern float DAT_142c48d60;

float FUN_140dea8d0()
{
    return DAT_142c48d60;
}
}   // namespace f4m_140dea8d0

// @f4 0x140dea8e0
namespace f4m_140dea8e0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    long long unk180;
    long long unk188;
    long long unk190;
    long long unk198;
    long long unk1a0;
    long long unk1a8;
    long long unk1b0;
    long long unk1b8;
    long long unk1c0;
    long long unk1c8;
    long long unk1d0;
    long long unk1d8;
    long long unk1e0;
    long long unk1e8;
    long long unk1f0;
    long long unk1f8;
    long long unk200;
    long long unk208;
    long long unk210;
    long long unk218;
    long long unk220;
    long long unk228;
    long long unk230;
    long long unk238;
    long long unk240;
    long long unk248;
    long long unk250;
    long long unk258;
    long long unk260;
    long long unk268;
    long long unk270;
    long long unk278;
    long long unk280;
    long long unk288;
    long long unk290;
    long long unk298;
    long long unk2a0;
    long long unk2a8;
    long long unk2b0;
    long long unk2b8;
    long long unk2c0;
    long long unk2c8;
    long long unk2d0;
    long long unk2d8;
    long long unk2e0;
    long long unk2e8;
    long long unk2f0;
    long long unk2f8;
    long long unk300;
    long long unk308;
    long long unk310;
    long long unk318;
    long long unk320;
    long long unk328;
    long long unk330;
    long long unk338;
    long long unk340;
    long long unk348;
    long long unk350;
    long long unk358;
    long long unk360;
    long long unk368;
    long long unk370;
    long long unk378;
    long long unk380;
    long long unk388;
    long long unk390;
    unsigned char pad398;
    unsigned char pad399;
    unsigned char pad39a;
    unsigned char pad39b;
    unsigned int unk39c;
};

unsigned int FUN_140dea8e0(C* self)
{
    return self->unk39c;
}
}   // namespace f4m_140dea8e0

// @f4 0x140dea8f0
namespace f4m_140dea8f0 {
extern "C" {
    extern void FUN_1401497f0(void* rcx);
}

void FUN_140dea8f0(void* rcx) {
    void* rcx_ptr = *(void**)((uint8_t*)rcx + 0xe0);
    void* target_rcx = (void*)((uintptr_t)rcx_ptr + 0x68);
    
    FUN_1401497f0(target_rcx);
}
}   // namespace f4m_140dea8f0

// @f4 0x140dea900
namespace f4m_140dea900 {
struct Object_140dea900
{
    uint32_t FUN_140dea900() const;

    uint8_t unk00[0xC];
    uint32_t unkBits : 8; // 0x0C
    uint32_t flag : 1;    // bit 8
};

// Returns flag bit 8.
uint32_t Object_140dea900::FUN_140dea900() const
{
    return flag;
}
}   // namespace f4m_140dea900

// @f4 0x140dea910
namespace f4m_140dea910 {
// src: reasoned name (a flag test: bit 18 of the uint32_t at offset 0x24; its real name is not known yet).
uint8_t FUN_140dea910(const void* object)
{
    return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(object) + 0x24) & 0x40000) != 0;
}
}   // namespace f4m_140dea910

// @f4 0x140dea920
namespace f4m_140dea920 {
// src: reasoned name (a flag test: bit 17 of the uint32_t at offset 0x24; its real name is not known yet).
uint8_t FUN_140dea920(const void* object)
{
    return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(object) + 0x24) & 0x20000) != 0;
}
}   // namespace f4m_140dea920

// @f4 0x140dea930
namespace f4m_140dea930 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140dea930(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140dea930

// @f4 0x140dea940
namespace f4m_140dea940 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
};
int FUN_140dea940(const UnknownRecord* record)
{
    return record->unk38;
}
}   // namespace f4m_140dea940

// @f4 0x140dea950
namespace f4m_140dea950 {
struct Object_140dea950
{
    uint32_t* FUN_140dea950(uint32_t index) const;

    uint8_t unk00[0x8];
    uint32_t* items; // 0x08
};

// The address of the item at the index.
uint32_t* Object_140dea950::FUN_140dea950(uint32_t index) const
{
    return &items[index];
}
}   // namespace f4m_140dea950

// @f4 0x140dea960
namespace f4m_140dea960 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140deabc0(void*);

void FUN_140dea960(Object* apArg1)
{
    FUN_140deabc0(&apArg1->m8);
}
}   // namespace f4m_140dea960

// @f4 0x140dea970
namespace f4m_140dea970 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140deac60(void*);

void FUN_140dea970(Object* apArg1)
{
    FUN_140deac60(&apArg1->m8);
}
}   // namespace f4m_140dea970

// @f4 0x140dea980
namespace f4m_140dea980 {
struct HashTable;

void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool FUN_140dda610(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        FUN_141b10830(hash, key, 0);
        return FUN_140dda610(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool FUN_140dea980(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_140dea980

// @f4 0x140dea9e0
namespace f4m_140dea9e0 {
struct HashTable;

void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool FUN_140dda6b0(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        FUN_141b10830(hash, key, 0);
        return FUN_140dda6b0(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool FUN_140dea9e0(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_140dea9e0

// @f4 0x140deaa40
namespace f4m_140deaa40 {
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

    TableEntry* FUN_140deaa40(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140deaa40(TableEntry* table, uint32_t hash, const uint32_t& key) const {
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
}   // namespace f4m_140deaa40

// @f4 0x140deaaa0
namespace f4m_140deaaa0 {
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

    TableEntry* FUN_140deaaa0(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140deaaa0(TableEntry* table, uint32_t hash, const uint32_t& key) const {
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
}   // namespace f4m_140deaaa0

// @f4 0x140deab00
namespace f4m_140deab00 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140deab00(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140deab00(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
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
}   // namespace f4m_140deab00

// @f4 0x140deab60
namespace f4m_140deab60 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140deab60(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140deab60(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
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
}   // namespace f4m_140deab60

// @f4 0x140deabc0
namespace f4m_140deabc0 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

bool FUN_140deabc0(const void* table, const uint32_t* key, uint64_t* outValue)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x198);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + static_cast<size_t>(hash & (capacity - 1)) * 0x18;
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x10) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x10);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint64_t*>(found + 0x8);
    }
    return ok;
}
}   // namespace f4m_140deabc0

// @f4 0x140deac60
namespace f4m_140deac60 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

bool FUN_140deac60(const void* table, const uint32_t* key, uint64_t* outValue)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x618);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + static_cast<size_t>(hash & (capacity - 1)) * 0x18;
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x10) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x10);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint64_t*>(found + 0x8);
    }
    return ok;
}
}   // namespace f4m_140deac60

// @f4 0x140dead00
namespace f4m_140dead00 {
// FUN_140dead00: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140dead00
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140dda610(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void FUN_140dead00(void* const& a_key, void* a_value);
};

void Table_140dead00::FUN_140dead00(void* const& a_key, void* a_value)
{
	Table_140dead00* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	t->FUN_140dda610(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_140dead00

// @f4 0x140dead60
namespace f4m_140dead60 {
// FUN_140dead60: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140dead60
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140dda6b0(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void FUN_140dead60(void* const& a_key, void* a_value);
};

void Table_140dead60::FUN_140dead60(void* const& a_key, void* a_value)
{
	Table_140dead60* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	t->FUN_140dda6b0(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_140dead60

// @f4 0x140deae00
namespace f4m_140deae00 {
class Actor;

bool FUN_140deae00(const Actor*)
{
    return false;
}
}   // namespace f4m_140deae00

// @f4 0x140deae10
namespace f4m_140deae10 {
struct FUN_140deae10_Other
{
    bool IsSet() const { return flag ? true : false; }
    uint8_t  unk00[0x110];
    uint32_t unkLow : 17;
    uint32_t flag   : 1;
    uint32_t unkHigh : 14;
};

// Reasoned: the flag of the given object (bit 17 at 0x110), or this object's own (bit 17 at 0x2a8).
struct FUN_140deae10_Object
{
    bool FUN_140deae10(const FUN_140deae10_Other* other) const;
    bool IsSet() const { return flag ? true : false; }

    uint8_t  unk00[0x2a8];
    uint32_t unkLow : 17;
    uint32_t flag   : 1;
    uint32_t unkHigh : 14;
};

bool FUN_140deae10_Object::FUN_140deae10(const FUN_140deae10_Other* other) const
{
    if (other)
        return other->IsSet();
    return IsSet();
}
}   // namespace f4m_140deae10

// @f4 0x140deae30
namespace f4m_140deae30 {
// src: reasoned name (a flag test: bit 29 of the uint32_t at offset 0x10; its real name is not known yet).
uint8_t FUN_140deae30(const void* object)
{
    return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(object) + 0x10) & 0x20000000) != 0;
}
}   // namespace f4m_140deae30

// @f4 0x140deae40
namespace f4m_140deae40 {
struct Object_140deae40
{
    char pad00[0x1a0];
    uint32_t flags;             // 0x1a0

    uint32_t FUN_140deae40() const;
};

uint32_t Object_140deae40::FUN_140deae40() const
{
    return (flags >> 2) & 1;
}
}   // namespace f4m_140deae40

// @f4 0x140deae50
namespace f4m_140deae50 {
extern uint32_t DAT_145ac67f4;
extern const char DAT_142d40198[];
extern uint32_t DAT_145ac67f0;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_140deae50()
{
    if ((DAT_145ac67f4 & 1) == 0) {
        DAT_145ac67f4 |= 1;
        DAT_145ac67f0 = FUN_14108a550(DAT_142d40198);
    }
    return DAT_145ac67f0;
}
}   // namespace f4m_140deae50

// @f4 0x140deae90
namespace f4m_140deae90 {
extern int DAT_145ac67f8;
void FUN_141b10470(void*, const char*, int, int);

int FUN_140deae90()
{
    if (DAT_145ac67f8 == 0)
    {
        FUN_141b10470(&DAT_145ac67f8, "MovementMessageNewPath", 0, 0);
    }
    return DAT_145ac67f8;
}
}   // namespace f4m_140deae90

// @f4 0x140deaed0
namespace f4m_140deaed0 {
extern int DAT_145ac6800;
void FUN_141b10470(void*, const char*, int, int);

int FUN_140deaed0()
{
    if (DAT_145ac6800 == 0)
    {
        FUN_141b10470(&DAT_145ac6800, "MovementMessagePathComplete", 0, 0);
    }
    return DAT_145ac6800;
}
}   // namespace f4m_140deaed0

// @f4 0x140deaf10
namespace f4m_140deaf10 {
extern int DAT_145ac6804;
void FUN_141b10470(void*, const char*, int, int);

int FUN_140deaf10()
{
    if (DAT_145ac6804 == 0)
    {
        FUN_141b10470(&DAT_145ac6804, "MovementMessagePathFailed", 0, 0);
    }
    return DAT_145ac6804;
}
}   // namespace f4m_140deaf10

// @f4 0x140deaf50
namespace f4m_140deaf50 {
extern int DAT_145ac67fc;
void FUN_141b10470(void*, const char*, int, int);

int FUN_140deaf50()
{
    if (DAT_145ac67fc == 0)
    {
        FUN_141b10470(&DAT_145ac67fc, "MovementMessageNewPathImmediate", 0, 0);
    }
    return DAT_145ac67fc;
}
}   // namespace f4m_140deaf50

// @f4 0x140deafe0
namespace f4m_140deafe0 {
struct Object;

struct Member2a0_Object
{
	char data[0x18];
};

struct Object
{
	char pad00[0x2a0];
	Member2a0_Object k2a0;
	unsigned __int64 u2b8;
};

unsigned int FUN_1416a60d0(void*);
void FUN_141721160(unsigned __int64, unsigned int);

void FUN_140deafe0(Object* apThis)
{
	unsigned __int64 v0 = apThis->u2b8;
	unsigned int r0 = FUN_1416a60d0(&apThis->k2a0);
	FUN_141721160(v0, (unsigned int)r0);
}
}   // namespace f4m_140deafe0
