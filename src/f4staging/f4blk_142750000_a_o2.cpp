// src/f4staging/f4blk_142750000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14275a000
namespace f4m_14275a000 {
struct Handle_14275a000 {
    uintptr_t bits;
};
void FUN_1426ed160(void* object);

// Copy-constructs the tagged handle (when there is storage), adding a reference to the object.
Handle_14275a000* FUN_14275a000(Handle_14275a000* handle, const Handle_14275a000* source)
{
    if (handle) {
        handle->bits = source->bits & ~static_cast<uintptr_t>(1);
        if (handle->bits) {
            FUN_1426ed160(reinterpret_cast<void*>(handle->bits));
        }
    }
    handle->bits = source->bits;
    return handle;
}
}   // namespace f4m_14275a000

// @f4 0x14275a040
namespace f4m_14275a040 {
struct Handle_14275a040 {
    uintptr_t bits;
};
void FUN_1426ed160(void* object);

// Copy-constructs the handle (when there is storage, adding a reference), then sets its tag bit to flag.
Handle_14275a040* FUN_14275a040(Handle_14275a040* handle, const Handle_14275a040* source, bool flag)
{
    if (handle) {
        handle->bits = source->bits;
        if (source->bits) {
            FUN_1426ed160(reinterpret_cast<void*>(source->bits));
        }
    }
    handle->bits &= ~static_cast<uintptr_t>(1);
    handle->bits |= static_cast<uint8_t>(flag);
    return handle;
}
}   // namespace f4m_14275a040

// @f4 0x14275a0a0
namespace f4m_14275a0a0 {
uint64_t FUN_141b13830(uint64_t);
uint64_t FUN_141b138a0(uint64_t, uint32_t);
uint64_t FUN_142762ab0(uint64_t);

extern unsigned char DAT_1438becc0[];

uint64_t FUN_14275a0a0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg3;
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg4;
    FUN_141b13830((arg1 + 0x18));
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = 0;
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = 6;
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = static_cast<uint64_t>(0);
    const uint64_t callResult2 = FUN_141b138a0(arg1 + 0x18, 0x80);
    *reinterpret_cast<uint32_t*>(callResult2 + 0x68) = 0;
    *reinterpret_cast<uint64_t*>(callResult2 + 0x30) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = callResult2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x44) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x4c) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x60) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = reinterpret_cast<uintptr_t>(DAT_1438becc0);
    FUN_142762ab0(arg1);
    return arg1;
}
}   // namespace f4m_14275a0a0

// @f4 0x14275a210
namespace f4m_14275a210 {
// FUN_14275a210: 43 bytes.
// Constructor: the initializer list stores the incoming pointer in
// the first field and constructs the middle block, whose own
// constructor clears its two pointer fields and its counter field;
// the body then constructs the trailing subobject at offset 0x20 by
// calling its constructor function. Neither class is in the shared
// headers yet, so only the layout this function touches is declared
// here.

struct TrailingSubobject
{
    char reserved[8];
};

void FUN_141b10d00(TrailingSubobject* self) throw();

struct MiddleFields
{
    void* field8;
    void* field10;
    unsigned int field18;
    unsigned int padding1c;

    MiddleFields()
        : field8(0), field10(0), field18(0)
    {
    }
};

struct BlockWithTrailingSubobject
{
    void* storedPointer;
    MiddleFields middle;
    TrailingSubobject trailing;

    BlockWithTrailingSubobject(void* value);
};

BlockWithTrailingSubobject::BlockWithTrailingSubobject(void* value)
    : storedPointer(value), middle()
{
    FUN_141b10d00(&trailing);
}
}   // namespace f4m_14275a210

// @f4 0x14275a260
namespace f4m_14275a260 {
void FUN_1426ed160(void* ptr);

struct RefPtr {
    void* pointee;
};

RefPtr* FUN_14275a260(RefPtr* self, const RefPtr* rhs)
{
    self->pointee = rhs->pointee;
    if (rhs->pointee)
        FUN_1426ed160(rhs->pointee);
    return self;
}
}   // namespace f4m_14275a260

// @f4 0x14275a5e0
namespace f4m_14275a5e0 {
// Not a PairOfUInt32: the PDB (PC_PDB_2019) shows BSScript::Internal::VirtualMachine::PendingLatentReturn here. A plain pair until the real type is written.
struct PairOfUInt32 {
    uint32_t first;
    uint32_t second;
};

// src: modding community - lock and pointer pair is the per-item state of a thread-safe table entry
struct N {
    PairOfUInt32 lock;
    void* ptr;
    N() : lock() { lock.first = 0; ptr = nullptr; }
};

void FUN_1426f0fb0(void* n, void* b);

struct FUN_14275a5e0 {
    int field0;
    int pad;
    N n;
    FUN_14275a5e0(int a, void* b);
};

FUN_14275a5e0::FUN_14275a5e0(int a, void* b) : field0(a), n() {
    FUN_1426f0fb0(&n.lock, b);
}
}   // namespace f4m_14275a5e0

// @f4 0x14275a630
namespace f4m_14275a630 {
struct Object_14275a630 {
    void* ref;       // 00
    uint32_t value;  // 08
};
void FUN_1426ed160(void* ref);

// Copies the object, adding a reference to its first member through FUN_1426ed160.
Object_14275a630* FUN_14275a630(Object_14275a630* object, const Object_14275a630* source)
{
    object->ref = source->ref;
    if (source->ref) {
        FUN_1426ed160(source->ref);
    }
    object->value = source->value;
    return object;
}
}   // namespace f4m_14275a630

// @f4 0x14275a670
namespace f4m_14275a670 {
struct Holder_14275a670 {
    void* object;    // 00
    uint32_t kind;   // 08
};
void FUN_1426ed160(void* object);

// Copies the pointer with a reference (FUN_1426ed160) and sets the kind to 1.
Holder_14275a670* FUN_14275a670(Holder_14275a670* holder, void* const* object)
{
    holder->object = *object;
    if (*object) {
        FUN_1426ed160(*object);
    }
    holder->kind = 1;
    return holder;
}
}   // namespace f4m_14275a670

// @f4 0x14275a6a0
namespace f4m_14275a6a0 {
struct Object_14275a6a0 {
    void* ref;       // 00
    uint32_t value;  // 08
};
void FUN_1426ed160(void* ref);

// Constructs the object from a reference (added through FUN_1426ed160) and a value.
Object_14275a6a0* FUN_14275a6a0(Object_14275a6a0* object, void** ref, uint32_t value)
{
    object->ref = *ref;
    if (*ref) {
        FUN_1426ed160(*ref);
    }
    object->value = value;
    return object;
}
}   // namespace f4m_14275a6a0

// @f4 0x14275a6f0
namespace f4m_14275a6f0 {
extern "C" uint8_t DAT_14307d560[];

void FUN_141b41d70(uint64_t destination, uint64_t source);
extern "C" void FUN_1426f0fb0(uint64_t object, uint64_t value);
extern "C" void FUN_14274e3d0(uint64_t object, uint64_t value);

struct RefCounted_14275a6f0
{
    uint64_t unk00;    
    long refCount;    
    uint32_t unk0c;    
};

struct SubObject_14275a6f0
{
    uint64_t unk00;    
    uint64_t unk08;    
};

struct QueryObject_14275a6f0
{
    void* vtable;                  
    uint32_t unk08;                
    uint32_t unk0c;                
    uint32_t unk10;                
    uint32_t unk14;                
    RefCounted_14275a6f0* source;  
    uint64_t unk20;                
    SubObject_14275a6f0 subObject; 
    uint64_t unk38;                
};

QueryObject_14275a6f0* FUN_14275a6f0(QueryObject_14275a6f0* object, uint32_t value,
                                     RefCounted_14275a6f0** source, uint64_t name,
                                     uint64_t arg5, uint64_t arg6)
{
    uint32_t* zeroSlot = &object->unk08;
    void** vtableSlot = &object->vtable;
    uint32_t* valueSlot = &object->unk10;
    RefCounted_14275a6f0** sourceSlot = &object->source;

    *zeroSlot = 0;
    *vtableSlot = DAT_14307d560;
    *valueSlot = value;
    *sourceSlot = *source;
    RefCounted_14275a6f0* ref = *source;
    if (ref != 0)
        _InterlockedIncrement(&ref->refCount);
    FUN_141b41d70((uint64_t)&object->unk20, name);
    uint64_t* sub = &object->subObject.unk00;
    *sub = 0;
    *(uint32_t*)sub = 0;
    sub[1] = 0;
    FUN_1426f0fb0((uint64_t)sub, arg5);
    FUN_14274e3d0((uint64_t)&object->unk38, arg6);
    return object;
}
}   // namespace f4m_14275a6f0

// @f4 0x14275a780
namespace f4m_14275a780 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A string kept once in the engine's string table.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

namespace BSScript {
namespace Internal {
namespace  {
// One script in the tree of loaded scripts.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ScriptNode {
public:
    ScriptNode(BSFixedString& name);

    uint32_t state;
    BSFixedString name;
    BSTArray children;
};

// src: modding community (Buffout 4 PDB)
ScriptNode::ScriptNode(BSFixedString& name) : state(0), name(name)
{
}
}
}
}
}   // namespace f4m_14275a780

// @f4 0x14275a9f0
namespace f4m_14275a9f0 {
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

    void FUN_14275a9f0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14275a9f0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14275a9f0

// @f4 0x14275aa20
namespace f4m_14275aa20 {
void FUN_142762d30(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_14275aa20(void* apArg1)
{
    FUN_142762d30(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_14275aa20

// @f4 0x14275aa40
namespace f4m_14275aa40 {
struct BSTEventSinkBSScript_StatsEvent;  // BSTEventSink<BSScript::StatsEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSScript::StatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSScript_StatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14275aa40();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSScript_StatsEventPtrArray::FUN_14275aa40()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14275aa40

// @f4 0x14275aa80
namespace f4m_14275aa80 {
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

    void FUN_14275aa80();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14275aa80()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14275aa80

// @f4 0x14275aab0
namespace f4m_14275aab0 {
struct BSScript_Internal_CodeTasklet;  // BSScript::Internal::CodeTasklet
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSScript::Internal::CodeTasklet*, BSTArrayHeapAllocator>
struct BSScript_Internal_CodeTaskletPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14275aab0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSScript_Internal_CodeTaskletPtrArray::FUN_14275aab0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14275aab0

// @f4 0x14275aaf0
namespace f4m_14275aaf0 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void FUN_142763ea0(Array* apThis, uint32_t auiStart, uint32_t auiCount);
void FUN_141b10fc0(BSTArrayBase* apThis);
void FUN_141b11250(BSTArrayHeapAllocator* apThis);

void FUN_14275aaf0(Array* apThis)
{
	if (apThis->kAlloc.data)
	{
		FUN_142763ea0(apThis, 0, apThis->kBase.size);
		apThis->kAlloc.Deallocate();
		apThis->kBase.size = 0;
	}
	FUN_141b10fc0(&apThis->kBase);
	FUN_141b11250(&apThis->kAlloc);
}
}   // namespace f4m_14275aaf0

// @f4 0x14275ab30
namespace f4m_14275ab30 {
void FUN_142762c70(void*, unsigned char);
void FUN_141b10fc0(unsigned char*);
void FUN_141b11250(void*);

void FUN_14275ab30(void* apArg1)
{
    FUN_142762c70(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    FUN_141b11250(apArg1);
}
}   // namespace f4m_14275ab30

// @f4 0x14275ab60
namespace f4m_14275ab60 {
void FUN_142762d30(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_14275ab60(void* apArg1)
{
    FUN_142762d30(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_14275ab60

// @f4 0x14275ab80
namespace f4m_14275ab80 {
void FUN_142762e00(void*, unsigned char);
void FUN_141b10fc0(unsigned char*);
void FUN_141b11250(void*);

void FUN_14275ab80(void* apArg1)
{
    FUN_142762e00(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    FUN_141b11250(apArg1);
}
}   // namespace f4m_14275ab80

// @f4 0x14275abb0
namespace f4m_14275abb0 {
void FUN_142762ed0(void*, unsigned char);
void FUN_141b10fc0(unsigned char*);
void FUN_141b11250(void*);

void FUN_14275abb0(void* apArg1)
{
    FUN_142762ed0(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    FUN_141b11250(apArg1);
}
}   // namespace f4m_14275abb0

// @f4 0x14275abe0
namespace f4m_14275abe0 {
struct RefCountedResource
{
    virtual ~RefCountedResource() throw();
    volatile long references;
};

struct ResourcePtr
{
    RefCountedResource* resource;

    ~ResourcePtr() throw()
    {
        RefCountedResource* value = resource;
        if (value && !_InterlockedDecrement(&value->references))
        {
            delete value;
        }
    }
};

struct ResourceArrayStorage
{
    ResourcePtr* entries;
    uint32_t capacity;
};

struct ResourceArray
{
    ResourceArrayStorage storage;
    uint32_t count;

    void FUN_14275abe0();
};

void FUN_141b111f0(ResourceArrayStorage* storage);
void FUN_141b10fc0(uint32_t* count);
void FUN_141b11250(ResourceArrayStorage* storage);

void ResourceArray::FUN_14275abe0()
{
    ResourcePtr* entry = storage.entries;
    if (entry)
    {
        const uint32_t entryCount = count;
        if (entryCount)
        {
            for (size_t remaining = entryCount; remaining != 0; --remaining, ++entry)
            {
                entry->~ResourcePtr();
            }
        }
        FUN_141b111f0(&storage);
        count = 0;
    }

    FUN_141b10fc0(&count);
    FUN_141b11250(&storage);
}
}   // namespace f4m_14275abe0

// @f4 0x14275ac60
namespace f4m_14275ac60 {
void FUN_1427696e0(uint64_t);
void FUN_141b111f0(uint64_t);
void FUN_141b10fc0(uint64_t);
void FUN_141b11250(uint64_t);

void FUN_14275ac60(int64_t *argument1)

{
  uint64_t *value1;
  uint64_t value2;
  
  value1 = (uint64_t *)*argument1;
  if (value1 != (uint64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        FUN_1427696e0((uint64_t)(*value1));
        value1 = value1 + 1;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    FUN_141b111f0((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 2));
  FUN_141b11250((uint64_t)(argument1));
  return;
}
}   // namespace f4m_14275ac60

// @f4 0x14275acd0
namespace f4m_14275acd0 {
void FUN_142763070(void*, unsigned char);
void FUN_141b10fc0(unsigned char*);
void FUN_141b11250(void*);

void FUN_14275acd0(void* apArg1)
{
    FUN_142763070(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    FUN_141b11250(apArg1);
}
}   // namespace f4m_14275acd0

// @f4 0x14275ad00
namespace f4m_14275ad00 {
extern void FUN_142763120(void*, bool);
extern void FUN_141b10fc0(void*);
extern void FUN_141b11250(void*);

// Stand-in (Q5 flagged until include/ has the class).
class Cls14275ad00 {
public:
    char pad1[0x10];        // Q4 debt (0x00-0x0f)
    uint64_t f10;           // +0x10 member with placeholder dtor

    void FUN_14275ad00();
};

void Cls14275ad00::FUN_14275ad00()
{
    FUN_142763120(this, true);
    FUN_141b10fc0(&f10);
    FUN_141b11250(this);
}
}   // namespace f4m_14275ad00

// @f4 0x14275ae30
namespace f4m_14275ae30 {
// One block of the pool's block list: the link to the next block at +0x30.
struct PoolBlock_14275ae30
{
	void*               m_unk00;  // 00
	void*               m_unk08;  // 08
	void*               m_unk10;  // 10
	void*               m_unk18;  // 18
	void*               m_unk20;  // 20
	void*               m_unk28;  // 28
	PoolBlock_14275ae30* m_next;  // 30
};

// The pool's table at +0x10: the head of the block list at its +8.
struct PoolTable_14275ae30
{
	void*                m_unk00;   // 00
	PoolBlock_14275ae30* m_blocks;  // 08
};

// A pool of blocks with an allocator at +0, a count at +8 and its table at +0x10.
struct BlockPool_14275ae30
{
	void*               m_allocator;  // 00
	unsigned int        m_count;      // 08
	PoolTable_14275ae30 m_table;      // 10

	void FUN_14274e9a0(PoolTable_14275ae30* a_table, void* a_result, bool a_flag);
	void FUN_141b138c0(PoolBlock_14275ae30* a_block);
	void FUN_141b13890();

	void ClearTable()
	{
		void* result;
		FUN_14274e9a0(&m_table, &result, true);
	}

	void FUN_14275ae30();
};

// Clears the pool: runs FUN_14274e9a0 on the table, frees every block of the list, zeroes the count, then FUN_141b13890.
void BlockPool_14275ae30::FUN_14275ae30()
{
	ClearTable();
	PoolBlock_14275ae30* block = m_table.m_blocks;
	while (block) {
		PoolBlock_14275ae30* current = block;
		block = block->m_next;
		FUN_141b138c0(current);
	}
	m_count = 0;
	FUN_141b13890();
}
}   // namespace f4m_14275ae30

// @f4 0x14275ae90
namespace f4m_14275ae90 {
// One block of the pool's block list: the link to the next block at +0x30.
struct PoolBlock_14275ae90
{
	void*               m_unk00;  // 00
	void*               m_unk08;  // 08
	void*               m_unk10;  // 10
	void*               m_unk18;  // 18
	void*               m_unk20;  // 20
	void*               m_unk28;  // 28
	PoolBlock_14275ae90* m_next;  // 30
};

// The pool's table at +0x10: the head of the block list at its +8.
struct PoolTable_14275ae90
{
	void*                m_unk00;   // 00
	PoolBlock_14275ae90* m_blocks;  // 08
};

// A pool of blocks with an allocator at +0, a count at +8 and its table at +0x10.
struct BlockPool_14275ae90
{
	void*               m_allocator;  // 00
	unsigned int        m_count;      // 08
	PoolTable_14275ae90 m_table;      // 10

	void FUN_14274e9a0(PoolTable_14275ae90* a_table, void* a_result, bool a_flag);
	void FUN_141b138c0(PoolBlock_14275ae90* a_block);
	void FUN_141b13890();

	void ClearTable()
	{
		void* result;
		FUN_14274e9a0(&m_table, &result, true);
	}

	void FUN_14275ae90();
};

// Clears the pool: runs FUN_14274e9a0 on the table, frees every block of the list, zeroes the count, then FUN_141b13890.
void BlockPool_14275ae90::FUN_14275ae90()
{
	ClearTable();
	PoolBlock_14275ae90* block = m_table.m_blocks;
	while (block) {
		PoolBlock_14275ae90* current = block;
		block = block->m_next;
		FUN_141b138c0(current);
	}
	m_count = 0;
	FUN_141b13890();
}
}   // namespace f4m_14275ae90
