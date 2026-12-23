// src/f4staging/f4blk_140de0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include <xmmintrin.h>
#include "TESObjectREFR.h"

// @f4 0x140de1030
namespace f4m_140de1030 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE1030 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE1030();
};

// Starts unlocked with empty lists.
LockedLists140DE1030::LockedLists140DE1030() : flag(false)
{
}
}   // namespace f4m_140de1030

// @f4 0x140de10a0
namespace f4m_140de10a0 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE10A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE10A0();
};

// Starts unlocked with empty lists.
LockedLists140DE10A0::LockedLists140DE10A0() : flag(false)
{
}
}   // namespace f4m_140de10a0

// @f4 0x140de1110
namespace f4m_140de1110 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE1110 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE1110();
};

// Starts unlocked with empty lists.
LockedLists140DE1110::LockedLists140DE1110() : flag(false)
{
}
}   // namespace f4m_140de1110

// @f4 0x140de1180
namespace f4m_140de1180 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE1180 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE1180();
};

// Starts unlocked with empty lists.
LockedLists140DE1180::LockedLists140DE1180() : flag(false)
{
}
}   // namespace f4m_140de1180

// @f4 0x140de11f0
namespace f4m_140de11f0 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE11F0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE11F0();
};

// Starts unlocked with empty lists.
LockedLists140DE11F0::LockedLists140DE11F0() : flag(false)
{
}
}   // namespace f4m_140de11f0

// @f4 0x140de1260
namespace f4m_140de1260 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE1260 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE1260();
};

// Starts unlocked with empty lists.
LockedLists140DE1260::LockedLists140DE1260() : flag(false)
{
}
}   // namespace f4m_140de1260

// @f4 0x140de1340
namespace f4m_140de1340 {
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

void* FUN_140de1340(void* apArg1)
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
}   // namespace f4m_140de1340

// @f4 0x140de1380
namespace f4m_140de1380 {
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

void* FUN_140de1380(void* apArg1)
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
}   // namespace f4m_140de1380

// @f4 0x140de13c0
namespace f4m_140de13c0 {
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

void* FUN_140de13c0(void* apArg1)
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
}   // namespace f4m_140de13c0

// @f4 0x140de1400
namespace f4m_140de1400 {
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

void* FUN_140de1400(void* apArg1)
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
}   // namespace f4m_140de1400

// @f4 0x140de1450
namespace f4m_140de1450 {
struct InitializedOwner140de1450 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner140de1450* FUN_140de1450(InitializedOwner140de1450* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_140de1450

// @f4 0x140de1480
namespace f4m_140de1480 {
struct __declspec(align(8)) ReadWriteLock
{
    uint32_t state;
};

ReadWriteLock* FUN_141b10d00(ReadWriteLock* lock);

struct LockedArray
{
    void* entries;
    void* allocator;
    uint32_t count;
    ReadWriteLock lock;

    LockedArray* FUN_140de1480();
};

LockedArray* LockedArray::FUN_140de1480()
{
    entries = 0;
    allocator = 0;
    count = 0;
    FUN_141b10d00(&lock);
    return this;
}
}   // namespace f4m_140de1480

// @f4 0x140de14b0
namespace f4m_140de14b0 {
void FUN_141b10d00(BSTArrayBase* self);

struct Object_140de14b0
{
    void* first;            // 0x00
    void* second;           // 0x08
    uint32_t third;         // 0x10
    uint32_t pad14;
    BSTArrayBase base;      // 0x18
};

Object_140de14b0* FUN_140de14b0(Object_140de14b0* self)
{
    self->first = 0;
    self->second = 0;
    self->third = 0;
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140de14b0

// @f4 0x140de1530
namespace f4m_140de1530 {
uint64_t FUN_141b41d70();
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint64_t FUN_140de1530(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    FUN_141b41d70();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg3);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg3);
    if (value4 == 0) {
        return arg1;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value4)->value);
    return arg1;
}
}   // namespace f4m_140de1530

// @f4 0x140de1590
namespace f4m_140de1590 {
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

extern "C" Target_140de1590* FUN_140de1590(Target_140de1590* self, void* param_rdx, const void* param_r8, RefCounted_140de1590** param_r9)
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
}   // namespace f4m_140de1590

// @f4 0x140de1670
namespace f4m_140de1670 {
void FUN_141b10d00(void*);

void* FUN_140de1670(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    FUN_141b10d00((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_140de1670

// @f4 0x140de1790
namespace f4m_140de1790 {
extern char DAT_143792c74;

void* FUN_140de1790(void* rcx)
{
    *(uint64_t*)((uint8_t*)rcx + 0x0c) = 0;
    *(uint32_t*)((uint8_t*)rcx + 0x14) = 0;
    *(void**)((uint8_t*)rcx + 0x18) = (void*)&DAT_143792c74;
    *(uint64_t*)((uint8_t*)rcx + 0x1a0) = 0;
    return rcx;
}
}   // namespace f4m_140de1790

// @f4 0x140de17b0
namespace f4m_140de17b0 {
// Reasoned: an optional 32-bit value; assignment resets it, then stores and engages.
struct FUN_140de17b0_Optional
{
    FUN_140de17b0_Optional* FUN_140de17b0(const uint32_t& v);

    uint32_t value;   // 0x00
    bool     engaged; // 0x04
};

FUN_140de17b0_Optional* FUN_140de17b0_Optional::FUN_140de17b0(const uint32_t& v)
{
    engaged = false;
    new (&value) uint32_t(v);
    engaged = true;
    return this;
}
}   // namespace f4m_140de17b0

// @f4 0x140de17c0
namespace f4m_140de17c0 {
struct Object_140de17c0
{
    Object_140de17c0* FUN_140de17c0();

    uint8_t unk00[0x4];
    uint8_t value; // 0x04
};

// Constructor: sets the field at 0x4 to 0.
Object_140de17c0* Object_140de17c0::FUN_140de17c0()
{
    value = 0;
    return this;
}
}   // namespace f4m_140de17c0

// @f4 0x140de17d0
namespace f4m_140de17d0 {
extern "C" void* DAT_142d41058;
extern "C" void FUN_141b41d70(void* self, void* src);

struct CombatQueuedEventT_140de17d0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" CombatQueuedEventT_140de17d0* FUN_140de17d0(CombatQueuedEventT_140de17d0* self, void* src)
{
    self->vtable = &DAT_142d41058;
    self->unk08 = *reinterpret_cast<uint64_t*>(src);
    FUN_141b41d70(&self->unk10, reinterpret_cast<uint8_t*>(src) + 8);
    FUN_141b41d70(&self->unk18, reinterpret_cast<uint8_t*>(src) + 0x10);
    return self;
}
}   // namespace f4m_140de17d0

// @f4 0x140de1a80
namespace f4m_140de1a80 {
struct Object;

struct Object
{
    bool pad0[8];
    void* __restrict m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* __restrict m28; // +0x28
    void* m30; // +0x30
    int m38; // +0x38
    int8_t pad3c[0x4];
    int m40; // +0x40
    uint32_t m44; // +0x44
    uint32_t m48; // +0x48
};

void FUN_141b13830(void*) throw();
void* FUN_140de1a80(Object* apArg1)
{
    FUN_141b13830(apArg1);
    apArg1->m8 = 0;
    (&apArg1->m18)[0] = 0;
    (&apArg1->m10)[0] = &apArg1->m8;
    (&apArg1->m20)[0] = 0;
    (&apArg1->m28)[0] = 0;
    (&apArg1->m30)[0] = 0;
    apArg1->m38 = 0;
    (&apArg1->m40)[0] = 0;
    (&apArg1->m44)[0] = 0x3f800000u;
    (&apArg1->m48)[0] = 3212836864;
    return apArg1;
}
}   // namespace f4m_140de1a80

// @f4 0x140de1b00
namespace f4m_140de1b00 {
extern "C" float DAT_145c08da0;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;

// A three-component float vector.  src: reasoned name
struct Vec3 {
    float x;
    float y;
    float z;
};

// An initialisation record holding four padded vectors and a disabled flag.
// src: reasoned name
struct InitRecord {
    Vec3 first;              // +0x00
    char pad0c[4];           // +0x0c
    Vec3 second;             // +0x10
    char pad1c[4];           // +0x1c
    volatile int32_t disabled;  // +0x20
    char pad24[12];          // +0x24
    Vec3 third;              // +0x30
    Vec3 fourth;             // +0x3c
};

// src: reasoned name
InitRecord* FUN_140de1b00(InitRecord* self)
{
    self->first.x = DAT_145c08da0;
    self->first.y = DAT_145c08da4;
    self->first.z = DAT_145c08da8;
    self->second.x = DAT_145c08da0;
    self->second.y = DAT_145c08da4;
    self->second.z = DAT_145c08da8;
    self->disabled = 0;
    self->third.x = DAT_145c08da0;
    self->third.y = DAT_145c08da4;
    self->third.z = DAT_145c08da8;
    self->fourth.x = DAT_145c08da0;
    self->fourth.y = DAT_145c08da4;
    self->fourth.z = DAT_145c08da8;
    return self;
}
}   // namespace f4m_140de1b00

// @f4 0x140de1bb0
namespace f4m_140de1bb0 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140de1bb0(char* p0, uint8_t p1, uint8_t p2, uint8_t p3)
{
    *reinterpret_cast<uint8_t*>(p0) = p1;
    *reinterpret_cast<uint8_t*>((p0 + 0x1)) = p2;
    *reinterpret_cast<uint8_t*>((p0 + 0x2)) = p3;
    return p0;
}
}   // namespace f4m_140de1bb0

// @f4 0x140de1bc0
namespace f4m_140de1bc0 {
struct Obj {
    void* m_vt;
    void* m_arg;
};

extern "C" char DAT_142d40a10;
Obj* FUN_140de1bc0(Obj* self, void* v) { self->m_arg = v; self->m_vt = &DAT_142d40a10; return self; }
}   // namespace f4m_140de1bc0

// @f4 0x140de1be0
namespace f4m_140de1be0 {
extern char DAT_142d40a20[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140de1be0(char* p0, char* p1, char* p2)
{
    *reinterpret_cast<char**>((p0 + 0x8)) = p1;
    *reinterpret_cast<char**>((p0 + 0x10)) = p2;
    *reinterpret_cast<char**>(p0) = DAT_142d40a20;
    *reinterpret_cast<uint8_t*>((p0 + 0x18)) = 0x0;
    return p0;
}
}   // namespace f4m_140de1be0

// @f4 0x140de1c00
namespace f4m_140de1c00 {
struct PointerAtStart {
  void *pointer;
};

void *FUN_140de1c00(PointerAtStart *object, void *value) {
  object->pointer = value;
  return object;
}
}   // namespace f4m_140de1c00

// @f4 0x140de1c10
namespace f4m_140de1c10 {
class Actor;
class TESBoundObject;
class ScrapHeap;

extern "C" const unsigned char DAT_142d40170[];  // vtable of ActorUtils::ArmorRatingVisitor  // src: PDB 1.10.155

// src: PDB 1.10.155
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

namespace ActorUtils {

// src: PDB 1.10.155
class ArmorRatingVisitorBase {
public:
    void* __vftable;
    const Actor* rActor;
    float fRating;
    float fArmorPerks;
    bool bCheckEquipped;
};

// src: PDB 1.10.155
class ArmorRatingVisitor : public ArmorRatingVisitorBase {
public:
    BSScrapArray<TESBoundObject*> FoundArmorA;
};

}  // namespace ActorUtils

extern "C" {
void FUN_140ca70c0(ActorUtils::ArmorRatingVisitorBase* self, const Actor* arActor, bool abCheckEquipped);  // ArmorRatingVisitorBase ctor
void FUN_141b10d00(BSTArrayBase* self);  // BSTArrayBase ctor
void FUN_141b10d50(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor* functor, uint32_t itemCount, uint32_t itemSize);  // InitialReserve
}

// src: PDB 1.10.155 ActorUtils::ArmorRatingVisitor::ArmorRatingVisitor
ActorUtils::ArmorRatingVisitor* FUN_140de1c10(ActorUtils::ArmorRatingVisitor* self, const Actor* arActor, bool abCheckEquipped)
{
    FUN_140ca70c0(self, arActor, abCheckEquipped);
    auto* foundArmor = &self->FoundArmorA;
    self->__vftable = (void*)DAT_142d40170;
    foundArmor->heap = nullptr;
    foundArmor->data = nullptr;
    foundArmor->capacity = 0;
    FUN_141b10d00(static_cast<BSTArrayBase*>(foundArmor));
    foundArmor->size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> arFunctor(foundArmor);
    FUN_141b10d50(static_cast<BSTArrayBase*>(foundArmor), &arFunctor, 0x2C, 8);
    return self;
}
}   // namespace f4m_140de1c10

// @f4 0x140de1ca0
namespace f4m_140de1ca0 {
void FUN_141b41d70(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140de1ca0(char* p0, void* p1, char* p2)
{
    uint32_t v1 = *reinterpret_cast<uint32_t*>(p2);
    *reinterpret_cast<uint32_t*>(((p0 + 0x8) - 0x8)) = v1;
    FUN_141b41d70((p0 + 0x8));
    return p0;
}
}   // namespace f4m_140de1ca0

// @f4 0x140de1d30
namespace f4m_140de1d30 {
extern "C" void FUN_141b41d70(void* self, void* ptr);

struct Cls_140de1d30 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" Cls_140de1d30* FUN_140de1d30(Cls_140de1d30* self, void* a, void* b, void* c)
{
    self->unk00 = a;
    FUN_141b41d70(&self->unk08, b);
    FUN_141b41d70(&self->unk10, c);
    return self;
}
}   // namespace f4m_140de1d30

// @f4 0x140de1d70
namespace f4m_140de1d70 {
// A counted pointer to a shared object; it is declared and defined in the unit.
struct RefPtr;

// The shape of the counted pointer's assignment routine.
typedef void RefAssignFn(RefPtr* self, const RefPtr* rhs);
extern RefAssignFn FUN_141b41d70;

// A record with two counted pointers.
struct RefPair {
    int64_t unk00;
    void* unk08;
    void* unk10;
};

// Copy assignment: the leading word is copied and both counted pointers are
// assigned one after the other.
RefPair* FUN_140de1d70(RefPair* self, const RefPair* rhs)
{
    self->unk00 = rhs->unk00;
    FUN_141b41d70((RefPtr*)&self->unk08, (const RefPtr*)&rhs->unk08);
    FUN_141b41d70((RefPtr*)&self->unk10, (const RefPtr*)&rhs->unk10);
    return self;
}
}   // namespace f4m_140de1d70

// @f4 0x140de1db0
namespace f4m_140de1db0 {
class Counted
{
public:
    virtual void unknown000();
    virtual void unknown008();

    long refCount;
};

struct InnerObject
{
    uint8_t unknown000[0x20];
    Counted counted;
};

struct Value
{
    uint32_t first;
    uint32_t second;
    uint32_t third;
    InnerObject* inner;
};

struct RefPtr
{
    InnerObject* object;
};

Value& FUN_140de1db0(Value* object, const Value* source, RefPtr* reference)
{
    object->first = source->first;
    object->second = source->second;
    object->third = source->third;
    object->inner = reference->object;
    InnerObject* added = reference->object;
    if (added != NULL)
        _InterlockedIncrement(&added->counted.refCount);
    object->inner = added;
    InnerObject* released = reference->object;
    if (released != NULL)
    {
        Counted* counted = &released->counted;
        long newCount = _InterlockedExchangeAdd(&counted->refCount, -1) - 1;
        if ((newCount & 0x3ff) == 0)
            counted->unknown008();
    }
    return *object;
}
}   // namespace f4m_140de1db0

// @f4 0x140de1eb0
namespace f4m_140de1eb0 {
// addr: 0x140de1eb0
// src: public symbol name, PC_PDB_2019 0x140de1eb0
// DISMEMBERMENT_CREATION_DATA::DISMEMBERMENT_CREATION_DATA: identity transform,
// empty object instance and the default dismemberment settings.

struct BGSObjectInstance_140de1eb0
{
    void* pObject;
    void* pInstanceData;
};

// BGSObjectInstance::BGSObjectInstance
void* FUN_1402f7b50(BGSObjectInstance_140de1eb0* instance, void* form, void* data);

struct BGSObjectInstanceInit_140de1eb0 : public BGSObjectInstance_140de1eb0
{
    BGSObjectInstanceInit_140de1eb0(void* form, void* data) throw() { FUN_1402f7b50(this, form, data); }
};

// Identity rotation rows and zero translation.
extern __m128 DAT_145c08db0;
extern __m128 DAT_145c08dc0;
extern __m128 DAT_145c08dd0;
extern __m128 DAT_145c08de0;

struct NiTransform_140de1eb0
{
    NiTransform_140de1eb0()
    {
        _mm_store_ps((float*)&m_Rotate[0], _mm_load_ps((const float*)&DAT_145c08db0));
        _mm_store_ps((float*)&m_Rotate[1], _mm_load_ps((const float*)&DAT_145c08dc0));
        _mm_store_ps((float*)&m_Rotate[2], _mm_load_ps((const float*)&DAT_145c08dd0));
        m_Translate.m128_f32[3] = 1.0f;
        _mm_store_ps((float*)&m_Translate, _mm_load_ps((const float*)&DAT_145c08de0));
    }

    __m128 m_Rotate[3];
    __m128 m_Translate;
};

struct DISMEMBERMENT_CREATION_DATA_140de1eb0
{
    DISMEMBERMENT_CREATION_DATA_140de1eb0();

    NiTransform_140de1eb0 kTransform;   // +0x00
    unsigned int uiUnk40;               // +0x40
    void* pUnk48;                       // +0x48
    void* pUnk50;                       // +0x50
    void* pUnk58;                       // +0x58
    void* pUnk60;                       // +0x60
    BGSObjectInstanceInit_140de1eb0 kInstance;        // +0x68
    void* pUnk78;                       // +0x78
    unsigned int uiUnk80;               // +0x80
    float fUnk84;                       // +0x84
    float fUnk88;                       // +0x88
    int iUnk8C;                         // +0x8c
    int iUnk90;                         // +0x90
    unsigned int uiUnk94;               // +0x94
    bool bUnk98;                        // +0x98
    bool bUnk99;                        // +0x99
    bool bUnk9A;                        // +0x9a
    bool bUnk9B;                        // +0x9b
    unsigned int uiUnk9C;               // +0x9c
};

DISMEMBERMENT_CREATION_DATA_140de1eb0::DISMEMBERMENT_CREATION_DATA_140de1eb0()
    : uiUnk40(0), pUnk48(0), pUnk50(0), pUnk58(0), pUnk60(0), kInstance(0, 0), pUnk78(0), uiUnk80(0),
      fUnk84(3.0f), fUnk88(16.0f), iUnk8C(-1), iUnk90(-1), uiUnk94(0), bUnk98(false), bUnk99(true),
      bUnk9A(true), bUnk9B(false), uiUnk9C(0)
{
}
}   // namespace f4m_140de1eb0

// @f4 0x140de1f80
namespace f4m_140de1f80 {
namespace BSContainer { enum ForEachResult { Continue,Stop }; }
class MovementMessageWarpToLocation;
class MovementMessageActivateDoor;
class MovementMessageBlocked;
class MovementMessagePlayIdle;
class MovementMessageActorCollision;
class MovementMessageNewPath;
class MovementMessagePathComplete;
class MovementMessagePathFailed;
class MovementMessageFreezeDirection;
class MovementMessageSetStaticPath;
class MovementMessageJump;
class MovementMessageApproachingDoor;
class MovementMessageWarpToMultiple;
class CombatPathMovementMessage;
class MovementMessageUpdateRequestImmediate;
class MagicTarget { public: virtual ~MagicTarget(); };
class Actor:public TESObjectREFR,public MagicTarget {
public:
    BSContainer::ForEachResult OnWarpActor(const MovementMessageWarpToLocation&);
    BSContainer::ForEachResult OnActivateDoor(const MovementMessageActivateDoor&);
    BSContainer::ForEachResult OnMovementBlocked(const MovementMessageBlocked&);
    BSContainer::ForEachResult OnPlayIdle(const MovementMessagePlayIdle&);
    BSContainer::ForEachResult OnActorCollision(const MovementMessageActorCollision&);
    BSContainer::ForEachResult OnNewPath(const MovementMessageNewPath&);
    BSContainer::ForEachResult OnPathComplete(const MovementMessagePathComplete&);
    BSContainer::ForEachResult OnPathFailed(const MovementMessagePathFailed&);
    BSContainer::ForEachResult OnFreezeDirection(const MovementMessageFreezeDirection&);
    BSContainer::ForEachResult OnSetStaticPath(const MovementMessageSetStaticPath&);
    BSContainer::ForEachResult OnJump(const MovementMessageJump&);
    BSContainer::ForEachResult OnApproachDoor(const MovementMessageApproachingDoor&);
    BSContainer::ForEachResult OnWarpActorMultiple(const MovementMessageWarpToMultiple&);
    BSContainer::ForEachResult OnCombatPathMovementMessage(const CombatPathMovementMessage&);
    BSContainer::ForEachResult OnUpdateRequestImmediate(const MovementMessageUpdateRequestImmediate&);
};
template<class T,unsigned int Count>struct BSTStaticFreeList {
    unsigned char storage[536];
    BSTStaticFreeList();
};
extern const char DAT_143792c74;
struct StaticMessageHandlerMapABI {
    unsigned char policyState[12];
    unsigned int size,freeCount,lastFree;
    const void* terminator;
    unsigned char staticEntries[384];
    void* table;
    StaticMessageHandlerMapABI():size(0),freeCount(0),lastFree(0),terminator(&DAT_143792c74),table(0) {}
};
template<unsigned int Count>class ActorMovementMessageMap {
public:
    struct RawMessageHandlerWrapperType { unsigned char value[32]; };
    BSTStaticFreeList<RawMessageHandlerWrapperType,Count> MessageTypeWrappers;
    StaticMessageHandlerMapABI MessageTypeToMessageHandlerWrapperMap;
    template<class Message>bool RegisterMessageHandler(BSContainer::ForEachResult (Actor::*handler)(const Message&));
};
extern void* DAT_145ac6b70;
template<class T>class BSTSingletonSDM {
public: BSTSingletonSDM() { DAT_145ac6b70=static_cast<T*>(this); }
};
namespace {
class DefaultMessageMap:public ActorMovementMessageMap<16>,public BSTSingletonSDM<DefaultMessageMap> {
public:DefaultMessageMap();
};
// src: PC_PDB_2019 0x140de1f80
DefaultMessageMap::DefaultMessageMap() {
    RegisterMessageHandler(&Actor::OnWarpActor);
    RegisterMessageHandler(&Actor::OnActivateDoor);
    RegisterMessageHandler(&Actor::OnMovementBlocked);
    RegisterMessageHandler(&Actor::OnPlayIdle);
    RegisterMessageHandler(&Actor::OnActorCollision);
    RegisterMessageHandler(&Actor::OnNewPath);
    RegisterMessageHandler(&Actor::OnPathComplete);
    RegisterMessageHandler(&Actor::OnPathFailed);
    RegisterMessageHandler(&Actor::OnFreezeDirection);
    RegisterMessageHandler(&Actor::OnSetStaticPath);
    RegisterMessageHandler(&Actor::OnJump);
    RegisterMessageHandler(&Actor::OnApproachDoor);
    RegisterMessageHandler(&Actor::OnWarpActorMultiple);
    RegisterMessageHandler(&Actor::OnCombatPathMovementMessage);
    RegisterMessageHandler(&Actor::OnUpdateRequestImmediate);
}
}
}   // namespace f4m_140de1f80
