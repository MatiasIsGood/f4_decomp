// src/f4staging/f4blk_142310000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142310270
namespace f4m_142310270 {
struct ByteBuffer
{
    const uint8_t* data;
};

// Reads a value packed in 1-4 bytes: the low two bits of the first byte give the extra byte count, the remaining
// bits form the low six bits of the value. Returns the number of bytes read.
struct PackedReader
{
    ByteBuffer* buffer;

    uint32_t FUN_142310270(uint32_t position, uint32_t* value) const;
};

uint32_t PackedReader::FUN_142310270(uint32_t position, uint32_t* value) const
{
    const uint8_t* data = buffer->data;
    uint32_t low = data[position];
    uint32_t extra = low & 3;
    low >>= 2;
    switch (extra)
    {
    case 0:
        *value = low;
        return 1;
    case 1:
        *value = (data[position + 1] << 6) | low;
        return 2;
    case 2:
        *value = (((data[position + 2] << 8) | data[position + 1]) << 6) | low;
        return 3;
    default:
        *value = (((((data[position + 3] << 8) | data[position + 2]) << 8) | data[position + 1]) << 6) | low;
        return 4;
    }
}
}   // namespace f4m_142310270

// @f4 0x1423103e0
namespace f4m_1423103e0 {
extern void FUN_14210ec90(void* value);

void FUN_1423103e0(void*, void* value)
{
    FUN_14210ec90(value);
}
}   // namespace f4m_1423103e0

// @f4 0x1423103f0
namespace f4m_1423103f0 {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void* Alloc(UPInt size, const AllocInfo* info);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

}

extern Scaleform::MemoryHeap* DAT_146577eb0; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* Alloc(UPInt size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
		static void Free(void* p) { DAT_146577eb0->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseGH {
	public:
		static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T, int Stat>
	struct AllocatorGH : AllocatorBaseGH<Stat> {
		static bool IsMovable() { return true; }
	};

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x1423103f0
	template <>
	void ArrayDataBase<int, AllocatorGH<int, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				AllocatorGH<int, 2>::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			newCapacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (int*)AllocatorGH<int, 2>::Realloc(Data, sizeof(int) * newCapacity);
			else
				Data = (int*)AllocatorGH<int, 2>::Alloc(pheapAddr, sizeof(int) * newCapacity);
			Policy.SetCapacity(newCapacity);
		}
	}
}
}   // namespace f4m_1423103f0

// @f4 0x142310490
namespace f4m_142310490 {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void v10();
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
		virtual void v13();
		virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
	};
}

extern Scaleform::MemoryHeap* DAT_146577eb0; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info) { return DAT_146577eb0->AllocAutoHeap(thisPtr, size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
		static void Free(void* p) { DAT_146577eb0->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseLH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	namespace GFx { namespace FontData { struct AdvanceEntry { char data[12]; }; } }

	template <class T, int Stat>
	struct AllocatorLH : AllocatorBaseLH<Stat> {
		static bool IsMovable() { return true; }
	};

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return false; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x142310490
	template <>
	void ArrayDataBase<GFx::FontData::AdvanceEntry, AllocatorLH<GFx::FontData::AdvanceEntry, 261>, ArrayDefaultPolicy >::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		typedef AllocatorLH<GFx::FontData::AdvanceEntry, 261> Alloc;
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				Alloc::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			UPInt capacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (GFx::FontData::AdvanceEntry*)Alloc::Realloc(Data, sizeof(GFx::FontData::AdvanceEntry) * capacity);
			else
				Data = (GFx::FontData::AdvanceEntry*)Alloc::Alloc(pheapAddr, sizeof(GFx::FontData::AdvanceEntry) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace f4m_142310490

// @f4 0x142310530
namespace f4m_142310530 {
extern "C" { extern void* const DAT_146577eb0; }

namespace Scaleform {
namespace GFx {
namespace { struct Range { unsigned int value; }; }
}}

typedef unsigned __int64 UPInt;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt Capacity;
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool NeverShrinking() const { return false; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt c) { Capacity = c; }
};

class Heap {
public:
    virtual void v00()=0; virtual void v01()=0; virtual void v02()=0;
    virtual void v03()=0; virtual void v04()=0; virtual void v05()=0;
    virtual void v06()=0; virtual void v07()=0; virtual void v08()=0;
    virtual void v09()=0;
    virtual void* Alloc(UPInt, unsigned*)=0;
    virtual void* Realloc(void*, UPInt)=0;
    virtual void Free(void*)=0;
};

template<class T, int SID> struct AllocatorGH
{
    static void* Alloc(void const*, UPInt size)
    {
        unsigned flags = 2;
        return ((Heap*)DAT_146577eb0)->Alloc(size, &flags);
    }
    static void* Realloc(void const*, void* p, UPInt size)
    {
        return ((Heap*)DAT_146577eb0)->Realloc(p, size);
    }
    static void Free(void* p) { if (p) ((Heap*)DAT_146577eb0)->Free(p); }
};

template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    // src: PC_PDB_2019 0x142310530
    void Reserve(void const* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < GetCapacity()) return;
        if (newCapacity < Policy.GetMinCapacity()) newCapacity = Policy.GetMinCapacity();
        if (newCapacity == 0) {
            if (Data) { Allocator::Free(Data); Data = 0; }
            Policy.SetCapacity(0);
        } else {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data) {
                Data = (T*)Allocator::Realloc(pheapAddr, Data, sizeof(T) * newCapacity);
            } else {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }
    UPInt GetCapacity() const { return Policy.GetCapacity(); }
};

} // namespace Scaleform

// src: PC_PDB_2019 0x142310530
template void Scaleform::ArrayDataBase<Scaleform::GFx::Range, Scaleform::AllocatorGH<Scaleform::GFx::Range,2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const*, UPInt);
}   // namespace f4m_142310530

// @f4 0x1423105d0
namespace f4m_1423105d0 {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void v10();
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
		virtual void v13();
		virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
	};
}

extern Scaleform::MemoryHeap* DAT_146577eb0; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info) { return DAT_146577eb0->AllocAutoHeap(thisPtr, size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
		static void Free(void* p) { DAT_146577eb0->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseLH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	namespace GFx { class ShapeDataBase; }
	template <class T> class Ptr { T* pObject; };

	template <class T, int Stat>
	struct AllocatorLH : AllocatorBaseLH<Stat> {
		static bool IsMovable() { return true; }
	};

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return false; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	typedef Ptr<GFx::ShapeDataBase> E;
	// src: PC_PDB_2019 0x1423105d0
	template <>
	void ArrayDataBase<E, AllocatorLH<E, 261>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		typedef AllocatorLH<E, 261> Alloc;
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				Alloc::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			UPInt capacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (E*)Alloc::Realloc(Data, sizeof(E) * capacity);
			else
				Data = (E*)Alloc::Alloc(pheapAddr, sizeof(E) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace f4m_1423105d0

// @f4 0x142310670
namespace f4m_142310670 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void* Allocate(unsigned long long size, const unsigned int& alignment);
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* DAT_146577eb0;

struct Buffer_142310670
{
    void* data;
    unsigned long long used;
    unsigned long long capacity;
};

void FUN_142310670(Buffer_142310670* buffer, unsigned long long size, unsigned long long extra)
{
    if (size > buffer->capacity)
    {
        if (buffer->data)
            DAT_146577eb0->Deallocate(buffer->data);
        buffer->capacity = size + extra;
        buffer->data = buffer->capacity ? DAT_146577eb0->Allocate(buffer->capacity, 2) : 0;
    }
    buffer->used = 0;
}
}   // namespace f4m_142310670

// @f4 0x142310720
namespace f4m_142310720 {
// The allocator singleton: a virtual interface whose Allocate and Free slots the buffer uses.  src: reasoned name
class HeapManager {
public:
    virtual void unknown00();
    virtual void unknown08();
    virtual void unknown10();
    virtual void unknown18();
    virtual void unknown20();
    virtual void unknown28();
    virtual void unknown30();
    virtual void unknown38();
    virtual void unknown40();
    virtual void unknown48();
    virtual void* Allocate(uint64_t size, int32_t* type);  // 0x50
    virtual void unknown58();
    virtual void Free(void* object);  // 0x60
};

extern "C" HeapManager* DAT_146577eb0;

// The block and the write position inside it.  src: reasoned name
struct BufferHead {
    void* data;         // 0x00
    uint64_t length;    // 0x08
};

// A growable byte buffer: the stored block with its write position, and the bytes it can hold.  src: reasoned name
struct ByteBuffer {
    BufferHead head;    // 0x00
    uint64_t capacity;  // 0x10
};

// Empties the buffer and makes sure it can hold the requested number of bytes plus the spare room,
// releasing the old block and allocating a larger one only when the capacity falls short.
// src: reasoned name
void ByteBuffer_Reset(ByteBuffer* self, uint64_t minimum, uint64_t spare)
{
    if (minimum > self->capacity) {
        if (self->head.data)
            DAT_146577eb0->Free(self->head.data);

        uint64_t capacity = minimum + spare;
        self->capacity = capacity;

        if (capacity != 0) {
            int32_t type = 2;
            self->head.data = DAT_146577eb0->Allocate(capacity, &type);
            self->head.length = 0;
            return;
        }

        memset(&self->head, 0, sizeof(self->head));
        return;
    }

    self->head.length = 0;
}
}   // namespace f4m_142310720

// @f4 0x142310890
namespace f4m_142310890 {
struct Object
{
    void** elements;
    uint64_t count;
};

void FUN_142310b50(Object* object, Object* other, uint64_t count);

void FUN_142310890(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    FUN_142310b50(object, object, count);
    if (count > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = count - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace f4m_142310890

// @f4 0x1423108f0
namespace f4m_1423108f0 {
struct UnkArray
{
    void* data;            // 00
    unsigned __int64 size;     // 08
    unsigned __int64 capacity; // 10
};

void FUN_142310490(UnkArray* a_this, UnkArray* a_array, unsigned __int64 a_capacity);

void FUN_1423108f0(UnkArray* a_this, unsigned __int64 a_size)
{
    if (a_size < a_this->size) {
        if (a_size < a_this->capacity / 2) {
            FUN_142310490(a_this, a_this, a_size);
        }
    } else if (a_size > a_this->capacity) {
        FUN_142310490(a_this, a_this, a_size + a_size / 4);
    }
    a_this->size = a_size;
}
}   // namespace f4m_1423108f0

// @f4 0x142310970
namespace f4m_142310970 {
struct Array_142310970
{
    void FUN_142310b50(Array_142310970* array, uint64_t size); // changes the storage and the size
    void FUN_142310970(uint64_t size);

    void**   data; // 0x00
    uint64_t size; // 0x08
};

// Resizes the array; new elements start out null.
void Array_142310970::FUN_142310970(uint64_t size)
{
    uint64_t oldSize = this->size;
    FUN_142310b50(this, size);
    if (size > oldSize)
    {
        void** element = data + oldSize;
        for (uint64_t remaining = size - oldSize; remaining != 0; --remaining, ++element)
        {
            new (element) void*(NULL);
        }
    }
}
}   // namespace f4m_142310970

// @f4 0x1423109d0
namespace f4m_1423109d0 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
};

void FUN_142310670(Object* object, uint64_t value);

void FUN_1423109d0(Object* object, uint64_t value)
{
    FUN_142310670(object, value);
    object->unknown008 = value;
}
}   // namespace f4m_1423109d0

// @f4 0x142310a00
namespace f4m_142310a00 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
};

void FUN_142310720(Object* object, uint64_t value);

void FUN_142310a00(Object* object, uint64_t value)
{
    FUN_142310720(object, value);
    object->unknown008 = value;
}
}   // namespace f4m_142310a00

// @f4 0x142310a30
namespace f4m_142310a30 {
// Sets the element count of a growable buffer, reallocating when it outgrows or shrinks well below its capacity.
struct GrowBuffer_142310a30
{
    void* data;
    unsigned long long size;
    unsigned long long capacity;
};

void FUN_1423103f0(GrowBuffer_142310a30* buffer, void* context, unsigned long long newCapacity);

void FUN_142310a30(GrowBuffer_142310a30* buffer, void* context, unsigned long long count)
{
    if (count < buffer->size) {
        if (count < (buffer->capacity >> 1)) {
            FUN_1423103f0(buffer, context, count);
        }
    } else if (count > buffer->capacity) {
        FUN_1423103f0(buffer, context, count + (count >> 2));
    }
    buffer->size = count;
}
}   // namespace f4m_142310a30

// @f4 0x142310a90
namespace f4m_142310a90 {
// Sets the element count of a growable buffer, reallocating when it outgrows or shrinks well below its capacity.
struct GrowBuffer_142310a90
{
    void* data;
    unsigned long long size;
    unsigned long long capacity;
};

void FUN_142310490(GrowBuffer_142310a90* buffer, void* context, unsigned long long newCapacity);

void FUN_142310a90(GrowBuffer_142310a90* buffer, void* context, unsigned long long count)
{
    if (count < buffer->size) {
        if (count < (buffer->capacity >> 1)) {
            FUN_142310490(buffer, context, count);
        }
    } else if (count > buffer->capacity) {
        FUN_142310490(buffer, context, count + (count >> 2));
    }
    buffer->size = count;
}
}   // namespace f4m_142310a90

// @f4 0x142310af0
namespace f4m_142310af0 {
// Sets the element count of a growable buffer, reallocating when it outgrows or shrinks well below its capacity.
struct GrowBuffer_142310af0
{
    void* data;
    unsigned long long size;
    unsigned long long capacity;
};

void FUN_142310530(GrowBuffer_142310af0* buffer, void* context, unsigned long long newCapacity);

void FUN_142310af0(GrowBuffer_142310af0* buffer, void* context, unsigned long long count)
{
    if (count < buffer->size) {
        if (count < (buffer->capacity >> 1)) {
            FUN_142310530(buffer, context, count);
        }
    } else if (count > buffer->capacity) {
        FUN_142310530(buffer, context, count + (count >> 2));
    }
    buffer->size = count;
}
}   // namespace f4m_142310af0

// @f4 0x142310b50
namespace f4m_142310b50 {
struct Object_142310b50;

void FUN_14210ec90(Object_142310b50* object); // releases a reference

struct Allocator_142310b50;

// Releases count entries, last to first.
inline void DestroyEntries_142310b50(Object_142310b50** first, uint64_t count)
{
    Object_142310b50** entry = first + count - 1;
    if (count)
    {
        do
        {
            if (*entry)
            {
                FUN_14210ec90(*entry);
            }
            --entry;
        } while (--count);
    }
}

// An array of counted pointers.
struct Array_142310b50
{
    void FUN_142310b50(Allocator_142310b50* allocator, uint64_t newSize);
    void FUN_1423105d0(Allocator_142310b50* allocator, uint64_t capacity); // reallocates the storage

    Object_142310b50** data;     // 0x00
    uint64_t           size;     // 0x08
    uint64_t           capacity; // 0x10
};

// Resizes the array, releasing removed entries and shrinking or growing the storage as needed.
void Array_142310b50::FUN_142310b50(Allocator_142310b50* allocator, uint64_t newSize)
{
    if (newSize < size)
    {
        DestroyEntries_142310b50(data + newSize, size - newSize);
        if (newSize < capacity >> 1)
        {
            FUN_1423105d0(allocator, newSize);
        }
    }
    else if (newSize > capacity)
    {
        FUN_1423105d0(allocator, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace f4m_142310b50

// @f4 0x142310c00
namespace f4m_142310c00 {
struct Object;
class Type1_18;
struct Local8;
class Type_146577eb0;

struct Object
{
	char pad00[0x18];
	Type1_18* p18;
	unsigned __int64 u20;
};

class Type1_18
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual unsigned __int64 V11();
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual unsigned __int64 V14(Object*, unsigned int, void*);
};

extern Type_146577eb0* DAT_146577eb0;
unsigned __int64 FUN_142306850(unsigned __int64, Type1_18*, unsigned __int64);
void FUN_14210ec90(Type1_18*);

void FUN_142310c00(Object* apThis)
{
	Local8 kLocal8;
	unsigned __int64 r0 = apThis->p18->V11();
	if (r0)
	{
	Type_146577eb0* v0 = DAT_146577eb0;
	kLocal8.u0 = 0x4b;
	unsigned __int64 r1 = v0->V14(apThis, 0x48, &kLocal8);
	unsigned __int64 v1;
	if (r1)
	{
	unsigned __int64 r2 = FUN_142306850(r1, apThis->p18, apThis->u20);
	v1 = r2;
	}
	else
	{
	v1 = 0;
	}
	Type1_18* v2 = apThis->p18;
	if (v2)
	{
	FUN_14210ec90(v2);
	}
	apThis->p18 = (Type1_18*)v1;
	}
}
}   // namespace f4m_142310c00

// @f4 0x142310cb0
namespace f4m_142310cb0 {
void FUN_142305030(uint64_t* object, uint64_t* other, uint64_t* values);

void FUN_142310cb0(uint64_t* object, uint64_t first, uint64_t second)
{
    uint64_t values[2] = { first, second };
    FUN_142305030(object, object, values);
}
}   // namespace f4m_142310cb0

// @f4 0x142310dc0
namespace f4m_142310dc0 {
// Takes a reference on a shared payload.
// src: shared symbol map
extern "C" void FUN_1421281b0(void* payload);

// Releases a reference and destroys the payload when the last one goes away.
// src: shared symbol map
extern "C" void FUN_142128e20(void* payload);

// A handle: an ownership state word and the payload pointer.
// src: reasoned name
struct Handle {
    int32_t state;  // 0x00
    int32_t pad04;  // 0x04
    void* payload;  // 0x08
};

// Copies a handle, keeping the payload alive across the assignment.
// src: reasoned name
void Handle_Assign(Handle* destination, Handle* source)
{
    if (source->state == 0 && source->payload != NULL)
        FUN_1421281b0(source->payload);

    if (destination->state == 0 && destination->payload != NULL)
        FUN_142128e20(destination->payload);

    destination->state = source->state;
    destination->payload = source->payload;
}
}   // namespace f4m_142310dc0

// @f4 0x142310e90
namespace f4m_142310e90 {
// Does nothing (an empty override or callback).
void FUN_142310e90()
{
}
}   // namespace f4m_142310e90

// @f4 0x142310ea0
namespace f4m_142310ea0 {
class RefCountImpl;
void FUN_14210ecb0(RefCountImpl* object);

class RefCountImpl {
public:
    void AddRef() { ++refCount; }
    void Release() { FUN_14210ecb0(this); }

    uint64_t vtable;
    int32_t refCount;
};

// A counted pointer.  src: modding community (Scaleform Ptr)
template <class T>
class Ptr {
public:
    Ptr& operator=(T* incoming) {
        if (incoming) {
            incoming->AddRef();
        }
        if (object) {
            object->Release();
        }
        object = incoming;
        return *this;
    }

    T* object;
};

struct ResourceOwner {
    uint8_t unk00[0x40];
    Ptr<RefCountImpl> resource;
};

// Replaces the owner's resource.
void FUN_142310ea0(ResourceOwner* owner, RefCountImpl* resource) {
    owner->resource = resource;
}
}   // namespace f4m_142310ea0
