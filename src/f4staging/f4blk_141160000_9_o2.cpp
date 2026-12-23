// src/f4staging/f4blk_141160000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include <float.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"

// @f4 0x141169060
namespace f4m_141169060 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_141169060(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_141169060

// @f4 0x1411690c0
namespace f4m_1411690c0 {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// A 16-byte entry: an object pointer and a float weight.
struct WeightedEntry_1411690c0 {
    void* m_object;
    float m_weight;

    WeightedEntry_1411690c0(void* a_object, float a_weight) :
        m_object(a_object),
        m_weight(a_weight)
    {}
};

// A scrap array of such entries.
struct WeightedEntryArray_1411690c0 : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t FUN_1411690c0(void* a_object, float a_weight);
};

// Appends an entry built from a_object and a_weight (the array grows through the scrap allocator's functor) and
// returns its index; nothing is built when the array could not grow (index -1).
uint32_t WeightedEntryArray_1411690c0::FUN_1411690c0(void* a_object, float a_weight)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(WeightedEntry_1411690c0));
    if (index != 0xFFFFFFFF)
        new (&static_cast<WeightedEntry_1411690c0*>(data)[index]) WeightedEntry_1411690c0(a_object, a_weight);
    return index;
}
}   // namespace f4m_1411690c0

// @f4 0x1411691d0
namespace f4m_1411691d0 {
void* FUN_1410f6ed0(void*);
void FUN_141169200(void*, void*, uint32_t);

void FUN_1411691d0(void* object)
{
    FUN_141169200(FUN_1410f6ed0(object), object, 112);
}
}   // namespace f4m_1411691d0

// @f4 0x141169200
namespace f4m_141169200 {
struct Object;
struct Arg1;
struct Elem2_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
	char pad14[0x4];
	unsigned int u18;
};

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

struct Elem2_0
{
	Arg1* p0;
};



void FUN_141169200(Object* apThis, Arg1* apArg1, unsigned int auiArg2)
{
	unsigned int v0 = apThis->u18 + (unsigned int)auiArg2;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	apArg1->u10 = (v0 + 3) & 0xfffffffc;
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, apThis->k0.capacity, 8);
	Elem2_0* v3;
	v3 = (Elem2_0*)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v1 = (Elem2_0*)((Elem2_0*)apThis->k0.data);
	Elem2_0* v2 = (Elem2_0*)&v1[(unsigned __int64)((unsigned int)r0)];
	if (v2)
	{
	v2->p0 = apArg1;
	}
	v3 = (Elem2_0*)v1;
	}
	apThis->u18 = apThis->u18 + ((((v0 + 3) & 0xfffffffc) - v0) + 8);
}
}   // namespace f4m_141169200

// @f4 0x141169290
namespace f4m_141169290 {
uint64_t FUN_14086c050(uint64_t, uint32_t);
uint64_t FUN_14116a3c0(uint64_t);

uint64_t FUN_141169290(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    FUN_14086c050(arg1, (value1 + 0x18));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 0x18);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    FUN_14116a3c0((static_cast<uint64_t>(value3) + value7) + 0x1);
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x8) = 0;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x10) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x14) = 0xff7fffffu;
    return arg2;
}
}   // namespace f4m_141169290

// @f4 0x141169370
namespace f4m_141169370 {
struct Info {
    uint8_t pad0[0x18];
    uint32_t size;
};

struct Entry {
    uint64_t a;
    uint32_t offset;
    uint32_t pad;
};

struct Table {
    uint8_t* base;
    uint64_t pad8;
    uint32_t flags;
    uint32_t pad14;
    Entry* ptr;
};

struct ThreadData {
    uint8_t pad0[0x128];
    Table* table;
    volatile uint64_t index;
};

extern int _tls_index;
extern __declspec(thread) ThreadData* DAT_146a8c8f0;

struct Ret {
    void* buf;
    uint32_t offset;
};

struct Callback {
    void** (*fn)(void*);
};

struct Buffer {
    uint8_t* data;
    uint32_t pad8;
    uint32_t used;

    Ret FUN_141169370(Callback* cb, uint32_t* arg);
};

Info* FUN_1410f6ed0(Buffer* b) throw();
void FUN_14086c050(Buffer* b, uint32_t size) throw();
void FUN_1411649e0(void* p, void* val, uint32_t type) throw();

static inline uint32_t Align4(uint32_t v)
{
    return (v + 3) & 0xfffffffc;
}

Ret Buffer::FUN_141169370(Callback* cb, uint32_t* arg)
{
    Info* info = FUN_1410f6ed0(this);
    uint32_t newUsed = Align4(Align4(info->size) + 0x70) + this->used;
    FUN_14086c050(this, newUsed);
    uint32_t oldUsed = this->used;
    this->used = newUsed;
    Ret r;
    r.buf = this;
    r.offset = oldUsed;
    uint8_t* ptr = this->data + oldUsed;
    if (ptr) {
        ThreadData* td = DAT_146a8c8f0;
        Table* table = td->table;
        uint64_t idx64 = td->index;
        uint32_t idx = (uint32_t)idx64;
        Entry* entries = (table->flags & 0x80000000) ? (Entry*)&table->ptr : table->ptr;
        void* item = table->base + entries[idx].offset;
        void** res = cb->fn(item);
        FUN_1411649e0(ptr, *res, *arg);
    }
    return r;
}
}   // namespace f4m_141169370

// @f4 0x141169440
namespace f4m_141169440 {
uint64_t FUN_14086c050(uint64_t, uint32_t);
uint64_t FUN_14116a3c0(uint64_t);

uint64_t FUN_141169440(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    FUN_14086c050(arg1, (value1 + 0x18));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 0x18);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    FUN_14116a3c0((static_cast<uint64_t>(value3) + value7) + 0x1);
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x8) = 0;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x10) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x14) = 0xff7fffffu;
    return arg2;
}
}   // namespace f4m_141169440

// @f4 0x1411694b0
namespace f4m_1411694b0 {
// A growable buffer with its used size at +0x0c.  src: reasoned name
struct Buffer {
    char unknown000[0xc];
    uint32_t size;
};

// Where a reserved field lives.  src: reasoned name
struct Cursor {
    Buffer* buffer;
    uint32_t offset;
};

void FUN_14086c050(Buffer* buffer, uint32_t size);

// Reserves four bytes at the end and returns where they are.
Cursor* FUN_1411694b0(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    FUN_14086c050(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_1411694b0

// @f4 0x141169560
namespace f4m_141169560 {
struct ReferencedObject {
    virtual ~ReferencedObject();
    virtual void deleteThis();
    long references;

    void release() {
        if (_InterlockedDecrement(&references) == 0)
            deleteThis();
    }
};

struct ObjectRef {
    ReferencedObject* object;
    ObjectRef(const ObjectRef& other);
    ~ObjectRef() {
        if (object)
            object->release();
    }
};

struct Point3 {
    float x, y, z;
    Point3(const Point3& other) : x(other.x), y(other.y), z(other.z) {}
};
extern Point3 DAT_145c08da0;

struct SampleRecord {
    ReferencedObject* object;
    Point3 start, end;
    void* context;
    float startTime, endTime;
    SampleRecord(ReferencedObject* source)
        : object(source), start(DAT_145c08da0), end(DAT_145c08da0), context(0),
          startTime(-FLT_MAX), endTime(-FLT_MAX) {}
};

struct SampleArray {
    SampleRecord* records;
};

void FUN_141169560(SampleArray* array, unsigned first, unsigned count, ObjectRef source) {
    SampleRecord* record = array->records + first;
    for (unsigned i = 0; i < count; ++i, ++record)
        new (record) SampleRecord(source.object);
}
}   // namespace f4m_141169560

// @f4 0x141169820
namespace f4m_141169820 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern char DAT_142d71858[];
void FUN_1410cb900(void*);
void FUN_141b0f450(void*, void*);
void* FUN_141b0efd0(void*, size_t, int, bool);

void* FUN_141169820(void* apArg1, void* apArg2, int apArg3)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* rbx = FUN_141b0efd0(DAT_1438cc980, 0x38, 0, false);
    if (rbx)
    {
        FUN_1410cb900(rbx);
        *(void**)rbx = (void*)DAT_142d71858;
        *(void**)((char*)rbx + 0x28) = *(void**)apArg1;
        *(int*)((char*)rbx + 0x30) = *(int*)apArg2;
        return rbx;
    }
    return rbx;
}
}   // namespace f4m_141169820

// @f4 0x1411698b0
namespace f4m_1411698b0 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorAttack;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorAttack>::Create();
}   // namespace f4m_1411698b0

// @f4 0x141169920
namespace f4m_141169920 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorRetargetAttack;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorRetargetAttack>::Create();
}   // namespace f4m_141169920

// @f4 0x141169990
namespace f4m_141169990 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorSpecialAttack;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorSpecialAttack>::Create();
}   // namespace f4m_141169990

// @f4 0x141169a00
namespace f4m_141169a00 {
struct Object
{
    uint8_t* data;
    uint8_t unknown008[0x4];
    uint32_t count;
};

void FUN_14116b440(uint8_t* data, uint8_t flag);

void FUN_141169a00(Object* object)
{
    FUN_14116b440(object->data + (object->count - 0x18), 0);
    object->count += -0x18;
}
}   // namespace f4m_141169a00

// @f4 0x141169a30
namespace f4m_141169a30 {
extern "C" void* FUN_1410f6ed0(void* self);
extern "C" void FUN_141164d70(void* ptr);

extern "C" void FUN_141169a30(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* info = FUN_1410f6ed0(self);
    uint32_t size = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(info) + 0x18);
    uint32_t aligned = (size + 3) & 0xFFFFFFFC;
    uint32_t total = aligned + 0x70;
    uint32_t offset = *reinterpret_cast<uint32_t*>(p + 0xC) - total;
    FUN_141164d70(reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(p)) + offset);
    *reinterpret_cast<uint32_t*>(p + 0xC) -= (total + 3) & 0xFFFFFFFC;
}
}   // namespace f4m_141169a30

// @f4 0x141169a70
namespace f4m_141169a70 {
// Byte-addressed stack of 0x18-byte records.
struct RecordStack
{
    char* data;
    uint32_t capacity;
    uint32_t used;

    void FUN_141169a70();
};

void FUN_14116b550(void* record, int flags);

// Destroys the top record and pops it off the stack.
void RecordStack::FUN_141169a70()
{
    FUN_14116b550(data + (used - 0x18), 0);
    used -= 0x18;
}
}   // namespace f4m_141169a70

// @f4 0x141169ab0
namespace f4m_141169ab0 {
struct Entry
{
    uint8_t unknown000[0x28];
};

struct Object
{
    uint8_t unknown000[0x8];
    Entry* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t FUN_141169ab0(Object* object, void* source, uint32_t start, bool (*predicate)(Entry*, void*))
{
    uint32_t count = object->count;
    uint32_t result = -1;
    if (start < count)
    {
        for (uint32_t index = start; index < count && result == -1; ++index)
        {
            Entry* entries = object->entries;
            if (predicate(&entries[index], source))
                result = index;
        }
    }
    return result;
}
}   // namespace f4m_141169ab0

// @f4 0x141169b20
namespace f4m_141169b20 {
struct Item
{
    uint64_t value;
    uint8_t unknown008[0x28];
};

struct Object
{
    Item* items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

int FUN_141169b20(Object* object, uint64_t* key, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->items[startIndex].value == *key)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace f4m_141169b20

// @f4 0x141169b70
namespace f4m_141169b70 {
// src: PDB 1.10.155 (NiRefObject base: vtable pointer, refcount; Event at 0x10)
struct BGSAttackData {
    void* __vftable;
    uint32_t m_uiRefCount;
    BSFixedString Event;
};

// src: PDB 1.10.155
struct AITimer {
    float fStartTime;
    float fTargetTime;
};

// src: PDB 1.10.155
struct CombatAttackData {
    BGSAttackData* pAttackData;
    NiPoint3 AttackVector;
    NiPoint3 AttackTranslation;
    float fAttackDistance;
    float fAttackTime;
    AITimer RecoveryTimer;
};

// src: PDB 1.10.155
struct CombatAttackDataArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<CombatAttackData, lambda, BSTArrayHeapAllocator, BSFixedString>: returns the index of
// the first attack whose event name matches the given string, starting at aiStartIndex.
// src: PDB 1.10.155
uint32_t FUN_141169b70(const CombatAttackDataArray* arArray, const BSFixedString* arValue,
                       uint32_t aiStartIndex, const void*)
{
    uint32_t iSize = arArray->size;
    uint32_t result = -1;
    unsigned int i = aiStartIndex;

    while (i < iSize) {
        if (result != -1)
            break;

        const CombatAttackData* pItem =
            (const CombatAttackData*)((const char*)arArray->data + sizeof(CombatAttackData) * i);
        if (pItem->pAttackData->Event.pData == arValue->pData)
            result = i;

        ++i;
    }
    return result;
}
}   // namespace f4m_141169b70

// @f4 0x141169bc0
namespace f4m_141169bc0 {
struct BSStringPoolEntry_141169bc0;

class BSFixedString
{
public:
    bool operator==(const BSFixedString& arRHS) const { return pData == arRHS.pData; }

    BSStringPoolEntry_141169bc0* pData;
};

class BGSAttackData
{
public:
    char pad00[0x10];
    BSFixedString strEventName;     // 0x10
};

class CombatAttackData
{
public:
    BGSAttackData* pAttackData;     // 0x00
    char pad08[0x28];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t aIndex) const { return static_cast<T*>(this->data)[aIndex]; }
};

// The lambda passed in by CombatBehaviorMelee: matches an attack by its event name.
struct AttackEventMatch_141169bc0
{
    bool operator()(const CombatAttackData& arData, const BSFixedString& arValue) const
    {
        return arData.pAttackData->strEventName == arValue;
    }
};

// src: PC_PDB_2019 0x141169bc0 (Find<CombatAttackData,<lambda>,BSTArrayHeapAllocator,BSFixedString>)
uint32_t FUN_141169bc0(const BSTArray<CombatAttackData, BSTArrayHeapAllocator>& arArray, const BSFixedString& arValue,
    uint32_t aiStartIndex, const AttackEventMatch_141169bc0& arFunctor)
{
    uint32_t uiIndex = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.GetSize() && uiIndex == (uint32_t)-1; ++i)
    {
        if (arFunctor(arArray[i], arValue))
            uiIndex = i;
    }
    return uiIndex;
}
}   // namespace f4m_141169bc0

// @f4 0x141169c10
namespace f4m_141169c10 {
// Each element is tested against two values carried by the caller's context.
int FUN_141169cb0(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_141169c10(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_141169cb0(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141169c10

// @f4 0x141169cb0
namespace f4m_141169cb0 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t FUN_141169cb0(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_141169cb0(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_141169cb0

// @f4 0x141169d80
namespace f4m_141169d80 {
int FUN_141168a70(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void FUN_141169d80(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = FUN_141168a70(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_141169d80

// @f4 0x141169e30
namespace f4m_141169e30 {
// A reference-counted object whose second virtual slot runs when the count
// lands on a multiple of 0x400.  Layout: vtable at +0, count at +8.
// src: reasoned from the interlocked decrement and the virtual call
struct CountedLock {
    virtual void firstSlot() {}
    virtual void onCountReached() {}
    long count;                 // +8
};

// The object returned by the lookup carries the lock at offset 0x20.
struct FoundObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    CountedLock lock;           // +0x20
};

// One 0xd0-byte record in the owner's array.
struct Record {
    uint32_t key;               // +0
    uint32_t unk04;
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
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
};

struct OwnerArray {
    void* unk00;                // +0
    Record* data;               // +8
    uint32_t unk10;             // +0x10
    uint32_t unk14;             // +0x14
    uint32_t size;              // +0x18
};

// Scratch result of one lookup: the raw out-pointer and the typed object.
struct LookupResult {
    void* ptr;
    FoundObject* found;
};

extern "C" void FUN_140023740(uint32_t* key, void** out);
extern "C" uint32_t FUN_141168bf0(void* context, FoundObject* found);

uint32_t FUN_141169e30(OwnerArray* owner, void* context, void* skip)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < owner->size; ++i)
    {
        if (result != 1)
            break;

        uint32_t key = owner->data[i].key;
        LookupResult r;
        r.ptr = nullptr;
        FUN_140023740(&key, &r.ptr);
        FoundObject* found = (FoundObject*)r.ptr;
        r.found = found;
        if (found)
        {
            if ((void*)found != skip)
                result = FUN_141168bf0(context, found);

            CountedLock* lock = &found->lock;
            if ((_InterlockedDecrement(&lock->count) & 0x3ff) == 0)
                lock->onCountReached();
        }
    }
    return result;
}
}   // namespace f4m_141169e30

// @f4 0x141169fa0
namespace f4m_141169fa0 {
struct UnkStruct_140879730 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_140879730* FUN_1410f6ed0();

extern "C" uint32_t FUN_141169fa0()
{
    UnkStruct_140879730* ptr = FUN_1410f6ed0();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x70;
    return val;
}
}   // namespace f4m_141169fa0

// @f4 0x141169fc0
namespace f4m_141169fc0 {
struct UnkStruct_140879730 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_140879730* FUN_1410f6ed0();

extern "C" uint32_t FUN_141169fc0()
{
    UnkStruct_140879730* ptr = FUN_1410f6ed0();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x70;
    return val;
}
}   // namespace f4m_141169fc0
