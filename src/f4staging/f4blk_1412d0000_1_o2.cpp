// src/f4staging/f4blk_1412d0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1412d1070
namespace f4m_1412d1070 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1412d1070(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1412d1070

// @f4 0x1412d10e0
namespace f4m_1412d10e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1412d01a0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1412d10e0(void* apArg1, int apArg2)
{
    FUN_1412d01a0(apArg1, apArg2);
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
}   // namespace f4m_1412d10e0

// @f4 0x1412d1140
namespace f4m_1412d1140 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1412d1140 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1412d1140* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl1412d1140* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1412d1140* CachedErrorMessageImpl1412d1140::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_1412d1140

// @f4 0x1412d11b0
namespace f4m_1412d11b0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1412d11b0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1412d11b0* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl1412d11b0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1412d11b0* CachedErrorMessageImpl1412d11b0::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_1412d11b0

// @f4 0x1412d1220
namespace f4m_1412d1220 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1412d1220 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1412d1220* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl1412d1220* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1412d1220* CachedErrorMessageImpl1412d1220::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_1412d1220

// @f4 0x1412d1290
namespace f4m_1412d1290 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_142ca2068[];
extern unsigned char DAT_142d8e138[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*, int);

void* FUN_1412d1290(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d8e138;
    FUN_141b41e60(&apArg1->m10, apArg2);
    apArg1->m0 = DAT_142ca2068;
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
}   // namespace f4m_1412d1290

// @f4 0x1412d1300
namespace f4m_1412d1300 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_1412d1300(void* apArg1, int apArg2)
{
    FUN_141b41e60((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_1412d1300

// @f4 0x1412d1360
namespace f4m_1412d1360 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1412c9fa0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1412d1360(void* apArg1, int apArg2)
{
    FUN_1412c9fa0(apArg1, apArg2);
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
}   // namespace f4m_1412d1360

// @f4 0x1412d13c0
namespace f4m_1412d13c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1412d02f0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1412d13c0(void* object, uint32_t flags)
{
    FUN_1412d02f0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1412d13c0

// @f4 0x1412d1420
namespace f4m_1412d1420 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    unsigned char m30; // +0x30
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_1412ce5b0(void*, void (*)(), unsigned char);
void* FUN_1412d1d50(void*, unsigned char);
void FUN_1412d2ce0();
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b11250(void*);
void* FUN_141b41e60(void*);

void* FUN_1412d1420(Object* apArg1, int apArg2)
{
    FUN_1412ce5b0(&apArg1->m30, FUN_1412d2ce0, 1);
    FUN_1412d1d50(&apArg1->m10, 1);
    FUN_141b10fc0(&apArg1->m20);
    FUN_141b11250(&apArg1->m10);
    FUN_141b41e60(&apArg1->m8);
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
}   // namespace f4m_1412d1420

// @f4 0x1412d14c0
namespace f4m_1412d14c0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_14037c8b0 {
    void** vtable;
    volatile long refCount;
};

struct Cls_14037c8b0 {
    uint8_t unk00[0x10];
    RefCounted_14037c8b0* ref;
};

extern "C" Cls_14037c8b0* FUN_1412d14c0(Cls_14037c8b0* self, uint32_t flags)
{
    RefCounted_14037c8b0* ref = self->ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            ref->vtable[0];
            reinterpret_cast<void(*)(RefCounted_14037c8b0*, int)>(ref->vtable[0])(ref, 1);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1412d14c0

// @f4 0x1412d1570
namespace f4m_1412d1570 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;

extern uint32_t FUN_141b10d80(void*, void*, uint32_t, uint32_t);
extern void FUN_141b41d70(void*, void*);

struct Functor_1412d1570 {
    void* vftable;
    void* allocator;
};

struct Elem_1412d1570 {
    uint32_t m_o0;
    uint32_t m_o4;
    uint64_t m_o8;
};

struct Obj_1412d1570 {
    Elem_1412d1570* m_o0;
    uint32_t m_o8;
    uint32_t m_oc;
    uint8_t m_o10[1];
};

uint32_t FUN_1412d1570(Obj_1412d1570* self, Elem_1412d1570* src) {
    Functor_1412d1570 functor;
    functor.vftable = &DAT_142c4a948;
    functor.allocator = self;
    uint32_t idx = FUN_141b10d80(self->m_o10, &functor, self->m_o8, 0x10);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        Elem_1412d1570* elem = self->m_o0 + idx;
        if (elem) {
            elem->m_o0 = src->m_o0;
            FUN_141b41d70(&elem->m_o8, &src->m_o8);
        }
    }
    return idx;
}
}   // namespace f4m_1412d1570

// @f4 0x1412d1600
namespace f4m_1412d1600 {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

namespace GameScript {
namespace Internal {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class LatentAnimationCallback : public BSIntrusiveRefCounted {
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

typedef BSTSmartPointer<GameScript::Internal::LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount> GameScript_Internal_LatentAnimationCallbackPtr;

// BSTArray<BSTSmartPointer<GameScript::Internal::LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct GameScript_Internal_LatentAnimationCallbackPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const GameScript_Internal_LatentAnimationCallbackPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t GameScript_Internal_LatentAnimationCallbackPtrArray::Add(const GameScript_Internal_LatentAnimationCallbackPtr& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(GameScript_Internal_LatentAnimationCallbackPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<GameScript_Internal_LatentAnimationCallbackPtr*>(data)[index]) GameScript_Internal_LatentAnimationCallbackPtr(item);
    }
    return index;
}
}   // namespace f4m_1412d1600

// @f4 0x1412d1670
namespace f4m_1412d1670 {
char* FUN_1412d3950();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1412d1670(char* arg0, char* arg1)
{
    char* result1 = FUN_1412d3950();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg1);
        *reinterpret_cast<char**>(result1) = value2;
        char* value3 = *reinterpret_cast<char**>(arg1);
        if (value3 != 0) {
            long value4 = _InterlockedIncrement(reinterpret_cast<long*>((value3 + 0x8)));
        }
    }
    uint32_t value6 = *reinterpret_cast<uint32_t*>((arg0 + 0x38));
    uint32_t value7 = value6 - 1;
    return value7;
}
}   // namespace f4m_1412d1670

// @f4 0x1412d19f0
namespace f4m_1412d19f0 {
struct GameScript_AnimCallbackMgr_AnimEvent;  // GameScript::AnimCallbackMgr::AnimEvent

// BSTArray<GameScript::AnimCallbackMgr::AnimEvent, BSTArrayHeapAllocator>
struct GameScript_AnimCallbackMgr_AnimEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t GameScript_AnimCallbackMgr_AnimEventArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(GameScript::AnimCallbackMgr::AnimEvent) */);
}
}   // namespace f4m_1412d19f0

// @f4 0x1412d1a30
namespace f4m_1412d1a30 {
struct BSTSmartPointerGameScript_Internal_LatentAnimationCallbackBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<GameScript::Internal::LatentAnimationCallback,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<GameScript::Internal::LatentAnimationCallback,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerGameScript_Internal_LatentAnimationCallbackBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerGameScript_Internal_LatentAnimationCallbackBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<GameScript::Internal::LatentAnimationCallback,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_1412d1a30

// @f4 0x1412d1a70
namespace f4m_1412d1a70 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1412d1a70(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1412d1a70

// @f4 0x1412d1ac0
namespace f4m_1412d1ac0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1412d1ac0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1412d1ac0

// @f4 0x1412d1b10
namespace f4m_1412d1b10 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1412d1b10(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1412d1b10

// @f4 0x1412d1ce0
namespace f4m_1412d1ce0 {
extern "C" void FUN_141b41e60(void* member);

struct _1412d1ce0_Elem {
    uint8_t pad00[0x8];
    uint8_t member[0x8];
    ~_1412d1ce0_Elem() { FUN_141b41e60(member); }
};

struct _ElementArray_1412d1ce0 : BSTArrayHeapAllocator, BSTArrayBase {
    static __forceinline void DestroyItems(_1412d1ce0_Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_1412d1ce0_Elem();
            ++p;
        }
    }

    void ClearElements_1412d1ce0(bool dealloc);
};

// Destroys all array elements via FUN_141b41e60 and optionally frees the buffer.
// src: reasoned name
void _ElementArray_1412d1ce0::ClearElements_1412d1ce0(bool dealloc) {
    if (data) {
        if (size) {
            DestroyItems((_1412d1ce0_Elem*)data, size);
        }
        if (dealloc) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1412d1ce0

// @f4 0x1412d1d50
namespace f4m_1412d1d50 {
struct RefObj { virtual void Delete(unsigned int); long refs; };
struct Node { long refs; char pad[0xc]; RefObj* obj; };
struct PoolState { int state; };
struct MemoryManager { unsigned char pad[0x10]; void Deallocate(void*, bool); };
extern MemoryManager DAT_1438cc980;
extern PoolState DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, PoolState*);
struct NodeArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    void FUN_1412d1d50(bool freeMemory);
};
void NodeArray::FUN_1412d1d50(bool freeMemory) {
    Node** items = (Node**)alloc.data;
    if (items) {
        unsigned int n = base.size;
        if (n) {
            unsigned __int64 count = n;
            do {
                Node* node = *items;
                if (node && _InterlockedDecrement(&node->refs) == 0) {
                    RefObj* o = node->obj;
                    if (o && _InterlockedDecrement(&o->refs) == 0) o->Delete(1);
                    if (DAT_1438cce00.state != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    DAT_1438cc980.Deallocate(node, false);
                }
                ++items;
            } while (--count);
        }
        if (freeMemory) alloc.Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_1412d1d50

// @f4 0x1412d1e60
namespace f4m_1412d1e60 {
extern "C" void FUN_141b138c0(void* q, void* page);

struct RefObj_1412d1e60 {
    virtual ~RefObj_1412d1e60();
    long refCount;

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct Item_1412d1e60 {
    RefObj_1412d1e60* ptr;

    ~Item_1412d1e60() {
        RefObj_1412d1e60* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page_1412d1e60 {
    Item_1412d1e60 items[32];
    Page_1412d1e60* next;
};

struct ChunkQueue_1412d1e60 {
    uint64_t unk00;
    Page_1412d1e60* head;
    Page_1412d1e60** tailNext;
    Page_1412d1e60* tail;
    Page_1412d1e60* freeList;
    Item_1412d1e60* headPtr;
    Item_1412d1e60* curItem;
    uint32_t count;

    void PopFrontPage(Page_1412d1e60* cur, Page_1412d1e60* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            FUN_141b138c0(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining smart-pointer items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue_1412d1e60::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_1412d1e60();
        Page_1412d1e60* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_1412d1e60* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1412d1e60

// @f4 0x1412d1fc0
namespace f4m_1412d1fc0 {
// src: reasoned name. A counted object (count at +8), deleted through its virtual destructor at zero.
class StackedCounted0 {
public:
    virtual ~StackedCounted0();
    long refCount;  // 08
};

// src: reasoned name. A stack of counted pointers kept in 0x100-byte blocks: the block at +8, the top at +0x30 and
// the count at +0x38.
struct CountedPointerStack0 {
    void* unk00;                  // 00
    char* block;                  // 08
    char unk10[0x20];
    StackedCounted0** top;  // 30
    uint32_t count;               // 38
};

void FUN_1412d37e0(CountedPointerStack0* stack, bool flag);  // moves to the next block

// src: reasoned name (one instance of a pop template). Drops the top pointer's reference, steps past it (moving to
// the next block at the end of this one) and counts one entry less.
void FUN_1412d1fc0(CountedPointerStack0* stack, bool flag)
{
    StackedCounted0* object = *stack->top;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    ++stack->top;
    if (reinterpret_cast<char*>(stack->top) >= stack->block + 0x100) {
        FUN_1412d37e0(stack, flag);
    }
    --stack->count;
}
}   // namespace f4m_1412d1fc0
