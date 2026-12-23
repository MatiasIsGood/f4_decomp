// src/f4staging/f4blk_1422c0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422cd040
namespace f4m_1422cd040 {
struct Object_1422cd040 {
    uint64_t* data;        
    uint64_t size;         
    uint64_t capacity;     
};

struct Allocator_1422cd040 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern Allocator_1422cd040* DAT_146577eb0;
void* FUN_142936d6e(void*, const void*, uint64_t);

void FUN_1422cd040(Object_1422cd040* array, uint64_t index, uint64_t count)
{
    uint64_t size = array->size;
    if (size == count)
    {
        if (size != 0)
        {
            if ((array->capacity & ~1ULL) > 0)
            {
                if (array->data != 0)
                {
                    DAT_146577eb0->unk60(array->data);
                    array->data = nullptr;
                }
                array->capacity = 0;
            }
        }
        array->size = 0;
    }
    else
    {
        FUN_142936d6e(array->data + index, array->data + index + count, (size - index - count) * 8);
        array->size -= count;
    }
}
}   // namespace f4m_1422cd040

// @f4 0x1422cd0d0
namespace f4m_1422cd0d0 {
struct ASStringNode_2cd0d0 {
    char pad00[0x18];
    int32_t refCount;
};

extern "C" void FUN_1421aca00(ASStringNode_2cd0d0* node) throw();

struct ScaleformPtrASStringNode {
    ASStringNode_2cd0d0* ptr;
};

struct ScaleformArrayDataBase {
    ScaleformPtrASStringNode* data;
    uint64_t size;
    char pad10[8];
    uint64_t capacity;
};

struct ScaleformArrayDataDH {
    ScaleformArrayDataBase base;
};

extern "C" void FUN_1422cdff0(ScaleformArrayDataBase* data, const void* value, uint64_t count) throw();

extern "C" void* FUN_142936d6e(void* destination, const void* source, uint64_t count) throw();

namespace Scaleform {
namespace GFx {
class ASStringNode_2cd0d0;
}
template<class T> class Ptr;
template<class T, class A, class P> class ArrayDataDH;
class ArrayDefaultPolicy;
template<class T, int N> class AllocatorDH;

template<class Data>
class ArrayBase {
public:
    void RemoveMultipleAt(uint64_t index, uint64_t num);
};
}

// src: PC_PDB_2019 0x1422cd0d0
void Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode_2cd0d0>,Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode_2cd0d0>,2>,Scaleform::ArrayDefaultPolicy> >::RemoveMultipleAt(uint64_t index, uint64_t num)
{
    ScaleformArrayDataDH* data = (ScaleformArrayDataDH*)this;
    if (data->base.size == num) {
        FUN_1422cdff0(&data->base, (const void*)data->base.capacity, 0);
        return;
    }
    ScaleformPtrASStringNode* end = (ScaleformPtrASStringNode*)((uint8_t*)data->base.data - 8 + (index + num) * 8);
    if (num != 0) {
        uint64_t remaining = num;
        do {
            ASStringNode_2cd0d0* node = end->ptr;
            if (node != nullptr) {
                if (--node->refCount == 0) {
                    FUN_1421aca00(node);
                }
            }
            --end;
            --remaining;
        } while (remaining != 0);
    }
    ScaleformPtrASStringNode* begin = (ScaleformPtrASStringNode*)((uint8_t*)data->base.data + index * 8);
    ScaleformPtrASStringNode* tail = (ScaleformPtrASStringNode*)((uint8_t*)data->base.data + (index + num) * 8);
    uint64_t tailCount = data->base.size - index - num;
    FUN_142936d6e(begin, tail, tailCount * 8);
    data->base.size -= num;
}
}   // namespace f4m_1422cd0d0

// @f4 0x1422cd190
namespace f4m_1422cd190 {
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
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}



namespace Scaleform {
// src: PC_PDB_2019 0x1422cd190
template <>
void ArrayDataBase<const long*, AllocatorDH<const long*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<const long*, 2> Allocator;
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
            Data = (const long**)Allocator::Realloc(Data, sizeof(const long*) * newCapacity);
        } else {
            Data = (const long**)Allocator::Alloc(pheapAddr, sizeof(const long*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1422cd190

// @f4 0x1422cd240
namespace f4m_1422cd240 {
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
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}



namespace Scaleform {
// src: PC_PDB_2019 0x1422cd240
template <>
void ArrayDataBase<const unsigned long*, AllocatorDH<const unsigned long*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<const unsigned long*, 2> Allocator;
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
            Data = (const unsigned long**)Allocator::Realloc(Data, sizeof(const unsigned long*) * newCapacity);
        } else {
            Data = (const unsigned long**)Allocator::Alloc(pheapAddr, sizeof(const unsigned long*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1422cd240

// @f4 0x1422cd2f0
namespace f4m_1422cd2f0 {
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

	template <int Stat>
	class AllocatorBaseDH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { AllocInfo info(Stat); return ((MemoryHeap*)pheapAddr)->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T, int Stat>
	struct AllocatorDH : AllocatorBaseDH<Stat> {
		static bool IsMovable() { return true; }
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

	// src: PC_PDB_2019 0x1422cd2f0
	template <>
	void ArrayDataBase<const double*, AllocatorDH<const double*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				AllocatorDH<const double*, 2>::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			UPInt capacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (const double**)AllocatorDH<const double*, 2>::Realloc(Data, sizeof(const double*) * capacity);
			else
				Data = (const double**)AllocatorDH<const double*, 2>::Alloc(pheapAddr, sizeof(const double*) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace f4m_1422cd2f0

// @f4 0x1422cd3a0
namespace f4m_1422cd3a0 {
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
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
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
struct ASStringNode;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1422cd3a0
template <>
void ArrayDataBase<const Scaleform::Ptr<Scaleform::GFx::ASStringNode>*, AllocatorDH<const Scaleform::Ptr<Scaleform::GFx::ASStringNode>*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<const Scaleform::Ptr<Scaleform::GFx::ASStringNode>*, 2> Allocator;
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
            Data = (const Scaleform::Ptr<Scaleform::GFx::ASStringNode>**)Allocator::Realloc(Data, sizeof(const Scaleform::Ptr<Scaleform::GFx::ASStringNode>*) * newCapacity);
        } else {
            Data = (const Scaleform::Ptr<Scaleform::GFx::ASStringNode>**)Allocator::Alloc(pheapAddr, sizeof(const Scaleform::Ptr<Scaleform::GFx::ASStringNode>*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1422cd3a0

// @f4 0x1422cd450
namespace f4m_1422cd450 {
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
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value;
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1422cd450
template <>
void ArrayDataBase<const Scaleform::GFx::AS3::Value*, AllocatorDH<const Scaleform::GFx::AS3::Value*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<const Scaleform::GFx::AS3::Value*, 2> Allocator;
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
            Data = (const Scaleform::GFx::AS3::Value**)Allocator::Realloc(Data, sizeof(const Scaleform::GFx::AS3::Value*) * newCapacity);
        } else {
            Data = (const Scaleform::GFx::AS3::Value**)Allocator::Alloc(pheapAddr, sizeof(const Scaleform::GFx::AS3::Value*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1422cd450

// @f4 0x1422cd500
namespace f4m_1422cd500 {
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
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}

namespace Scaleform {
template <class F, class S>
struct Pair
{
    F First;
    S Second;
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x1422cd500
template <>
void ArrayDataBase<Scaleform::Pair<double, unsigned long>, AllocatorDH<Scaleform::Pair<double, unsigned long>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<Scaleform::Pair<double, unsigned long>, 2> Allocator;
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
            Data = (Scaleform::Pair<double, unsigned long>*)Allocator::Realloc(Data, sizeof(Scaleform::Pair<double, unsigned long>) * newCapacity);
        } else {
            Data = (Scaleform::Pair<double, unsigned long>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Pair<double, unsigned long>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1422cd500

// @f4 0x1422cd5a0
namespace f4m_1422cd5a0 {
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
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
class ASString;
}
}

namespace Scaleform {
template <class F, class S>
struct Pair;
}

namespace Scaleform {
// src: PC_PDB_2019 0x1422cd5a0
template <>
void ArrayDataBase<Scaleform::Pair<Scaleform::GFx::ASString, unsigned long>, AllocatorDH<Scaleform::Pair<Scaleform::GFx::ASString, unsigned long>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef Scaleform::Pair<Scaleform::GFx::ASString, unsigned long> Entry;
    typedef AllocatorDH<Entry, 2> Allocator;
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
            Data = (Entry*)Allocator::Realloc(Data, 16 * newCapacity);
        } else {
            Data = (Entry*)Allocator::Alloc(pheapAddr, 16 * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1422cd5a0

// @f4 0x1422cd640
namespace f4m_1422cd640 {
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
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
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
struct ASStringNode;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1422cd640
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>, AllocatorDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>, 2> Allocator;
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
            Data = (Scaleform::Ptr<Scaleform::GFx::ASStringNode>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::ASStringNode>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::ASStringNode>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::ASStringNode>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1422cd640

// @f4 0x1422cd710
namespace f4m_1422cd710 {
namespace Scaleform
{
	namespace GFx { struct ASStringNode; }

	template <class C> class Ptr
	{
	public:
		Ptr() : pObject(0) {}
		C* pObject;
	};

	struct ArrayDefaultPolicy { size_t Capacity; };

	template <class T, int SID>
	struct AllocatorDH
	{
		static void ConstructArray(void* p, size_t count)
		{
			T* pdata = static_cast<T*>(p);
			for (size_t i = 0; i < count; ++i, ++pdata)
				::new (pdata) T();
		}
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase
	{
		void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
		T* Data;
		size_t Size;
		SizePolicy Policy;
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
	{
		void Resize(size_t newSize)
		{
			size_t oldSize = this->Size;
			this->ResizeNoConstruct(pHeap, newSize);
			if (newSize > oldSize)
				Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
		}
		const void* pHeap;
	};

	template <class ArrayData>
	class ArrayBase
	{
	public:
		void Resize(size_t newSize);
		ArrayData Data;
	};

	// src: PC_PDB_2019 0x1422cd710
	template <>
	void ArrayBase<ArrayDataDH<Ptr<GFx::ASStringNode>, AllocatorDH<Ptr<GFx::ASStringNode>, 2>, ArrayDefaultPolicy> >::Resize(size_t newSize)
	{
		Data.Resize(newSize);
	}
}
}   // namespace f4m_1422cd710

// @f4 0x1422cd770
namespace f4m_1422cd770 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    template<class T, int SID>
    struct AllocatorDH
    {
        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1422cd770
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }

        const MemoryHeap* pHeap;
    };

    template void ArrayDataDH<long, AllocatorDH<long, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace f4m_1422cd770

// @f4 0x1422cd7e0
namespace f4m_1422cd7e0 {
namespace Scaleform {
template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
template <class T, int SID>
struct AllocatorGH {
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, size_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
    void ResizeNoConstructImpl(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
struct ArrayDefaultPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Allocator = AllocatorDH<T, 2>, class SizePolicy = ArrayDefaultPolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy> {
    void Resize(size_t newSize);
    const void* pHeap;   // 18
};
}

using namespace Scaleform;

// src: PC_PDB_2019 0x1422cd7e0
template <>
void ArrayDataDH<double, AllocatorDH<double, 2>, ArrayDefaultPolicy>::Resize(size_t newSize) {
    this->ResizeNoConstructImpl(pHeap, newSize);
}
}   // namespace f4m_1422cd7e0

// @f4 0x1422cd850
namespace f4m_1422cd850 {
// src: PC_PDB_2019 0x1422cd850
// Scaleform ArrayDataDH::Resize: grow storage then zero the new element slots.

extern "C" void FUN_1422cdff0(void* self, const void* heap, unsigned __int64 newSize);

struct ArrayData
{
    void** data;
    unsigned __int64 size;
    unsigned __int64 capacityAndFlags;
    const void* heap;
};

void FUN_1422cd850(ArrayData* self, unsigned __int64 newSize)
{
    unsigned __int64 oldSize = self->size;
    unsigned __int64 count = newSize;
    ArrayData* array = self;
    FUN_1422cdff0(array, array->heap, count);
    if (count <= oldSize)
        return;
    void** first = array->data + oldSize;
    count -= oldSize;
    if (count == 0)
        return;
    void* zero = nullptr;
    do
    {
        if (first != nullptr)
            *first = zero;
        ++first;
    } while (--count != 0);
}
}   // namespace f4m_1422cd850

// @f4 0x1422cd970
namespace f4m_1422cd970 {
// src: PC_PDB_2019 0x1422cd970 (Scaleform/GFx/AS3/Obj/Vec/AS3_Obj_Vec_All.cpp)

namespace Scaleform {

typedef unsigned __int64 UPInt;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorDH {
};

// src: Scaleform SDK (ArrayDataDH)
template <class T, class Allocator, class SizePolicy>
class ArrayDataDH {
public:
    void Resize(UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
    const void* pHeap;
};

// src: Scaleform SDK (ArrayDH)
template <class T, int SID, class SizePolicy>
class ArrayDH {
public:
    typedef ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> BaseType;

    UPInt GetSize() const { return Data.Size; }
    void Resize(UPInt newSize) { Data.Resize(newSize); }
    T& operator[](UPInt index) { return Data.Data[index]; }

    BaseType Data;
};

namespace GFx {

struct ASStringNode {
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;
};

class ASString {
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class VM {
public:
    enum ErrorID {
        eVectorFixedError = 1126
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);

        int ID;
        ASString Message;
    };

    void ThrowSecurityError(const Error& e) throw();
};

// src: PC_PDB_2019 (Scaleform::GFx::AS3::CheckResult)
class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

// src: Scaleform SDK (AS3 ArrayBase)
class ArrayBase {
public:
    VM& GetVM() const { return *pVM; }

    bool CheckFixed() const
    {
        if (Fixed)
        {
            VM& vm = GetVM();
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }

    void* vtable;   // 00
    bool Fixed;     // 08
    VM* pVM;        // 10
};

// src: Scaleform SDK (AS3 VectorBase<T>)
template <class T>
class VectorBase : public ArrayBase {
public:
    CheckResult Resize(UPInt newSise)
    {
        if (CheckFixed())
        {
            UPInt i = ValueA.GetSize();
            ValueA.Resize(newSise);
            for (; i < newSise; ++i)
                ValueA[i] = T();
            return true;
        }
        return false;
    }

    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;   // 18
};

template CheckResult VectorBase<double>::Resize(UPInt newSise);

}
}
}
}   // namespace f4m_1422cd970

// @f4 0x1422cdcf0
namespace f4m_1422cdcf0 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_1422cd190(ArrData* self, void* heap, uint64_t newCap);

void target_1422cdcf0(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_1422cd190(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_1422cd190(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1422cdcf0

// @f4 0x1422cdd50
namespace f4m_1422cdd50 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_1422cd240(ArrData* self, void* heap, uint64_t newCap);

void target_1422cdd50(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_1422cd240(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_1422cd240(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1422cdd50

// @f4 0x1422cddb0
namespace f4m_1422cddb0 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_1422cd2f0(ArrData* self, void* heap, uint64_t newCap);

void target_1422cddb0(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_1422cd2f0(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_1422cd2f0(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1422cddb0

// @f4 0x1422cde10
namespace f4m_1422cde10 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_1422cd3a0(ArrData* self, void* heap, uint64_t newCap);

void target_1422cde10(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_1422cd3a0(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_1422cd3a0(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1422cde10

// @f4 0x1422cde70
namespace f4m_1422cde70 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_1422cd450(ArrData* self, void* heap, uint64_t newCap);

void target_1422cde70(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_1422cd450(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_1422cd450(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1422cde70

// @f4 0x1422cded0
namespace f4m_1422cded0 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_1422cd500(ArrData* self, void* heap, uint64_t newCap);

void target_1422cded0(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_1422cd500(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_1422cd500(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1422cded0

// @f4 0x1422cdf30
namespace f4m_1422cdf30 {
// src: PDB 1.10.155

extern "C" void FUN_1421aca00(void* p);
extern "C" void FUN_1422cd5a0(void* self, const void* heap, size_t newCap);

struct ASStringNode_1422cdf30 {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void Release() {
        if (--RefCount == 0) {
            FUN_1421aca00(this);
        }
    }
};

struct Pair_1422cdf30 {
    ASStringNode_1422cdf30* pNode;
    uint32_t val;
    uint32_t unk0c;
    ~Pair_1422cdf30() {
        pNode->Release();
    }
};

struct ArrBase_1422cdf30 {
    Pair_1422cdf30* Data;
    size_t Size;
    size_t Capacity;

    void ResizeNoConstruct_1422cdf30(const void* pheapAddr, size_t newSize);
};

void ArrBase_1422cdf30::ResizeNoConstruct_1422cdf30(const void* pheapAddr, size_t newSize) {
    size_t oldSize = Size;
    if (newSize < oldSize) {
        size_t count = oldSize - newSize;
        Pair_1422cdf30* p = Data + newSize + count - 1;
        for (size_t i = 0; i < count; ++i, --p) {
            p->~Pair_1422cdf30();
        }
        if (newSize < (Capacity >> 1)) {
            FUN_1422cd5a0(this, pheapAddr, newSize);
        }
    } else if (newSize > Capacity) {
        FUN_1422cd5a0(this, pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}   // namespace f4m_1422cdf30

// @f4 0x1422cdff0
namespace f4m_1422cdff0 {
namespace Scaleform
{
namespace GFx
{
struct ASStringNode
{
public:
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    __declspec(nothrow) void ReleaseNode();

private:
    char stringState[24];
    unsigned int RefCount;
};
}

template <class T>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

private:
    T* pObject;
};

template <class T, int Stat>
struct AllocatorDH
{
    static void DestructArray(T* first, size_t count)
    {
        uintptr_t last = reinterpret_cast<uintptr_t>(first) + (count - 1) * sizeof(T);
        for (; count; last -= sizeof(T), --count)
            reinterpret_cast<T*>(last)->~T();
    }
};

struct ArrayDefaultPolicy
{
    size_t Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    __declspec(nothrow) void Reserve(const void* pheapAddr, size_t capacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

    T* Data;
    size_t Size;
    SizePolicy Policy;
};

typedef Ptr<GFx::ASStringNode> StringPtr;

// src: PC_PDB_2019 0x1422cdff0
template <>
void ArrayDataBase<StringPtr, AllocatorDH<StringPtr, 2>, ArrayDefaultPolicy>::
    ResizeNoConstruct(const void* pheapAddr, size_t newSize)
{
    if (newSize < Size)
    {
        AllocatorDH<StringPtr, 2>::DestructArray(Data + newSize, Size - newSize);
        if (newSize < Policy.Capacity / 2)
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize / 4 + newSize);
    }
    Size = newSize;
}
}
}   // namespace f4m_1422cdff0
