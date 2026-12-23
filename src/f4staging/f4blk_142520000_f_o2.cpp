// src/f4staging/f4blk_142520000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14252f020
namespace f4m_14252f020 {
// FUN_14252f020: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_14252f020 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_14252f020 {
    void FUN_14252f020();

    SmallArrayAllocator_14252f020 allocator;  // 00
    BSTArrayBase              base;       // 30
};

void SmallArray_14252f020::FUN_14252f020()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_14252f020

// @f4 0x14252f070
namespace f4m_14252f070 {
// FUN_14252f070: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_14252f070 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_14252f070 {
    void FUN_14252f070();

    SmallArrayAllocator_14252f070 allocator;  // 00
    BSTArrayBase              base;       // 30
};

void SmallArray_14252f070::FUN_14252f070()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_14252f070

// @f4 0x14252f110
namespace f4m_14252f110 {
class MovementAgent;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<MovementPathManagerAgentStaticAvoider, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementPathManagerAgentStaticAvoider_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_14252f110

// @f4 0x14252f160
namespace f4m_14252f160 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_14252f160(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_14252f160(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14252f160

// @f4 0x14252f1b0
namespace f4m_14252f1b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_14252f1b0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_14252f1b0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14252f1b0

// @f4 0x14252f200
namespace f4m_14252f200 {
class MovementAgent;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementPathManagerAgentStaticAvoider_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_14252f200

// @f4 0x14252f250
namespace f4m_14252f250 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_1424ef0d0(void* object);

// src: RTTI (IMovementQueryStaticAvoider, vtable slot 0 is its scalar deleting destructor)
class IMovementQueryStaticAvoider
{
public:
	virtual ~IMovementQueryStaticAvoider() { FUN_1424ef0d0(this); }

	void* FUN_14252f250(unsigned int flags);
};

void* IMovementQueryStaticAvoider::FUN_14252f250(unsigned int flags)
{
	this->IMovementQueryStaticAvoider::~IMovementQueryStaticAvoider();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14252f250

// @f4 0x14252f2b0
namespace f4m_14252f2b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_1424ef0d0(void* object);

// src: RTTI (IMovementSetStaticAvoider, vtable slot 0 is its scalar deleting destructor)
class IMovementSetStaticAvoider
{
public:
	virtual ~IMovementSetStaticAvoider() { FUN_1424ef0d0(this); }

	void* FUN_14252f2b0(unsigned int flags);
};

void* IMovementSetStaticAvoider::FUN_14252f2b0(unsigned int flags)
{
	this->IMovementSetStaticAvoider::~IMovementSetStaticAvoider();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14252f2b0

// @f4 0x14252f310
namespace f4m_14252f310 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14252e230(void*, int);

void* FUN_14252f310(void* apArg1, int apArg2)
{
    FUN_14252e230(apArg1, apArg2);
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
}   // namespace f4m_14252f310

// @f4 0x14252f370
namespace f4m_14252f370 {
template <unsigned int N> class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heap;
        char local[N];
    };
};

struct NineFloatEntry {
    float values[9];
};

struct NineFloatEntryArray : BSTSmallArrayHeapAllocator<0x24>, BSTArrayBase {
    NineFloatEntry* GetData() {
        return (capacity & 0x80000000) ? reinterpret_cast<NineFloatEntry*>(local) : static_cast<NineFloatEntry*>(heap);
    }

    uint32_t FUN_14252f370(const NineFloatEntry& entry);
};

// Appends a copy of the entry and returns its index.
uint32_t NineFloatEntryArray::FUN_14252f370(const NineFloatEntry& entry) {
    uint32_t currentCapacity = capacity & 0x7FFFFFFF;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x24> > functor(this);
    uint32_t index = AddUninitialized(functor, currentCapacity, sizeof(NineFloatEntry));
    new (GetData() + index) NineFloatEntry(entry);
    return index;
}
}   // namespace f4m_14252f370

// @f4 0x14252f420
namespace f4m_14252f420 {
extern const void* const DAT_142e09e08[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendInlineEntryOfSize24(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields) & 0x7fffffff;
    const void* callback[] = {DAT_142e09e08, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x30)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x24);
}
}   // namespace f4m_14252f420

// @f4 0x14252f460
namespace f4m_14252f460 {
// FUN_14252f460: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_14252f460 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
};

struct SmallArray_14252f460 {
    void FUN_14252f460(bool a_freeMemory);

    SmallArrayAllocator_14252f460 allocator;  // 00
    BSTArrayBase              base;       // 30
};

void SmallArray_14252f460::FUN_14252f460(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_14252f460

// @f4 0x14252f4b0
namespace f4m_14252f4b0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementAgent;

class MovementPathManagerAgentStaticAvoider;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementAgent* FUN_14252e1a0(void* memory);  // MovementPathManagerAgentStaticAvoider's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent>'s vtable, shared by the factory classes built on it). Makes a new MovementPathManagerAgentStaticAvoider on the
// engine heap for this creator.
MovementAgent* Create(BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xc8, 0, false);
    if (memory) {
        return FUN_14252e1a0(memory);
    }
    return 0;
}
}   // namespace f4m_14252f4b0

// @f4 0x14252f500
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_14252f500 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void FUN_14252f500(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace f4m_14252f500
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x14252f520
namespace f4m_14252f520 {
// Does nothing (an empty override or callback).
void FUN_14252f520()
{
}
}   // namespace f4m_14252f520

// @f4 0x14252f530
namespace f4m_14252f530 {
struct Getter14252f530 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    int f30;
    unsigned char value34;
};

unsigned char FUN_14252f530(Getter14252f530* self) {
    return self->value34;
}
}   // namespace f4m_14252f530

// @f4 0x14252f540
namespace f4m_14252f540 {
struct Obj {
    char m_pad[0x20];
    float m_value;
};

float FUN_14252f540(Obj* self) { return self->m_value; }
}   // namespace f4m_14252f540

// @f4 0x14252f550
namespace f4m_14252f550 {
struct Obj {
    char m_pad[0x28];
    float m_value;
};

float FUN_14252f550(Obj* self) { return self->m_value; }
}   // namespace f4m_14252f550

// @f4 0x14252f560
namespace f4m_14252f560 {
struct RecordReader
{
    virtual void Reset();
    virtual void ReadFloat(float* value);
    virtual void ReadFlags(uint32_t* value);
    virtual void ReadIndex(uint32_t* value);
    virtual void ReadCount(uint32_t* count);
};

struct Sample
{
    float values[9];
};

struct SampleBuffer
{
    uint32_t storageFlags;
    union
    {
        Sample* heap;
        Sample inlineSamples[1];
    };

    Sample* Data()
    {
        return (storageFlags & 0x80000000) ? inlineSamples : heap;
    }

    Sample& operator[](uint32_t index)
    {
        return Data()[index];
    }
};

bool FUN_14252f620(SampleBuffer* samples, uint32_t count);
void FUN_1425196a0(Sample* sample, RecordReader* reader);

bool FUN_14252f560(RecordReader* reader, SampleBuffer* samples)
{
    uint32_t count;
    reader->ReadCount(&count);
    FUN_14252f620(samples, count);
    for (uint32_t index = 0; index < count; ++index)
        FUN_1425196a0(&(*samples)[index], reader);
    return true;
}
}   // namespace f4m_14252f560

// @f4 0x14252f600
namespace f4m_14252f600 {
void FUN_1425196a0(void *value, void *object);

bool FUN_14252f600(void *object, void *value) {
  FUN_1425196a0(value, object);
  return true;
}
}   // namespace f4m_14252f600

// @f4 0x14252f620
namespace f4m_14252f620 {
struct BSPathingAvoidNode;  // BSPathingAvoidNode

// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Allocate  // src: modding community (Buffout 4 PDB)
    bool FUN_141b119a0(uint32_t count, uint32_t itemSize, uint32_t localSize);
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool FUN_141b11a60(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Allocate(uint32_t count, uint32_t itemSize) { return FUN_141b119a0(count, itemSize, LocalSize); }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
    {
        return FUN_141b11a60(minCount, frontCount, shiftCount, backCount, itemSize, LocalSize);
    }

    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<BSPathingAvoidNode, BSTSmallArrayHeapAllocator<36>>
struct BSPathingAvoidNodeArraySmall36 : BSTSmallArrayHeapAllocator<36>, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSPathingAvoidNodeArraySmall36::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (GetData()) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else {
        uint32_t capacity = GetCapacity();
        if (newSize > capacity) {
            if (capacity == 0) {
                result = Allocate(newSize, 36  /* sizeof(BSPathingAvoidNode) */);
            } else {
                result = Reallocate(newSize, size, 0, 0, 36  /* sizeof(BSPathingAvoidNode) */);
            }
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_14252f620

// @f4 0x14252f6d0
namespace f4m_14252f6d0 {
struct Element_14252f6d0
{
    char data[0x24];
};

class Stream_14252f6d0
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void Reserve(uint32_t count);   // 0x20

    bool FUN_14252f6d0(void* array);
};

struct SmallArray_14252f6d0
{
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    uint32_t pad04;
    void* external;             // 0x08 (or inline storage)
    char inlineRest[0x30 - 0x10];
    uint32_t size;              // 0x30

};

void FUN_142519600(Element_14252f6d0* element, Stream_14252f6d0* stream) throw();

bool Stream_14252f6d0::FUN_14252f6d0(void* arrayPtr)
{
    SmallArray_14252f6d0* array = (SmallArray_14252f6d0*)arrayPtr;
    uint32_t count = array->size;
    Reserve(count);
    for (uint32_t i = 0; i < count; ++i) {
        void* base = array->isLocal ? (void*)&array->external : array->external;
        FUN_142519600(&((Element_14252f6d0*)base)[i], this);
    }
    return true;
}
}   // namespace f4m_14252f6d0

// @f4 0x14252f760
namespace f4m_14252f760 {
// src: reasoned name

void FUN_142519600(void*, void*);

bool FUN_14252f760(char* rcx, char* rdx)
{
    FUN_142519600(rdx, rcx);
    return 1;
}
}   // namespace f4m_14252f760

// @f4 0x14252f780
namespace f4m_14252f780 {
struct FixedString { const char* data; };
struct FactoryDispatch;
struct Creator { const FactoryDispatch* dispatch; };
struct Entry { FixedString key; Creator* value; Entry* next; };
struct Registry {
    unsigned flags, capacity, freeCount, lastFree;
    Entry* sentinel;
    Entry local[64];
    Entry* entries;
};
struct OverwriteExisting {};
struct Manager { void* dispatch; Registry factories; };

extern void FUN_141b41d40(FixedString*, const char*);
extern int FUN_142936bcc(void (*)());
extern Manager* FUN_140282470();
extern void FUN_141b10830(unsigned*, const char*, unsigned);
extern bool FUN_1402816e0(Registry*, Entry*, unsigned, const FixedString*, Creator* const*, const OverwriteExisting&);
extern void FUN_140282630(Registry*);
extern void FUN_1424e6dc0(unsigned char, const FixedString*);
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern unsigned DAT_1465949e0;
extern FixedString DAT_1465949a8;
extern unsigned DAT_1465949b0;
extern Creator DAT_1465949d8;
extern const FactoryDispatch DAT_143032828, DAT_143032868;
extern void FUN_142c03070();
extern void FUN_142c03040();
extern FixedString DAT_1465949b8;
extern unsigned DAT_1465949c0;
extern Creator DAT_1465949e8;
extern const FactoryDispatch DAT_1430328a8, DAT_1430328e8;
extern void FUN_142c03080();
extern void FUN_142c03050();
extern FixedString DAT_1465949c8;
extern unsigned DAT_1465949d0;
extern Creator DAT_1465949f0;
extern const FactoryDispatch DAT_143032928, DAT_143032968;
extern void FUN_142c03090();
extern void FUN_142c03060();

inline void registerFactory(const FixedString* name, Creator* const& creator) {
    Registry* registry = &FUN_140282470()->factories;
    unsigned hash;
    FUN_141b10830(&hash, name->data, 0);
    unsigned keyHash = hash;
    OverwriteExisting overwrite;
    while (!FUN_1402816e0(registry, registry->entries, keyHash, name, &creator, overwrite))
        FUN_140282630(registry);
}

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned category) : previous(DAT_146a8c9c0) {
        DAT_146a8c9c0 = category;
    }
    void restore() const { DAT_146a8c9c0 = previous; }
};

void FUN_14252f780() {
    MemoryContext context(76);
    if (!(DAT_1465949e0 & 1)) {
        DAT_1465949e0 |= 1;
        if (!(DAT_1465949b0 & 1)) {
            DAT_1465949b0 |= 1;
            FUN_141b41d40(&DAT_1465949a8, "Angle Controller");
            FUN_142936bcc(FUN_142c03070);
        }
        DAT_1465949d8.dispatch = &DAT_143032828;
        registerFactory(&DAT_1465949a8, &DAT_1465949d8);
        DAT_1465949d8.dispatch = &DAT_143032868;
        FUN_1424e6dc0(2, &DAT_1465949a8);
        FUN_142936bcc(FUN_142c03040);
    }
    if (!(DAT_1465949e0 & 2)) {
        DAT_1465949e0 |= 2;
        if (!(DAT_1465949c0 & 1)) {
            DAT_1465949c0 |= 1;
            FUN_141b41d40(&DAT_1465949b8, "Large Delta Idle");
            FUN_142936bcc(FUN_142c03080);
        }
        DAT_1465949e8.dispatch = &DAT_1430328a8;
        registerFactory(&DAT_1465949b8, &DAT_1465949e8);
        DAT_1465949e8.dispatch = &DAT_1430328e8;
        FUN_1424e6dc0(6, &DAT_1465949b8);
        FUN_142936bcc(FUN_142c03050);
    }
    if (!(DAT_1465949e0 & 4)) {
        DAT_1465949e0 |= 4;
        if (!(DAT_1465949d0 & 1)) {
            DAT_1465949d0 |= 1;
            FUN_141b41d40(&DAT_1465949c8, "Translation Controller");
            FUN_142936bcc(FUN_142c03090);
        }
        DAT_1465949f0.dispatch = &DAT_143032928;
        registerFactory(&DAT_1465949c8, &DAT_1465949f0);
        DAT_1465949f0.dispatch = &DAT_143032968;
        FUN_1424e6dc0(9, &DAT_1465949c8);
        FUN_142936bcc(FUN_142c03060);
    }
    context.restore();
}
}   // namespace f4m_14252f780

// @f4 0x14252fb10
namespace f4m_14252fb10 {
struct Self_14252fb10 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual uint32_t Read(uint32_t* value);
};

// Reads one 32-bit value through the object's fifth virtual function and stores it into *out; returns what the read reports.
uint32_t FUN_14252fb10(Self_14252fb10* object, uint32_t* out)
{
    uint32_t value;
    uint32_t result = object->Read(&value);
    *out = value;
    return result;
}
}   // namespace f4m_14252fb10

// @f4 0x14252fb30
namespace f4m_14252fb30 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source14252fb30 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* FUN_14252fb30(Source14252fb30* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_14252fb30

// @f4 0x14252fb50
namespace f4m_14252fb50 {
// Forward declarations of vftables // src: PDB 1.10.155
extern const void *DAT_143032828[];
extern const void *DAT_143032848[];

// Forward declarations of callees // src: PDB 1.10.155
struct BSTFactoryManager; // src: reasoned
struct BSFixedString; // src: reasoned
BSTFactoryManager *__fastcall FUN_140282470(void);
void __fastcall FUN_140282840(void *scatterTable, const BSFixedString *identifier, const void **creatorPtr);

// AutoRegisterCreator constructor // src: PDB 1.10.155
struct AutoRegisterCreator { // src: reasoned
    const void *__vftable;
};

AutoRegisterCreator *__fastcall FUN_14252fb50( // src: PDB 1.10.155
    AutoRegisterCreator *thisPtr,
    const BSFixedString *arIdentifier)
{
    thisPtr->__vftable = DAT_143032828;
    AutoRegisterCreator *thisa = thisPtr;
    BSTFactoryManager *v4 = FUN_140282470();
    FUN_140282840((void *)((uintptr_t)v4 + 8), arIdentifier, (const void **)&thisa);
    thisPtr->__vftable = DAT_143032848;
    return thisPtr;
}
}   // namespace f4m_14252fb50

// @f4 0x14252fba0
namespace f4m_14252fba0 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_1430328a8[];
extern const void* const DAT_1430328c8[];

struct FixedString14252fba0 {
    const char* data;
};

struct FactoryManager14252fba0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager14252fba0* FUN_140282470();
// Register a creator under a name.
void FUN_140282840(void* factories, const FixedString14252fba0& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator14252fba0 {
    const void* const* vftable;

    AutoRegisterCreator14252fba0* FUN_14252fba0(const FixedString14252fba0& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator14252fba0* AutoRegisterCreator14252fba0::FUN_14252fba0(const FixedString14252fba0& name)
{
    vftable = DAT_1430328a8;
    void* self = this;
    FUN_140282840(FUN_140282470()->factories, name, self);
    vftable = DAT_1430328c8;
    return this;
}
}   // namespace f4m_14252fba0

// @f4 0x14252fbf0
namespace f4m_14252fbf0 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_143032928[];
extern const void* const DAT_143032948[];

struct FixedString14252fbf0 {
    const char* data;
};

struct FactoryManager14252fbf0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager14252fbf0* FUN_140282470();
// Register a creator under a name.
void FUN_140282840(void* factories, const FixedString14252fbf0& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator14252fbf0 {
    const void* const* vftable;

    AutoRegisterCreator14252fbf0* FUN_14252fbf0(const FixedString14252fbf0& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator14252fbf0* AutoRegisterCreator14252fbf0::FUN_14252fbf0(const FixedString14252fbf0& name)
{
    vftable = DAT_143032928;
    void* self = this;
    FUN_140282840(FUN_140282470()->factories, name, self);
    vftable = DAT_143032948;
    return this;
}
}   // namespace f4m_14252fbf0

// @f4 0x14252fc40
namespace f4m_14252fc40 {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const DAT_143032828[];

struct Key14252fc40 {
    const void* data;
};

struct FactoryManager14252fc40 {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager14252fc40* FUN_140282470();
// Register a creator under a key.
void FUN_140282840(void* factories, const Key14252fc40& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct AutoRegisterFactory14252fc40 {
    const void* const* vftable;

    AutoRegisterFactory14252fc40* FUN_14252fc40(const Key14252fc40& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
AutoRegisterFactory14252fc40* AutoRegisterFactory14252fc40::FUN_14252fc40(const Key14252fc40& key)
{
    vftable = DAT_143032828;
    void* self = this;
    FUN_140282840(FUN_140282470()->factories, key, self);
    return this;
}
}   // namespace f4m_14252fc40

// @f4 0x14252fc90
namespace f4m_14252fc90 {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const DAT_1430328a8[];

struct Key14252fc90 {
    const void* data;
};

struct FactoryManager14252fc90 {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager14252fc90* FUN_140282470();
// Register a creator under a key.
void FUN_140282840(void* factories, const Key14252fc90& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct AutoRegisterFactory14252fc90 {
    const void* const* vftable;

    AutoRegisterFactory14252fc90* FUN_14252fc90(const Key14252fc90& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
AutoRegisterFactory14252fc90* AutoRegisterFactory14252fc90::FUN_14252fc90(const Key14252fc90& key)
{
    vftable = DAT_1430328a8;
    void* self = this;
    FUN_140282840(FUN_140282470()->factories, key, self);
    return this;
}
}   // namespace f4m_14252fc90

// @f4 0x14252fce0
namespace f4m_14252fce0 {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const DAT_143032928[];

struct Key14252fce0 {
    const void* data;
};

struct FactoryManager14252fce0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager14252fce0* FUN_140282470();
// Register a creator under a key.
void FUN_140282840(void* factories, const Key14252fce0& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct AutoRegisterFactory14252fce0 {
    const void* const* vftable;

    AutoRegisterFactory14252fce0* FUN_14252fce0(const Key14252fce0& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
AutoRegisterFactory14252fce0* AutoRegisterFactory14252fce0::FUN_14252fce0(const Key14252fce0& key)
{
    vftable = DAT_143032928;
    void* self = this;
    FUN_140282840(FUN_140282470()->factories, key, self);
    return this;
}
}   // namespace f4m_14252fce0

// @f4 0x14252fd30
namespace f4m_14252fd30 {
// Vtables stored into the object during construction.
extern void* DAT_143032828;
extern void* DAT_143032868;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* FUN_140282470(CreatorObject* object);
void FUN_140282840(void* subobject, void* manager, CreatorObject** owner);
void FUN_1424e6dc0(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* FUN_14252fd30(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_143032828;
    CreatorObject* self = object;
    FactoryBase* base = FUN_140282470(object);
    FUN_140282840(&base->field_08, manager, &self);
    object->vtable = &DAT_143032868;
    FUN_1424e6dc0(flag, manager);
    return object;
}
}   // namespace f4m_14252fd30

// @f4 0x14252fda0
namespace f4m_14252fda0 {
// Vtables stored into the object during construction.
extern void* DAT_1430328a8;
extern void* DAT_1430328e8;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* FUN_140282470(CreatorObject* object);
void FUN_140282840(void* subobject, void* manager, CreatorObject** owner);
void FUN_1424e6dc0(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* FUN_14252fda0(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_1430328a8;
    CreatorObject* self = object;
    FactoryBase* base = FUN_140282470(object);
    FUN_140282840(&base->field_08, manager, &self);
    object->vtable = &DAT_1430328e8;
    FUN_1424e6dc0(flag, manager);
    return object;
}
}   // namespace f4m_14252fda0

// @f4 0x14252fe10
namespace f4m_14252fe10 {
// Vtables stored into the object during construction.
extern void* DAT_143032928;
extern void* DAT_143032968;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* FUN_140282470(CreatorObject* object);
void FUN_140282840(void* subobject, void* manager, CreatorObject** owner);
void FUN_1424e6dc0(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* FUN_14252fe10(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_143032928;
    CreatorObject* self = object;
    FactoryBase* base = FUN_140282470(object);
    FUN_140282840(&base->field_08, manager, &self);
    object->vtable = &DAT_143032968;
    FUN_1424e6dc0(flag, manager);
    return object;
}
}   // namespace f4m_14252fe10

// @f4 0x14252feb0
namespace f4m_14252feb0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_1424e6cc0(ConstructedObject* object);

extern const char DAT_143032658;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_14252feb0(ConstructedObject* object)
{
    FUN_1424e6cc0(object);
    object->vtable = &DAT_143032658;
    return object;
}
}   // namespace f4m_14252feb0

// @f4 0x14252fee0
namespace f4m_14252fee0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_1430326e8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14252fee0();
};
// Base class constructor.
void FUN_1424e6cc0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14252fee0()
{
    FUN_1424e6cc0(this);
    vftable = DAT_1430326e8;
    return this;
}
}   // namespace f4m_14252fee0

// @f4 0x14252ff10
namespace f4m_14252ff10 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_143032778[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14252ff10();
};
// Base class constructor.
void FUN_1424e6cc0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14252ff10()
{
    FUN_1424e6cc0(this);
    vftable = DAT_143032778;
    return this;
}
}   // namespace f4m_14252ff10
