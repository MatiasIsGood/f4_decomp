// src/f4staging/f4blk_1402b0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <cstring>
#include <string.h>

// @f4 0x1402bd0f0
namespace f4m_1402bd0f0 {
// A reference-counted object that deletes itself through its second virtual function.
struct RefObject1402bd0f0 {
    virtual void Unknown00();
    virtual void DeleteThis();

    long refCount;
};

// A counted reference; dropping the last one deletes the object.
struct RefPointer1402bd0f0 {
    ~RefPointer1402bd0f0();

    RefObject1402bd0f0* object;
};

RefPointer1402bd0f0::~RefPointer1402bd0f0()
{
    RefObject1402bd0f0* released = object;
    if (released && _InterlockedDecrement(&released->refCount) == 0)
        released->DeleteThis();
}
}   // namespace f4m_1402bd0f0

// @f4 0x1402bd110
namespace f4m_1402bd110 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

extern "C" TargetStruct* FUN_1402bd110(TargetStruct* dest, TargetStruct* src)
{
    dest->unk00 = src->unk00;
    dest->unk04 = src->unk04;
    dest->unk08 = src->unk08;

    return dest;
}
}   // namespace f4m_1402bd110

// @f4 0x1402bd130
namespace f4m_1402bd130 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

extern "C" TargetStruct* FUN_1402bd130(TargetStruct* dest, TargetStruct* src)
{
    dest->unk00 = src->unk00;
    dest->unk04 = src->unk04;
    dest->unk08 = src->unk08;

    return dest;
}
}   // namespace f4m_1402bd130

// @f4 0x1402bd150
namespace f4m_1402bd150 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_1402bd150(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1402bd150

// @f4 0x1402bd190
namespace f4m_1402bd190 {
struct RefCountedObject {
    virtual ~RefCountedObject();
    virtual void DeleteThis();

    volatile long referenceCount;
};

struct ObjectPtr {
    RefCountedObject* pointer;

    ObjectPtr& FUN_1402bd190(const ObjectPtr& source);
};

ObjectPtr& ObjectPtr::FUN_1402bd190(const ObjectPtr& source)
{
    RefCountedObject* replacement = source.pointer;
    RefCountedObject* previous = pointer;
    if (previous != replacement) {
        if (replacement)
            _InterlockedIncrement(&replacement->referenceCount);
        pointer = replacement;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0)
            previous->DeleteThis();
    }
    return *this;
}
}   // namespace f4m_1402bd190

// @f4 0x1402bd1d0
namespace f4m_1402bd1d0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_1402bd1d0(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1402bd1d0

// @f4 0x1402bd210
namespace f4m_1402bd210 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_1402bd210(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1402bd210

// @f4 0x1402bd270
namespace f4m_1402bd270 {
void FUN_141b41ed0(void* apThis);

void* FUN_1402bd270(void* apThis)
{
	FUN_141b41ed0(apThis);
	return apThis;
}
}   // namespace f4m_1402bd270

// @f4 0x1402bd290
namespace f4m_1402bd290 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_1402bd290(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1402bd290

// @f4 0x1402bd2d0
namespace f4m_1402bd2d0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// A reference-counted pointer and a pointer-sized value; FUN_1402bd2d0 is its copy assignment: the pointer as a counted
// assignment written out (new reference taken before the old one is dropped), then the value.
struct PointerWithValuebd2d0
{
	NiPointer<NiRefObject> m_object;  // 00
	void*                  m_value;   // 08

	PointerWithValuebd2d0& FUN_1402bd2d0(const PointerWithValuebd2d0& a_source);
};

PointerWithValuebd2d0& PointerWithValuebd2d0::FUN_1402bd2d0(const PointerWithValuebd2d0& a_source)
{
	NiRefObject* object = a_source.m_object.m_object;
	NiRefObject* old = m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_value = a_source.m_value;
	return *this;
}
}   // namespace f4m_1402bd2d0

// @f4 0x1402bd320
namespace f4m_1402bd320 {
void FUN_141b41ed0(void*);
void* FUN_1402bd320(void* apArg1, void* apArg2)
{
    FUN_141b41ed0(apArg1);
    void* value = *(void**)((uintptr_t)apArg2 + 8);
    *(void**)((uintptr_t)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_1402bd320

// @f4 0x1402bd440
namespace f4m_1402bd440 {
uint64_t FUN_1402bd440(const unsigned char* object)
{
    return *reinterpret_cast<const uint64_t*>(object);
}
}   // namespace f4m_1402bd440

// @f4 0x1402bd450
namespace f4m_1402bd450 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402bd450 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1402bd450(Owner_1402bd450* p) { return p->value; }
}   // namespace f4m_1402bd450

// @f4 0x1402bd460
namespace f4m_1402bd460 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402bd460 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1402bd460(Owner_1402bd460* p) { return p->value; }
}   // namespace f4m_1402bd460

// @f4 0x1402bd470
namespace f4m_1402bd470 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402bd470 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1402bd470(Owner_1402bd470* p) { return p->value; }
}   // namespace f4m_1402bd470

// @f4 0x1402bd480
namespace f4m_1402bd480 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402bd480 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1402bd480(Owner_1402bd480* p) { return p->value; }
}   // namespace f4m_1402bd480

// @f4 0x1402bd490
namespace f4m_1402bd490 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402bd490 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1402bd490(Owner_1402bd490* p) { return p->value; }
}   // namespace f4m_1402bd490

// @f4 0x1402bd4a0
namespace f4m_1402bd4a0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402bd4a0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1402bd4a0(Owner_1402bd4a0* p) { return p->value; }
}   // namespace f4m_1402bd4a0

// @f4 0x1402bd4b0
namespace f4m_1402bd4b0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402bd4b0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1402bd4b0(Owner_1402bd4b0* p) { return p->value; }
}   // namespace f4m_1402bd4b0

// @f4 0x1402bd4c0
namespace f4m_1402bd4c0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402bd4c0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1402bd4c0(Owner_1402bd4c0* p) { return p->value; }
}   // namespace f4m_1402bd4c0

// @f4 0x1402bd4d0
namespace f4m_1402bd4d0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402bd4d0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1402bd4d0(Owner_1402bd4d0* p) { return p->value; }
}   // namespace f4m_1402bd4d0

// @f4 0x1402bd4e0
namespace f4m_1402bd4e0 {
struct Object {
    uintptr_t value;
};

uintptr_t FUN_1402bd4e0(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_1402bd4e0

// @f4 0x1402bd4f0
namespace f4m_1402bd4f0 {
struct Object {
    uintptr_t value;
};

uintptr_t FUN_1402bd4f0(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_1402bd4f0

// @f4 0x1402bd500
namespace f4m_1402bd500 {
struct Object {
    uintptr_t value;
};

uintptr_t FUN_1402bd500(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_1402bd500

// @f4 0x1402bd510
namespace f4m_1402bd510 {
struct Object_1402bd510
{
    Object_1402bd510& FUN_1402bd510();

    uint64_t value; // 0x00
};

// Advances the value by 0xc0 and returns the object.
Object_1402bd510& Object_1402bd510::FUN_1402bd510()
{
    value += 0xc0;
    return *this;
}
}   // namespace f4m_1402bd510

// @f4 0x1402bd520
namespace f4m_1402bd520 {
struct Object {
    uintptr_t value;
};

uintptr_t FUN_1402bd520(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_1402bd520

// @f4 0x1402bd530
namespace f4m_1402bd530 {
// One block of a block chain; the next block follows the fixed-size payload.
// src: reasoned name (0x380-byte payload and a next link, as in BlockChain)
struct ChainBlock
{
    char payload[0x380];   // 0x000
    ChainBlock* next;      // 0x380
};

// A walk position: the current element and the block that holds it.
// src: reasoned name (BlockChain iterator)
struct ChainCursor
{
    char* pos;             // 0x00
    ChainBlock* block;     // 0x08
};

// Steps the cursor one element (0x38 bytes) forward, moving to the next block
// when the current one is exhausted.  src: reasoned name
ChainCursor* Advance(ChainCursor* cursor)
{
    ChainBlock* block = cursor->block;
    cursor->pos += 0x38;
    if (cursor->pos >= (char*)&block->next)
    {
        cursor->block = block->next;
        if (cursor->block != 0)
            cursor->pos = (char*)cursor->block;
    }
    return cursor;
}
}   // namespace f4m_1402bd530

// @f4 0x1402bd560
namespace f4m_1402bd560 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy38ToBoundary700(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x38;
    const uintptr_t end = chunk + 0x700;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace f4m_1402bd560

// @f4 0x1402bd590
namespace f4m_1402bd590 {
// Reasoned: a writer that stores a value through the pointer it holds (a visitor callback; always continues).
struct FUN_1402bd590_Writer
{
    void** target;
    bool FUN_1402bd590(void* unused, void* const* value);
};

bool FUN_1402bd590_Writer::FUN_1402bd590(void* unused, void* const* value)
{
    *target = *value;
    return true;
}
}   // namespace f4m_1402bd590

// @f4 0x1402bd5a0
namespace f4m_1402bd5a0 {
// Always reports the same state value.
int FUN_1402bd5a0()
{
    return 1;
}
}   // namespace f4m_1402bd5a0

// @f4 0x1402bd5b0
namespace f4m_1402bd5b0 {
// FUN_1402bd5b0: returns the constant 1.
// src: reasoned â€” immediate-return shape.
int FUN_1402bd5b0(void* self) { return 1; }
}   // namespace f4m_1402bd5b0

// @f4 0x1402bd5c0
namespace f4m_1402bd5c0 {
// Does nothing (an empty override or callback).
void FUN_1402bd5c0()
{
}
}   // namespace f4m_1402bd5c0

// @f4 0x1402bd5d0
namespace f4m_1402bd5d0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, FinalizeDismembermentData*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* FUN_1402bd5d0(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry::FUN_1402bd5d0(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_1402bd5d0

// @f4 0x1402bd620
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_1402bd620 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** FUN_1402bd620(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402bd620
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1402bd690
namespace f4m_1402bd690 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c496c8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1402bd690(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c496c8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1402bd690

// @f4 0x1402bd6e0
namespace f4m_1402bd6e0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1402bcc90(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1402bd6e0(void* object, uint32_t flags)
{
    FUN_1402bcc90(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402bd6e0

// @f4 0x1402bd740
namespace f4m_1402bd740 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_141b96670(void* object);

// src: RTTI (BSDismembermentLimbExtraData, vtable slot 0 is its scalar deleting destructor)
class BSDismembermentLimbExtraData
{
public:
	virtual ~BSDismembermentLimbExtraData() { FUN_141b96670(this); }

	void* FUN_1402bd740(unsigned int flags);
};

void* BSDismembermentLimbExtraData::FUN_1402bd740(unsigned int flags)
{
	this->BSDismembermentLimbExtraData::~BSDismembermentLimbExtraData();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1402bd740

// @f4 0x1402bd7a0
namespace f4m_1402bd7a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void* vf0(int);
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c6afd8[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b96670(void*);

void* FUN_1402bd7a0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142c6afd8;
    if (apArg1->m18 != 0)
    {
        apArg1->m18->vf0(1);
    }
    apArg1->m18 = 0;
    FUN_141b96670(apArg1);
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
}   // namespace f4m_1402bd7a0

// @f4 0x1402bd820
namespace f4m_1402bd820 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b41e60(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1402bd820(void* object, uint32_t flags)
{
    FUN_141b41e60(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402bd820

// @f4 0x1402bd880
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_1402bd880 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

uint8_t* FUN_1402bd880(uint8_t* object, unsigned int flags)
{
    NiRefObject* referenced = *reinterpret_cast<NiRefObject**>(object + 0x1f0);
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402bd880
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1402bd8f0
namespace f4m_1402bd8f0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1402afa50(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1402bd8f0(void* object, uint32_t flags)
{
    FUN_1402afa50(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402bd8f0

// @f4 0x1402bd950
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_1402bd950 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** FUN_1402bd950(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402bd950
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1402bd9c0
namespace f4m_1402bd9c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1402bce10(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1402bd9c0(void* object, uint32_t flags)
{
    FUN_1402bce10(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402bd9c0

// @f4 0x1402bda20
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_1402bda20 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** FUN_1402bda20(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402bda20
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1402bda90
namespace f4m_1402bda90 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140fdfa90(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1402bda90(void* object, uint32_t flags)
{
    FUN_140fdfa90(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402bda90

// @f4 0x1402bdb00
namespace f4m_1402bdb00 {
struct Form;

class BSTArrayHeapAllocator
{
public:
    Form** entries;
    uint32_t capacity;
};

template<class Allocator>
class BSTArrayAllocatorFunctor
{
public:
    explicit BSTArrayAllocatorFunctor(Allocator& source) : allocator(&source) {}

    virtual bool Allocate(uint32_t capacity, uint32_t elementSize);
    virtual bool Resize(uint32_t capacity, uint32_t preserveCount, uint32_t skipCount,
                        uint32_t copyOffset, uint32_t elementSize);

private:
    Allocator* allocator;
};

struct FormArray : BSTArrayHeapAllocator
{
    uint32_t size;
};

uint32_t FUN_141b10d80(uint32_t* size, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>* allocator,
                       uint32_t capacity, uint32_t elementSize);

uint32_t FUN_1402bdb00(FormArray* array, Form* const& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(*array);
    const uint32_t index = FUN_141b10d80(&array->size, &allocator, array->capacity, sizeof(Form*));
    if (index != uint32_t(-1))
    {
        Form** slot = array->entries + index;
        if (slot)
            *slot = value;
    }
    return index;
}
}   // namespace f4m_1402bdb00

// @f4 0x1402bdb60
namespace f4m_1402bdb60 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_1402bdb60(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_1402bdb60

// @f4 0x1402bdbc0
namespace f4m_1402bdbc0 {
extern void FUN_1402b8200(uint8_t*, uint32_t, uint32_t, const void*);
extern const void* const DAT_142c6b140[];

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertAlignedArrayValueOfSizeC0(uint8_t* fields, const void* value) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c6b140, fields};
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0xc0);
    if (index != UINT32_MAX) {
        FUN_1402b8200(fields, index, 1, value);
    }
    return index;
}
}   // namespace f4m_1402bdbc0

// @f4 0x1402bdc30
namespace f4m_1402bdc30 {
struct RefHolder_1402bdc30 {
    void* ptr;
    uint8_t flag;
};

struct RefSource_1402bdc30 {
    void* ptr;
    uint8_t flag;
};

struct RefCounted_1402bdc30 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t refCount;
};

struct RefContainer_1402bdc30 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t count;
};

RefHolder_1402bdc30* FUN_1402bffd0(RefContainer_1402bdc30* container);

uint32_t FUN_1402bdc30(RefContainer_1402bdc30* container, RefSource_1402bdc30* source)
{
    RefHolder_1402bdc30* holder = FUN_1402bffd0(container);
    if (holder) {
        holder->ptr = source->ptr;
        RefCounted_1402bdc30* counted = (RefCounted_1402bdc30*)source->ptr;
        if (counted)
            _InterlockedIncrement((long*)&counted->unk08);
        holder->ptr = counted;
        holder->flag = source->flag;
    }
    return container->count - 1;
}
}   // namespace f4m_1402bdc30

// @f4 0x1402bdc80
#pragma push_macro("BSTObjectArenaHeapAlloc_1402bdc80")
#pragma push_macro("BSTObjectArena_1402bdc80")
#pragma push_macro("HavokBodySaveLoad_1402bdc80")
namespace f4m_1402bdc80 {
// addr: 0x1402bdc80
// src: public symbol PC_PDB_2019 0x1402bdc80
// BSTObjectArena<HavokBodySaveLoad,BSTObjectArenaHeapAlloc,16>::Add
// Shared/TempEffects/BSDismember.cpp
// Reserves a slot in the arena, copy-constructs the element into it and
// returns the index of the new element.

struct NiPoint3_1402bdc80
{
    float x;    // +0x00
    float y;    // +0x04
    float z;    // +0x08

    NiPoint3_1402bdc80(const NiPoint3_1402bdc80& arOther)
        : x(arOther.x), y(arOther.y), z(arOther.z) // member-wise copy
    { }
};

struct NiQuaternion_1402bdc80
{
    float w;    // +0x00
    float x;    // +0x04
    float y;    // +0x08
    float z;    // +0x0C

    NiQuaternion_1402bdc80(const NiQuaternion_1402bdc80& arOther)
        : w(arOther.w), x(arOther.x), y(arOther.y), z(arOther.z) // member-wise copy
    { }
};

#define HavokBodySaveLoad_1402bdc80 HavokBodySaveLoad
struct HavokBodySaveLoad_1402bdc80
{
    NiPoint3_1402bdc80 Pos;              // +0x00
    NiQuaternion_1402bdc80 Rot;          // +0x0C
    NiPoint3_1402bdc80 LinVel;           // +0x1C
    NiPoint3_1402bdc80 AngVel;           // +0x28
    char cFlags;                         // +0x34
    bool bComponentWritten[3];           // +0x35

    static void* operator new(unsigned __int64, void* apWhere) // placement
    { return apWhere; }
    static void operator delete(void*, void*) // placement
    { }
};

#define BSTObjectArenaHeapAlloc_1402bdc80 BSTObjectArenaHeapAlloc
struct BSTObjectArenaHeapAlloc_1402bdc80
{
};

#define BSTObjectArena_1402bdc80 BSTObjectArena
template <class T, class Alloc, int PageSize>
class BSTObjectArena_1402bdc80
{
    friend unsigned int FUN_1402bdc80(BSTObjectArena_1402bdc80<HavokBodySaveLoad_1402bdc80, BSTObjectArenaHeapAlloc_1402bdc80, 16>* apThis, const HavokBodySaveLoad_1402bdc80& arElem);

private:
    void* Reserve();

    char pad00[0x20];       // +0x00
    char* pCurrAddPos;      // +0x20
    char* pCurrHeadPos;     // +0x28
    unsigned int Size;      // +0x30
};

typedef BSTObjectArena_1402bdc80<HavokBodySaveLoad_1402bdc80, BSTObjectArenaHeapAlloc_1402bdc80, 16> Arena_1402bdc80;

unsigned int FUN_1402bdc80(Arena_1402bdc80* apThis, const HavokBodySaveLoad_1402bdc80& arElem)
{
    new (apThis->Reserve()) HavokBodySaveLoad_1402bdc80(arElem);
    return apThis->Size - 1;
}
}   // namespace f4m_1402bdc80
#pragma pop_macro("BSTObjectArenaHeapAlloc_1402bdc80")
#pragma pop_macro("BSTObjectArena_1402bdc80")
#pragma pop_macro("HavokBodySaveLoad_1402bdc80")

// @f4 0x1402bdd20
namespace f4m_1402bdd20 {
void* FUN_1402c0180(void*, void*);

int FUN_1402bdd20(void* apArg1, void* apArg2)
{
    void* result = FUN_1402c0180(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace f4m_1402bdd20

// @f4 0x1402bdd50
namespace f4m_1402bdd50 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock-free ring of 256 pointers with separate reserve and publish cursors.
struct LockFreePointerRing {
    void* slots[256];
    char pad800[0x80];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
    char pad904[0x7c];
    volatile long reserveIndex;
};

// src: reasoned name (reserves a slot, stores the item, then advances the publish cursor over filled slots)
void PushPointer_1402bdd50(LockFreePointerRing* ring, void* item)
{
    long reserved = ring->reserveIndex;
    for (;;) {
        if (((ring->readIndex ^ (reserved + 1)) & 0xff) == 0) {
            Sleep(0);
            reserved = ring->reserveIndex;
            continue;
        }
        if (_InterlockedCompareExchange(&ring->reserveIndex, reserved + 1, reserved) == reserved) {
            break;
        }
        reserved = ring->reserveIndex;
    }
    ring->slots[reserved & 0xff] = item;
    long published = ring->publishIndex;
    while (ring->slots[published & 0xff]) {
        if (ring->publishIndex == ring->reserveIndex) {
            break;
        }
        if (_InterlockedCompareExchange(&ring->publishIndex, published + 1, published) != published) {
            break;
        }
        published = ring->publishIndex;
    }
}
}   // namespace f4m_1402bdd50

// @f4 0x1402bde10
namespace f4m_1402bde10 {
// addr: 0x1402bde10
// src: reasoned from disassembly and shared BSTArray RTTI

struct Obj_1402bde10 { uint8_t pad[8]; long refs; };
struct Group_1402bde10 : public BSTArrayHeapAllocator { BSTArrayBase base; };
struct Extra_1402bde10 { uint8_t pad[0x18]; Group_1402bde10 groups[1]; };

void FUN_1402bde10(Extra_1402bde10* self, int32_t limb, Obj_1402bde10* obj)
{
    Group_1402bde10* g = &self->groups[limb];
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(g);
    uint32_t index = g->base.AddUninitialized(functor, g->capacity, 8);
    if (index != 0xffffffff) {
        Obj_1402bde10** slot = (Obj_1402bde10**)g->data + index;
        if (slot) {
            *slot = obj;
            if (obj) _InterlockedIncrement(&obj->refs);
        }
    }
}
}   // namespace f4m_1402bde10

// @f4 0x1402bde80
namespace f4m_1402bde80 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FUN_1402bde80(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_1402bde80

// @f4 0x1402bdec0
namespace f4m_1402bdec0 {
struct NiNode;  // NiNode
class ScrapHeap;

// BSTArray<NiNode*, BSScrapArrayAllocator>
struct NiNodePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiNodePtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiNode*));
}
}   // namespace f4m_1402bdec0

// @f4 0x1402bdf00
namespace f4m_1402bdf00 {
extern const void* const DAT_142c6b140[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSizeC0(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c6b140, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0xc0);
}
}   // namespace f4m_1402bdf00

// @f4 0x1402bdf40
namespace f4m_1402bdf40 {
struct NiPointerBSSubIndexTriShape;  // NiPointer<BSSubIndexTriShape>

// BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator>
struct NiPointerBSSubIndexTriShapeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSSubIndexTriShapeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSSubIndexTriShape>) */);
}
}   // namespace f4m_1402bdf40

// @f4 0x1402bdf80
namespace f4m_1402bdf80 {
struct BoundObject
{
    virtual ~BoundObject();
    virtual void DeleteThis();

    long references;
};

struct BindingSlots
{
    BoundObject* objects[6];
    void* contexts[7];
};

struct ObjectBinding
{
    BoundObject* object;
    void* context;

    void FUN_1402bdf80(const BindingSlots& source, uint32_t index);
};

void ObjectBinding::FUN_1402bdf80(const BindingSlots& source, uint32_t index)
{
    BoundObject* previous = object;
    if (previous && !_InterlockedDecrement(&previous->references))
        previous->DeleteThis();

    memcpy_s(&object, sizeof(object), &source.objects[index], sizeof(object));
    context = source.contexts[index + 1];
}
}   // namespace f4m_1402bdf80

// @f4 0x1402bdfe0
namespace f4m_1402bdfe0 {
struct EntryPair
{
    uint64_t key;
    uint64_t value;
};

struct EntryTable
{
    uint64_t keys[6];
    uint64_t values[7];
};

void FUN_141b41e60(EntryPair* entry);

void FUN_1402bdfe0(EntryPair* entry, const EntryTable* table, uint32_t index)
{
    FUN_141b41e60(entry);
    memcpy_s(&entry->key, sizeof(entry->key), &table->keys[index], sizeof(entry->key));
    entry->value = table->values[index + 1];
}
}   // namespace f4m_1402bdfe0
