// src/f4staging/f4blk_141630000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141634040
namespace f4m_141634040 {
struct NameField {
    const char* data;
};

struct NodeField {
    uint64_t unk00;
};

void FUN_141b41ca0(NameField* name);
void FUN_1414a5bd0(NodeField* node);

struct NamedNodeRef {
    NameField name;
    NodeField node;
    int32_t index;
    uint32_t count;
    uint32_t flags;
};

// Initialises the reference: empty name, empty node, index -1 and cleared counters.
NamedNodeRef* FUN_141634040(NamedNodeRef* ref) {
    FUN_141b41ca0(&ref->name);
    FUN_1414a5bd0(&ref->node);
    ref->index = -1;
    ref->count = 0;
    ref->flags = 0;
    return ref;
}
}   // namespace f4m_141634040

// @f4 0x141634150
namespace f4m_141634150 {
extern "C" void FUN_1414b0100(void* self);
extern "C" void FUN_1414b0210(void* dst, void* src);

struct Cls_141634150 {
    uint64_t unk00;
    uint8_t unk08;
};

extern "C" Cls_141634150* FUN_141634150(Cls_141634150* self, Cls_141634150* other)
{
    FUN_1414b0100(self);
    if (self != other) {
        FUN_1414b0210(self, other);
        self->unk08 = other->unk08;
    }
    return self;
}
}   // namespace f4m_141634150

// @f4 0x141634a80
namespace f4m_141634a80 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	Member10 k10;
};
extern void* DAT_142dbecd8[];
void FUN_1414b0100(void* apThis);

Object* FUN_141634a80(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = DAT_142dbecd8;
	FUN_1414b0100(&apThis->k10);
	return apThis;
}
}   // namespace f4m_141634a80

// @f4 0x141634ab0
namespace f4m_141634ab0 {
// src: reasoned; a one-byte tag value passed by value (value-initialized, so false)
struct Tag_141632e20 {
    bool value;
};

void FUN_1417c88c0(void* object, Tag_141632e20 tag);

struct Object_141634ab0 {
    void* data;          // 00
    unsigned int size;   // 08
    unsigned int flags;  // 0c
    char member[8];      // 10
};

// src: reasoned; empties the object (flags 0x80000000) and initializes its +0x10 member; returns the object. Name unknown.
Object_141634ab0* FUN_141634ab0(Object_141634ab0* object)
{
    object->flags = 0x80000000;
    object->data = 0;
    object->size = 0;
    FUN_1417c88c0(object->member, Tag_141632e20());
    return object;
}
}   // namespace f4m_141634ab0

// @f4 0x141634b10
namespace f4m_141634b10 {
struct Entry
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void FUN_141b41e60(Entry* entry);
void FUN_141b114b0(Object* object);
void FUN_141b10fc0(uint32_t* count);

void FUN_141634b10(Object* object)
{
    Entry* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                FUN_141b41e60(entry);
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        FUN_141b114b0(object);
        object->count = 0;
    }
    FUN_141b10fc0(&object->count);
}
}   // namespace f4m_141634b10

// @f4 0x141634b70
namespace f4m_141634b70 {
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

    void FUN_141634b70();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_141634b70()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_141634b70

// @f4 0x141634ba0
namespace f4m_141634ba0 {
struct BSTEventSinkBSActiveGraphIfInactiveEvent;  // BSTEventSink<BSActiveGraphIfInactiveEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSActiveGraphIfInactiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141634ba0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSActiveGraphIfInactiveEventPtrArray::FUN_141634ba0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141634ba0

// @f4 0x141634be0
namespace f4m_141634be0 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141634be0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSAnimationGraphEventPtrArray::FUN_141634be0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141634be0

// @f4 0x141634c20
namespace f4m_141634c20 {
struct BSTEventSinkBSMovementDataChangedEvent;  // BSTEventSink<BSMovementDataChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSMovementDataChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMovementDataChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141634c20();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSMovementDataChangedEventPtrArray::FUN_141634c20()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141634c20

// @f4 0x141634c60
namespace f4m_141634c60 {
struct BSTEventSinkBSSubGraphActivationUpdate;  // BSTEventSink<BSSubGraphActivationUpdate>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSSubGraphActivationUpdate>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSubGraphActivationUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141634c60();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSSubGraphActivationUpdatePtrArray::FUN_141634c60()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141634c60

// @f4 0x141634ca0
namespace f4m_141634ca0 {
struct BSTEventSinkBSTransformDeltaEvent;  // BSTEventSink<BSTransformDeltaEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTransformDeltaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTransformDeltaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141634ca0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTransformDeltaEventPtrArray::FUN_141634ca0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141634ca0

// @f4 0x141634ce0
namespace f4m_141634ce0 {
struct BShkNonTransformController;  // BShkNonTransformController
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator>
struct BShkNonTransformControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141634ce0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BShkNonTransformControllerPtrArray::FUN_141634ce0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141634ce0

// @f4 0x141634d20
namespace f4m_141634d20 {
struct Tail20
{
	unsigned int m_value;
};

void FUN_141b10fc0(Tail20* a_tail);

// A buffer whose data is stored inline when the high bit of its header is set, otherwise behind a pointer.
struct InlineBuffer
{
	unsigned int m_header;
	unsigned int m_pad04;
	void* m_data;
	unsigned long long m_word10;
	unsigned long long m_word18;
	Tail20 m_tail;

	void* GetData()
	{
		return (m_header & 0x80000000) ? (void*)&m_data : m_data;
	}

	void FUN_141b11be0();
	void FUN_141634d20();
};

void InlineBuffer::FUN_141634d20()
{
	if (GetData())
	{
		FUN_141b11be0();
		m_tail.m_value = 0;
	}
	FUN_141b10fc0(&m_tail);
}
}   // namespace f4m_141634d20

// @f4 0x141634d60
namespace f4m_141634d60 {
struct BSBoneLODSetting;  // BSBoneLODSetting
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>
struct BSBoneLODSettingArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141634d60();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSBoneLODSettingArray::FUN_141634d60()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141634d60

// @f4 0x141634da0
namespace f4m_141634da0 {
struct BShkbAnimationGraph_DeferredMove;  // BShkbAnimationGraph::DeferredMove
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BShkbAnimationGraph::DeferredMove, BSTArrayHeapAllocator>
struct BShkbAnimationGraph_DeferredMoveArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141634da0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BShkbAnimationGraph_DeferredMoveArray::FUN_141634da0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141634da0

// @f4 0x141634de0
namespace f4m_141634de0 {
// src: PC_PDB_2019 0x141634de0
// BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo, BSTSmallArrayHeapAllocator<24> >::~BSTArray()
// (BSAnimation/BShkbAnimationGraph.cpp): destroys the elements, frees the storage and the BSTArrayBase part.

// src: symbol map (~BSFixedString is bound)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

// BSTArrayBase destructor (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);

class BShkbAnimationGraph
{
public:
    // src: PC_PDB_2019 (BShkbAnimationGraph::PushedSpeedContourInfo, 24 bytes)
    struct PushedSpeedContourInfo
    {
        void* pContour;               // 00
        BSFixedString kName;          // 08
        float fSpeed;                 // 10
    };
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
    }
};

template class BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo, BSTSmallArrayHeapAllocator<24> >;
}   // namespace f4m_141634de0

// @f4 0x141634f60
namespace f4m_141634f60 {
struct Entry
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void FUN_141b41e60(Entry* entry);
void FUN_141b114b0(Object* object);
void FUN_141b10fc0(uint32_t* count);

void FUN_141634f60(Object* object)
{
    Entry* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                FUN_141b41e60(entry);
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        FUN_141b114b0(object);
        object->count = 0;
    }
    FUN_141b10fc0(&object->count);
}
}   // namespace f4m_141634f60

// @f4 0x141634fc0
namespace f4m_141634fc0 {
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

    void FUN_141634fc0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_141634fc0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_141634fc0

// @f4 0x141634ff0
namespace f4m_141634ff0 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// An object kept alive by an intrusive reference count.
struct RefCountedItem_141634ff0 {
    virtual ~RefCountedItem_141634ff0();

    long refCount;  // 08
};

// A BSTArray of reference-counted pointers.
struct RefCountedItemArray_141634ff0 {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void FUN_141634ff0(RefCountedItemArray_141634ff0* array)
{
    RefCountedItem_141634ff0** items = static_cast<RefCountedItem_141634ff0**>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        if (count) {
            for (uint64_t i = count; i != 0; --i) {
                RefCountedItem_141634ff0* item = *items;
                if (item && _InterlockedDecrement(&item->refCount) == 0) {
                    delete item;
                }
                ++items;
            }
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}
}   // namespace f4m_141634ff0
