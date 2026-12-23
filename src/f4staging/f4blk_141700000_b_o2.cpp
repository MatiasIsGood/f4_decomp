// src/f4staging/f4blk_141700000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x14170b000
namespace f4m_14170b000 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_14170b000(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_14170b000

// @f4 0x14170b050
namespace f4m_14170b050 {
void FUN_14170b1a0(void* apThis);

void* FUN_14170b050(void* apThis)
{
	FUN_14170b1a0(apThis);
	return apThis;
}
}   // namespace f4m_14170b050

// @f4 0x14170b070
namespace f4m_14170b070 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_14170b070(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_14170b070

// @f4 0x14170b0c0
namespace f4m_14170b0c0 {
void FUN_14170b1a0(void*);

void* FUN_14170b0c0(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_14170b1a0(ptr);
    return apArg1;
}
}   // namespace f4m_14170b0c0

// @f4 0x14170b0e0
namespace f4m_14170b0e0 {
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

void* FUN_14170b0e0(void* apArg1)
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
}   // namespace f4m_14170b0e0

// @f4 0x14170b120
namespace f4m_14170b120 {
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

void* FUN_14170b120(void* apArg1)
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
}   // namespace f4m_14170b120

// @f4 0x14170b160
namespace f4m_14170b160 {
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

void* FUN_14170b160(void* apArg1)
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
}   // namespace f4m_14170b160

// @f4 0x14170b1a0
namespace f4m_14170b1a0 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_14382e0b0;
extern void FUN_141b0f450(MemoryManager* mgr, int32_t* initFlag);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_14170b1a0 {
    uint64_t payload[2];
    ScrapEntry_14170b1a0* next;
};

struct ScrapStorage_14170b1a0 {
    ScrapHeap* heap;
    ScrapEntry_14170b1a0* entries;

    ScrapStorage_14170b1a0() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_14170b1a0 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_14170b1a0 storage;

    void ClearEntries() {
        ScrapEntry_14170b1a0* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable_14170b1a0(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_14170b1a0(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_14170b1a0::ScrapTable_14170b1a0(uint32_t initialSize)
    : capacity(CalcPow2Cap_14170b1a0(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_14382e0b0),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_14170b1a0*>(FUN_141b13f70(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_14170b1a0), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_14170b1a0

// @f4 0x14170b2b0
namespace f4m_14170b2b0 {
extern void* FUN_141b41d70(void* dest, const uintptr_t* source);

// src: REASONED retains the source name and initializes the accompanying fields.
uint8_t* InitializeRetainedNameAndMetadataAt8_14170b2b0(uint8_t* fields, const uintptr_t* name, const uint32_t* metadata) {
    FUN_141b41d70(fields, name);
    *reinterpret_cast<uint32_t*>(fields + 8) = *metadata;
    return fields;
}
}   // namespace f4m_14170b2b0

// @f4 0x14170b300
namespace f4m_14170b300 {
extern void* FUN_141b41d70(void* dest, const uintptr_t* source);

// src: REASONED retains the source name and initializes the accompanying fields.
uint8_t* InitializeRetainedNameAndMetadataAt8WithOwner_14170b300(uint8_t* fields, const void* owner, const uintptr_t* name, const uint32_t* metadata) {
    FUN_141b41d70(fields, name);
    *reinterpret_cast<uint32_t*>(fields + 8) = *metadata;
    *reinterpret_cast<const void**>(fields + 16) = owner;
    return fields;
}
}   // namespace f4m_14170b300

// @f4 0x14170b390
namespace f4m_14170b390 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_14170b390(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_14170b390

// @f4 0x14170b3d0
namespace f4m_14170b3d0 {
void FUN_14170b1a0(void*);

void* FUN_14170b3d0(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_14170b1a0(ptr);
    return apArg1;
}
}   // namespace f4m_14170b3d0

// @f4 0x14170b3f0
namespace f4m_14170b3f0 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_14170b3f0(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_14170b3f0

// @f4 0x14170b460
namespace f4m_14170b460 {
void FUN_141b41d70(void*, void*);

void* FUN_14170b460(void* apArg1, void* apArg2)
{
    FUN_141b41d70(apArg1, apArg2);
    int32_t value = *(int32_t*)((uint8_t*)apArg2 + 8);
    *(int32_t*)((uint8_t*)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_14170b460

// @f4 0x14170b490
namespace f4m_14170b490 {
void FUN_141b41ca0(void* apThis);

void* FUN_14170b490(void* apThis)
{
	FUN_141b41ca0(apThis);
	return apThis;
}
}   // namespace f4m_14170b490

// @f4 0x14170b4b0
namespace f4m_14170b4b0 {
extern void* FUN_141b41d70(void* dest, const uintptr_t* source);

// src: REASONED retains the source name and initializes the accompanying fields.
uint8_t* InitializeRetainedNameAndMetadataAt8_14170b4b0(uint8_t* fields, const uintptr_t* name, const uint32_t* metadata) {
    FUN_141b41d70(fields, name);
    *reinterpret_cast<uint32_t*>(fields + 8) = *metadata;
    return fields;
}
}   // namespace f4m_14170b4b0

// @f4 0x14170b530
namespace f4m_14170b530 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* FUN_141506f20(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return FUN_141506f20(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// src: RTTI (class key)
class hkbStateMachine {
public:
    // class key unknown (no RTTI)
    struct ProspectiveTransitionInfo {
        uint8_t data[0x10];  // src: reasoned (the size the code uses)
    };
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkbStateMachine::ProspectiveTransitionInfo>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hkbStateMachine::ProspectiveTransitionInfo>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_14170b530

// @f4 0x14170b6c0
namespace f4m_14170b6c0 {
extern const void* const DAT_142dc1ce8[];

struct Base_14170b6c0 {
    uint64_t unk00;                     
};

struct Bucket_14170b6c0 {
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    uint64_t unk20;                     
    uint64_t unk28;                     
    uint64_t unk30;                     
    uint64_t unk38;                     
};

void FUN_141b13830(Base_14170b6c0* base, void* arg);
void FUN_141b0ecc0(void* out, uint32_t size, uint32_t elementSize);

struct Loader_14170b6c0 {
    const void* dispatch;               
    uint32_t flags;                     
    uint32_t unk0c;                     
    Base_14170b6c0 base;                
    void* unk18;                        
    void* unk20;                        
    void* unk28;                        
    void* unk30;                        
    void* unk38;                        
    void* unk40;                        
    uint32_t count;                     
    uint32_t unk4c;                     
    Bucket_14170b6c0* buckets;          
    void* unk58;                        
    void* unk60;                        
    void* unk68;                        
    uint8_t mode;
    uint8_t mode_hi;                      
    uint8_t initialized;                
};

Loader_14170b6c0* FUN_14170b6c0(Loader_14170b6c0* self, void* arg)
{
    self->flags = 0xffff0001;
    self->dispatch = DAT_142dc1ce8;
    FUN_141b13830(&self->base, arg);

    self->unk18 = 0;
    self->unk20 = &self->unk18;
    self->unk28 = 0;
    self->unk30 = 0;
    self->unk38 = 0;
    self->unk40 = 0;
    self->count = 0;
    FUN_141b0ecc0(&self->buckets, 0x1000, 8);

    self->unk58 = 0;
    (&self->unk60)[0] = 0;
    Bucket_14170b6c0* buckets = self->buckets;
    uint32_t remaining = 0x40;
    self->unk68 = arg;
    self->mode = 0x1; self->mode_hi = 0x0;
    self->initialized = 0;

    for (uint32_t i = 0; i < remaining; ++i) {
        buckets->unk00 = 0;
        buckets->unk08 = 0;
        buckets->unk10 = 0;
        ++buckets;
        buckets[-1].unk18 = 0;
        buckets[-1].unk20 = 0;
        buckets[-1].unk28 = 0;
        buckets[-1].unk30 = 0;
        buckets[-1].unk38 = 0;
    }

    return self;
}
}   // namespace f4m_14170b6c0

// @f4 0x14170b790
namespace f4m_14170b790 {
extern const void* const DAT_142dc1ce8[];

struct Base_14170b6c0;
void FUN_141b13830(Base_14170b6c0*, void*);
void FUN_141b0ecc0(void* state, uint32_t size, uint32_t alignment);

struct Loader_14170b790
{
    const void* vtable;            
    uint32_t unk08;                
    uint32_t unk0c;                
    uint64_t unk10;                
    uint64_t unk18;                
    uint64_t* unk20;               
    uint64_t unk28;                
    uint64_t unk30;                
    uint64_t unk38;                
    uint64_t unk40;                
    uint32_t unk48;                
    uint32_t unk4c;                
    uint64_t* entries;             
    uint64_t unk58;                
    uint64_t unk60;                
    uint64_t unk68;                
    uint8_t flag;                  
    uint8_t unk71;                 
    uint8_t unk72;                 
};

static inline void StoreHalfword_14170b790(uint8_t* location, uint16_t value)
{
    *reinterpret_cast<uint16_t*>(location) = value;
}

Loader_14170b790* FUN_14170b790(Loader_14170b790* self, bool flag)
{
    self->unk08 = 0xffff0001;
    self->vtable = DAT_142dc1ce8;
    reinterpret_cast<void (*)(void*)>(&FUN_141b13830)(&self->unk10);

    self->unk18 = 0;
    self->unk20 = &self->unk18;
    self->unk28 = 0;
    self->unk30 = 0;
    self->unk38 = 0;
    self->unk40 = 0;
    self->unk48 = 0;
    FUN_141b0ecc0(&self->entries, 0x1000, 8);

    self->unk58 = 0;
    (&self->unk60)[0] = 0;
    uint64_t* values = self->entries;
    uint64_t count = 64;
    self->unk68 = 0;
    self->flag = flag;
    StoreHalfword_14170b790(&self->unk71, 0);

    for (; count != 0; --count)
    {
        values[0] = 0;
        values[1] = 0;
        values[2] = 0;
        values += 8;
        values[-5] = 0;
        values[-4] = 0;
        values[-3] = 0;
        values[-2] = 0;
        values[-1] = 0;
    }

    return self;
}
}   // namespace f4m_14170b790

// @f4 0x14170b890
namespace f4m_14170b890 {
struct Node;
struct Source;

// src: reasoned name
struct Object {
    char unknown000[8];
    Node* head;
    Node** tail;
    void* slots[4];
    uint32_t count;
    char unknown03c[4];
    Source* source;
    int32_t index;
};

void FUN_141b13830(Object* object);

// Sets up the base, an empty list and the source, with no index.
Object* FUN_14170b890(Object* object, Source* source)
{
    FUN_141b13830(object);
    object->head = 0;
    object->tail = &object->head;
    object->slots[0] = 0;
    object->slots[1] = 0;
    object->slots[2] = 0;
    object->slots[3] = 0;
    ((uint32_t*)object)[0x38/4] = 0;
    object->source = source;
    object->index = -1;
    return object;
}
}   // namespace f4m_14170b890

// @f4 0x14170baa0
namespace f4m_14170baa0 {
// Base of Havok's reference-counted objects: the low half of the counter word is the reference count, the high half
// the memory size, and objects whose size is zero are not counted.  src: Havok SDK naming
class hkReferencedObject {
public:
    virtual ~hkReferencedObject() throw();
    virtual void unknown1() throw();
    virtual void unknown2() throw();
    virtual void deleteThisReferencedObject() throw();

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void addReference() throw()
    {
        if (getMemorySizeAndFlags() != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                                        newValue, oldValue)) != oldValue);
        }
    }

    void removeReference() throw()
    {
        if (getMemorySizeAndFlags() != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                                        newValue, oldValue)) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// Counted pointer to a Havok object.  src: Havok SDK naming
template <class T>
class hkRefPtr {
public:
    hkRefPtr() throw() : m_pntr(0) {}

    __forceinline hkRefPtr& operator=(const hkRefPtr& other)
    {
        T* pntr = other.m_pntr;
        if (pntr) {
            pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = pntr;
        return *this;
    }

    T* m_pntr;
};

// A number and the object it belongs to.
struct NumberedObject {
    NumberedObject(uint32_t value) { number = value; }

    uint32_t number;
    hkRefPtr<hkReferencedObject> object;
};

// A key with a numbered object.
struct KeyedReference {
    KeyedReference(const KeyedReference& other);

    uint32_t key;
    NumberedObject value;
};

// Copies the key and the number and takes a reference on the other's object.
KeyedReference::KeyedReference(const KeyedReference& other) : key(other.key), value(other.value.number)
{
    value.object = other.value.object;
}
}   // namespace f4m_14170baa0

// @f4 0x14170bb60
namespace f4m_14170bb60 {
uint64_t FUN_141b41d70(uint64_t, uint64_t);

uint64_t FUN_14170bb60(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    FUN_141b41d70((arg1 + 8), (arg2 + 8));
    FUN_141b41d70(arg1 + 0x10, arg2 + 0x10);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg2 + 0x1c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value9;
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg2 + 0x24);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value11;
    const uint8_t value13 = *reinterpret_cast<const uint8_t*>(arg2 + 0x28);
    *reinterpret_cast<uint8_t*>(arg1 + 0x28) = static_cast<uint8_t>(static_cast<uint32_t>(value13));
    const uint8_t value15 = *reinterpret_cast<const uint8_t*>(arg2 + 0x29);
    *reinterpret_cast<uint8_t*>(arg1 + 0x29) = static_cast<uint8_t>(static_cast<uint32_t>(value15));
    const uint8_t value17 = *reinterpret_cast<const uint8_t*>(arg2 + 0x2a);
    *reinterpret_cast<uint8_t*>(arg1 + 0x2a) = static_cast<uint8_t>(static_cast<uint32_t>(value17));
    return arg1;
}
}   // namespace f4m_14170bb60

// @f4 0x14170bbd0
namespace f4m_14170bbd0 {
struct Object;
struct Object2;

struct Object
{
    void* __restrict m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    float m18; // +0x18
    float m1c; // +0x1c
    float m20; // +0x20
    float m24; // +0x24
    uint8_t m28; // +0x28
    unsigned char m29; // +0x29
    unsigned char m2a; // +0x2a
};

void FUN_141b41d40(void*, void*);

void* FUN_14170bbd0(Object2* apArg1, Object* apArg2, void* apArg3, void* apArg4, float apArg5, float apArg6, float apArg7, float apArg8, unsigned char apArg9, unsigned char apArg10, unsigned char apArg11)
{
    apArg1->m0 = apArg2->m0;
    FUN_141b41d40(&apArg1->m8, apArg3);
    FUN_141b41d40(&apArg1->m10, apArg4);
    apArg1->m18 = apArg5;
    apArg1->m1c = apArg6;
    apArg1->m28 = apArg9;
    apArg1->m29 = apArg10;
    apArg1->m20 = apArg7;
    apArg1->m24 = apArg8;
    apArg1->m2a = apArg11;
    return apArg1;
}
}   // namespace f4m_14170bbd0

// @f4 0x14170bc80
namespace f4m_14170bc80 {
// A reference-counted object (count in the low 16 bits of +0x08).  src: reasoned name
struct RefObject
{
    void (**m_pVtable)(void* self);  // 0x00
    uint16_t m_uRefCount;                        // 0x08
    uint16_t m_uFlags;                           // 0x0a
};

// src: reasoned name — increments the reference count.
static inline void AddRef(RefObject* object)
{
    uint32_t old;
    uint32_t next;
    do
    {
        old = *(uint32_t*)&object->m_uRefCount;
        next = ((old + 1) ^ old) & 0xffffu;
        next ^= old;
    } while ((uint32_t)_InterlockedCompareExchange((long*)&object->m_uRefCount, next, old) != old);
}

// src: reasoned name — decrements the reference count and releases at zero.
static inline void Release(RefObject* object)
{
    uint32_t old;
    uint32_t next;
    do
    {
        old = *(uint32_t*)&object->m_uRefCount;
        next = ((old - 1) ^ old) & 0xffffu;
        next ^= old;
    } while ((uint32_t)_InterlockedCompareExchange((long*)&object->m_uRefCount, next, old) != old);

    if ((uint16_t)next == 0)
        object->m_pVtable[3](object);
}

// src: reasoned name
struct Self
{
    uint32_t m_uField0;   // 0x00
    uint8_t m_auGap04[4];
    RefObject* m_pRef;    // 0x08
};

// src: reasoned name — copies the value and its reference.
Self* FUN_14170bc80(Self* self, const Self* rhs)
{
    self->m_uField0 = rhs->m_uField0;
    self->m_pRef = NULL;

    RefObject* object = rhs->m_pRef;
    if (object && object->m_uFlags)
        AddRef(object);

    RefObject* old = self->m_pRef;
    if (old && old->m_uFlags)
        Release(old);

    self->m_pRef = object;
    return self;
}
}   // namespace f4m_14170bc80

// @f4 0x14170bd30
namespace f4m_14170bd30 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* FUN_14170bd30(Object* apArg1, int apArg2, void* apArg3)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = 0;
    if (apArg3 != 0)
    {
        HkAddReference(apArg3);
    }
    if (apArg1->m8 != 0)
    {
        HkRemoveReference(apArg1->m8);
    }
    apArg1->m8 = apArg3;
    return apArg1;
}
}   // namespace f4m_14170bd30

// @f4 0x14170bdf0
namespace f4m_14170bdf0 {
void FUN_14170d6a0(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_14170bdf0(void* apArg1)
{
    FUN_14170d6a0(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_14170bdf0

// @f4 0x14170be10
namespace f4m_14170be10 {
void FUN_14170d6a0(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_14170be10(void* apArg1)
{
    FUN_14170d6a0(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_14170be10

// @f4 0x14170be70
namespace f4m_14170be70 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct Item_14170be70 {
    void* str;
    uint64_t val;
    ~Item_14170be70() {
        FUN_141b41e60(this);
    }
};

struct Page_14170be70 {
    Item_14170be70 items[32];
    Page_14170be70* next;
};

struct ChunkQueue_14170be70 {
    uint64_t unk00;
    Page_14170be70* head;
    Page_14170be70** tailNext;
    Page_14170be70* tail;
    Page_14170be70* freeList;
    Item_14170be70* headPtr;
    Item_14170be70* curItem;
    uint32_t count;

    void PopFrontPage(Page_14170be70* cur, Page_14170be70* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        FUN_141b138c0(this, cur);
        head = next;
    }

    ~ChunkQueue_14170be70();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_14170be70::~ChunkQueue_14170be70() {
    while (count != 0) {
        curItem->~Item_14170be70();
        Page_14170be70* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_14170be70* next = freeList->next;
        FUN_141b138c0(this, freeList);
        freeList = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_14170be70

// @f4 0x14170bf90
namespace f4m_14170bf90 {
struct DeferredSlot_14170bf90 {
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

void FUN_140005280(DeferredSlot_14170bf90* slot, void* obj);

struct DeferredMgr_14170bf90 {
    uint8_t pad00[0x22700];
    DeferredSlot_14170bf90 slots[32];
    volatile uint32_t currentIndex;

    void Push(void* apObj) {
        uint32_t s = currentIndex + (32U - 1U);
        FUN_140005280(&slots[static_cast<size_t>(s) & (32U - 1U)], apObj);
    }
};

extern "C" {
extern DeferredMgr_14170bf90* DAT_1438ccfd0;
bool FUN_141b6e100(void* obj);

void FUN_141b138c0(void* q, void* page);
void FUN_141b13890(void* q);
}

struct Item_14170bf90 {
    uint64_t unk00;
    void* obj;
    __forceinline ~Item_14170bf90() {
        void* p = obj;
        if (p) {
            DeferredMgr_14170bf90* mgr = DAT_1438ccfd0;
            if (FUN_141b6e100(p)) {
                mgr->Push(p);
            }
        }
    }
};

struct Page_14170bf90 {
    Item_14170bf90 items[32];
    Page_14170bf90* next;
};

struct ChunkQueue_14170bf90 {
    uint64_t unk00;
    Page_14170bf90* head;
    Page_14170bf90** tailNext;
    Page_14170bf90* tail;
    Page_14170bf90* freeList;
    Item_14170bf90* headPtr;
    Item_14170bf90* curItem;
    uint32_t count;

    void PopFrontPage(Page_14170bf90* cur, Page_14170bf90* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        FUN_141b138c0(this, cur);
        head = next;
    }

    ~ChunkQueue_14170bf90();
};

// src: PC_PDB_2019 0x14170bf90
ChunkQueue_14170bf90::~ChunkQueue_14170bf90() {
    while (count != 0) {
        curItem->~Item_14170bf90();
        Page_14170bf90* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_14170bf90* next = freeList->next;
        FUN_141b138c0(this, freeList);
        freeList = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_14170bf90
