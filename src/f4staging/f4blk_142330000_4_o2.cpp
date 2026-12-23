// src/f4staging/f4blk_142330000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <string.h>
#include <intrin.h>

// @f4 0x142334020
namespace f4m_142334020 {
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

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt Capacity;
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
    static void Construct(void* p) { ::new(p) T; }
    static void Construct(void* p, const T& source) { ::new(p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        unsigned char* pdata = (unsigned char*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val);
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};
}

namespace Scaleform {
namespace Render {
template <class T>
class Matrix3x4Data
{
public:
    T M[3][4];
};

template <class T>
class Matrix3x4 : public Matrix3x4Data<T>
{
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142334020
template <>
void ArrayData<Scaleform::Render::Matrix3x4<float>, AllocatorLH<Scaleform::Render::Matrix3x4<float>, 2>, ArrayConstPolicy<0, 8, true>>::PushBack(Scaleform::Render::Matrix3x4<float> const& val)
{
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    AllocatorType::Construct(this->Data + this->Size - 1, val);
}
}
}   // namespace f4m_142334020

// @f4 0x1423340e0
namespace f4m_1423340e0 {
// src: reasoned name unknown; kept as the placeholder.

namespace Scaleform {
namespace Render {

template <class T>
class Matrix4x4 {
public:
    Matrix4x4(const Matrix4x4& m)
    {
        M[0] = m.M[0];
        M[1] = m.M[1];
        M[2] = m.M[2];
        M[3] = m.M[3];
        M[4] = m.M[4];
        M[5] = m.M[5];
        M[6] = m.M[6];
        M[7] = m.M[7];
        M[8] = m.M[8];
        M[9] = m.M[9];
        M[10] = m.M[10];
        M[11] = m.M[11];
        M[12] = m.M[12];
        M[13] = m.M[13];
        M[14] = m.M[14];
        M[15] = m.M[15];
    }
    T M[16];
};

}

template <class T, int SID>
struct AllocatorLH {};

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy {};

template <class T, class Allocator, class SizePolicy>
class ArrayDataBase {
public:
    void Reserve(const void* pheapAddr, size_t newCapacity);

    // Grows or shrinks the element count without constructing anything.
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize)
    {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Capacity >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Capacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    size_t Size;
    size_t Capacity;
};

typedef Render::Matrix4x4<float> Matrix1423340e0;
typedef ArrayDataBase<Matrix1423340e0, AllocatorLH<Matrix1423340e0, 2>, ArrayConstPolicy<0, 8, true> > MatrixArrayBase1423340e0;

// A Scaleform array of 4x4 matrices.
class MatrixArray1423340e0 : public MatrixArrayBase1423340e0 {
public:
    void FUN_1423340e0(const Matrix1423340e0& val);
};

// Appends a copy of the matrix, growing the storage by a quarter when it is full.
void MatrixArray1423340e0::FUN_1423340e0(const Matrix1423340e0& val)
{
    ResizeNoConstruct(this, Size + 1);
    ::new (Data + Size - 1) Matrix1423340e0(val);
}

}
}   // namespace f4m_1423340e0

// @f4 0x1423348a0
namespace f4m_1423348a0 {
uint64_t FUN_1423340e0(uint64_t, uint64_t, uint64_t);

uint64_t FUN_1423348a0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    *reinterpret_cast<uint32_t*>(value2 + 0x60) = value1;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(value2 + 0x64) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(value2 + 0x68) = value6;
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(value2 + 0x6c) = value8;
    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    *reinterpret_cast<uint32_t*>(value2 + 0x70) = value10;
    const uint32_t value12 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    *reinterpret_cast<uint32_t*>(value2 + 0x74) = value12;
    const uint32_t value14 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    *reinterpret_cast<uint32_t*>(value2 + 0x78) = value14;
    const uint32_t value16 = *reinterpret_cast<const uint32_t*>(arg2 + 0x1c);
    *reinterpret_cast<uint32_t*>(value2 + 0x7c) = value16;
    const uint32_t value18 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    *reinterpret_cast<uint32_t*>(value2 + 0x80) = value18;
    const uint32_t value20 = *reinterpret_cast<const uint32_t*>(arg2 + 0x24);
    *reinterpret_cast<uint32_t*>(value2 + 0x84) = value20;
    const uint32_t value22 = *reinterpret_cast<const uint32_t*>(arg2 + 0x28);
    *reinterpret_cast<uint32_t*>(value2 + 0x88) = value22;
    const uint32_t value24 = *reinterpret_cast<const uint32_t*>(arg2 + 0x2c);
    *reinterpret_cast<uint32_t*>(value2 + 0x8c) = value24;
    const uint32_t value26 = *reinterpret_cast<const uint32_t*>(arg2 + 0x30);
    *reinterpret_cast<uint32_t*>(value2 + 0x90) = value26;
    const uint32_t value28 = *reinterpret_cast<const uint32_t*>(arg2 + 0x34);
    *reinterpret_cast<uint32_t*>(value2 + 0x94) = value28;
    const uint32_t value30 = *reinterpret_cast<const uint32_t*>(arg2 + 0x38);
    *reinterpret_cast<uint32_t*>(value2 + 0x98) = value30;
    const uint32_t value32 = *reinterpret_cast<const uint32_t*>(arg2 + 0x3c);
    *reinterpret_cast<uint32_t*>(value2 + 0x9c) = value32;
    const uint64_t value34 = *reinterpret_cast<const uint64_t*>((arg1 + 0x208) - 0x1e0);
    *reinterpret_cast<uint8_t*>(value34 + 0x280) = 1;
    return FUN_1423340e0((arg1 + 0x208), arg2, value2);
}
}   // namespace f4m_1423348a0

// @f4 0x142334950
namespace f4m_142334950 {
struct PtrBuffer_142334950
{
    void** data;                // 0x00
    uint64_t size;              // 0x08
    uint64_t capacity;          // 0x10

    void FUN_142334a50(void* arg, uint64_t newCapacity);
    void Resize(uint64_t newSize);
};

void PtrBuffer_142334950::Resize(uint64_t newSize)
{
    if (newSize < size)
    {
        if (newSize >= (capacity >> 1))
            return;
        FUN_142334a50(this, newSize);
    }
    else
    {
        if (newSize <= capacity)
            return;
        FUN_142334a50(this, newSize + (newSize >> 2));
    }
}

struct Owner_142334950
{
    char pad00[0x2d8];
    PtrBuffer_142334950 items;  // 0x2d8
};

void FUN_142334950(Owner_142334950* self, void* value)
{
    PtrBuffer_142334950* buffer = &self->items;
    uint64_t newSize = buffer->size + 1;
    buffer->Resize(newSize);
    buffer->size = newSize;
    void** slot = buffer->data + (newSize - 1);
    if (slot)
        *slot = value;
}
}   // namespace f4m_142334950

// @f4 0x1423349d0
namespace f4m_1423349d0 {
struct SourceData_1423349d0
{
    uint32_t values[12];   
};

struct TargetData_1423349d0
{
    uint8_t unk00[0x30];   
    uint32_t values[12];   
    uint8_t unk60[0x220];  
    uint8_t flag280;       
};

struct Owner_1423349d0
{
    uint8_t unk000[0x28];          
    TargetData_1423349d0* target;  
    uint8_t unk030[0x1c0];         
    void* unk1f0;                  
};

void FUN_142334020(void* arg);

void FUN_1423349d0(Owner_1423349d0* owner, SourceData_1423349d0* source)
{
    TargetData_1423349d0* target = owner->target;
    target->values[0] = source->values[0];
    target->values[1] = source->values[1];
    target->values[2] = source->values[2];
    target->values[3] = source->values[3];
    target->values[4] = source->values[4];
    target->values[5] = source->values[5];
    target->values[6] = source->values[6];
    target->values[7] = source->values[7];
    target->values[8] = source->values[8];
    target->values[9] = source->values[9];
    target->values[10] = source->values[10];
    target->values[11] = source->values[11];

    void* other = *(void**)((char*)owner + 0x28);
    ((TargetData_1423349d0*)other)->flag280 = 1;

    FUN_142334020(&owner->unk1f0);
}
}   // namespace f4m_1423349d0

// @f4 0x142334a50
namespace f4m_142334a50 {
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

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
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
namespace Render {
class UserDataState
{
public:
    struct Data;
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142334a50
template <>
void ArrayDataBase<const Scaleform::Render::UserDataState::Data*, AllocatorLH<const Scaleform::Render::UserDataState::Data*, 2>, ArrayConstPolicy<0, 8, true>>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<const Scaleform::Render::UserDataState::Data*, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity < Policy.GetMinCapacity())
        newCapacity = Policy.GetMinCapacity();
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
            Data = (const Scaleform::Render::UserDataState::Data**)Allocator::Realloc(Data, sizeof(const Scaleform::Render::UserDataState::Data*) * newCapacity);
        } else {
            Data = (const Scaleform::Render::UserDataState::Data**)Allocator::Alloc(pheapAddr, sizeof(const Scaleform::Render::UserDataState::Data*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_142334a50

// @f4 0x142334b00
namespace f4m_142334b00 {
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

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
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

namespace Render {
class FilterPrimitive;

class RenderTarget;

class HAL
{
public:
    struct FilterStackEntry
    {
        Scaleform::Ptr<Scaleform::Render::FilterPrimitive> pPrimitive;
        Scaleform::Ptr<Scaleform::Render::RenderTarget> pRenderTarget;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142334b00
template <>
void ArrayDataBase<Scaleform::Render::HAL::FilterStackEntry, AllocatorLH<Scaleform::Render::HAL::FilterStackEntry, 2>, ArrayConstPolicy<0, 8, true>>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::HAL::FilterStackEntry, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity < Policy.GetMinCapacity())
        newCapacity = Policy.GetMinCapacity();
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
            Data = (Scaleform::Render::HAL::FilterStackEntry*)Allocator::Realloc(Data, sizeof(Scaleform::Render::HAL::FilterStackEntry) * newCapacity);
        } else {
            Data = (Scaleform::Render::HAL::FilterStackEntry*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::HAL::FilterStackEntry) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_142334b00

// @f4 0x142334bb0
namespace f4m_142334bb0 {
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

	namespace Render { namespace HAL { struct MaskStackEntry { char data[32]; }; } }

	template <class T, int Stat>
	struct AllocatorLH : AllocatorBaseLH<Stat> {
		static bool IsMovable() { return true; }
	};

	template <int MinCap, int Gran, int NoShrink>
	struct ArrayConstPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return MinCap; }
		UPInt GetGranularity() const { return Gran; }
		bool NeverShrinking() const { return NoShrink != 0; }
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

	// src: PC_PDB_2019 0x142334bb0
	template <>
	void ArrayDataBase<Render::HAL::MaskStackEntry, AllocatorLH<Render::HAL::MaskStackEntry, 2>, ArrayConstPolicy<0, 8, 1> >::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		typedef AllocatorLH<Render::HAL::MaskStackEntry, 2> Alloc;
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
				Data = (Render::HAL::MaskStackEntry*)Alloc::Realloc(Data, sizeof(Render::HAL::MaskStackEntry) * capacity);
			else
				Data = (Render::HAL::MaskStackEntry*)Alloc::Alloc(pheapAddr, sizeof(Render::HAL::MaskStackEntry) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace f4m_142334bb0

// @f4 0x142334c60
namespace f4m_142334c60 {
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

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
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
namespace Render {
template <class T>
class Matrix3x4Data
{
public:
    T M[3][4];
};

template <class T>
class Matrix3x4 : public Matrix3x4Data<T>
{
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142334c60
template <>
void ArrayDataBase<Scaleform::Render::Matrix3x4<float>, AllocatorLH<Scaleform::Render::Matrix3x4<float>, 2>, ArrayConstPolicy<0, 8, true>>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::Matrix3x4<float>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity < Policy.GetMinCapacity())
        newCapacity = Policy.GetMinCapacity();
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
            Data = (Scaleform::Render::Matrix3x4<float>*)Allocator::Realloc(Data, sizeof(Scaleform::Render::Matrix3x4<float>) * newCapacity);
        } else {
            Data = (Scaleform::Render::Matrix3x4<float>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::Matrix3x4<float>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_142334c60

// @f4 0x142334d10
namespace f4m_142334d10 {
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

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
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
namespace Render {
template <class T>
class Matrix4x4Data
{
public:
    T M[4][4];
};

template <class T>
class Matrix4x4 : public Matrix4x4Data<T>
{
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142334d10
template <>
void ArrayDataBase<Scaleform::Render::Matrix4x4<float>, AllocatorLH<Scaleform::Render::Matrix4x4<float>, 2>, ArrayConstPolicy<0, 8, true>>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::Matrix4x4<float>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity < Policy.GetMinCapacity())
        newCapacity = Policy.GetMinCapacity();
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
            Data = (Scaleform::Render::Matrix4x4<float>*)Allocator::Realloc(Data, sizeof(Scaleform::Render::Matrix4x4<float>) * newCapacity);
        } else {
            Data = (Scaleform::Render::Matrix4x4<float>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::Matrix4x4<float>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_142334d10

// @f4 0x142334dd0
namespace f4m_142334dd0 {
extern "C" void FUN_142334a50(void* self, void* param_rdx, uint64_t param_r8);

struct FUN_142334dd0_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_142334dd0(FUN_142334dd0_Struct* self, uint64_t newSize)
{
    if (newSize < self->unk08)
    {
        if (newSize < (self->unk10 >> 1))
        {
            FUN_142334a50(self, self, newSize);
            self->unk08 = newSize;
            return;
        }
    }
    else if (newSize > self->unk10)
    {
        FUN_142334a50(self, self, newSize + (newSize >> 2));
        self->unk08 = newSize;
        return;
    }
    self->unk08 = newSize;
}
}   // namespace f4m_142334dd0

// @f4 0x142334e50
namespace f4m_142334e50 {
extern "C" void FUN_1423350f0(void* self, void* param_rdx, void* param_r8);

struct FUN_1421083d0_Struct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" void FUN_142334e50(FUN_1421083d0_Struct* self, uint64_t count)
{
    uint64_t oldSize = self->unk08;
    FUN_1423350f0(self, self, (void*)count);
    if (count > oldSize)
    {
        uint64_t* p = (uint64_t*)((uint8_t*)self->unk00 + (oldSize << 4));
        uint64_t n = count - oldSize;
        if (n != 0)
        {
            do
            {
                if (p != nullptr)
                {
                    p[0] = 0;
                    p[1] = 0;
                }
                p += 2;
            } while (--n);
        }
    }
}
}   // namespace f4m_142334e50

// @f4 0x142334ec0
namespace f4m_142334ec0 {
// Scaleform array storage (SF_Array.h): resizing an array; new elements are default-constructed.

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return DAT_146577eb0->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

class RefCountNTSImpl
{
public:
    void Release() const;
};

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;

    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void Clear() { Data.Resize(0); }

    void RemoveMultipleAt(UPInt index, UPInt num)
    {
        if (Data.Size == num)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::DestructArray(Data.Data + index, num);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + num, Data.Size - num - index);
            Data.Size -= num;
        }
    }

    ArrayData Data;
};

namespace Render {
class HAL
{
public:
    struct MaskStackEntryPart
    {
        MaskStackEntryPart() : a(0), b(0), c(0), d(0) {}

        unsigned a;   // field names not known
        unsigned b;
        unsigned c;
        unsigned d;
    };

    struct MaskStackEntry
    {
        MaskStackEntry() {}

        Ptr<RefCountNTSImpl> pPrimitive;
        unsigned Unk08;
        MaskStackEntryPart Part;
        unsigned Unk1C;
    };
};
}

// src: PC_PDB_2019 0x142334ec0
template void ArrayData<Render::HAL::MaskStackEntry, AllocatorLH<Render::HAL::MaskStackEntry, 2>, ArrayConstPolicy<0, 8, 1> >::Resize(UPInt newSize);

}
}   // namespace f4m_142334ec0

// @f4 0x142334f30
namespace f4m_142334f30 {
namespace Scaleform
{
    namespace Render
    {
        struct Matrix3x4
        {
            float m[12];
        };
    }

    template<class T, unsigned int N>
    struct AllocatorLH;

    template<unsigned int A, unsigned int B, unsigned int C>
    struct ArrayConstPolicy;

    template<class T, class A, class P>
    class ArrayDataBase
    {
    public:
        void Reserve(const void* heap, unsigned __int64 capacity);
        T* m_data;
        unsigned __int64 m_size;
        unsigned __int64 m_capacity;
    };

    template<class T, class A, class P>
    class ArrayData : public ArrayDataBase<T, A, P>
    {
    public:
        void Resize(unsigned __int64 newSize);
    };
}

typedef Scaleform::Render::Matrix3x4 Matrix3x4_f;
typedef Scaleform::AllocatorLH<Matrix3x4_f, 2> AllocatorLH_Matrix3x4_2;
typedef Scaleform::ArrayConstPolicy<0, 8, 1> ArrayConstPolicy_0_8_1;
typedef Scaleform::ArrayData<Matrix3x4_f, AllocatorLH_Matrix3x4_2, ArrayConstPolicy_0_8_1> ArrayData_Matrix3x4;

extern "C" void* memset(void* dest, int value, size_t count);

void FUN_142334c60(ArrayData_Matrix3x4* obj, const void* heap, unsigned __int64 capacity);

// src: PC_PDB_2019 0x142334f30
void ArrayData_Matrix3x4::Resize(unsigned __int64 newSize)
{
    unsigned __int64 oldSize = m_size;
    if (newSize < oldSize)
    {
        unsigned __int64 halfCapacity = m_capacity >> 1;
        if (newSize < halfCapacity)
            FUN_142334c60(this, this, newSize);
    }
    else
    {
        if (newSize > m_capacity)
            FUN_142334c60(this, this, newSize + (newSize >> 2));
    }
    m_size = newSize;
    if (newSize > oldSize)
    {
        Matrix3x4_f* dest = m_data + oldSize;
        unsigned __int64 count = newSize - oldSize;
        if (count != 0)
        {
            do
            {
                if (dest != nullptr)
                {
                    memset(dest, 0, 0x30);
                    dest->m[0] = 1.0f;
                    dest->m[5] = 1.0f;
                    dest->m[10] = 1.0f;
                }
                ++dest;
                --count;
            } while (count != 0);
        }
    }
}
}   // namespace f4m_142334f30

// @f4 0x142334fe0
namespace f4m_142334fe0 {
// A 4x4 float matrix that starts out as the identity.
struct Matrix44
{
    float m[4][4];

    Matrix44()
    {
        memset(this, 0, sizeof(*this));
        m[0][0] = 1.0f;
        m[1][1] = 1.0f;
        m[2][2] = 1.0f;
        m[3][3] = 1.0f;
    }
};

// A growable array of matrices: data, element count, capacity.
struct Matrix44Array
{
    Matrix44* data;
    size_t size;
    size_t capacity;
};

void FUN_142334d10(Matrix44Array* allocator, Matrix44Array* array, size_t newCapacity);

// Sets the element count, shrinking the storage when it drops below half and growing it by a quarter more than
// needed; new elements start as identity matrices.
void FUN_142334fe0(Matrix44Array* array, size_t newSize)
{
    size_t oldSize = array->size;
    if (newSize < oldSize)
    {
        if (newSize < array->capacity >> 1)
            FUN_142334d10(array, array, newSize);
    }
    else if (newSize > array->capacity)
    {
        FUN_142334d10(array, array, newSize + (newSize >> 2));
    }
    array->size = newSize;
    if (newSize > oldSize)
    {
        Matrix44* element = array->data + oldSize;
        for (size_t count = newSize - oldSize; count != 0; --count)
        {
            new (element) Matrix44();
            ++element;
        }
    }
}
}   // namespace f4m_142334fe0
