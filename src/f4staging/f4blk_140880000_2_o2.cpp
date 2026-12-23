// src/f4staging/f4blk_140880000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x140882000
namespace f4m_140882000 {
// src: reasoned name. A record whose 32-bit field at +0x20 holds its state.
struct StateRecord {
    char unk00[0x20];
    uint32_t state;  // 20
};

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool FUN_140882000(const StateRecord* record) const;
};

bool StateIsOneFilter::FUN_140882000(const StateRecord* record) const
{
    return record->state == 1;
}
}   // namespace f4m_140882000

// @f4 0x140882010
namespace f4m_140882010 {
// src: reasoned name. A record whose 32-bit field at +0x20 holds its state.
struct StateRecord {
    char unk00[0x20];
    uint32_t state;  // 20
};

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool FUN_140882010(const StateRecord* record) const;
};

bool StateIsOneFilter::FUN_140882010(const StateRecord* record) const
{
    return record->state == 1;
}
}   // namespace f4m_140882010

// @f4 0x140882020
namespace f4m_140882020 {
// src: reasoned name. A record whose 32-bit field at +0x20 holds its state.
struct StateRecord {
    char unk00[0x20];
    uint32_t state;  // 20
};

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool FUN_140882020(const StateRecord* record) const;
};

bool StateIsOneFilter::FUN_140882020(const StateRecord* record) const
{
    return record->state == 1;
}
}   // namespace f4m_140882020

// @f4 0x140882030
namespace f4m_140882030 {
// src: reasoned name. A record whose 32-bit field at +0x20 holds its state.
struct StateRecord {
    char unk00[0x20];
    uint32_t state;  // 20
};

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool FUN_140882030(const StateRecord* record) const;
};

bool StateIsOneFilter::FUN_140882030(const StateRecord* record) const
{
    return record->state == 1;
}
}   // namespace f4m_140882030

// @f4 0x140882040
namespace f4m_140882040 {
// FUN_140882040: a filter's test of an object: true when both FUN_1410bf200 and FUN_1410c3b60 accept it (both are
// always asked). The filter's own fields are not used. The filter and the object are private stand-ins in own words.

struct TestedObject;

bool FUN_1410bf200(TestedObject* object);
bool FUN_1410c3b60(TestedObject* object);

struct ObjectFilter
{
    bool FUN_140882040(TestedObject* object);
};

bool ObjectFilter::FUN_140882040(TestedObject* object)
{
    bool accepted = FUN_1410bf200(object);
    if (!FUN_1410c3b60(object))
        accepted = false;
    return accepted;
}
}   // namespace f4m_140882040

// @f4 0x140882080
namespace f4m_140882080 {
// FUN_140882080: a filter's test of an object: true when both FUN_1410bf200 and FUN_1410c3fb0 accept it (both are
// always asked). The filter's own fields are not used. The filter and the object are private stand-ins in own words.

struct TestedObject;

bool FUN_1410bf200(TestedObject* object);
bool FUN_1410c3fb0(TestedObject* object);

struct ObjectFilter
{
    bool FUN_140882080(TestedObject* object);
};

bool ObjectFilter::FUN_140882080(TestedObject* object)
{
    bool accepted = FUN_1410bf200(object);
    if (!FUN_1410c3fb0(object))
        accepted = false;
    return accepted;
}
}   // namespace f4m_140882080

// @f4 0x1408820c0
namespace f4m_1408820c0 {
extern void FUN_1410bf200(void* value);

void FUN_1408820c0(void*, void* value)
{
    FUN_1410bf200(value);
}
}   // namespace f4m_1408820c0

// @f4 0x1408820d0
namespace f4m_1408820d0 {
extern void FUN_1410bf220(void* value);

void FUN_1408820d0(void*, void* value)
{
    FUN_1410bf220(value);
}
}   // namespace f4m_1408820d0

// @f4 0x1408820e0
namespace f4m_1408820e0 {
extern void FUN_1410bf220(void* value);

void FUN_1408820e0(void*, void* value)
{
    FUN_1410bf220(value);
}
}   // namespace f4m_1408820e0

// @f4 0x1408820f0
namespace f4m_1408820f0 {
extern void FUN_1410bf220(void* value);

void FUN_1408820f0(void*, void* value)
{
    FUN_1410bf220(value);
}
}   // namespace f4m_1408820f0

// @f4 0x140882100
namespace f4m_140882100 {
extern void FUN_1410bf220(void* value);

void FUN_140882100(void*, void* value)
{
    FUN_1410bf220(value);
}
}   // namespace f4m_140882100

// @f4 0x140882110
namespace f4m_140882110 {
extern void FUN_1410bf220(void* value);

void FUN_140882110(void*, void* value)
{
    FUN_1410bf220(value);
}
}   // namespace f4m_140882110

// @f4 0x140882120
namespace f4m_140882120 {
extern void FUN_1410bf220(void* value);

void FUN_140882120(void*, void* value)
{
    FUN_1410bf220(value);
}
}   // namespace f4m_140882120

// @f4 0x140882130
namespace f4m_140882130 {
extern void FUN_1410bf220(void* value);

void FUN_140882130(void*, void* value)
{
    FUN_1410bf220(value);
}
}   // namespace f4m_140882130

// @f4 0x140882140
namespace f4m_140882140 {
extern void FUN_1410bf220(void* value);

void FUN_140882140(void*, void* value)
{
    FUN_1410bf220(value);
}
}   // namespace f4m_140882140

// @f4 0x140882150
namespace f4m_140882150 {
extern void FUN_1410bf220(void* value);

void FUN_140882150(void*, void* value)
{
    FUN_1410bf220(value);
}
}   // namespace f4m_140882150

// @f4 0x140882160
namespace f4m_140882160 {
extern void FUN_1410bf220(void* value);

void FUN_140882160(void*, void* value)
{
    FUN_1410bf220(value);
}
}   // namespace f4m_140882160

// @f4 0x140882170
namespace f4m_140882170 {
extern void FUN_1410bf210(void* value);

void FUN_140882170(void*, void* value)
{
    FUN_1410bf210(value);
}
}   // namespace f4m_140882170

// @f4 0x140882180
namespace f4m_140882180 {
extern void FUN_1410bf220(void* value);

void FUN_140882180(void*, void* value)
{
    FUN_1410bf220(value);
}
}   // namespace f4m_140882180

// @f4 0x140882190
namespace f4m_140882190 {
extern void FUN_1410bf200(void* value);

void FUN_140882190(void*, void* value)
{
    FUN_1410bf200(value);
}
}   // namespace f4m_140882190

// @f4 0x1408821a0
namespace f4m_1408821a0 {
extern void FUN_1410bf220(void* value);

void FUN_1408821a0(void*, void* value)
{
    FUN_1410bf220(value);
}
}   // namespace f4m_1408821a0

// @f4 0x1408821b0
namespace f4m_1408821b0 {
extern void FUN_1410bf220(void* value);

void FUN_1408821b0(void*, void* value)
{
    FUN_1410bf220(value);
}
}   // namespace f4m_1408821b0

// @f4 0x1408821c0
namespace f4m_1408821c0 {
extern void FUN_1410bf220(void* value);

void FUN_1408821c0(void*, void* value)
{
    FUN_1410bf220(value);
}
}   // namespace f4m_1408821c0

// @f4 0x1408821d0
namespace f4m_1408821d0 {
extern void FUN_1410bf220(void* value);

void FUN_1408821d0(void*, void* value)
{
    FUN_1410bf220(value);
}
}   // namespace f4m_1408821d0

// @f4 0x1408821e0
namespace f4m_1408821e0 {
extern void FUN_1410bf220(void* value);

void FUN_1408821e0(void*, void* value)
{
    FUN_1410bf220(value);
}
}   // namespace f4m_1408821e0

// @f4 0x1408821f0
namespace f4m_1408821f0 {
// Always true (a trivial override).
bool FUN_1408821f0()
{
    return true;
}
}   // namespace f4m_1408821f0

// @f4 0x140882200
namespace f4m_140882200 {
struct SourceStruct
{
    uint8_t unk00[24];
};

extern "C" uint64_t* FUN_140882200(SourceStruct* self, uint64_t* dest)
{
    SourceStruct* pSelf = self;
    uint32_t* pUnk18 = (uint32_t*)((uint8_t*)pSelf + 0x18);

    if (*pUnk18 == 0)
    {
        *dest = 0;
    }
    else
    {
        uint64_t* pUnk08 = (uint64_t*)((uint8_t*)pSelf + 0x8);
        uint64_t val = *pUnk08;
        *dest = val;
    }
    return dest;
}
}   // namespace f4m_140882200

// @f4 0x140882220
namespace f4m_140882220 {
// src: reasoned name (a small string container: the high flag bit selects the inline buffer)

// A string body that keeps short contents inside the object and long ones on the heap.
struct BSSmallString {
    unsigned int flags;
    unsigned int unk04;
    union {
        const char* heapData;
        char inlineData[0x30];
    };
    unsigned int length;
};

// Hands out a pointer to the characters, or null when the string is empty.
const char** FUN_140882220(BSSmallString* self, const char** out)
{
    if (self->length == 0) {
        *out = nullptr;
        return out;
    }

    if ((self->flags & 0x80000000u) != 0) {
        *out = self->inlineData;
    } else {
        *out = self->heapData;
    }
    return out;
}
}   // namespace f4m_140882220

// @f4 0x140882250
namespace f4m_140882250 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* value;
    uint8_t unknown010[0x138];
    uint32_t unknown148;
};

uint64_t* FUN_140882250(Object* object, uint64_t* result)
{
    if (object->unknown148 == 0)
    {
        *result = 0;
        return result;
    }
    if ((object->flags & 0x80000000u) != 0)
        *result = (uint64_t)&object->value;
    else
        *result = (uint64_t)object->value;
    return result;
}
}   // namespace f4m_140882250

// @f4 0x140882280
namespace f4m_140882280 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140882280 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* FUN_140882280(Owner_140882280* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140882280

// @f4 0x1408822a0
namespace f4m_1408822a0 {
// src: reasoned name. One 0x20-byte item of the array.
struct ArrayItem20 {
    char unk[0x20];
};

// src: reasoned name. An array of 0x20-byte items: the block at +8, the count at +0x18.
struct ItemArray20 {
    char unk00[8];
    ArrayItem20* items;  // 08
    char unk10[8];
    uint32_t count;      // 18
};

// src: reasoned name. A position in the array.
struct ItemArray20Iterator {
    ArrayItem20* item;  // 00
};

// src: reasoned name (one instance of an end() template). The position past the last item (null when empty).
ItemArray20Iterator* FUN_1408822a0(ItemArray20* array, ItemArray20Iterator* result)
{
    uint32_t count = array->count;
    if (!count) {
        result->item = 0;
        return result;
    }
    result->item = array->items + count;
    return result;
}
}   // namespace f4m_1408822a0

// @f4 0x1408822d0
namespace f4m_1408822d0 {
struct FUN_1403725e0_Array {
    uint32_t flags;
    uint32_t pad04;
    void* data;
    uint32_t pad10;
    uint32_t pad14;
    uint32_t pad18;
    uint32_t pad1c;
    uint32_t pad20;
    uint32_t pad24;
    uint32_t pad28;
    uint32_t pad2c;
    uint32_t pad30;
    uint32_t pad34;
    uint32_t size;
};

extern "C" void** FUN_1408822d0(FUN_1403725e0_Array* self, void** out)
{
    uint32_t size = self->size;
    if (size == 0) {
        *out = nullptr;
        return out;
    }
    uint8_t* base;
    if ((self->flags & 0x80000000U) != 0) {
        base = reinterpret_cast<uint8_t*>(&self->data);
    } else {
        base = reinterpret_cast<uint8_t*>(self->data);
    }
    *out = base + static_cast<uint64_t>(size) * 24;
    return out;
}
}   // namespace f4m_1408822d0

// @f4 0x140882310
namespace f4m_140882310 {
extern "C" void* FUN_140882310(void* self, void** out)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x148);
    if (count == 0) {
        *out = nullptr;
        return out;
    }
    uint8_t* data;
    if ((*reinterpret_cast<uint32_t*>(self) & 0x80000000U) != 0) {
        data = reinterpret_cast<uint8_t*>(self) + 8;
    } else {
        data = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(self) + 8);
    }
    uint64_t offset = static_cast<uint64_t>(count) * 0xA0;
    *out = data + offset;
    return out;
}
}   // namespace f4m_140882310

// @f4 0x140882350
namespace f4m_140882350 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140882350(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140882350

// @f4 0x140882380
namespace f4m_140882380 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140882380(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140882380

// @f4 0x1408823a0
namespace f4m_1408823a0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1408823a0(void **item);
};

bool HolderStub::FUN_1408823a0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1408823a0

// @f4 0x1408823e0
namespace f4m_1408823e0 {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& FUN_1408823e0(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::FUN_1408823e0(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_1408823e0

// @f4 0x1408823f0
namespace f4m_1408823f0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1408823f0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408823f0

// @f4 0x140882440
namespace f4m_140882440 {
// A reference-counted engine object: the heap block, the count and the state
// bits packed above them.  src: reasoned name
struct RefObject {
    void* data;               // 0x00
    int32_t count;            // 0x08
    volatile uint32_t flags;  // 0x0c
};

extern unsigned char* DAT_1458cd0a0;
extern "C" void FUN_14000e040(void* manager, RefObject* object);

// Returns the object to the manager when its state is ready.
// src: reasoned name (state transition and manager hand-off)
bool CombatObject_ReturnToManager(void* unused, RefObject** objectPtr)
{
    RefObject* object = *objectPtr;
    unsigned char* manager = DAT_1458cd0a0;
    uint32_t state = object->flags & 0x70000000;
    if ((state + 0xf0000000) & 0xefffffff)
        return true;
    FUN_14000e040(manager + 0x100, object);
    (void)object->flags;
    return true;
}
}   // namespace f4m_140882440

// @f4 0x1408824a0
namespace f4m_1408824a0 {
// CombatBehaviorContextMovementRequest::SetRequest: a new request of no higher priority than an active one is
// marked as superseded; otherwise the current request is finished and replaced.
// src: symbol map (?SetRequest@CombatBehaviorContextMovementRequest@@QEAAXPEAVCombatMovementRequest@@@Z)

class CombatMovementRequest
{
public:
    virtual void v00();
    virtual void DeleteThis();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void Finish();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

    // The state lives in the top three bits of the flags, the priority in the two below.
    int32_t GetState() const { return (flags >> 29) & 7; }
    void SetState(int32_t state)
    {
        flags &= 0x1fffffff;
        flags |= state << 29;
    }
    int32_t GetPriority() const { return flags & 0x18000000; }
    bool IsDone() const { return GetState() == 2 || GetState() == 3; }

    long refCount;
    uint32_t unk0c;
    int32_t flags;
};

class CombatBehaviorContextMovementRequest
{
public:
    void SetRequest(CombatMovementRequest* apRequest);

    CombatMovementRequest* spRequest;
};

void CombatBehaviorContextMovementRequest::SetRequest(CombatMovementRequest* apRequest)
{
    if (apRequest && spRequest && spRequest->GetState() == 1 && spRequest->GetPriority() >= apRequest->GetPriority())
    {
        apRequest->SetState(3);
        return;
    }
    if (spRequest)
    {
        spRequest->SetState(spRequest->IsDone() ? spRequest->GetState() : 3);
        spRequest->Finish();
    }
    CombatMovementRequest* old = spRequest;
    if (old != apRequest)
    {
        if (apRequest)
            apRequest->IncRefCount();
        spRequest = apRequest;
        if (old)
            old->DecRefCount();
    }
}
}   // namespace f4m_1408824a0

// @f4 0x140882570
namespace f4m_140882570 {
struct Actor;
struct SaveBuffer;
struct CombatState
{
    Actor* owner;

    void FUN_140882570(SaveBuffer* buffer);
};

void FUN_140886af0(CombatState* state, SaveBuffer* buffer);
void FUN_14108bd10(SaveBuffer* buffer, Actor* actor);

void CombatState::FUN_140882570(SaveBuffer* buffer)
{
    FUN_140886af0(this, buffer);
    return FUN_14108bd10(buffer, owner);
}
}   // namespace f4m_140882570

// @f4 0x1408825a0
namespace f4m_1408825a0 {
// A reference-counted object whose second virtual slot releases it.  src: reasoned name
struct RefCounted {
    virtual void slot0();
    virtual void Release();   // +0x08
    int32_t refCount;         // +0x08
};

// The owner holding one reference-counted slot.  src: reasoned name
struct Owner {
    RefCounted* object;       // +0x00
};

extern "C" void FUN_140886780(Owner* self);
extern "C" void* FUN_14108b310(void* arg);

// Rebinds the owner's reference-counted object.  src: reasoned name
void FUN_1408825a0(Owner* self, void* arg)
{
    FUN_140886780(self);

    RefCounted* object = (RefCounted*)FUN_14108b310(arg);
    RefCounted* previous = self->object;
    if (previous != object) {
        if (object != NULL)
            _InterlockedIncrement((long*)&object->refCount);

        self->object = object;

        if (previous != NULL) {
            long count = _InterlockedDecrement((long*)&previous->refCount);
            if (count == 0)
                previous->Release();
        }
    }
}
}   // namespace f4m_1408825a0

// @f4 0x140882600
namespace f4m_140882600 {
// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// The stack of behavior objects of one behavior thread.  src: PC_PDB_2019 CombatBehaviorStack
class CombatBehaviorStack {
public:
    unsigned char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

class CombatBehaviorTreeNode;

// A BSTTuple<const CombatBehaviorTreeNode*, unsigned int>: a node and the stack position of its object.
// src: PC_PDB_2019 BSTTuple
struct Unknown140882600FrameTuple {
    const CombatBehaviorTreeNode* first;
    uint32_t second;
};

// A BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>.  src: PC_PDB_2019 BSTSmallArray
class Unknown140882600FrameArray {
public:
    Unknown140882600FrameTuple* Data() { return (allocator.capacityAndFlag & 0x80000000) ? local : heap; }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        Unknown140882600FrameTuple* heap;
        Unknown140882600FrameTuple local[16];
    };
    BSTArrayBase base;
};

// A thread running a combat behavior tree.  src: PC_PDB_2019 CombatBehaviorThread
class CombatBehaviorThread {
public:
    // The thread and stack frame of a behavior object.  src: PC_PDB_2019 CombatBehaviorThread::ObjectPtr
    class ObjectPtr {
    public:
        template <class T>
        T* Get() const
        {
            return reinterpret_cast<T*>(pThread->Stack.pBuffer + pThread->StackFrameArray.Data()[uiStackIndex].second);
        }

        CombatBehaviorThread* pThread;
        uint32_t uiStackIndex;
    };

    void Resume();  // src: PC_PDB_2019 0x1410c7de0

    ObjectPtr GetContextPtr() const { return ContextPtr; }

    CombatBehaviorStack Stack;
    Unknown140882600FrameArray StackFrameArray;
    uint32_t uiStackPosition;
    ObjectPtr ContextPtr;
};

// The behavior thread of the current OS thread.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// Combat behavior flags.  src: PC_PDB_2019 (CombatFlagsT<int>)
struct Unknown140882600Flags {
    bool IsSet(int flag) const { return ((static_cast<uint32_t>(value) >> flag) & 1) != 0; }
    void Clear(int flag) { value &= ~(1 << flag); }

    int value;
};

class CombatMovementRequest;

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// Sent when a movement request is made.  src: PC_PDB_2019 (CombatMovementRequestEvent)
class CombatMovementRequestEvent {
public:
    NiPointer<CombatMovementRequest> spRequest;
};

// The behavior context that keeps the current movement request.  src: PC_PDB_2019 (CombatBehaviorContextMovementRequest)
class CombatBehaviorContextMovementRequest {
public:
    void SetRequest(CombatMovementRequest* apRequest);
};

// Waits for a movement request and hands it to the movement request context.
// src: PC_PDB_2019 (CombatBehaviorWaitForMovementRequest)
class CombatBehaviorWaitForMovementRequest {
public:
    void ProcessEvent(const CombatMovementRequestEvent& arEvent);

    uint32_t unk00;
    Unknown140882600Flags Flags;
};

// If the behavior is waiting, stops waiting and resumes the behavior thread; then hands the request to the context.
// src: PC_PDB_2019 0x140882600
void CombatBehaviorWaitForMovementRequest::ProcessEvent(const CombatMovementRequestEvent& arEvent)
{
    if (Flags.IsSet(2)) {
        Flags.Clear(2);
        DAT_146a8c8f0->Resume();
    }
    DAT_146a8c8f0->GetContextPtr().Get<CombatBehaviorContextMovementRequest>()->SetRequest(arEvent.spRequest);
}
}   // namespace f4m_140882600

// @f4 0x1408826a0
namespace f4m_1408826a0 {
// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    // Takes a reference on the new object before the old one is let go.
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arPointer)
    {
        if (m_pObject != arPointer.m_pObject) {
            T* pOld = m_pObject;
            T* pNew = arPointer.m_pObject;
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatMovementRequest: a counted object; its status in the top three bits of the flags at 10)
class CombatMovementRequest : public NiRefObject
{
public:
    // src: reasoned names (the request's state)
    enum STATUS
    {
        STATUS_COMPLETE = 2,
        STATUS_FAILED = 3,
        STATUS_STARTED = 4
    };

    virtual void Unk02() = 0;
    virtual void Unk03();
    virtual void Unk04();
    virtual void Start();   // 28  src: reasoned name (starts the request)

    // src: reasoned name (the status bits)
    STATUS GetStatus() const { return static_cast<STATUS>((iFlags >> 29) & 7); }
    // src: reasoned name (the request has finished, either way)
    bool IsFinished() const { return GetStatus() == STATUS_COMPLETE || GetStatus() == STATUS_FAILED; }

    int iFlags;   // 10
};

// One context on the behavior thread's stack: its offset in the stack's buffer at 0x8 (16 bytes).
struct CombatBehaviorStackEntry
{
    void* pBehavior;
    unsigned int uiOffset;
    unsigned int uiPad0C;
};

// The behavior thread's context stack: a buffer, and a small array of entries (local while bit 31 of the size is set).
struct CombatBehaviorStack
{
    char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiPad0C;
    unsigned int uiEntryAllocSize;
    unsigned int uiPad14;
    union
    {
        CombatBehaviorStackEntry* pEntries;
        CombatBehaviorStackEntry kLocalEntries[1];
    };

    template <class T>
    T* GetContext(unsigned int auiIndex) const
    {
        const CombatBehaviorStackEntry* pArray = (uiEntryAllocSize & 0x80000000) ? kLocalEntries : pEntries;
        return reinterpret_cast<T*>(pBuffer + pArray[auiIndex].uiOffset);
    }
};

// src: PC_PDB_2019 (CombatBehaviorThread: the context stack at 0x128, the current index at 0x130)
class CombatBehaviorThread
{
public:
    template <class T>
    T* GetCurrentContext() const { return pStack->GetContext<T>(uiStackIndex); }
    void SetFailed(bool abFailed);
    void Ascend();

    char cThreadData[0x128];
    CombatBehaviorStack* pStack;            // 0x128
    unsigned int uiStackIndex;              // 0x130
};

// src: reasoned name (the combat behavior thread running on this thread)
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// src: PC_PDB_2019 (CombatBehaviorMovementRequest)
class CombatBehaviorMovementRequest
{
public:
    void Enter();

    NiPointer<CombatMovementRequest> spRequest;   // 00
};

// src: PC_PDB_2019 0x1408826a0
void CombatBehaviorMovementRequest::Enter()
{
    spRequest = *DAT_146a8c8f0->GetCurrentContext<NiPointer<CombatMovementRequest> >();
    if (spRequest && !spRequest->IsFinished()) {
        if (spRequest->GetStatus() != CombatMovementRequest::STATUS_STARTED)
            spRequest->Start();
    } else {
        const bool bFailed = spRequest && spRequest->GetStatus() == CombatMovementRequest::STATUS_FAILED;
        CombatBehaviorThread* pThread = DAT_146a8c8f0;
        pThread->SetFailed(bFailed);
        pThread->Ascend();
    }
}
}   // namespace f4m_1408826a0

// @f4 0x140882790
namespace f4m_140882790 {
// src: PC_PDB_2019 0x140882790

class CombatBehaviorThread;
class CombatMovementRequest;

class CombatMovementRequest : public NiRefObject
{
public:
    enum STATE
    {
        STATE_NONE = 0,
        STATE_RUNNING = 1,
        STATE_SUCCEEDED = 2,
        STATE_FAILED = 3,
        STATE_ABORTED = 4
    };

    virtual void GetObjectType() = 0;   // slot 2 (+0x10)
    virtual void SaveGame();            // slot 3 (+0x18)
    virtual void LoadGame();            // slot 4 (+0x20)
    virtual void Start();               // slot 5 (+0x28)
    virtual void Update();              // slot 6 (+0x30)
    virtual void Stop();                // slot 7 (+0x38)

    int32_t iFlags;                     // +0x10: priority in bits 27..28, state in bits 29..31

    int32_t GetState() const { return (iFlags >> 29) & 7; }
    bool IsFinished() const { return static_cast<uint32_t>(GetState() - STATE_SUCCEEDED) <= 1; }
};

struct CombatBehaviorStackEntry882790
{
    void* pNode;                        // +0x00
    uint32_t uiContextOffset;           // +0x08
    uint32_t unk0C;                     // +0x0C
};

struct CombatBehaviorNodeAlloc882790
{
    uint32_t uiCapacity : 31;           // +0x00
    uint32_t bLocal : 1;                // +0x00 (bit 31)
    uint32_t unk04;                     // +0x04
    union                               // +0x08
    {
        CombatBehaviorStackEntry882790 aLocal[16];
        CombatBehaviorStackEntry882790* pHeap;
    };

    CombatBehaviorStackEntry882790* QBuffer()
    {
        if (bLocal)
            return aLocal;
        return pHeap;
    }
};

struct CombatBehaviorContextRef882790
{
    CombatBehaviorThread* pThread;      // +0x00
    uint32_t uiIndex;                   // +0x08
};

class CombatBehaviorThread
{
public:
    void* pBuffer;                          // +0x00
    uint32_t uiCapacity;                    // +0x08
    uint32_t uiTop;                         // +0x0C
    CombatBehaviorNodeAlloc882790 nodes;    // +0x10
    uint32_t uiDepth;                       // +0x118
    uint32_t unk11C;                        // +0x11C
    uint32_t uiSavedIndex;                  // +0x120
    uint32_t unk124;                        // +0x124
    CombatBehaviorContextRef882790 context; // +0x128

    void Ascend();
    void Restart();
    void SetFailed(bool bFailed);
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorContextMovementRequest
{
public:
    CombatMovementRequest* spRequest;   // +0x00
};

template <class T>
class CombatBehaviorContextAction
{
public:
    T* GetContext() const
    {
        CombatBehaviorContextRef882790 ref = DAT_146a8c8f0->context;
        uint32_t uiOffset = ref.pThread->nodes.QBuffer()[ref.uiIndex].uiContextOffset;
        return reinterpret_cast<T*>(static_cast<char*>(ref.pThread->pBuffer) + uiOffset);
    }
};

class CombatBehaviorMovementRequest : public CombatBehaviorContextAction<CombatBehaviorContextMovementRequest>
{
public:
    CombatMovementRequest* spRequest;   // +0x00
    void Update();
};

// src: PC_PDB_2019 0x140882790
void CombatBehaviorMovementRequest::Update()
{
    if (!spRequest->IsFinished())
        spRequest->Update();

    CombatMovementRequest* pRequest = spRequest;
    if (!pRequest->IsFinished())
        return;

    if (GetContext()->spRequest && GetContext()->spRequest != pRequest)
    {
        DAT_146a8c8f0->Restart();
    }
    else
    {
        CombatBehaviorThread* pThread = DAT_146a8c8f0;
        // Q14: reading via spRequest keeps the state reload after the context check
        pThread->SetFailed(spRequest->GetState() == CombatMovementRequest::STATE_FAILED);
        pThread->Ascend();
    }
}
}   // namespace f4m_140882790

// @f4 0x140882880
namespace f4m_140882880 {
// addr: 0x140882880
// src: reasoned from PC_PDB_2019 0x140882880 (CombatBehaviorMovementRequest::Exit)

class CombatMovementRequest140882880 {
public:
    void* pad00[2];
    int iFlags;
};

class CombatBehaviorContextMovementRequest140882880;
class CombatBehaviorMovementRequest140882880;

// CombatBehaviorContextChild<CombatBehaviorContextMovementRequest, CombatBehaviorAction>::GetContext
CombatBehaviorContextMovementRequest140882880* FUN_140886270(const CombatBehaviorMovementRequest140882880* apThis);
// CombatBehaviorContextMovementRequest::ClearRequest
bool FUN_140885850(CombatBehaviorContextMovementRequest140882880* apThis);

struct CombatBehaviorStackEntry140882880 {
    void* pData;
    unsigned int uiOffset;
};

struct CombatBehaviorStack140882880 {
    char* pBase;
    void* pad08;
    unsigned int uiFlags;
    unsigned int pad14;
    union {
        CombatBehaviorStackEntry140882880* pEntries;
        CombatBehaviorStackEntry140882880 kEntries[1];
    };
    CombatBehaviorStackEntry140882880* GetEntries() { return (uiFlags & 0x80000000) ? kEntries : pEntries; }
};

struct CombatBehaviorStackRef140882880 {
    CombatBehaviorStack140882880* pStack;
    unsigned int uiIndex;
};

struct CombatBehaviorThread140882880 {
    char pad000[0x128];
    CombatBehaviorStackRef140882880 kCurrent;
};

extern __declspec(thread) CombatBehaviorThread140882880* DAT_146a8c8f0;

class CombatBehaviorMovementRequest140882880 {
public:
    CombatMovementRequest140882880* spRequest;
    void FUN_140882880();
};

void CombatBehaviorMovementRequest140882880::FUN_140882880()
{
    CombatMovementRequest140882880* pRequest = spRequest;
    if (pRequest && ((pRequest->iFlags >> 29) & 7) != 1) {
        CombatBehaviorThread140882880* pThread = DAT_146a8c8f0;
        CombatBehaviorStackRef140882880 kRef = pThread->kCurrent;
        if (*(CombatMovementRequest140882880**)(kRef.pStack->pBase + kRef.pStack->GetEntries()[kRef.uiIndex].uiOffset) == pRequest) {
            FUN_140885850(FUN_140886270(this));
        }
    }
}
}   // namespace f4m_140882880

// @f4 0x140882930
namespace f4m_140882930 {
// The combat behavior thread that runs the current actor's behavior tree.  src: PC_PDB_2019 (CombatBehaviorThread)
class CombatBehaviorThread {
public:
    void Abort();
};

// The behavior thread of the current OS thread.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatSharedObject)
class CombatSharedObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatMovementRequest)
class CombatMovementRequest : public CombatSharedObject {
};

// src: PC_PDB_2019 (CombatObjectSharedSaveLoadManager)
class CombatObjectSharedSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// The behavior context action base of a movement request.  src: PC_PDB_2019 (CombatBehaviorContextAction<CombatBehaviorContextMovementRequest>)
class Unknown140882930ContextAction {
};

// A behavior that keeps a combat movement request.  src: PC_PDB_2019 CombatBehaviorMovementRequest
class CombatBehaviorMovementRequest : public Unknown140882930ContextAction {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatMovementRequest> spRequest;
};

// Reads the movement request from a save game; without one the behavior thread stops.  src: PC_PDB_2019 0x140882930
void CombatBehaviorMovementRequest::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    spRequest = static_cast<CombatMovementRequest*>(CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    if (!spRequest) {
        DAT_146a8c8f0->Abort();
    }
}
}   // namespace f4m_140882930

// @f4 0x1408829a0
namespace f4m_1408829a0 {
class SharedArgument;
class InnerPart;

// src: reasoned name. An object whose base part and inner part at +0x10 both receive the same argument.
class TwoPartObject {
public:
    void FUN_14108be60(SharedArgument* argument);  // hands the argument to the base part
    void FUN_1408829a0(SharedArgument* argument);

    char unk00[0x10];
    char inner[1];  // 10
};

void FUN_1408ab100(void* inner, SharedArgument* argument);  // hands the argument to the inner part

// Gives the argument to the base part, then to the inner part at +0x10.
void TwoPartObject::FUN_1408829a0(SharedArgument* argument)
{
    FUN_14108be60(argument);
    FUN_1408ab100(inner, argument);
}
}   // namespace f4m_1408829a0

// @f4 0x1408829e0
namespace f4m_1408829e0 {
// FUN_1408829e0: hands the argument to the object itself, then to its member at +0x10.
// src: reasoned (name unknown)

struct Arg_1408829e0;

struct Member_1408829e0 {
    uint64_t unk00;  // 00

    void FUN_1408ab020(Arg_1408829e0* a_arg);
};

struct Object_1408829e0 {
    uint64_t         unk00;   // 00
    uint64_t         unk08;   // 08
    Member_1408829e0 member;  // 10

    void FUN_14108b4d0(Arg_1408829e0* a_arg);
    void FUN_1408829e0(Arg_1408829e0* a_arg);
};

void Object_1408829e0::FUN_1408829e0(Arg_1408829e0* a_arg)
{
    FUN_14108b4d0(a_arg);
    member.FUN_1408ab020(a_arg);
}
}   // namespace f4m_1408829e0

// @f4 0x140882a60
namespace f4m_140882a60 {
extern uint8_t DAT_142c4cc38[];
extern uint8_t DAT_142d0c708[];
extern uint32_t DAT_145c08e70;

uint64_t *
FUN_140882a60(uint64_t *argument1,uint32_t *argument2,uint32_t *argument3,float argument4,
             int argument5)

{
  *argument1 = (uint64_t)DAT_142c4cc38;
  *(uint32_t *)(argument1 + 1) = 0;
  _InterlockedIncrement((long *)(&DAT_145c08e70));
  *(int *)(argument1 + 2) = argument5 << 0x1b;
  *argument1 = (uint64_t)DAT_142d0c708;
  argument1[3] = 0;
  *(uint32_t *)(argument1 + 4) = *argument2;
  *(uint32_t *)((int64_t)argument1 + 0x24) = *argument3;
  *(float *)(argument1 + 5) = argument4;
  return argument1;
}
}   // namespace f4m_140882a60

// @f4 0x140882ab0
namespace f4m_140882ab0 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

extern unsigned char DAT_142c4cc38[];
extern volatile long DAT_145c08e70;
extern unsigned char DAT_142d0c708[];

uint64_t FUN_140882ab0(uint64_t arg1, uint64_t arg2, uint64_t arg3, float arg4, uint64_t arg5, uint64_t arg6)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4cc38);
    _InterlockedIncrement(&DAT_145c08e70);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (static_cast<uint32_t>(arg6) << 0x1b);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d0c708);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = arg5;
    if (arg5 == 0) {
        const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg2);
        *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value7;
        const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg3);
        *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value9;
        *reinterpret_cast<float*>(arg1 + 0x28) = arg4;
        return arg1;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg5)->value);
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value8;
    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(arg3);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value10;
    *reinterpret_cast<float*>(arg1 + 0x28) = arg4;
    return arg1;
}
}   // namespace f4m_140882ab0

// @f4 0x140882d70
namespace f4m_140882d70 {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class CountedObject_140882d70 {
public:
    virtual ~CountedObject_140882d70();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. An object holding a counted reference at +0x18.
struct HolderAt18_140882d70 {
    char unk00[0x18];
    CountedObject_140882d70* object;  // 18
};

// src: reasoned name (a reset, written out). Forgets the reference at +0x18 and releases it.
void FUN_140882d70(HolderAt18_140882d70* holder)
{
    CountedObject_140882d70* held = holder->object;
    if (held) {
        holder->object = 0;
        if (_InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }
}
}   // namespace f4m_140882d70

// @f4 0x140882da0
namespace f4m_140882da0 {
class BGSSaveGameBuffer;
class Actor;
class CombatPath;

struct BSPointerHandleBits {
    uint32_t bits;
};

struct NiPointerActor {
    Actor* ptr;
};

struct NiPointerActorWide {
    Actor* ptr;
    uint8_t padding[8];
};

struct NiRefObject {
    virtual void Destroy() = 0;     // vtable slot 0
    virtual void DeleteThis() = 0;  // vtable slot 1
    uint32_t refCount;              // 0x08
};

class BGSSaveGameBuffer {
public:
    void* vftable;             // 0x00
    void* Buffer;              // 0x08
    uint32_t iBufferSize;      // 0x10
    uint32_t iBufferPosition;  // 0x14
};

class CombatMovementRequestFollowActor {
public:
    void* vftable;       // 0x00
    uint8_t padding0[8]; // 0x08
    int Flags;           // 0x10
    uint8_t padding1[4]; // 0x14
    CombatPath* spPath;  // 0x18
    uint32_t hActor;     // 0x20
    uint32_t hTarget;    // 0x24
    float fDistance;     // 0x28

    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;  // src: PC_PDB_2019 0x140882da0
};

void FUN_14108be60(void* self, BGSSaveGameBuffer* buffer);
void FUN_1408ab100(const void* flags, BGSSaveGameBuffer* buffer);
void FUN_14108bbf0(BGSSaveGameBuffer* buffer, void* object);
void FUN_140023740(const BSPointerHandleBits* handle, NiPointerActor* out);
void FUN_140023740(const BSPointerHandleBits* handle, NiPointerActorWide* out);
void FUN_140d09aa0(BGSSaveGameBuffer* buffer, const Actor* form, unsigned int flags);
void FUN_140d0a110(BGSSaveGameBuffer* buffer, unsigned int size);

void CombatMovementRequestFollowActor::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    union {
        Actor* actorPtr;
        uint32_t position;
    } scratch;

    FUN_14108be60((void*)this, apSaveGameBuffer);
    FUN_1408ab100(&Flags, apSaveGameBuffer);
    FUN_14108bbf0(apSaveGameBuffer, spPath);

    BSPointerHandleBits handleActor;
    handleActor.bits = hActor;
    NiPointerActor actorOut;
    actorOut.ptr = nullptr;

    uint32_t reserved;
    if (&reserved == nullptr) {
        return;
    }

    FUN_140023740(&handleActor, &actorOut);
    scratch.actorPtr = actorOut.ptr;
    FUN_140d09aa0(apSaveGameBuffer, scratch.actorPtr, 0);
    if (scratch.actorPtr) {
        NiRefObject* refObject = (NiRefObject*)((char*)scratch.actorPtr + 0x20);
        if ((_InterlockedDecrement((long*)&refObject->refCount) & 0x3ff) == 0) {
            refObject->DeleteThis();
        }
    }

    BSPointerHandleBits handleTarget;
    handleTarget.bits = hTarget;
    NiPointerActorWide targetOut;
    targetOut.ptr = nullptr;
    FUN_140023740(&handleTarget, &targetOut);
    scratch.actorPtr = targetOut.ptr;
    FUN_140d09aa0(apSaveGameBuffer, scratch.actorPtr, 0);
    if (scratch.actorPtr) {
        NiRefObject* refObject = (NiRefObject*)((char*)scratch.actorPtr + 0x20);
        if ((_InterlockedDecrement((long*)&refObject->refCount) & 0x3ff) == 0) {
            refObject->DeleteThis();
        }
    }

    float distance = fDistance;
    scratch.position = apSaveGameBuffer->iBufferPosition + 4;
    if (scratch.position > apSaveGameBuffer->iBufferSize) {
        FUN_140d0a110(apSaveGameBuffer, scratch.position);
    }
    *(float*)((char*)apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = distance;
    apSaveGameBuffer->iBufferPosition = scratch.position;
}
}   // namespace f4m_140882da0

// @f4 0x140882ec0
namespace f4m_140882ec0 {
// An untyped handle to a reference.  src: PC_PDB_2019 BSUntypedPointerHandle
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

// A typed handle to a reference.  src: PC_PDB_2019 BSPointerHandle
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

class Actor;

// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);

    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle);
};

class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public NiRefObject {
public:
    virtual void LoadGame(LoadBuffer* apLoadGameBuffer);

    static Object* Load(LoadBuffer* apLoadGameBuffer);

    // CombatObjectT::LoadGame, called directly.  src: PC_PDB_2019 0x14108b4d0
    void FUN_14108b4d0(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// src: PC_PDB_2019 (CombatObjectSharedSaveLoadManager)
class CombatObjectSharedSaveLoadManager;

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatSharedObject)
class CombatSharedObject : public CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
};

// A set of combat flags.  src: PC_PDB_2019 CombatFlagsT
template <class T>
class CombatFlagsT {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    T Flags;
};

// A request to move in combat.  src: PC_PDB_2019 CombatMovementRequest
class CombatMovementRequest : public CombatSharedObject {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        FUN_14108b4d0(apLoadGameBuffer);
        Flags.LoadGame(apLoadGameBuffer);
    }

    CombatFlagsT<int> Flags;
};

// A request to follow an actor.  src: PC_PDB_2019 CombatMovementRequestFollowActor
class CombatMovementRequestFollowActor : public CombatMovementRequest {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    NiPointer<CombatPath> spPath;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    float fDistance;
};

// Reads the request, its path, the two actors and the distance from a save game.  src: PC_PDB_2019 0x140882ec0
void CombatMovementRequestFollowActor::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatMovementRequest::LoadGame(apLoadGameBuffer);
    spPath = static_cast<CombatPath*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    apLoadGameBuffer->LoadFormID(hActor);
    apLoadGameBuffer->LoadFormID(hTarget);
    apLoadGameBuffer->LoadDataEndian(&fDistance, sizeof(fDistance), sizeof(fDistance));
}
}   // namespace f4m_140882ec0

// @f4 0x140882f50
namespace f4m_140882f50 {
extern uint32_t DAT_145a5c874;
extern const char DAT_142d0c748[];
extern uint32_t DAT_145a5c870;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_140882f50()
{
    if ((DAT_145a5c874 & 1) == 0) {
        DAT_145a5c874 |= 1;
        DAT_145a5c870 = FUN_14108a550(DAT_142d0c748);
    }
    return DAT_145a5c870;
}
}   // namespace f4m_140882f50

// @f4 0x140882fd0
namespace f4m_140882fd0 {
struct Node_140882fd0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_140882fd0* a_node, Node_140882fd0* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_140882fd0
{
    Node_140882fd0* node;
};

uint32_t FUN_140882fd0(NodeRef_140882fd0* a_this, Node_140882fd0* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_140882fd0
