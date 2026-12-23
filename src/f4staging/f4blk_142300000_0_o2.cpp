// src/f4staging/f4blk_142300000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>

// @f4 0x142300380
namespace f4m_142300380 {
class DispatchInterface142300380_14 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint8_t, uint64_t) = 0;
};

uint64_t FUN_142300380(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x90);
    return reinterpret_cast<DispatchInterface142300380_14*>(value1)->Invoke(arg2, (static_cast<uint8_t>(arg3) & 1), arg1);
}
}   // namespace f4m_142300380

// @f4 0x1423003a0
namespace f4m_1423003a0 {
// Projects the point (x, y) onto the segment from (x1, y1) to (x2, y2),
// returning the normalized position along the segment. // src: PDB 1.10.155 (Scaleform::Render::Math2D::PointToSegmentPos)
float PointToSegmentPos(float x1, float y1, float x2, float y2, float x, float y)
{
    float dx = x2 - x1;
    float dy = y2 - y1;
    if (dx != 0.0f || dy != 0.0f)
        return ((x - x1) * dx + (y - y1) * dy) / (dy * dy + dx * dx);
    return 0.0f;
}
}   // namespace f4m_1423003a0

// @f4 0x142300400
namespace f4m_142300400 {
void FUN_142300470();

void FUN_142300400(void)
{
    FUN_142300470();
    return;
}
}   // namespace f4m_142300400

// @f4 0x142300410
namespace f4m_142300410 {
struct Counted
{
    uint8_t unknown000[8];
    uint32_t count;
};

struct Element
{
    Counted* object;
    uint64_t value;
};

struct Container
{
    Element* elements;
    uint64_t size;
};

void FUN_142301000(Container* container, Container* other, uint64_t newSize);

void FUN_142300410(Container* container, Element* element)
{
    FUN_142301000(container, container, container->size + 1);
    Element* slot = &container->elements[container->size - 1];
    if (slot != NULL)
    {
        Counted* counted = element->object;
        if (counted != NULL)
            ++counted->count;
        slot->object = element->object;
        slot->value = element->value;
    }
}
}   // namespace f4m_142300410

// @f4 0x142300470
namespace f4m_142300470 {
void FUN_142300ca0(void* obj, void* array, uint64_t newCapacity);

struct GrowableArray {
    void** data;        // +0x00
    uint64_t count;     // +0x08
    uint64_t capacity;  // +0x10
};

static inline void Resize(GrowableArray* array, uint64_t newCount)
{
    if (newCount < array->count) {
        if (newCount < (array->capacity >> 1)) {
            FUN_142300ca0(array, array, newCount);
        }
    } else if (newCount > array->capacity) {
        FUN_142300ca0(array, array, newCount + (newCount >> 2));
    }
    array->count = newCount;
}

void FUN_142300470(GrowableArray* array, void** value)
{
    Resize(array, array->count + 1);
    void** slot = &array->data[array->count - 1];
    if (slot != 0) {
        *slot = *value;
    }
}
}   // namespace f4m_142300470

// @f4 0x1423004f0
namespace f4m_1423004f0 {
struct Counted
{
    uint8_t unknown000[8];
    uint32_t count;
};

struct Element
{
    Counted* object;
    uint64_t value;
};

struct Container
{
    Element* elements;
    uint64_t size;
};

void FUN_142301000(Container* container, Container* other, uint64_t newSize);

void FUN_1423004f0(Container* container, Element* element)
{
    FUN_142301000(container, container, container->size + 1);
    Element* slot = &container->elements[container->size - 1];
    if (slot != NULL)
    {
        Counted* counted = element->object;
        if (counted != NULL)
            ++counted->count;
        slot->object = element->object;
        slot->value = element->value;
    }
}
}   // namespace f4m_1423004f0

// @f4 0x142300a90
namespace f4m_142300a90 {
struct Entry_142300a90 {
    int value;
    float weight;
};

struct Container_142300a90 {
    Entry_142300a90* entries;
};

void FUN_142300f10(Container_142300a90* container, int64_t count);
int FUN_1422fbc20(void* source, int index);
int FUN_1422fb5b0(void* source, int index);

void FUN_142300a90(Container_142300a90* container, void* source, int count, int index, int extra)
{
    FUN_142300f10(container, count);

    for (int64_t i = 0; i < count; ++i)
    {
        Entry_142300a90* entries = container->entries;
        entries[i].value = FUN_1422fbc20(source, index);

        entries = container->entries;
        entries[i].weight = (float)FUN_1422fb5b0(source, extra);
    }
}
}   // namespace f4m_142300a90

// @f4 0x142300ca0
namespace f4m_142300ca0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace GFx {
class StaticTextRecord;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142300ca0
template <>
void ArrayDataBase<Scaleform::GFx::StaticTextRecord*, AllocatorLH<Scaleform::GFx::StaticTextRecord*, 258>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::StaticTextRecord*, 258> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::StaticTextRecord**)Allocator::Realloc(Data, sizeof(Scaleform::GFx::StaticTextRecord*) * newCapacity);
        } else {
            Data = (Scaleform::GFx::StaticTextRecord**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::StaticTextRecord*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_142300ca0

// @f4 0x142300d40
namespace f4m_142300d40 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace GFx {
class StaticTextCharacter;

class StaticTextSnapshotData
{
public:
    struct CharRef
    {
        Scaleform::Ptr<Scaleform::GFx::StaticTextCharacter> pChar;
        unsigned __int64 CharCount;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142300d40
template <>
void ArrayDataBase<Scaleform::GFx::StaticTextSnapshotData::CharRef, AllocatorLH<Scaleform::GFx::StaticTextSnapshotData::CharRef, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::StaticTextSnapshotData::CharRef, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::StaticTextSnapshotData::CharRef*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::StaticTextSnapshotData::CharRef) * newCapacity);
        } else {
            Data = (Scaleform::GFx::StaticTextSnapshotData::CharRef*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::StaticTextSnapshotData::CharRef) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_142300d40

// @f4 0x142300de0
namespace f4m_142300de0 {
// Scaleform::ArrayDataBase<Scaleform::GFx::StaticTextRecord::GlyphEntry,
//     Scaleform::AllocatorLH<Scaleform::GFx::StaticTextRecord::GlyphEntry, 258>,
//     Scaleform::ArrayDefaultPolicy>::Reserve  // src: PDB 1.10.155
//
// Grows or shrinks the glyph buffer to exactly newCapacity elements (rounded up
// to the policy granularity), reusing the block when it can be reallocated.

namespace Scaleform
{
	// Allocator debug tag stored with every allocation (release build: StatId only).
	struct AllocInfo
	{
		AllocInfo(unsigned a_statId, const char*, unsigned) : statId(a_statId) {}

		unsigned statId;  // 00
	};

	// Global Scaleform memory heap; the virtual slots below are the ones Reserve uses.
	class MemoryHeap
	{
	public:
		virtual void Unk00();
		virtual void Unk01();
		virtual void Unk02();
		virtual void Unk03();
		virtual void Unk04();
		virtual void Unk05();
		virtual void Unk06();
		virtual void Unk07();
		virtual void Unk08();
		virtual void Unk09();
		virtual void Unk0A();
		virtual void* Realloc(void* a_old, size_t a_newSize);  // 58
		virtual void Free(void* a_memory);  // 60
		virtual void Unk0D();
		virtual void* AllocAutoHeap(const void* a_heapAddr, size_t a_size, const AllocInfo* a_info);  // 70
	};
}

extern Scaleform::MemoryHeap* DAT_146577eb0;  // Scaleform::Memory::pGlobalHeap

struct Memory
{
	static void* AllocAutoHeap(const void* a_heapAddr, size_t a_size, const Scaleform::AllocInfo& a_info)
	{
		return DAT_146577eb0->AllocAutoHeap(a_heapAddr, a_size, &a_info);
	}
	static void* Realloc(void* a_old, size_t a_size) { return DAT_146577eb0->Realloc(a_old, a_size); }
	static void Free(void* a_memory) { DAT_146577eb0->Free(a_memory); }
};

// AllocatorLH<GlyphEntry, 258>: allocates from the global heap and tags the block
// with stat id 258 (0x102).
struct HeapAllocator
{
	static bool IsMovable() { return true; }
	static void* Alloc(const void* a_heapAddr, size_t a_size, const char*, unsigned)
	{
		return Memory::AllocAutoHeap(a_heapAddr, a_size, Scaleform::AllocInfo(0x102, 0, 0));
	}
	static void* Realloc(void* a_old, size_t a_size, const char*, unsigned)
	{
		return Memory::Realloc(a_old, a_size);
	}
	static void Free(void* a_memory) { Memory::Free(a_memory); }
};

// ArrayDefaultPolicy: shrinking is allowed, minimum capacity is zero, granularity 4.
struct ArrayDefaultPolicy
{
	size_t capacity;  // 0
	bool NeverShrinking() const { return false; }
	size_t GetMinCapacity() const { return 0; }
	size_t GetGranularity() const { return 4; }
	void SetCapacity(size_t c) { capacity = c; }
};

struct PointerArrayData
{
	void** data;                // 00
	size_t size;                // 08
	ArrayDefaultPolicy policy;  // 10
};

void FUN_142300de0(PointerArrayData* a_self, const void* pheapAddr, size_t newCapacity)
{
	if (a_self->policy.NeverShrinking() && newCapacity < a_self->policy.capacity)
		return;
	if (newCapacity < a_self->policy.GetMinCapacity())
		newCapacity = a_self->policy.GetMinCapacity();

	if (newCapacity == 0)
	{
		if (a_self->data)
		{
			HeapAllocator::Free(a_self->data);
			a_self->data = 0;
		}
		a_self->policy.SetCapacity(0);
	}
	else
	{
		size_t gran = a_self->policy.GetGranularity();
		newCapacity = (newCapacity + gran - 1) / gran * gran;
		if (a_self->data)
		{
			if (HeapAllocator::IsMovable())
			{
				a_self->data = static_cast<void**>(HeapAllocator::Realloc(a_self->data, sizeof(void*) * newCapacity, 0, 0));
			}
			else
			{
				// Non-movable allocators allocate a new block, copy the live elements, free the old.
				void** newData = static_cast<void**>(HeapAllocator::Alloc(pheapAddr, sizeof(void*) * newCapacity, 0, 0));
				size_t i, s;
				s = (a_self->size < newCapacity) ? a_self->size : newCapacity;
				for (i = 0; i < s; ++i)
					newData[i] = a_self->data[i];
				HeapAllocator::Free(a_self->data);
				a_self->data = newData;
			}
		}
		else
		{
			a_self->data = static_cast<void**>(HeapAllocator::Alloc(pheapAddr, sizeof(void*) * newCapacity, 0, 0));
		}
		a_self->policy.SetCapacity(newCapacity);
	}
}
}   // namespace f4m_142300de0

// @f4 0x142300e90
namespace f4m_142300e90 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
    uint64_t unknown010;
};

void FUN_142300ca0(Object* object, Object* owner, uint64_t count);

void FUN_142300e90(Object* object, uint64_t value)
{
    if (value < object->unknown008)
    {
        if (value < object->unknown010 / 2)
        {
            FUN_142300ca0(object, object, value);
            object->unknown008 = value;
            return;
        }
    }
    else if (value > object->unknown010)
    {
        FUN_142300ca0(object, object, value + value / 4);
        object->unknown008 = value;
        return;
    }
    object->unknown008 = value;
}
}   // namespace f4m_142300e90

// @f4 0x142300f10
namespace f4m_142300f10 {
namespace Scaleform {

typedef size_t UPInt;

template <class T>
inline T* Construct(void* p) { return ::new(p) T(); }

template <class T, int SID>
struct AllocatorLH {
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
    static void ConstructArray(void* p, UPInt count)
    {
        unsigned char* pdata = (unsigned char*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct<T>(pdata);
    }
};

struct ArrayDefaultPolicy {
    UPInt GetCapacity() const { return Capacity; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
};

namespace GFx {

    class StaticTextRecord {
    public:
        // One glyph of a static text record: the glyph index and the advance to the next one.
        class GlyphEntry {
        public:
            GlyphEntry() : Index(~0u), Advance(0.0f) {}

            unsigned Index;
            float Advance;
        };
    };

}

// src: PC_PDB_2019 0x142300f10
template void ArrayData<GFx::StaticTextRecord::GlyphEntry, AllocatorLH<GFx::StaticTextRecord::GlyphEntry, 258>, ArrayDefaultPolicy>::Resize(UPInt);

}
}   // namespace f4m_142300f10

// @f4 0x142300fa0
namespace f4m_142300fa0 {
// Sets the element count of a growable buffer, reallocating when it outgrows or shrinks well below its capacity.
struct GrowBuffer
{
    void* data;
    unsigned long long size;
    unsigned long long capacity;
};

void FUN_142300ca0(GrowBuffer* buffer, void* context, unsigned long long newCapacity);

void FUN_142300fa0(GrowBuffer* buffer, void* context, unsigned long long count)
{
    if (count < buffer->size) {
        if (count < (buffer->capacity >> 1)) {
            FUN_142300ca0(buffer, context, count);
        }
    } else if (count > buffer->capacity) {
        FUN_142300ca0(buffer, context, count + (count >> 2));
    }
    buffer->size = count;
}
}   // namespace f4m_142300fa0
