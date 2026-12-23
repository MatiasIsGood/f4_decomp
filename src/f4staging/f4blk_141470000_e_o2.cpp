// src/f4staging/f4blk_141470000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <functional>
#include <utility>
#include <new>

// @f4 0x14147e040
namespace f4m_14147e040 {
struct Resource;
void FUN_1426ed160(Resource* resource);

struct ResourceRef
{
    Resource* resource;

    void CopyFrom(const ResourceRef& source)
    {
        resource = source.resource;
        if (source.resource)
            FUN_1426ed160(source.resource);
    }
};

struct EffectInstance
{
    uint32_t state;
    ResourceRef resource;
    void* owner;
    void* target;
    float rangeSquared;
    uint32_t flags;
};

EffectInstance* FUN_14147e040(EffectInstance* effect, const ResourceRef& resource,
                             void* owner, void* target, uint32_t flags, float range)
{
    effect->state = 0;
    effect->resource.CopyFrom(resource);
    effect->owner = owner;
    effect->flags = flags;
    effect->target = target;
    effect->rangeSquared = range * range;
    return effect;
}
}   // namespace f4m_14147e040

// @f4 0x14147e0b0
namespace f4m_14147e0b0 {
extern "C" {
void FUN_14147e820(void* aObject, uint32_t aFlag);
void FUN_141b10fc0(void* aBase);
void FUN_141b11250(void* aSelf);
}

struct RefCountedObject {
    volatile long refCount;
};

// src: reasoned from layout and callees — BSTArray<T*>::Release, drops each element's intrusive reference.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void ReleaseElements();
};

void PointerArray::ReleaseElements()
{
    RefCountedObject** items = static_cast<RefCountedObject**>(this->data);
    if (items) {
        uint32_t count = this->size;
        if (count) {
            size_t n = count;
            do {
                RefCountedObject* obj = *items;
                if (obj && _InterlockedDecrement(&obj->refCount) == 0)
                    FUN_14147e820(obj, 1);
                ++items;
            } while (--n);
        }
        this->Deallocate();
        this->size = 0;
    }
    FUN_141b10fc0(&this->size);
    FUN_141b11250(this);
}
}   // namespace f4m_14147e0b0

// @f4 0x14147e1a0
namespace f4m_14147e1a0 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_14147e1a0();
};

void ObjectStub::FUN_14147e1a0()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_14147e1a0

// @f4 0x14147e210
namespace f4m_14147e210 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14147e210();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14147e210()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14147e210

// @f4 0x14147e230
namespace f4m_14147e230 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14147e230();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14147e230()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14147e230

// @f4 0x14147e250
namespace f4m_14147e250 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14147e250();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14147e250()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14147e250

// @f4 0x14147e270
namespace f4m_14147e270 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14147e270();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14147e270()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14147e270

// @f4 0x14147e2a0
namespace f4m_14147e2a0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_14147e2a0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14147e2a0

// @f4 0x14147e2f0
namespace f4m_14147e2f0 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_14147e2f0();
};

void ObjectStub::FUN_14147e2f0()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_14147e2f0

// @f4 0x14147e340
namespace f4m_14147e340 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct HeldObject;
int32_t FUN_1426ed210(HeldObject* object);
void FUN_1426ebfa0(HeldObject* object);

struct ObjectHolder {
    void FUN_14147e340();

    uint64_t unk00;
    HeldObject* object;
};

// Destroys and frees the held object when it is no longer in use.
void ObjectHolder::FUN_14147e340() {
    HeldObject* held = object;
    if (held && FUN_1426ed210(held) == 0) {
        FUN_1426ebfa0(held);
        GetMemoryManager().Deallocate(held, false);
    }
}
}   // namespace f4m_14147e340

// @f4 0x14147e3b0
namespace f4m_14147e3b0 {
struct RefObject
{
    long refCount;
};

struct RefPointer
{
    RefObject* pointer;
};

void FUN_14147e820(RefObject* object, int decrement);

RefPointer* FUN_14147e3b0(RefPointer* target, RefPointer* source)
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
                FUN_14147e820(oldPointer, 1);
        }
    }
    return target;
}
}   // namespace f4m_14147e3b0

// @f4 0x14147e3f0
namespace f4m_14147e3f0 {
extern "C" void FUN_14147e820(void* self, uint32_t flag);

struct RefCounted_1412fffe0 {
    long refCount;
};

extern "C" RefCounted_1412fffe0** FUN_14147e3f0(RefCounted_1412fffe0** self, RefCounted_1412fffe0* ptr)
{
    RefCounted_1412fffe0* old = *self;
    if (ptr != old) {
        if (ptr != nullptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
        *self = ptr;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                FUN_14147e820(old, 1);
            }
        }
    }
    return self;
}
}   // namespace f4m_14147e3f0

// @f4 0x14147e4b0
namespace f4m_14147e4b0 {
// A stored callable keeps its three inline words first and the allocated target at 0x18.
// src: reasoned name — the layout and the bad_function_call check identify a std::function-style holder.
struct CallbackTarget {
    virtual void* Clone(void*) = 0;
    virtual void* Relocate(void*) = 0;
    virtual void Invoke(uint64_t&, uint64_t&&, uint64_t&&, uint64_t&&, uint64_t&&) = 0;
};

class ScriptEventCallback {
    void* inlineStorage[3];
    CallbackTarget* target;

public:
    // src: reasoned name — forwards one referenced argument and four 64-bit values to the stored target.
    void Dispatch(uint64_t& context, uint64_t a, uint64_t b, uint64_t c, uint64_t d) const;
};

void ScriptEventCallback::Dispatch(uint64_t& context, uint64_t a, uint64_t b, uint64_t c, uint64_t d) const
{
    if (!target)
        std::_Xbad_function_call();
    target->Invoke(context, std::forward<uint64_t>(a), std::forward<uint64_t>(b),
                   std::forward<uint64_t>(c), std::forward<uint64_t>(d));
}
}   // namespace f4m_14147e4b0

// @f4 0x14147e500
namespace f4m_14147e500 {
extern "C" void FUN_14147e820(void* self, int flag);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_141472ad0_Struct
{
    long* refCount;
};

extern "C" FUN_141472ad0_Struct* FUN_14147e500(FUN_141472ad0_Struct* self, int flags)
{
    long* rc = self->refCount;
    if (rc != nullptr) {
        if (_InterlockedDecrement(rc) == 0) {
            FUN_14147e820(rc, 1);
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
}   // namespace f4m_14147e500

// @f4 0x14147e570
namespace f4m_14147e570 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_403c2f17 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_403c2f17* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_403c2f17* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_403c2f17* CachedErrorMessageImpl_403c2f17::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14147e570

// @f4 0x14147e5e0
namespace f4m_14147e5e0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_47fb9cba {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_47fb9cba* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_47fb9cba* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_47fb9cba* CachedErrorMessageImpl_47fb9cba::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14147e5e0

// @f4 0x14147e650
namespace f4m_14147e650 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_6706071d {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_6706071d* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_6706071d* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_6706071d* CachedErrorMessageImpl_6706071d::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14147e650

// @f4 0x14147e6c0
namespace f4m_14147e6c0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_7bc3597f {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_7bc3597f* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_7bc3597f* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_7bc3597f* CachedErrorMessageImpl_7bc3597f::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14147e6c0

// @f4 0x14147e730
namespace f4m_14147e730 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142db5ee8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14147e730(void** self, uint32_t flags) {
    *self = DAT_142db5ee8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14147e730

// @f4 0x14147e780
namespace f4m_14147e780 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142db5ee8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14147e780(void** self, uint32_t flags) {
    *self = DAT_142db5ee8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14147e780

// @f4 0x14147e7d0
namespace f4m_14147e7d0 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142ca2068[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void FUN_141b0f450(void* heap, int* state);
// Free a block: heap, block, aligned.
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink14147e7d0 {
    const void* const* vftable;

    EventSink14147e7d0* FUN_14147e7d0(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink14147e7d0* EventSink14147e7d0::FUN_14147e7d0(uint32_t flags)
{
    vftable = DAT_142ca2068;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14147e7d0

// @f4 0x14147e820
namespace f4m_14147e820 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void  FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned);
void  FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct Shared_14147e820
{
    int32_t FUN_1426ed210(); // drops a reference; returns the count left
    void    FUN_1426ebfa0(); // destructor
};

struct Holder_14147e820
{
    void* FUN_14147e820(uint32_t flags);

    uint64_t          unk00;
    Shared_14147e820* shared; // 0x08
};

// The deleting destructor, written out by hand: releases the shared object, then frees this one when asked to.
void* Holder_14147e820::FUN_14147e820(uint32_t flags)
{
    Shared_14147e820* object = shared;
    if (object && object->FUN_1426ed210() == 0)
    {
        object->FUN_1426ebfa0();
        FUN_141b0f2e0(&MemoryManager::GetSingleton(), object, false);
    }
    if (flags & 1)
    {
        FUN_141b0f2e0(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_14147e820

// @f4 0x14147e8d0
namespace f4m_14147e8d0 {
extern "C" {
void FUN_14147e0b0(void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
long _InterlockedDecrement(long*);

extern void* DAT_1459da220;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142db5d08;
}

struct RefCounted {
    void** vtbl;
    long refs;
};

struct DistanceEventHandler {
    void* vptr;
    char pad0[8];
    RefCounted* ref;
    char pad1[8];
    char arr[0x10];
};

namespace GameScript {

// Scalar deleting destructor of DistanceEventHandler: install the vftable, destroy the
// owned array, release the intrusive pointer, then free the object when the flag asks for it.
// src: RTTI
DistanceEventHandler* Destroy(DistanceEventHandler* self, unsigned int flags)
{
    self->vptr = (void*)&DAT_142db5d08;
    FUN_14147e0b0(&self->arr);

    RefCounted* p = self->ref;
    if (p) {
        if (_InterlockedDecrement(&p->refs) == 0) {
            ((void(*)(RefCounted*, int))p->vtbl[0])(p, 1);
        }
    }

    DAT_1459da220 = 0;

    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}

}
}   // namespace f4m_14147e8d0

// @f4 0x14147e970
namespace f4m_14147e970 {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

namespace GameScript {
namespace Internal {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class DistanceEventData : public BSIntrusiveRefCounted {
};
}
}

// The policy of BSTSmartPointer for objects that carry their own count.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
};

// A counted reference.  src: modding community (Buffout 4 PDB)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
        : object(other.object)
    {
        if (other.object) {
            RefManager<T>::Acquire(other.object);
        }
    }

    T* object;
};

typedef BSTSmartPointer<GameScript::Internal::DistanceEventData, BSTSmartPointerIntrusiveRefCount> GameScript_Internal_DistanceEventDataPtr;

// BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct GameScript_Internal_DistanceEventDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const GameScript_Internal_DistanceEventDataPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t GameScript_Internal_DistanceEventDataPtrArray::Add(const GameScript_Internal_DistanceEventDataPtr& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(GameScript_Internal_DistanceEventDataPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<GameScript_Internal_DistanceEventDataPtr*>(data)[index]) GameScript_Internal_DistanceEventDataPtr(item);
    }
    return index;
}
}   // namespace f4m_14147e970

// @f4 0x14147e9e0
namespace f4m_14147e9e0 {
struct BSTSmartPointerGameScript_Internal_DistanceEventDataBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerGameScript_Internal_DistanceEventDataBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerGameScript_Internal_DistanceEventDataBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_14147e9e0

// @f4 0x14147ea30
namespace f4m_14147ea30 {
// Ref-counted distance event payload; the intrusive count sits at offset 0 // src: PDB 1.10.155
struct DistanceEventData
{
    long uiRefCount;                   // src: PDB 1.10.155
};

// BSTArray<BSTSmartPointer<DistanceEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>
// src: PDB 1.10.155
struct DistanceEventArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// GameScript::Internal::DistanceEventData::`scalar deleting destructor' // src: PDB 1.10.155
void FUN_14147e820(DistanceEventData* apData, int abFreeMemory);

// BSTArray<BSTSmartPointer<DistanceEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Clear
// src: PDB 1.10.155
void FUN_14147ea30(DistanceEventArray* this_, bool abFreeMemory)
{
    DistanceEventData** pBuffer = static_cast<DistanceEventData**>(this_->allocator.data);
    if (pBuffer)
    {
        unsigned int iSize = this_->base.size;
        if (iSize != 0)
        {
            for (unsigned __int64 i = iSize; i != 0; --i)
            {
                DistanceEventData* pData = *pBuffer;
                if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0)
                    FUN_14147e820(pData, 1);
                ++pBuffer;
            }
        }
        if (abFreeMemory)
            this_->allocator.Deallocate();
        this_->base.size = 0;
    }
}
}   // namespace f4m_14147ea30

// @f4 0x14147eab0
namespace f4m_14147eab0 {
struct RefCounted
{
    long refCount;
};

void FUN_14147e820(RefCounted* object, int flags);

struct RefArray
{
    RefCounted** items;
};

void FUN_14147eab0(RefArray* array, uint32_t start, uint32_t count)
{
    RefCounted** slot = &array->items[start];
    for (uint32_t i = 0; i < count; ++i)
    {
        RefCounted* object = *slot;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            FUN_14147e820(object, 1);
        ++slot;
    }
}
}   // namespace f4m_14147eab0

// @f4 0x14147eb00
namespace f4m_14147eb00 {
extern uint64_t DAT_1458d4170;
extern int DAT_1458d4178;
extern char DAT_142c4bb83;
extern char DAT_142b57d10;

void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void*);
void FUN_14147b960(void*, void*, void*);
void FUN_141b41ed0(void*, void*);

// The message node the resolved pair points at (stand-in, Q5 flagged until include/ has it).
struct Node_14147eb00 {
    void* head;                 // +0x00
};

// The resolved link: message node plus the follow-up element.
struct Pair_14147eb00 {
    Node_14147eb00* node;       // +0x00
    void* tail;                 // +0x08
};

// CachedErrorMessageImpl's element view (RTTI, virtual slot 1); stand-in layout (Q5 flagged).
struct Impl_14147eb00 {
    void* vtbl;                 // +0x00
    Pair_14147eb00* link;       // +0x08
    uint64_t message;           // +0x10

    void FUN_14147eb00(void* out);
};

void Impl_14147eb00::FUN_14147eb00(void* out)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(&DAT_142b57d10);
    }
    if (message == DAT_1458d4170) {
        Pair_14147eb00* p = link;
        Node_14147eb00* n = p->node;
        void* t = p->tail;
        FUN_14147b960(n->head, t, &message);
    }
    return FUN_141b41ed0(out, &message);
}
}   // namespace f4m_14147eb00

// @f4 0x14147eb90
namespace f4m_14147eb90 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14147bd80(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_14147eb90(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14147bd80(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_14147eb90

// @f4 0x14147ec10
namespace f4m_14147ec10 {
struct BSFixedString_14147ec10 {
    const char* data;
    bool operator==(const BSFixedString_14147ec10& rhs) const { return data == rhs.data; }
};

extern "C" {
    extern uint32_t DAT_1458d4178;
    extern BSFixedString_14147ec10 DAT_1458d4170;
    extern const char DAT_142c4bb83[];
    extern const char DAT_142db5ec8[];
    void FUN_142b57d10();
    int atexit(void (*fn)());
    BSFixedString_14147ec10* FUN_141b41d40(BSFixedString_14147ec10* self, const char* s);
    void FUN_140550b00(void* buf, const char* fmt, const char* arg);
    BSFixedString_14147ec10* FUN_141b41e70(BSFixedString_14147ec10* self, const char* s);
    BSFixedString_14147ec10* FUN_141b41ed0(BSFixedString_14147ec10* self, const BSFixedString_14147ec10& rhs);
}

struct BSStringT_14147ec10 {
    char buf[0x400];
    const char* pData;
    uint32_t size;
    BSStringT_14147ec10() : pData(0), size(0) {}
    const char* CStr() const { return pData ? pData : DAT_142c4bb83; }
};

struct CachedErrorMessageImpl_14147ec10 {
    void* vtbl;
    const char** pStr;
    BSFixedString_14147ec10 cachedMsg;

    // Formats and caches the error message string on first query.
    // src: PC_PDB_2019 0x14147ec10
    void GetErrorMsg(BSFixedString_14147ec10* arMessage) const;
};

void CachedErrorMessageImpl_14147ec10::GetErrorMsg(BSFixedString_14147ec10* arMessage) const {
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        atexit(FUN_142b57d10);
    }
    if (cachedMsg == DAT_1458d4170) {
        const char* s = *pStr;
        {
            BSStringT_14147ec10 b;
            FUN_140550b00(&b, DAT_142db5ec8, s);
            const char* c = b.CStr();
            FUN_141b41e70(const_cast<BSFixedString_14147ec10*>(&cachedMsg), c);
        }
    }
    FUN_141b41ed0(arMessage, cachedMsg);
}
}   // namespace f4m_14147ec10

// @f4 0x14147ece0
namespace f4m_14147ece0 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void FUN_141b41ed0(BSFixedString* out, const BSFixedString* source);
extern "C" int FUN_142936bcc(void (*function)());
void FUN_142b57d10();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern const char DAT_142db5db0[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_7bc3597ff58c6b9197f232777dc06e11>
class CachedErrorMessage_14147ece0 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_7bc3597f...>; format "Object with save ID 0x%016I64X is missing, ...")
void CachedErrorMessage_14147ece0::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, DAT_142db5db0, **capture);
        message = buffer;
    }
    FUN_141b41ed0(out, &message);
}
}   // namespace f4m_14147ece0

// @f4 0x14147ee20
namespace f4m_14147ee20 {
struct BSTSmartPointerGameScript_Internal_DistanceEventDataBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerGameScript_Internal_DistanceEventDataBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerGameScript_Internal_DistanceEventDataBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTSmartPointer<GameScript::Internal::DistanceEventData,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_14147ee20

// @f4 0x14147ee70
namespace f4m_14147ee70 {
struct RefObj_14147ee70 {
    volatile long refCount;
};

struct Arr_14147ee70 {
    RefObj_14147ee70** data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

extern void FUN_14147e820(RefObj_14147ee70* obj, uint32_t flag);

void FUN_14147ee70(Arr_14147ee70* arr, uint32_t index, uint32_t count) {
    uint32_t size = arr->base.size;
    if (count == size) {
        RefObj_14147ee70** p = arr->data;
        if (p) {
            if (size) {
                size_t i = size;
                do {
                    RefObj_14147ee70* obj = *p;
                    if (obj) {
                        if (_InterlockedDecrement(&obj->refCount) == 0) {
                            FUN_14147e820(obj, 1);
                        }
                    }
                    ++p;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
    } else {
        RefObj_14147ee70** p = arr->data + index;
        if (count) {
            size_t i = count;
            do {
                RefObj_14147ee70* obj = *p;
                if (obj) {
                    if (_InterlockedDecrement(&obj->refCount) == 0) {
                        FUN_14147e820(obj, 1);
                    }
                }
                ++p;
                --i;
            } while (i);
        }
        arr->base.MoveItems(arr->data, index, index + count, arr->base.size - index - count, sizeof(RefObj_14147ee70*));
        arr->base.size -= count;
    }
}
}   // namespace f4m_14147ee70

// @f4 0x14147ef60
namespace f4m_14147ef60 {
namespace GameScript {
namespace Internal {
class DistanceEventData;
}
}

struct BSTSmartPointerIntrusiveRefCount;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x14147ef60
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTSmartPointer<GameScript::Internal::DistanceEventData, BSTSmartPointerIntrusiveRefCount> > BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<GameScript::Internal::DistanceEventData, BSTSmartPointerIntrusiveRefCount> >);
}   // namespace f4m_14147ef60

// @f4 0x14147efd0
namespace f4m_14147efd0 {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item_140fdee10
{
    uint64_t ptr;
};

class Iterator_140fdee10
{
public:
    Iterator_140fdee10() : pItem(0) {}
    Iterator_140fdee10(Item_140fdee10* apItem) : pItem(apItem) {}
    Iterator_140fdee10(const Iterator_140fdee10& arOther) : pItem(arOther.pItem) {}

    Item_140fdee10* pItem;
};

class Array_140fdee10
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator_140fdee10 aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator_140fdee10 At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator_140fdee10();
        return Iterator_140fdee10(pData + auiIndex);
    }

    void FUN_14147f040(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator_140fdee10 FUN_14147efd0(Iterator_140fdee10 aWhere);

    Item_140fdee10* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator_140fdee10 Array_140fdee10::FUN_14147efd0(Iterator_140fdee10 aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    FUN_14147f040(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace f4m_14147efd0
