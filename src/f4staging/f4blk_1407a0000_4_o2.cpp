// src/f4staging/f4blk_1407a0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x1407a4050
namespace f4m_1407a4050 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0e470(void* self);
extern "C" void* FUN_141b13f70(void* self, uint32_t size, uint32_t align);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Node_1407a4050 {
    Node_1407a4050* next;
    Node_1407a4050* prev;
};

extern "C" bool FUN_1407a4050(Node_1407a4050** self)
{
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = FUN_141b0e470(&DAT_1438cc980);
    Node_1407a4050* node = static_cast<Node_1407a4050*>(FUN_141b13f70(heap, 0x48, 8));
    *self = node;
    if (node != nullptr) {
        node->next = node;
        node = *self;
        node->prev = node;
    }
    return *self != nullptr;
}
}   // namespace f4m_1407a4050

// @f4 0x1407a40c0
namespace f4m_1407a40c0 {
namespace PathBuilderFlight
{
// One leg of a flight path: entry/action directions and positions and the
// distance travelled to reach it. // src: PC_PDB_2019 0x1407a40c0
class ActionPathData
{
public:
    NiPoint3 EntryDir;      // 0x00
    NiPoint3 EntryPos;      // 0x0C
    NiPoint3 ActionDir;     // 0x18
    NiPoint3 ActionEndPos;  // 0x24
    float fEntryDist;       // 0x30
};
} // namespace PathBuilderFlight

// src: PC_PDB_2019 0x1407a40c0
class BSTListScrapAllocator
{
};

// Node of an intrusive list, payload first allocated in a scrap heap. // src: PDB 1.10.155
template <class T>
class BSTListNode
{
public:
    BSTListNode<T>* pNext;  // 0x00
    BSTListNode<T>* pPrev;  // 0x08
    T Data;                 // 0x10
};

// src: PC_PDB_2019 0x1407a40c0
template <class T, class Alloc>
class BSTList : public Alloc
{
public:
    BSTListNode<T>* pList;  // 0x00

    // src: PC_PDB_2019 0x1407a40c0
    BSTListNode<T>* CreateNode(const T& aP0);
};

extern "C" unsigned char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
extern "C" void FUN_141b0f450(unsigned char*, unsigned int*);
extern "C" void* FUN_141b0e470(void*);
extern "C" void* FUN_141b13f70(void*, size_t, size_t);

// Allocates a node in the thread's scrap heap and copies the payload into it.
// src: PC_PDB_2019 0x1407a40c0
template <class T, class Alloc>
BSTListNode<T>* BSTList<T, Alloc>::CreateNode(const T& aP0)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    BSTListNode<T>* node = (BSTListNode<T>*)FUN_141b13f70(FUN_141b0e470(DAT_1438cc980),
        sizeof(BSTListNode<T>), __alignof(BSTListNode<T>));
    if (node != nullptr)
    {
        T* data = &node->Data;
        if (data != nullptr)
            *data = aP0;
    }
    return node;
}

template class BSTList<PathBuilderFlight::ActionPathData, BSTListScrapAllocator>;
}   // namespace f4m_1407a40c0

// @f4 0x1407a4180
namespace f4m_1407a4180 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_1407a4180(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_1407a4180

// @f4 0x1407a41d0
namespace f4m_1407a41d0 {
extern "C" void FUN_141b0f450(void* lock, void* name);
extern "C" void* FUN_141b0e470(void* memoryManager);
extern "C" void FUN_141b14580(void* scrapHeap, void* ptr);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

extern "C" void FUN_1407a41d0(void** self)
{
    void* ptr = *self;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* scrapHeap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(scrapHeap, ptr);
    *self = nullptr;
}
}   // namespace f4m_1407a41d0

// @f4 0x1407a4250
namespace f4m_1407a4250 {
// BSPathingNode (72 bytes)
struct BSPathingNode {
    // BSPathingNode::~BSPathingNode  // src: modding community (Buffout 4 PDB)
    void FUN_1424cae30();

    uint8_t bytes[72];
};

// BSTArray<BSPathingNode, BSTArrayHeapAllocator>
struct BSPathingNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPathingNodeArray::DestructItems(uint32_t start, uint32_t count)
{
    BSPathingNode* item = &static_cast<BSPathingNode*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->FUN_1424cae30();
        ++item;
    }
}
}   // namespace f4m_1407a4250

// @f4 0x1407a42d0
namespace f4m_1407a42d0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_1407a42d0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_1407a42d0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 48);
}
}   // namespace f4m_1407a42d0

// @f4 0x1407a4310
namespace f4m_1407a4310 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_1407a4310(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_1407a4310(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 12);
}
}   // namespace f4m_1407a4310

// @f4 0x1407a4350
namespace f4m_1407a4350 {
extern const void* const DAT_142c49db8[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayForCByteEntries(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {DAT_142c49db8, fields};
    if (FUN_141b10d50(entries, callback, capacity, 0xc) && count) {
        entries->size = count;
    }
}
}   // namespace f4m_1407a4350

// @f4 0x1407a43d0
namespace f4m_1407a43d0 {
class ScrapHeap;

struct Data_1407a43d0 {
    uint32_t unk00; 
    uint32_t unk04; 
    uint32_t unk08; 
    uint32_t unk0c; 
    uint32_t unk10; 
    uint32_t unk14; 
    uint32_t unk18; 
    uint32_t unk1c; 
    uint32_t unk20; 
    uint32_t unk24; 
    uint32_t unk28; 
    uint32_t unk2c; 
    uint32_t unk30; 
};

struct Node_1407a43d0 {
    Node_1407a43d0* previous; 
    Node_1407a43d0* next; 
    uint32_t unk10; 
    uint32_t unk14; 
    uint32_t unk18; 
    uint32_t unk1c; 
    uint32_t unk20; 
    uint32_t unk24; 
    uint32_t unk28; 
    uint32_t unk2c; 
    uint32_t unk30; 
    uint32_t unk34; 
    uint32_t unk38; 
    uint32_t unk3c; 
    uint32_t unk40; 
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

bool FUN_1407a4050(void* source);
void FUN_141b0f450(void* lock, void* state);
void* FUN_141b13f70(void* heap, uint32_t size, uint32_t alignment);

Node_1407a43d0** FUN_1407a43d0(Node_1407a43d0** source, Node_1407a43d0** out, Node_1407a43d0** list, const Data_1407a43d0* data)
{
    if (*source == 0)
    {
        if (!FUN_1407a4050(source))
        {
            *out = *source;
            return out;
        }
        *list = *source;
    }

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* heap = DAT_1438cc980.GetThreadScrapHeap();
    Node_1407a43d0* node = (Node_1407a43d0*)FUN_141b13f70(heap, 0x48, 8);
    if (node == 0)
    {
        *out = *source;
        return out;
    }

    uint32_t* fields = &node->unk10;
    if (fields != 0)
    {
        fields[0] = data->unk00;
        fields[1] = data->unk04;
        fields[2] = data->unk08;
        fields[3] = data->unk0c;
        fields[4] = data->unk10;
        fields[5] = data->unk14;
        fields[6] = data->unk18;
        fields[7] = data->unk1c;
        fields[8] = data->unk20;
        fields[9] = data->unk24;
        fields[10] = data->unk28;
        fields[11] = data->unk2c;
        fields[12] = data->unk30;
    }

    Node_1407a43d0* head = *list;
    *out = node;
    node->previous = head;
    node->next = head->next;
    head->next->previous = node;
    head->next = node;
    return out;
}
}   // namespace f4m_1407a43d0

// @f4 0x1407a44e0
namespace f4m_1407a44e0 {
extern const void* const DAT_142c4a948[];
extern bool FUN_141b10f40(BSTArrayBase*, void*, uint32_t, uint32_t, uint32_t);
// src: REASONED from the nested heap array and reserve call.
bool ReserveNestedHeapArray_1407a44e0(uint8_t* fields, uint32_t count) {
    uint8_t* array = fields + 0x90;
    auto* storage = reinterpret_cast<BSTArrayHeapAllocator*>(array);
    auto* entries = reinterpret_cast<BSTArrayBase*>(array + 0x10);
    const void* callback[] = {DAT_142c4a948, array};
    return FUN_141b10f40(entries, callback, storage->capacity, count, 72);
}
}   // namespace f4m_1407a44e0

// @f4 0x1407a4520
namespace f4m_1407a4520 {
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;          // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

struct SmallArray_1407a4520 : public BSTSmallArrayHeapAllocator<0x70>
{
    BSTArrayBase base;          // 0x78
};

struct Owner_1407a4520
{
    char pad00[8];
    SmallArray_1407a4520 array; // 0x08

    void FUN_1407a4520(uint32_t newSize);
};

void Owner_1407a4520::FUN_1407a4520(uint32_t newSize)
{
    SmallArray_1407a4520* self = &array;
    uint32_t capacity = self->capacity & ~0x80000000;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x70> > functor(self);
    FUN_141b10f40(&self->base, functor, capacity, newSize, 0x38);
}
}   // namespace f4m_1407a4520

// @f4 0x1407a46d0
namespace f4m_1407a46d0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1407a46d0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1407a46d0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 72);
}
}   // namespace f4m_1407a46d0

// @f4 0x1407a4710
namespace f4m_1407a4710 {
struct BSVirtualPathingNode;  // BSVirtualPathingNode

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>
struct BSVirtualPathingNodeArraySmall112 : BSTSmallArrayHeapAllocator<112>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSVirtualPathingNodeArraySmall112::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<112>> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 56  /* sizeof(BSVirtualPathingNode) */);
}
}   // namespace f4m_1407a4710

// @f4 0x1407a4cd0
namespace f4m_1407a4cd0 {
class PathingRequestHide;
class PathBuilderHide
{
public:
    class PathBuilderHidePath;
};

char* FUN_14028a4f0();
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);
bool FUN_140289100(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void FUN_14028a780(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestHide, PathBuilderHide::PathBuilderHidePath>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = FUN_14028a4f0() + 8;
    unsigned int hashOut;
    FUN_141b107a0(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!FUN_140289100(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        FUN_14028a780(registry);
    }
}

template AutoRegisterPathBuilderFactory<PathingRequestHide, PathBuilderHide::PathBuilderHidePath>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_1407a4cd0

// @f4 0x1407a4e00
namespace f4m_1407a4e00 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d00;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1407a4e00(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d00;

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
}   // namespace f4m_1407a4e00
