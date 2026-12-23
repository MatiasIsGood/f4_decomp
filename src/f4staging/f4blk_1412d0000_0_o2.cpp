// src/f4staging/f4blk_1412d0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x1412d0020
namespace f4m_1412d0020 {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    uint8_t unknown000[8];
    RefCounted* object;
    uint64_t unknown010;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

extern "C" long _InterlockedDecrement(long* addend);

void FUN_1412d02f0(RefCounted* object);
void FUN_141b0f450(unsigned char* manager, int* state);
void FUN_141b0f2e0(unsigned char* manager, void* object, int flags);

void FUN_1412d0020(Reference* reference)
{
    RefCounted* object = reference->object;
    reference->unknown010 = 0;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            FUN_1412d02f0(object);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, object, 0);
        }
    }
}
}   // namespace f4m_1412d0020

// @f4 0x1412d0080
namespace f4m_1412d0080 {
void FUN_1412d1420(char*, uint32_t);
void FUN_141b41e60(void* member);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412d0080(char* arg0)
{
    *reinterpret_cast<char**>((arg0 + 0x10)) = 0;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            FUN_1412d1420(value1, 1);
        }
    }
    FUN_141b41e60(arg0);
}
}   // namespace f4m_1412d0080

// @f4 0x1412d0120
namespace f4m_1412d0120 {
// FUN_1412d0120: releases a handle to a shared object holder. The last reference releases the
// holder's contents and returns the holder to the pool.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

struct SharedObjectHolder
{
    volatile long refCount;
};

void ReleaseSharedObjectHolder(SharedObjectHolder* a_holder);

struct SharedObjectHolderHandle
{
    void FUN_1412d0120();

    SharedObjectHolder* holder;
};

void SharedObjectHolderHandle::FUN_1412d0120()
{
    SharedObjectHolder* counted = holder;
    if (counted && _InterlockedDecrement(&counted->refCount) == 0) {
        ReleaseSharedObjectHolder(counted);
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, counted, 0);
    }
}
}   // namespace f4m_1412d0120

// @f4 0x1412d01a0
namespace f4m_1412d01a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412d01a0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            char* value3 = *reinterpret_cast<char**>((value1 + 0x10));
            if (value3 != 0) {
                long value4 = _InterlockedDecrement(reinterpret_cast<long*>((value3 + 0x8)));
                if (value4 == 0) {
                    char* value5 = *reinterpret_cast<char**>(value3);
                    (*reinterpret_cast<void (***)(char*, uint32_t)>(value3))[0](value3, 1);
                }
            }
            int value7 = DAT_1438cce00;
            if (value7 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_1412d01a0

// @f4 0x1412d0220
namespace f4m_1412d0220 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1412d0220();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1412d0220()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1412d0220

// @f4 0x1412d0240
namespace f4m_1412d0240 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1412d0240();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1412d0240()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1412d0240

// @f4 0x1412d0260
namespace f4m_1412d0260 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1412d0260();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1412d0260()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1412d0260

// @f4 0x1412d02a0
namespace f4m_1412d02a0 {
void FUN_141b41e60(void* member);
extern char DAT_142d8e138[];
extern char DAT_142ca2068[];

// src: reasoned name (a destructor body written out: stores its own vtable DAT_142d8e138, destroys the member at offset 0x10
// with FUN_141b41e60, then restores the base vtable DAT_142ca2068).
void FUN_1412d02a0(void** object)
{
    object[0] = DAT_142d8e138;
    FUN_141b41e60(reinterpret_cast<char*>(object) + 0x10);
    object[0] = DAT_142ca2068;
}
}   // namespace f4m_1412d02a0

// @f4 0x1412d02f0
namespace f4m_1412d02f0 {
struct PooledSharedObject;

struct SharedObjectHolder {
    uint8_t unknown00[8];
    PooledSharedObject* object;
    uint8_t unknown10[8];
    void* name;
};

extern uint32_t DAT_1438cce00; // pool init state
extern uint8_t DAT_1438cc980[]; // pool
void FUN_141b41e60(void** name);
int FUN_1426ed210(PooledSharedObject* object);
void FUN_1426ebfa0(PooledSharedObject* object);
void FUN_141b0f450(void* pool, uint32_t* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// src: reasoned name (releases the name, then drops the shared object and returns it to the pool when unreferenced)
void ReleaseSharedObjectHolder(SharedObjectHolder* holder)
{
    FUN_141b41e60(&holder->name);
    PooledSharedObject* object = holder->object;
    if (object && FUN_1426ed210(object) == 0) {
        FUN_1426ebfa0(object);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
}
}   // namespace f4m_1412d02f0

// @f4 0x1412d0360
namespace f4m_1412d0360 {
uint64_t FUN_1412ce5b0(uint64_t, uint64_t, uint8_t);
uint64_t FUN_1412d1d50(uint64_t, uint8_t);
uint64_t FUN_141b10fc0(uint64_t);
uint64_t FUN_141b11250(uint64_t);
uint64_t FUN_141b41e60(uint64_t);

extern unsigned char DAT_1412d2ce0[];

uint64_t FUN_1412d0360(uint64_t arg1)
{
    FUN_1412ce5b0((arg1 + 0x30), reinterpret_cast<uintptr_t>(DAT_1412d2ce0), 1);
    FUN_1412d1d50(arg1 + 0x10, 1);
    FUN_141b10fc0(arg1 + 0x20);
    FUN_141b11250(arg1 + 0x10);
    return FUN_141b41e60(arg1 + 0x8);
}
}   // namespace f4m_1412d0360

// @f4 0x1412d03b0
namespace f4m_1412d03b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

uint32_t FUN_1426ed210(char*);
void FUN_1426ebfa0(char*);
void FUN_1412cfdc0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412d03b0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x40));
    if (value1 != 0) {
        uint32_t result2 = FUN_1426ed210(value1);
        if (result2 == 0) {
            FUN_1426ebfa0(value1);
            int value4 = DAT_1438cce00;
            if (value4 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
    }
    FUN_1412cfdc0(arg0);
}
}   // namespace f4m_1412d03b0

// @f4 0x1412d0420
namespace f4m_1412d0420 {
extern "C" int FUN_1426ed210(void* self);
extern "C" void FUN_1426ebfa0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_1412d0420_Struct
{
    void* unk00;
};

extern "C" void FUN_1412d0420(FUN_1412d0420_Struct* self)
{
    void* ptr = self->unk00;
    if (ptr == nullptr) {
        return;
    }
    if (FUN_1426ed210(ptr) != 0) {
        return;
    }
    FUN_1426ebfa0(ptr);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
}
}   // namespace f4m_1412d0420

// @f4 0x1412d04f0
namespace f4m_1412d04f0 {
struct SharedRefTarget {
    void* dispatch;
    long refCount;
};

struct SharedRefPayload {
    virtual void unk00(int flags) = 0;
};

struct SharedRefBlock {
    uint32_t key;
    uint32_t unk04;
    SharedRefTarget* target;
    uint64_t unk10;
};

struct SharedRefSource {
    uint32_t key;
    uint32_t unk04;
    SharedRefTarget* target;
    uint64_t unk10;
};

SharedRefBlock* FUN_1412d04f0(SharedRefBlock* dest, const SharedRefSource* source)
{
    dest->key = source->key;

    SharedRefTarget* incoming = source->target;
    SharedRefTarget* previous = dest->target;
    if (incoming != previous)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        dest->target = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
        {
            SharedRefPayload* payload = (SharedRefPayload*)previous;
            payload->unk00(1);
        }
    }

    dest->unk10 = source->unk10;
    return dest;
}
}   // namespace f4m_1412d04f0

// @f4 0x1412d0550
namespace f4m_1412d0550 {
extern "C" void FUN_141b41ed0(void* self);
extern "C" void FUN_1412d1420(void* self, int32_t flag);

struct RefCounted_1412d0550 {
    volatile long refCount;
};

struct Obj_1412d0550 {
    uint64_t unk00;
    RefCounted_1412d0550* ptr08;
    uint64_t unk10;
};

extern "C" Obj_1412d0550* FUN_1412d0550(Obj_1412d0550* self, Obj_1412d0550* other)
{
    FUN_141b41ed0(self);

    RefCounted_1412d0550* src = other->ptr08;
    RefCounted_1412d0550* old = self->ptr08;
    if (src != old) {
        if (src != nullptr) {
            _InterlockedIncrement(&src->refCount);
        }
        self->ptr08 = src;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                FUN_1412d1420(old, 1);
            }
        }
    }

    self->unk10 = other->unk10;
    return self;
}
}   // namespace f4m_1412d0550

// @f4 0x1412d05b0
namespace f4m_1412d05b0 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted1412d05b0 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer1412d05b0 {
    RefCounted1412d05b0* object;

    SmartPointer1412d05b0* FUN_1412d05b0(const SmartPointer1412d05b0& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer1412d05b0* SmartPointer1412d05b0::FUN_1412d05b0(const SmartPointer1412d05b0& other)
{
    RefCounted1412d05b0* newObject = other.object;
    RefCounted1412d05b0* oldObject = object;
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
}   // namespace f4m_1412d05b0

// @f4 0x1412d05f0
namespace f4m_1412d05f0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_1412d05f0(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_1412d05f0(RefObject* other)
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
}   // namespace f4m_1412d05f0

// @f4 0x1412d0630
namespace f4m_1412d0630 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_1412d02f0(Counted* object);
void FUN_141b0f450(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* FUN_1412d0630(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            FUN_1412d02f0(previous);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_1412d0630

// @f4 0x1412d06b0
namespace f4m_1412d06b0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_1412d02f0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void** FUN_1412d06b0(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            FUN_1412d02f0(old);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace f4m_1412d06b0

// @f4 0x1412d0720
namespace f4m_1412d0720 {
struct RefObject
{
    long refCount;
};

struct RefPointer
{
    RefObject* pointer;
};

void FUN_1412d1420(RefObject* object, int decrement);

RefPointer* FUN_1412d0720(RefPointer* target, RefPointer* source)
{
    RefObject* newPointer = source->pointer;
    RefObject* oldPointer = target->pointer;
    if (newPointer != oldPointer)
    {
        if (newPointer != NULL)
            _InterlockedIncrement(&newPointer->refCount);
        target->pointer = newPointer;
        if (oldPointer != NULL)
        {
            if (_InterlockedDecrement(&oldPointer->refCount) == 0)
                FUN_1412d1420(oldPointer, 1);
        }
    }
    return target;
}
}   // namespace f4m_1412d0720

// @f4 0x1412d0760
namespace f4m_1412d0760 {
void FUN_1412d1420(void* obj, int mode);

struct RefPtr {
    void* target;
};

RefPtr* FUN_1412d0760(RefPtr* self, void* rdx)
{
    void* rcx = self->target;
    if (rdx != rcx) {
        if (rdx != 0) {
            _InterlockedIncrement((long*)rdx);
        }
        self->target = rdx;
        if (rcx != 0) {
            if (_InterlockedDecrement((long*)rcx) == 0) {
                FUN_1412d1420(rcx, 1);
            }
        }
    }
    return self;
}
}   // namespace f4m_1412d0760

// @f4 0x1412d07a0
namespace f4m_1412d07a0 {
struct RefObject
{
    long refCount;
};

struct RefPtr
{
    RefObject* object;
};

void FUN_1412d32f0(RefObject* object);

RefPtr* FUN_1412d07a0(RefPtr* self, RefObject* source)
{
    RefObject* previous = self->object;
    if (source != previous)
    {
        if (source != NULL)
            _InterlockedIncrement(&source->refCount);
        self->object = source;
        FUN_1412d32f0(previous);
    }
    return self;
}
}   // namespace f4m_1412d07a0

// @f4 0x1412d07d0
namespace f4m_1412d07d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_1426ed160(char*);
uint32_t FUN_1426ed210(char*);
void FUN_1426ebfa0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_1412d07d0(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    if (value1 != value2) {
        if (value1 != 0) {
            FUN_1426ed160(value1);
        }
        *reinterpret_cast<char**>(arg0) = value1;
        if (value2 != 0) {
            uint32_t result4 = FUN_1426ed210(value2);
            if (result4 == 0) {
                FUN_1426ebfa0(value2);
                int value6 = DAT_1438cce00;
                if (value6 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(value2, false);
            }
        }
    }
    return arg0;
}
}   // namespace f4m_1412d07d0

// @f4 0x1412d0b70
namespace f4m_1412d0b70 {
struct BSStorage;

namespace GameScript
{
namespace Internal
{
struct LatentAnimationCallback
{
    bool Save(BSStorage& storage) const;
};
}
}

struct SmartPtr
{
    GameScript::Internal::LatentAnimationCallback* pPtr;
};

struct SaveFunctor
{
    bool bSuccess;
    char pad[7];
    BSStorage* rkStorage;
};

enum ForEachResult
{
    kContinue = 0,
    kStop = 1
};

bool FUN_1412c8c60(GameScript::Internal::LatentAnimationCallback const* self, BSStorage* storage);

// src: PC_PDB_2019 0x1412d0b70
ForEachResult FUN_1412d0b70(SaveFunctor* functor, const SmartPtr& akValue)
{
    functor->bSuccess = functor->bSuccess && akValue.pPtr != nullptr && FUN_1412c8c60(akValue.pPtr, functor->rkStorage);
    return functor->bSuccess ? kStop : kContinue;
}
}   // namespace f4m_1412d0b70

// @f4 0x1412d0bc0
namespace f4m_1412d0bc0 {
class SaveEntry;
class SaveStream;

bool FUN_1412caa50(SaveEntry* entry, void* context, SaveStream* stream);

enum VisitResult {
    kStop = 0,
    kContinue = 1
};

struct SaveEntryVisitor {
    bool succeeded;
    SaveStream* stream;
    void* context;

    VisitResult FUN_1412d0bc0(const void* key, SaveEntry* const& entry);
};

// Writes each entry to the stream while every write so far has succeeded; stops at the first failure.
VisitResult SaveEntryVisitor::FUN_1412d0bc0(const void* key, SaveEntry* const& entry)
{
    succeeded = succeeded && entry && FUN_1412caa50(entry, context, stream);
    return succeeded ? kContinue : kStop;
}
}   // namespace f4m_1412d0bc0

// @f4 0x1412d0c10
namespace f4m_1412d0c10 {
// FUN_1412d0c10: a visitor's step for one item: while all earlier steps succeeded, the item (when there is one) goes to
// FUN_1412c9100 with the two values the visitor carries; the visitor keeps whether this step succeeded too and answers
// 1 (go on) while it has, else 0. The key argument is not used. The visitor and the item are private stand-ins in own
// words.

struct VisitedItem;
struct FirstValue;
struct SecondValue;

bool FUN_1412c9100(VisitedItem* item, SecondValue* second, FirstValue* first);

struct AllVisitor
{
    uint32_t FUN_1412d0c10(void* key, VisitedItem* const& item);

    bool succeeded;
    FirstValue* first;
    SecondValue* second;
};

uint32_t AllVisitor::FUN_1412d0c10(void* key, VisitedItem* const& item)
{
    succeeded = succeeded && item && FUN_1412c9100(item, second, first);
    return succeeded ? 1 : 0;
}
}   // namespace f4m_1412d0c10

// @f4 0x1412d0c60
namespace f4m_1412d0c60 {
// FUN_1412d0c60: a visitor's step for one item: while all earlier steps succeeded, the item (when there is one) goes to
// FUN_1412c9770 with the two values the visitor carries; the visitor keeps whether this step succeeded too and answers
// 1 (go on) while it has, else 0. The key argument is not used. The visitor and the item are private stand-ins in own
// words.

struct VisitedItem;
struct FirstValue;
struct SecondValue;

bool FUN_1412c9770(VisitedItem* item, SecondValue* second, FirstValue* first);

struct AllVisitor
{
    uint32_t FUN_1412d0c60(void* key, VisitedItem* const& item);

    bool succeeded;
    FirstValue* first;
    SecondValue* second;
};

uint32_t AllVisitor::FUN_1412d0c60(void* key, VisitedItem* const& item)
{
    succeeded = succeeded && item && FUN_1412c9770(item, second, first);
    return succeeded ? 1 : 0;
}
}   // namespace f4m_1412d0c60

// @f4 0x1412d0ce0
namespace f4m_1412d0ce0 {
extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
void __fastcall FUN_140551440(void* arr, uint32_t newSize);
void __fastcall FUN_1426f0960(void* var);
void __fastcall FUN_1412cc750(void* var, const void* a1, const void* a2);
void __fastcall FUN_1426ef070(void* var, const void* str);
}

struct MemCtx_1412d0ce0 {
    uint32_t saved;
    MemCtx_1412d0ce0(uint32_t ctx) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = ctx; }
    ~MemCtx_1412d0ce0() { DAT_146a8c9c0 = saved; }
};

struct TypeInfo_1412d0ce0 {
    uint64_t raw;
    TypeInfo_1412d0ce0() {}
    TypeInfo_1412d0ce0(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable_1412d0ce0 {
    TypeInfo_1412d0ce0 type;
    uint64_t value;
    Variable_1412d0ce0() {}
    Variable_1412d0ce0(TypeInfo_1412d0ce0 ty) : type(ty), value(0) {}
    ~Variable_1412d0ce0() { FUN_1426f0960(this); }
    void Swap(Variable_1412d0ce0& other) {
        TypeInfo_1412d0ce0 ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray_1412d0ce0 {
    uint64_t pad;
    Variable_1412d0ce0* data;
};

struct Src_1412d0ce0 {
    const void* p0;
    uint64_t str8;
    const void* p10;
};

// Packs native struct fields into a Papyrus variable array under script memory context.
// src: PC_PDB_2019 0x1412d0ce0
bool PackStruct_1412d0ce0(const Src_1412d0ce0& src, VarArray_1412d0ce0& outArr) {
    MemCtx_1412d0ce0 ctx(0x12);
    FUN_140551440(&outArr, 2);
    {
        Variable_1412d0ce0 tmp;
        FUN_1412cc750(&tmp, src.p0, src.p10);
        tmp.Swap(outArr.data[0]);
    }
    {
        Variable_1412d0ce0 tmp(TypeInfo_1412d0ce0(2));
        FUN_1426ef070(&tmp, &src.str8);
        tmp.Swap(outArr.data[1]);
    }
    return true;
}
}   // namespace f4m_1412d0ce0

// @f4 0x1412d0df0
namespace f4m_1412d0df0 {
// src: PC_PDB_2019 0x1412d0df0 GameScript::`anonymous namespace'::CleanupCallbacksFunctor::operator()
// (unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks> const& aspWaitingObjects, bool& arRemove).
// The class is in an anonymous namespace, so the placeholder name stays.

// src: PC_PDB_2019 GameScript::Internal::AnimationCallbacks::RemoveAllEvents
void FUN_1412ca670(uint8_t*, uint8_t*);
// src: PC_PDB_2019 BSTObjectArena<BSTSmartPointer<AnimationCallbacks>, BSTObjectArenaScrapAlloc, 32>::Reserve
uint8_t* FUN_1412d3950(uint8_t*);

// The two counts compared at +0x1c and +0x20 of AnimationCallbacks. The game loads the first into a register and
// compares it with the second in memory: the first is read as a volatile member.
struct Counts1412d0df0
{
    uint8_t pad0[0x1c];
    volatile uint32_t a;
    uint32_t b;
};

uint32_t FUN_1412d0df0(uint8_t* self, uint64_t, uint8_t** aspWaitingObjects, uint8_t* arRemove)
{
    FUN_1412ca670(*aspWaitingObjects, self + 0x40);
    Counts1412d0df0* s = (Counts1412d0df0*)*aspWaitingObjects;
    if (s->a == s->b) {
        uint8_t** p = (uint8_t**)FUN_1412d3950(self);
        if (p) {
            *p = *aspWaitingObjects;
            uint8_t* o = *aspWaitingObjects;
            if (o) {
                _InterlockedIncrement((long*)(o + 0x8));
            }
        }
        *arRemove = 1;
    } else {
        *arRemove = 0;
    }
    return 1;
}
}   // namespace f4m_1412d0df0

// @f4 0x1412d0e60
namespace f4m_1412d0e60 {
extern void FUN_1412d36d0(void* a, void* b, void** c, unsigned char* d);

int FUN_1412d0e60(void* a, void* unused, void** b, unsigned char* out) {
    FUN_1412d36d0(*b, a, b, out);
    char* o = (char*)*b;
    if (*(int*)(o + 0x20) == 0 && *(int*)(o + 0x34) - *(int*)(o + 0x38) == 0) {
        *out = 1;
    } else {
        *out = 0;
    }
    return 1;
}
}   // namespace f4m_1412d0e60

// @f4 0x1412d0ec0
namespace f4m_1412d0ec0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

typedef void (*FUN_VTABLE_DTOR_1407740e0)(void*, int);

struct RefCounted_1407740e0 {
    void** vtable;
    volatile long refCount;
};

struct FUN_1407740e0_Struct {
    uint64_t unk00;
    RefCounted_1407740e0* ptr08;
    uint64_t unk10;
};

extern "C" FUN_1407740e0_Struct* FUN_1412d0ec0(FUN_1407740e0_Struct* self, int32_t flags)
{
    self->unk10 = 0;
    RefCounted_1407740e0* obj = self->ptr08;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            FUN_VTABLE_DTOR_1407740e0 dtor = reinterpret_cast<FUN_VTABLE_DTOR_1407740e0>(obj->vtable[0]);
            dtor(obj, 1);
        }
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1412d0ec0

// @f4 0x1412d0f40
namespace f4m_1412d0f40 {
class MemoryManager;

struct SharedScriptStorage1412d0f40 {
    volatile long referenceCount;
};

struct SharedScriptStorageOwner1412d0f40 {
    void* unknown00;
    SharedScriptStorage1412d0f40* storage;
    void* value;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_1412d02f0(SharedScriptStorage1412d0f40* storage);
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// src: reasoned name from dropping shared script storage and optionally freeing its owner.
SharedScriptStorageOwner1412d0f40* DestroySharedScriptStorageOwner_1412d0f40(SharedScriptStorageOwner1412d0f40* owner, uint32_t flags)
{
    SharedScriptStorage1412d0f40* storage = owner->storage;
    owner->value = nullptr;
    if (storage && _InterlockedDecrement(&storage->referenceCount) == 0) {
        FUN_1412d02f0(storage);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, storage, false);
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, owner, false);
    }
    return owner;
}
}   // namespace f4m_1412d0f40

// @f4 0x1412d0ff0
namespace f4m_1412d0ff0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_1412d1420(void*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);

void* FUN_1412d0ff0(Object* apArg1, int apArg2)
{
    apArg1->m10 = 0;
    if (apArg1->m8 != 0)
    {
        void* value = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m0) == 0)
        {
            FUN_1412d1420(value, 1);
        }
    }
    FUN_141b41e60(apArg1);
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
}   // namespace f4m_1412d0ff0
