// src/f4staging/f4blk_141fc0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <atomic>

// @f4 0x141fc83a0
namespace f4m_141fc83a0 {
struct Object_141fc83a0
{
    uint8_t unk00[0x14];
    uint32_t value; // 0x14
};

// Returns the 32-bit field at offset 0x14.
uint32_t FUN_141fc83a0(const Object_141fc83a0* object)
{
    return object->value;
}
}   // namespace f4m_141fc83a0

// @f4 0x141fc83b0
namespace f4m_141fc83b0 {
struct BlockAllocator
{
    virtual void* Allocate(uint32_t bytes);
    virtual void* AllocateBuffer(uint32_t& bytes);
    virtual void Free(void* block, uint32_t bytes);
    virtual void* Resize(void* block, uint32_t oldBytes, uint32_t newBytes);
    virtual void FreeBuffer(void* block, uint32_t bytes);
};

struct ArrayStorage
{
    void* entries;
    uint32_t length;
    int32_t capacityAndFlags;

    void FUN_141fc83b0(BlockAllocator* allocator);
};

void ArrayStorage::FUN_141fc83b0(BlockAllocator* allocator)
{
    const int32_t capacity = capacityAndFlags;
    length = 0;
    if (capacity >= 0)
        allocator->FreeBuffer(entries, (static_cast<uint32_t>(capacity) & 0x3fffffffu) * 16);
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141fc83b0

// @f4 0x141fc8410
namespace f4m_141fc8410 {
class hkMemoryAllocator;

// Havok's result code; its constructor makes functions return it through a hidden pointer.
struct hkResult {
    enum Value { HK_SUCCESS = 0, HK_FAILURE = 1 };
    hkResult(Value value) : m_enum(value) {}
    Value m_enum;
};

extern hkResult FUN_1414d7140(hkMemoryAllocator& alloc, void* array, int capacity, int elementSize);

// An hkArray of 16-byte elements.
struct hkArray16141fc8410 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkResult reserve(hkMemoryAllocator& alloc, int n);
};

// src: reasoned name (Havok hkArrayBase::reserve for a 16-byte element: grow to max(n, 2 * capacity))
hkResult hkArray16141fc8410::reserve(hkMemoryAllocator& alloc, int n)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < n) {
        int doubled = 2 * capacity;
        return FUN_1414d7140(alloc, this, n < doubled ? doubled : n, 16);
    }
    return hkResult::HK_SUCCESS;
}
}   // namespace f4m_141fc8410

// @f4 0x141fc8480
namespace f4m_141fc8480 {
// src: Havok (hkArrayBase<T>::_setSize for a 16-byte element with a constructor): reserves max(n, twice the
// capacity) through hkArrayUtil::_reserve when needed, constructs the new elements (each set to (0, 0, 0, 0) by
// FUN_141fc0830) and sets the size to n.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element141fc8480
{
    Element141fc8480() { FUN_141fc0830(0.0f, 0.0f, 0.0f, 0.0f); }
    void FUN_141fc0830(float x, float y, float z, float w) throw();

    float values[4];
};

// src: Havok (hkArrayUtil::construct)
template <class T>
inline void Construct141fc8480(T* p, int n)
{
    for (int i = 0; i < n; ++i)
        ::new ((void*)(p + i)) T();
}

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase141fc8480
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult FUN_1414d7140(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
void hkArrayBase141fc8480<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    if (getCapacity() < n) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (n < capacity2) ? capacity2 : n;
        FUN_1414d7140(alloc, this, newCapacity, sizeof(T));
    }
    Construct141fc8480(m_data + m_size, n - m_size);
    m_size = n;
}

template class hkArrayBase141fc8480<Element141fc8480>;
}   // namespace f4m_141fc8480

// @f4 0x141fc8540
namespace f4m_141fc8540 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator141fc8540 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char DAT_14382a4d0[];

// A 16-byte element.
struct Item141fc8540 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray141fc8540 {
    Item141fc8540* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void FUN_141fc8540();
};

// hkArray::clearAndDeallocate.
void HavokArray141fc8540::FUN_141fc8540()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator141fc8540*>(DAT_14382a4d0)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item141fc8540)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_141fc8540

// @f4 0x141fc86d0
namespace f4m_141fc86d0 {
struct DataBlockSwap
{
    uint64_t field00;
    uint32_t field08;
    uint32_t field0c;
};

extern "C" void FUN_141fc86d0(DataBlockSwap* dest, DataBlockSwap* src)
{
    uint64_t src_f00 = src->field00;
    uint64_t dest_f00 = dest->field00;
    dest->field00 = src_f00;
    src->field00 = dest_f00;

    uint32_t src_f08 = src->field08;
    uint32_t dest_f08 = dest->field08;
    dest->field08 = src_f08;
    src->field08 = dest_f08;

    uint32_t src_f0c = src->field0c;
    uint32_t dest_f0c = dest->field0c;
    dest->field0c = src_f0c;
    src->field0c = dest_f0c;
}
}   // namespace f4m_141fc86d0

// @f4 0x141fc8700
namespace f4m_141fc8700 {
struct DataBlockSwap
{
    uint64_t field00;
    uint32_t field08;
    uint32_t field0c;
};

extern "C" void FUN_141fc8700(DataBlockSwap* dest, DataBlockSwap* src)
{
    uint64_t src_f00 = src->field00;
    uint64_t dest_f00 = dest->field00;
    dest->field00 = src_f00;
    src->field00 = dest_f00;

    uint32_t src_f08 = src->field08;
    uint32_t dest_f08 = dest->field08;
    dest->field08 = src_f08;
    src->field08 = dest_f08;

    uint32_t src_f0c = src->field0c;
    uint32_t dest_f0c = dest->field0c;
    dest->field0c = src_f0c;
    src->field0c = dest_f0c;
}
}   // namespace f4m_141fc8700

// @f4 0x141fc8730
namespace f4m_141fc8730 {
extern "C" void* DAT_142e48b20;

struct hkbAttachmentSetup_141fc8730 {
    void* vtable;
    uint32_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint8_t unk2c;
};

extern "C" hkbAttachmentSetup_141fc8730* FUN_141fc8730(hkbAttachmentSetup_141fc8730* self)
{
    self->vtable = &DAT_142e48b20;
    self->unk08 = 0xffff0001;
    self->unk10 = 0;
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x18) = 0x3e99999aULL;
    self->unk20 = 0;
    self->unk24 = 0x3f800000;
    self->unk28 = 0x43340000;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk2c = 0;
    return self;
}
}   // namespace f4m_141fc8730

// @f4 0x141fc8770
namespace f4m_141fc8770 {
struct Object;
struct Arg1;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	Member10_Object k10;
};

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x10];
	Member10_Arg1 k10;
};

extern void* DAT_142e48b20[];
void FUN_1416550a0(void*, void*, unsigned int);

Object* FUN_141fc8770(Object* apThis, Arg1* apArg1)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = DAT_142e48b20;
	FUN_1416550a0(&apThis->k10, &apArg1->k10, 0x1d);
	return apThis;
}
}   // namespace f4m_141fc8770

// @f4 0x141fc87c0
namespace f4m_141fc87c0 {
struct Assignment
{
    int32_t m_attributeIndex;
    float m_attributeValue;
};

struct Assignments
{
    Assignment* m_data;
    int32_t m_size;
};

struct AttributeModifier
{
    char pad0[0x58];
    Assignments m_assignments;
};

struct Tracks
{
    char pad0[4];
    int32_t m_numTracks;
    char pad8[0x6a];
    int16_t m_numData;
    int16_t m_dataOffset;
    char pad76[6];
    int8_t m_storage;
};

struct GeneratorOutput
{
    Tracks* m_tracks;
};

// hkbAttributeModifierUtils::modifyInternal  // src: PDB 1.10.155
void FUN_141fc87c0(const AttributeModifier* mod, const int32_t* attributeIdMap,
                   GeneratorOutput* inOut)
{
    Tracks* tracks = inOut->m_tracks;
    if (tracks->m_numTracks > 6 && (tracks->m_storage & 0x10) == 0)
    {
        float* data = reinterpret_cast<float*>(reinterpret_cast<char*>(tracks) +
                                               tracks->m_dataOffset);
        int32_t index = 0;
        for (;;)
        {
            if (index >= mod->m_assignments.m_size)
                break;
            const Assignment* assignment = &mod->m_assignments.m_data[index];
            const int32_t sourceIndex = assignment->m_attributeIndex;
            if (sourceIndex != -1)
            {
                const int32_t destIndex = attributeIdMap[sourceIndex];
                if (destIndex >= 0 && destIndex < tracks->m_numData)
                    data[destIndex] = assignment->m_attributeValue;
            }
            ++index;
        }
    }
}
}   // namespace f4m_141fc87c0
