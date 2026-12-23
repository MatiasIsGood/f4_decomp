// src/f4staging/f4blk_1416e0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x1416ed000
namespace f4m_1416ed000 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;

    void FUN_1416ed000(void* buffer);
};

// Reads 1 bytes and moves on by what was read.
void Stream::FUN_1416ed000(void* buffer)
{
    position += Read(buffer, 1);
}
}   // namespace f4m_1416ed000

// @f4 0x1416ed020
namespace f4m_1416ed020 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual __int64 Op(const void* apBuffer, unsigned __int64 auiSize);
	__int64 iPos;
};

void FUN_1416ed020(Stream* apThis, const void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, auiCount);
}
}   // namespace f4m_1416ed020

// @f4 0x1416ed040
namespace f4m_1416ed040 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;

    void FUN_1416ed040(void* buffer);
};

// Reads 1 bytes and moves on by what was read.
void Stream::FUN_1416ed040(void* buffer)
{
    position += Read(buffer, 1);
}
}   // namespace f4m_1416ed040

// @f4 0x1416ed060
namespace f4m_1416ed060 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t FUN_1416ec720(SortList* list, void* context, uint32_t low, uint32_t high);
void FUN_1416ec830(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void FUN_1416ed060(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = FUN_1416ec720(list, context, 0, last);
            if (pivot != 0)
                FUN_1416ec830(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                FUN_1416ec830(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_1416ed060

// @f4 0x1416ed1b0
namespace f4m_1416ed1b0 {
extern "C" int FUN_141b42170(void* self);
extern "C" void* FUN_141b41fe0(void* self);

struct Cls_1416ed1b0 {
    void** vtbl;
    uint8_t unk08[8];
};

extern "C" void FUN_1416ed1b0(Cls_1416ed1b0* self, void* arg)
{
    uint8_t flag;
    if (FUN_141b42170(arg)) {
        flag = static_cast<uint8_t>(FUN_141b42170(arg) + 1);
    } else {
        flag = 0;
    }
    void** vtbl = self->vtbl;
    uint64_t r = reinterpret_cast<uint64_t(*)(void*, uint8_t*, uint32_t)>(vtbl[6])(self, &flag, 1);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 8) += r;
    if (flag != 0) {
        void* p = FUN_141b41fe0(arg);
        void** vtbl2 = self->vtbl;
        uint64_t r2 = reinterpret_cast<uint64_t(*)(void*, void*, uint32_t)>(vtbl2[6])(self, p, flag);
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 8) += r2;
    }
}
}   // namespace f4m_1416ed1b0

// @f4 0x1416ed230
namespace f4m_1416ed230 {
struct FixedStr_1416ed230 {
    const void* pData;
};

extern "C" void FUN_141b41d70(FixedStr_1416ed230* dst, const FixedStr_1416ed230* src);

struct RefObj_1416ed230 {
    virtual ~RefObj_1416ed230();
    volatile long refCount;
};

struct SmartPtr_1416ed230 {
    RefObj_1416ed230* ptr;

    __forceinline void InitFrom(const SmartPtr_1416ed230& o) {
        ptr = o.ptr;
        if (o.ptr) {
            _InterlockedIncrement(&o.ptr->refCount);
        }
    }

    __forceinline void Assign(const SmartPtr_1416ed230& o) {
        RefObj_1416ed230* old = ptr;
        RefObj_1416ed230* np = o.ptr;
        if (np != old) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old && (_InterlockedExchangeAdd(&old->refCount, -1) - 1) == 0) {
                delete old;
            }
        }
    }
};

struct ScatterEntry_1416ed230;
struct ScatterTable_1416ed230;

extern "C" void FUN_1416ee0c0(ScatterEntry_1416ed230* dst, ScatterEntry_1416ed230* next, const FixedStr_1416ed230* key, const SmartPtr_1416ed230* value);
extern ScatterEntry_1416ed230* FUN_1416ee530(ScatterTable_1416ed230* table, ScatterEntry_1416ed230* entries);
extern void FUN_141b10830(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry_1416ed230 {
    FixedStr_1416ed230 key;
    SmartPtr_1416ed230 value;
    ScatterEntry_1416ed230* next;

    __forceinline ScatterEntry_1416ed230(ScatterEntry_1416ed230* nextEntry, const FixedStr_1416ed230& newKey, const SmartPtr_1416ed230& newValue) {
        FUN_141b41d70(&key, &newKey);
        value.InitFrom(newValue);
        next = nextEntry;
    }
};

struct ScatterTable_1416ed230 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1416ed230* sentinel;

    bool SetAt(ScatterEntry_1416ed230* entries, uint32_t hash, const FixedStr_1416ed230* key, const SmartPtr_1416ed230* value);
};

// src: PC_PDB_2019 0x1416ed230
bool ScatterTable_1416ed230::SetAt(ScatterEntry_1416ed230* entries, uint32_t hash, const FixedStr_1416ed230* key, const SmartPtr_1416ed230* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1416ed230* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1416ed230(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1416ed230* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value.Assign(*value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1416ed230* freeEntry = FUN_1416ee530(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_1416ed230* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_1416ee0c0(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1416ed230), entry, sizeof(ScatterEntry_1416ed230));
                        home->next = freeEntry;
                        FUN_1416ee0c0(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1416ed230

// @f4 0x1416ed3e0
namespace f4m_1416ed3e0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1416ee810(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1416ed230(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1416ed3e0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1416ed230(table, table->entries, keyHash, key, value, extra)) {
        FUN_1416ee810(table);
    }
}
}   // namespace f4m_1416ed3e0

// @f4 0x1416ed470
namespace f4m_1416ed470 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_1416ed470(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_1416ed470

// @f4 0x1416ed5f0
namespace f4m_1416ed5f0 {
extern "C" void FUN_141b41d70(void* self);

struct Cls_1416ed5f0 {
    void* vtable;
    void* ref;
};

struct RefCounted_1416ed5f0 {
    uint64_t unk00;
    volatile long refCount;
};

extern "C" Cls_1416ed5f0* FUN_1416ed5f0(Cls_1416ed5f0* self, void* a2, void** src)
{
    FUN_141b41d70(self);
    self->ref = *src;
    void* p = *src;
    if (p != nullptr) {
        _InterlockedIncrement(&static_cast<RefCounted_1416ed5f0*>(p)->refCount);
    }
    return self;
}
}   // namespace f4m_1416ed5f0

// @f4 0x1416ed630
namespace f4m_1416ed630 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_140de1590 {
    void* data;
};

struct RefCounted_140de1590 {
    void** vtable;
    volatile long refCount;
};

struct Target_140de1590 {
    BSFixedString_140de1590 str;
    RefCounted_140de1590* ptr;
    void* unk10;
};

extern "C" Target_140de1590* FUN_1416ed630(Target_140de1590* self, void* param_rdx, const void* param_r8, RefCounted_140de1590** param_r9)
{
    FUN_141b41d70(&self->str, param_r8);
    RefCounted_140de1590* obj = *param_r9;
    self->ptr = obj;
    RefCounted_140de1590* obj2 = *param_r9;
    if (obj2 != nullptr) {
        _InterlockedIncrement(&obj2->refCount);
    }
    self->unk10 = param_rdx;
    return self;
}
}   // namespace f4m_1416ed630

// @f4 0x1416ed770
namespace f4m_1416ed770 {
void FUN_141b41d70(void* object, void* source);

struct Object_1416ed770 {
    void* unk00;          // 00
    unsigned int value;   // 08
    unsigned char flagA;  // 0c
    unsigned char flagB;  // 0d
};

// src: reasoned; copies the base part (FUN_141b41d70), then clears the value and flags; returns the object. Name unknown.
Object_1416ed770* FUN_1416ed770(Object_1416ed770* object, void* source)
{
    FUN_141b41d70(object, source);
    object->value = 0;
    object->flagA = 0;
    object->flagB = 0;
    return object;
}
}   // namespace f4m_1416ed770

// @f4 0x1416ed7a0
namespace f4m_1416ed7a0 {
// A shared, interned game string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    void* data;
};

namespace AnimationSpeedInformationTypes {
// Two flags: not applied yet, enabled.  src: reasoned (stored as one 16-bit 0x100)
struct AdjustmentFlags {
    AdjustmentFlags() : applied(false), enabled(true) {}

    bool applied;
    bool enabled;
};

// A speed adjustment for one animation state.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct AnimationStateAdjustment {
    AnimationStateAdjustment(const BSFixedString& stateName, int adjustment);

    BSFixedString stateName;
    int adjustment;
    AdjustmentFlags flags;
};

// src: modding community (Buffout 4 PDB)
AnimationStateAdjustment::AnimationStateAdjustment(const BSFixedString& stateName, int adjustment) :
    stateName(stateName), adjustment(adjustment)
{
}
}
}   // namespace f4m_1416ed7a0

// @f4 0x1416ed7e0
namespace f4m_1416ed7e0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1416ed7e0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1416ed7e0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1416ed7e0

// @f4 0x1416ed810
namespace f4m_1416ed810 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1416ed810();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1416ed810()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1416ed810

// @f4 0x1416ed840
namespace f4m_1416ed840 {
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed;  // BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1416ed840();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray::FUN_1416ed840()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1416ed840

// @f4 0x1416ed940
namespace f4m_1416ed940 {
struct NamedScatterEntry;

// One slot of the table: a BSFixedString key, its value and the chain link.
struct NamedScatterEntry {
    const char* key;
    void* value;
    NamedScatterEntry* next;
};

// A scatter table keyed by BSFixedString whose slots live in a fixed inline buffer.
struct NamedScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    char storage[0x308];
    NamedScatterEntry* entries;
};

void FUN_1416ee670(NamedScatterEntry* entry, void** value);
void FUN_141b41e60(NamedScatterEntry* key);  // BSFixedString destructor

// src: reasoned name (destroys every used slot and empties the table)
void FUN_1416ed940(NamedScatterTable* table)
{
    NamedScatterEntry* entry = table->entries;
    if (entry) {
        uint32_t count = table->capacity;
        while (count) {
            --count;
            if (entry->next) {
                FUN_1416ee670(entry, &entry->value);
                entry->next = 0;
                FUN_141b41e60(entry);
            }
            ++entry;
        }
        table->capacity = 0;
        table->free = 0;
        table->entries = 0;
        table->lastFree = 0;
    } else {
        table->capacity = 0;
        table->free = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_1416ed940

// @f4 0x1416eda00
namespace f4m_1416eda00 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x8.  src: reasoned name
struct Holder {
    char unknown000[0x8];
    RefObject* object;

    void FUN_1416eda00();
};

void FUN_141b41e60(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_1416eda00()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_141b41e60(this);
}
}   // namespace f4m_1416eda00

// @f4 0x1416eda40
namespace f4m_1416eda40 {
struct SharedObject {
    virtual void Destroy(unsigned flags);
    volatile long references;
};

struct FixedString {
    const char* text;
};

struct NamedResource {
    FixedString name;
    SharedObject* object;
    void* cachedData;
};

extern "C" void FUN_141b41e60(FixedString*);

void FUN_1416eda40(NamedResource* resource)
{
    resource->cachedData = 0;
    SharedObject* object = resource->object;
    if (object && _InterlockedDecrement(&object->references) == 0)
        object->Destroy(1);
    FUN_141b41e60(&resource->name);
}
}   // namespace f4m_1416eda40

// @f4 0x1416edae0
namespace f4m_1416edae0 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted1416edae0 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer1416edae0 {
    RefCounted1416edae0* object;

    SmartPointer1416edae0* FUN_1416edae0(const SmartPointer1416edae0& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer1416edae0* SmartPointer1416edae0::FUN_1416edae0(const SmartPointer1416edae0& other)
{
    RefCounted1416edae0* newObject = other.object;
    RefCounted1416edae0* oldObject = object;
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
}   // namespace f4m_1416edae0

// @f4 0x1416edb20
namespace f4m_1416edb20 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_1416edb20(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_1416edb20(RefObject* other)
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
}   // namespace f4m_1416edb20

// @f4 0x1416edc40
namespace f4m_1416edc40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_1416edc40(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1416edc40

// @f4 0x1416edca0
namespace f4m_1416edca0 {
struct MemoryManager;
struct FixedString;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);
void FUN_141b41e60(FixedString* string);

struct FixedString
{
    const char* data;
};

struct SharedObject
{
    virtual void* Destroy(uint32_t flags);

    long referenceCount;

    void Release()
    {
        if (_InterlockedDecrement(&referenceCount) == 0)
            Destroy(1);
    }
};

struct NamedObject
{
    FixedString name;
    SharedObject* object;
    void* association;

    NamedObject* FUN_1416edca0(uint32_t destructionFlags);
};

NamedObject* NamedObject::FUN_1416edca0(uint32_t destructionFlags)
{
    association = 0;
    if (object)
        object->Release();
    FUN_141b41e60(&name);
    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1416edca0

// @f4 0x1416edd20
namespace f4m_1416edd20 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

struct ReferencedObject;
struct ReferencedObjectDispatch
{
    void (*Destroy)(ReferencedObject* object, uint32_t deleteFlags);
};

struct ReferencedObject
{
    const ReferencedObjectDispatch* dispatch;
    volatile long referenceCount;
};

struct ObjectReference
{
    ReferencedObject* object;

    void Release()
    {
        ReferencedObject* current = object;
        if (current && !_InterlockedDecrement(&current->referenceCount))
            current->dispatch->Destroy(current, 1);
    }

    ObjectReference* FUN_1416edd20(uint32_t deleteFlags);
};

ObjectReference* ObjectReference::FUN_1416edd20(uint32_t deleteFlags)
{
    Release();
    if (deleteFlags & 1)
        ReleaseMemory(this);
    return this;
}
}   // namespace f4m_1416edd20

// @f4 0x1416edd90
namespace f4m_1416edd90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1416eb590(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1416edd90(void* apArg1, int apArg2)
{
    FUN_1416eb590(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1416edd90

// @f4 0x1416ede00
namespace f4m_1416ede00 {
// The same machine code as BSTArray<BSTPoint2<int,BSTPointDefaultOps<int>>,BSScrapArrayAllocator>::Add(BSTPoint2<int,BSTPointDefaultOps<int>>&) (0x140d4ada0); the declarations below are named after that copy's types.

// BSTPoint2<int,BSTPointDefaultOps<int>>
struct BSTPoint2IntBSTPointDefaultOpsInt {
    BSTPoint2IntBSTPointDefaultOpsInt(const BSTPoint2IntBSTPointDefaultOpsInt& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};
class ScrapHeap;

// BSTArray<BSTPoint2<int,BSTPointDefaultOps<int>>, BSScrapArrayAllocator>
struct BSTPoint2IntBSTPointDefaultOpsIntArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t FUN_1416ede00(const BSTPoint2IntBSTPointDefaultOpsInt& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTPoint2IntBSTPointDefaultOpsIntArrayScrap::FUN_1416ede00(const BSTPoint2IntBSTPointDefaultOpsInt& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTPoint2IntBSTPointDefaultOpsInt));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTPoint2IntBSTPointDefaultOpsInt*>(data)[index]) BSTPoint2IntBSTPointDefaultOpsInt(item);
    }
    return index;
}
}   // namespace f4m_1416ede00

// @f4 0x1416ede70
namespace f4m_1416ede70 {
struct Counted {
    uint64_t field_00;
    uint32_t refCount;
};

struct CountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t FUN_1416ede70(CountedArray* array, Counted** value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        Counted** slot = &static_cast<Counted**>(array->allocator.data)[index];
        if (slot) {
            *slot = *value;
            if (*value) {
                _InterlockedIncrement(reinterpret_cast<long*>(&(*value)->refCount));
            }
        }
    }
    return index;
}
}   // namespace f4m_1416ede70

// @f4 0x1416edee0
namespace f4m_1416edee0 {
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed;  // BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>
class ScrapHeap;

// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>, BSScrapArrayAllocator>
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>) */);
}
}   // namespace f4m_1416edee0

// @f4 0x1416edf20
namespace f4m_1416edf20 {
struct BSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_1416edf20

// @f4 0x1416edf60
namespace f4m_1416edf60 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1416edf60(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1416edf60

// @f4 0x1416edfb0
namespace f4m_1416edfb0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1416edfb0(bool enable);
};

void NiCamera::FUN_1416edfb0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1416edfb0

// @f4 0x1416edfe0
namespace f4m_1416edfe0 {
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed;  // BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>

// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1416edfe0
