// src/f4staging/f4blk_142750000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x142758020
namespace f4m_142758020 {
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
BlockTree* FUN_142758020(BlockTree* tree)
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
}   // namespace f4m_142758020

// @f4 0x142758070
namespace f4m_142758070 {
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
BlockTree* FUN_142758070(BlockTree* tree)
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
}   // namespace f4m_142758070

// @f4 0x142758110
namespace f4m_142758110 {
// vftable for this message queue // src: PDB 1.10.155
extern const unsigned char DAT_14307d6a8[];

// ObjQueueBase constructor for the embedded lock-free queue // src: PDB 1.10.155
extern "C" void FUN_142759d20(void* queueBuffer);

// src: PDB 1.10.155
struct BSTCommonStaticMessageQueue
{
    const unsigned char* vftable;            // 0x00
    unsigned char pad0[0x80 - 0x08];         // 0x08
    unsigned char QueueBuffer[0x1c00];       // 0x80
    void* pLLQueue;                          // 0x1c80
};

// BSTCommonStaticMessageQueue<BSScript::Internal::SuspendedStack,128> constructor // src: PDB 1.10.155
BSTCommonStaticMessageQueue* FUN_142758110(BSTCommonStaticMessageQueue* self)
{
    unsigned char* queueBuffer = self->QueueBuffer;
    self->vftable = DAT_14307d6a8;
    if (queueBuffer)
    {
        FUN_142759d20(queueBuffer);
        self->pLLQueue = queueBuffer;
    }
    else
    {
        self->pLLQueue = nullptr;
    }
    return self;
}
}   // namespace f4m_142758110

// @f4 0x1427582d0
namespace f4m_1427582d0 {
void FUN_142758910(void* apThis);

void* FUN_1427582d0(void* apThis)
{
	FUN_142758910(apThis);
	return apThis;
}
}   // namespace f4m_1427582d0

// @f4 0x1427582f0
namespace f4m_1427582f0 {
// FUN_1427582f0: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array_1427582f0 {
    Array_1427582f0()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~Array_1427582f0();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct Lock_1427582f0 {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object_1427582f0 {
    Object_1427582f0* FUN_1427582f0();

    Lock_1427582f0  lock;    // 00
    Array_1427582f0 first;   // 08
    Array_1427582f0 second;  // 20
    Array_1427582f0 third;   // 38
    bool            flag;    // 50
};

Object_1427582f0* Object_1427582f0::FUN_1427582f0()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array_1427582f0::Array_1427582f0();
    second.Array_1427582f0::Array_1427582f0();
    third.Array_1427582f0::Array_1427582f0();
    flag = false;
    return this;
}
}   // namespace f4m_1427582f0

// @f4 0x142758510
namespace f4m_142758510 {
void FUN_142758910(void*);

void* FUN_142758510(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_142758910(ptr);
    return apArg1;
}
}   // namespace f4m_142758510

// @f4 0x142758530
namespace f4m_142758530 {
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
BlockTree* FUN_142758530(BlockTree* tree)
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
}   // namespace f4m_142758530

// @f4 0x1427586e0
namespace f4m_1427586e0 {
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

void* FUN_1427586e0(void* apArg1)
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
}   // namespace f4m_1427586e0

// @f4 0x142758720
namespace f4m_142758720 {
struct Handle_142758720 {
    uintptr_t bits;
};
void FUN_1426ed160(void* object);

// Copy-constructs the tagged handle (when there is storage), adding a reference to the object.
Handle_142758720* FUN_142758720(Handle_142758720* handle, const Handle_142758720* source)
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
}   // namespace f4m_142758720

// @f4 0x142758760
namespace f4m_142758760 {
struct Holder_142758760 {
    void* object;
};
void FUN_1426ed160(void* object);

// Copy-constructs the holder in place (when there is room) and adds a reference to its object.
Holder_142758760* FUN_142758760(Holder_142758760* holder, const Holder_142758760* other)
{
    if (holder) {
        holder->object = other->object;
        if (other->object) {
            FUN_1426ed160(other->object);
        }
    }
    return holder;
}
}   // namespace f4m_142758760

// @f4 0x142758910
namespace f4m_142758910 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_1438bec94;
extern void FUN_141b0f450(MemoryManager* mgr, int32_t* initFlag);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_142758910 {
    uint64_t payload[2];
    ScrapEntry_142758910* next;
};

struct ScrapStorage_142758910 {
    ScrapHeap* heap;
    ScrapEntry_142758910* entries;

    ScrapStorage_142758910() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_142758910 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_142758910 storage;

    void ClearEntries() {
        ScrapEntry_142758910* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable_142758910(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_142758910(uint32_t initialSize) {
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

ScrapTable_142758910::ScrapTable_142758910(uint32_t initialSize)
    : capacity(CalcPow2Cap_142758910(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_1438bec94),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_142758910*>(FUN_141b13f70(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_142758910), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_142758910

// @f4 0x142758b60
namespace f4m_142758b60 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

void FUN_141b41d70(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

TargetObject* FUN_142758b60(TargetObject* object, void* context, void** source)
{
    FUN_141b41d70(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    return object;
}
}   // namespace f4m_142758b60

// @f4 0x142758bd0
namespace f4m_142758bd0 {
struct Resource;
void FUN_1426ed160(Resource* resource);

struct ResourceHandle
{
    uintptr_t taggedPointer;

    void CopyFrom(const ResourceHandle& source)
    {
        taggedPointer = source.taggedPointer & ~uintptr_t(1);
        if (taggedPointer)
            FUN_1426ed160(reinterpret_cast<Resource*>(taggedPointer));
        taggedPointer = source.taggedPointer;
    }
};

struct ResourceValue
{
    uint32_t kind;
    ResourceHandle handle;
};

struct ResourceEntry
{
    const void* key;
    ResourceValue value;
};

ResourceEntry* FUN_142758bd0(ResourceEntry* destination, const void* const& key,
                              const ResourceValue& source)
{
    destination->key = key;
    destination->value.kind = source.kind;
    if (destination->value.kind == 1)
    {
        ResourceHandle* handle = &destination->value.handle;
        if (handle)
            handle->CopyFrom(source.handle);
    }
    else
        destination->value.handle.taggedPointer = source.handle.taggedPointer;
    return destination;
}
}   // namespace f4m_142758bd0

// @f4 0x142758c70
namespace f4m_142758c70 {
struct Object_142758c70 {
    void* first;   // 00
    void* second;  // 08
};
void FUN_1426ed160(void* second);

// Stores both pointers, adding a reference to the second through FUN_1426ed160.
Object_142758c70* FUN_142758c70(Object_142758c70* object, void** first, void** second)
{
    object->first = *first;
    object->second = *second;
    if (*second) {
        FUN_1426ed160(*second);
    }
    return object;
}
}   // namespace f4m_142758c70

// @f4 0x142758d00
namespace f4m_142758d00 {
void FUN_141b41d70(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_142758d00(char* arg0, char* arg1, char* arg2, char* arg3)
{
    FUN_141b41d70(arg0, arg2);
    char* value2 = *reinterpret_cast<char**>(arg3);
    *reinterpret_cast<char**>((arg0 + 0x8)) = value2;
    char* value3 = *reinterpret_cast<char**>(arg3);
    if (value3 != 0) {
        long value4 = _InterlockedIncrement(reinterpret_cast<long*>(value3));
    }
    *reinterpret_cast<char**>((arg0 + 0x10)) = arg1;
    return arg0;
}
}   // namespace f4m_142758d00

// @f4 0x142758d80
namespace f4m_142758d80 {
struct Object;

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
};

void FUN_142758bd0(Object*, unsigned __int64, unsigned __int64);

Object* FUN_142758d80(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_142758bd0(apThis, auiArg2, auiArg3);
	apThis->u18 = auiArg1;
	return apThis;
}
}   // namespace f4m_142758d80

// @f4 0x142758dd0
namespace f4m_142758dd0 {
void FUN_1426ed160(void* object); // adds a reference

// src: reasoned
struct Binding_142758dd0
{
    Binding_142758dd0(void* data, void* const* a, void* const* b);

    void* a;    // 0x00
    void* b;    // 0x08
    void* data; // 0x10
};

// Constructor (b is counted).
Binding_142758dd0::Binding_142758dd0(void* d, void* const* pa, void* const* pb)
{
    a = *pa;
    b = *pb;
    if (*pb)
        FUN_1426ed160(*pb);
    data = d;
}
}   // namespace f4m_142758dd0
