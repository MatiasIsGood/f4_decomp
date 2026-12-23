// src/f4staging/f4blk_1412d0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1412dd030
namespace f4m_1412dd030 {
// Intrusive smart pointer assignment: takes a reference on the new object, then drops the old one; the last
// reference destroys the old object and returns its memory to the pool.

struct RefPool1412dd030
{
	void FUN_141b0f450(int32_t* a_initState);
	void FUN_141b0f2e0(void* a_memory, int32_t a_flags);
};

extern RefPool1412dd030 DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct RefCounted1412dd030
{
	void FUN_1412dca40();

	long refCount;  // 00
};

struct RefPointer1412dd030
{
	RefPointer1412dd030& operator=(const RefPointer1412dd030& a_rhs);

	RefCounted1412dd030* ptr;  // 00
};

// src: reasoned name (smart pointer copy assignment)
RefPointer1412dd030& RefPointer1412dd030::operator=(const RefPointer1412dd030& a_rhs)
{
	RefCounted1412dd030* incoming = a_rhs.ptr;
	RefCounted1412dd030* old = ptr;
	if (incoming != old) {
		if (incoming)
			_InterlockedIncrement(&incoming->refCount);
		ptr = incoming;
		if (old && _InterlockedDecrement(&old->refCount) == 0) {
			old->FUN_1412dca40();
			if (DAT_1438cce00 != 2)
				DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
			DAT_1438cc980.FUN_141b0f2e0(old, 0);
		}
	}
	return *this;
}
}   // namespace f4m_1412dd030

// @f4 0x1412dd0d0
namespace f4m_1412dd0d0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1412df4e0;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void FUN_1412d9dc0(void* payload, void* info, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** FUN_1412dd0d0(SharedBlock** self, SharedBlock** source)
{
    SharedBlock* block = *source;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            FUN_1412d9dc0(previous->payload, &DAT_1412df4e0, true);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, previous, 0);
        }
    }
    return self;
}
}   // namespace f4m_1412dd0d0

// @f4 0x1412dd470
namespace f4m_1412dd470 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Shared state with an intrusive count in its first field; torn down by FUN_1412dc7f0.
struct SharedState
{
    volatile long refCount;
};

void FUN_1412dc7f0(SharedState* state);

// Handle onto a shared state plus a cached pointer into it.
struct StateHandle
{
    uint64_t unk00;
    SharedState* state;  // 0x08
    void* cached;        // 0x10

    ~StateHandle()
    {
        SharedState* shared = state;
        cached = 0;
        if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        {
            FUN_1412dc7f0(shared);
            GameHeapFree(shared);
        }
    }

    StateHandle* FUN_1412dd470(uint32_t flags);
};

// Deleting destructor: releases the shared state and frees the handle when asked to.
StateHandle* StateHandle::FUN_1412dd470(uint32_t flags)
{
    this->~StateHandle();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1412dd470

// @f4 0x1412dd520
namespace f4m_1412dd520 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1412dc130(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1412dd520(void* apArg1, int apArg2)
{
    FUN_1412dc130(apArg1, apArg2);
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
}   // namespace f4m_1412dd520

// @f4 0x1412dd580
namespace f4m_1412dd580 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1412dc1a0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1412dd580(void* apArg1, int apArg2)
{
    FUN_1412dc1a0(apArg1, apArg2);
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
}   // namespace f4m_1412dd580

// @f4 0x1412dd5e0
namespace f4m_1412dd5e0 {
class MemoryManager;

struct SharedScriptStorage1412dd5e0 {
    volatile long referenceCount;
};

struct SharedScriptStorageOwner1412dd5e0 {
    void* unknown00;
    SharedScriptStorage1412dd5e0* storage;
    void* value;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_1412dc8d0(SharedScriptStorage1412dd5e0* storage);
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// src: reasoned name from dropping shared script storage and optionally freeing its owner.
SharedScriptStorageOwner1412dd5e0* DestroySharedScriptStorageOwner_1412dd5e0(SharedScriptStorageOwner1412dd5e0* owner, uint32_t flags)
{
    SharedScriptStorage1412dd5e0* storage = owner->storage;
    owner->value = nullptr;
    if (storage && _InterlockedDecrement(&storage->referenceCount) == 0) {
        FUN_1412dc8d0(storage);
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
}   // namespace f4m_1412dd5e0

// @f4 0x1412dd690
namespace f4m_1412dd690 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1412dc270(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1412dd690(void* apArg1, int apArg2)
{
    FUN_1412dc270(apArg1, apArg2);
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
}   // namespace f4m_1412dd690

// @f4 0x1412dd6f0
namespace f4m_1412dd6f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1412dc2e0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1412dd6f0(void* apArg1, int apArg2)
{
    FUN_1412dc2e0(apArg1, apArg2);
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
}   // namespace f4m_1412dd6f0

// @f4 0x1412dd750
namespace f4m_1412dd750 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1412dc350(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1412dd750(void* apArg1, int apArg2)
{
    FUN_1412dc350(apArg1, apArg2);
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
}   // namespace f4m_1412dd750

// @f4 0x1412dd7b0
namespace f4m_1412dd7b0 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_141b0f450(unsigned char* cbuffer, unsigned* initFence);
void FUN_141b0f2e0(unsigned char* cbuffer, void* block, bool aligned);

namespace GameScript {
namespace FragmentSystem {
struct SceneFragments {
    volatile long m_uiRefCount;
};
} // namespace FragmentSystem
} // namespace GameScript

template <class T>
struct BSTSmartPointerIntrusiveRefCount {};

template <class T>
struct BSTSmartPointer {
    T* pPtr;
};

template <class TKey, class TValue>
struct BSTScatterTableDefaultKVStorage {
    TKey Key;
    TValue Value;
};

template <class TKey, class TValue, template <class, class> class TStorage>
struct BSTScatterTableEntry : TStorage<TKey, TValue> {
    BSTScatterTableEntry* pNext;
};

typedef BSTSmartPointer<GameScript::FragmentSystem::SceneFragments> SceneFragmentsPtr;
typedef BSTScatterTableDefaultKVStorage<unsigned int, SceneFragmentsPtr> SceneFragmentsStorage;
typedef BSTScatterTableEntry<unsigned int, SceneFragmentsPtr, BSTScatterTableDefaultKVStorage> SceneFragmentsEntry;

void FUN_1412dca40(GameScript::FragmentSystem::SceneFragments* pPtr);

// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::FragmentSystem::SceneFragments,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'  // src: PDB 1.10.155
SceneFragmentsEntry* FUN_1412dd7b0(SceneFragmentsEntry* entry, int flags)
{
    GameScript::FragmentSystem::SceneFragments* pPtr = entry->Value.pPtr;
    entry->pNext = nullptr;

    if (pPtr != nullptr && _InterlockedDecrement(&pPtr->m_uiRefCount) == 0)
    {
        FUN_1412dca40(pPtr);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, pPtr, false);
    }

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, entry, false);
    }

    return entry;
}
}   // namespace f4m_1412dd7b0

// @f4 0x1412dd860
namespace f4m_1412dd860 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

struct Object1412dd860;

void FUN_1412dc420(Object1412dd860* object);

// Deleting destructor: destroys the object and frees it when asked to.
Object1412dd860* FUN_1412dd860(Object1412dd860* object, uint32_t flags)
{
    FUN_1412dc420(object);
    if (flags & 1)
        FUN_141b0f2e0(GetMemoryManager(), object, false);
    return object;
}
}   // namespace f4m_1412dd860

// @f4 0x1412dd8c0
namespace f4m_1412dd8c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1412dc7f0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1412dd8c0(void* apArg1, int apArg2)
{
    FUN_1412dc7f0(apArg1, apArg2);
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
}   // namespace f4m_1412dd8c0

// @f4 0x1412dd920
namespace f4m_1412dd920 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*);

void* FUN_1412dd920(void* apArg1, int apArg2)
{
    FUN_141b41e60((char*)apArg1 + 0x10);
    FUN_141b41e60((char*)apArg1 + 8);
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
}   // namespace f4m_1412dd920

// @f4 0x1412dd990
namespace f4m_1412dd990 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1412dc8d0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1412dd990(void* apArg1, int apArg2)
{
    FUN_1412dc8d0(apArg1, apArg2);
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
}   // namespace f4m_1412dd990

// @f4 0x1412dd9f0
namespace f4m_1412dd9f0 {
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void DAT_1412df4e0(void* member);
void FUN_1412d9dc0(void* members, void (*destroy)(void*), bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

void* FUN_1412dd9f0(ManagedObject* object, uint32_t flags)
{
    FUN_1412d9dc0(object->members, DAT_1412df4e0, true);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1412dd9f0

// @f4 0x1412dda60
namespace f4m_1412dda60 {
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void DAT_1412df4f0(void* member);
void FUN_1412d9ee0(void* members, void (*destroy)(void*), bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

void* FUN_1412dda60(ManagedObject* object, uint32_t flags)
{
    FUN_1412d9ee0(object->members, DAT_1412df4f0, true);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1412dda60

// @f4 0x1412ddad0
namespace f4m_1412ddad0 {
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void DAT_1412df4e0(void* member);
void FUN_1412d9dc0(void* members, void (*destroy)(void*), bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

void* FUN_1412ddad0(ManagedObject* object, uint32_t flags)
{
    FUN_1412d9dc0(object->members, DAT_1412df4e0, true);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1412ddad0

// @f4 0x1412ddb40
namespace f4m_1412ddb40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1412dca40(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1412ddb40(void* apArg1, int apArg2)
{
    FUN_1412dca40(apArg1, apArg2);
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
}   // namespace f4m_1412ddb40

// @f4 0x1412ddba0
namespace f4m_1412ddba0 {
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void DAT_1412df4e0(void* member);
void FUN_1412d9dc0(void* members, void (*destroy)(void*), bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

void* FUN_1412ddba0(ManagedObject* object, uint32_t flags)
{
    FUN_1412d9dc0(object->members, DAT_1412df4e0, true);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1412ddba0

// @f4 0x1412ddca0
namespace f4m_1412ddca0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1412ddca0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1412ddca0

// @f4 0x1412ddcf0
namespace f4m_1412ddcf0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1412ddcf0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1412ddcf0

// @f4 0x1412ddd40
namespace f4m_1412ddd40 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1412ddd40(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1412ddd40

// @f4 0x1412ddd90
namespace f4m_1412ddd90 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1412ddd90(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1412ddd90

// @f4 0x1412ddde0
namespace f4m_1412ddde0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1412ddde0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1412ddde0

// @f4 0x1412dde30
namespace f4m_1412dde30 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1412dde30(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1412dde30

// @f4 0x1412dde80
namespace f4m_1412dde80 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1412dde80(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1412dde80

// @f4 0x1412dded0
namespace f4m_1412dded0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1412dded0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1412dded0

// @f4 0x1412ddf20
namespace f4m_1412ddf20 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1412ddf20(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1412ddf20
