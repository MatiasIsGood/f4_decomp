// src/f4staging/f4blk_1421f0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x1421fd020
namespace f4m_1421fd020 {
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
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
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
class MovieDefImpl;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421fd020
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 264>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 264> Allocator;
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
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1421fd020

// @f4 0x1421fd0c0
namespace f4m_1421fd0c0 {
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
class MovieDefImpl;
}
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421fd0c0
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, AllocatorLH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 264>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 264> Allocator;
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
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1421fd0c0

// @f4 0x1421fd160
namespace f4m_1421fd160 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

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

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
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
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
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
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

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

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

}

namespace Scaleform { class String { char pad[8]; }; }
namespace Scaleform {

// src: PC_PDB_2019 0x1421fd160
template void ArrayDataBase<String, AllocatorGH<String, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity);

}
}   // namespace f4m_1421fd160

// @f4 0x1421fd200
namespace f4m_1421fd200 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;
extern void FUN_1421f8670(uint64_t, uint64_t);

void FUN_1421fd200(int64_t *argument1,uint64_t *argument2,char argument3)
{
  uint64_t *value1;

  value1 = (uint64_t *)*argument1;
  if (value1 != argument2) {
    if ((value1 != (uint64_t *)0x0) && ((char)argument1[1] != '\0')) {
      *(uint8_t *)(argument1 + 1) = 0;
      FUN_1421f8670((uint64_t)(*value1), (uint64_t)(value1[1]));
      ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(*value1));
      ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(value1));
    }
    *argument1 = (int64_t)argument2;
  }
  if ((argument2 == (uint64_t *)0x0) || (argument3 == '\0')) {
    *(uint8_t *)(argument1 + 1) = 0;
  }
  else {
    *(uint8_t *)(argument1 + 1) = 1;
  }
  return;
}
}   // namespace f4m_1421fd200

// @f4 0x1421fd2a0
namespace f4m_1421fd2a0 {
namespace Scaleform
{
namespace GFx
{
namespace TimelineDef
{
struct Frame
{
    void* pTagPtrList;
    unsigned int TagCount;
};
}
}

template <class T, int N>
struct AllocatorLH
{
};

struct ArrayDefaultPolicy
{
};

template <class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template <class T, class A, class P>
struct ArrayData : ArrayDataBase<T, A, P>
{
    void Resize(unsigned __int64 newSize);
};
}

// src: PC_PDB_2019 0x1421fd2a0
void Scaleform::ArrayData<Scaleform::GFx::TimelineDef::Frame, Scaleform::AllocatorLH<Scaleform::GFx::TimelineDef::Frame, 2>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64 newSize)
{
    unsigned __int64 oldSize = this->Size;
    if (newSize < oldSize)
    {
        if (newSize < (this->Capacity >> 1))
        {
            this->Reserve(this, newSize);
        }
    }
    else if (newSize > this->Capacity)
    {
        this->Reserve(this, newSize + (newSize >> 2));
    }
    this->Size = newSize;
    if (newSize > oldSize)
    {
        Scaleform::GFx::TimelineDef::Frame* frame = this->Data + oldSize;
        unsigned __int64 count = newSize - oldSize;
        if (count != 0)
        {
            do
            {
                if (frame)
                {
                    frame->pTagPtrList = 0;
                    frame->TagCount = 0;
                }
                ++frame;
                --count;
            } while (count != 0);
        }
    }
}
}   // namespace f4m_1421fd2a0

// @f4 0x1421fd330
namespace f4m_1421fd330 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_1421fcda0(ArrData* self, void* heap, uint64_t newCap);

void target_1421fd330(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_1421fcda0(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_1421fcda0(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1421fd330

// @f4 0x1421fd390
namespace f4m_1421fd390 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_1421fce40(ArrData* self, void* heap, uint64_t newCap);

void target_1421fd390(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_1421fce40(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_1421fce40(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1421fd390

// @f4 0x1421fd3f0
namespace f4m_1421fd3f0 {
namespace Scaleform {

typedef size_t UPInt;

template <class T> class ConstructorMov {
public:
    static void DestructArray(T* p, UPInt count);
};

template <class T, int SID> struct AllocatorLH : ConstructorMov<T> {};

struct ArrayDefaultPolicy {
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity; // +0x00
};

namespace GFx {
class MovieDataDef {
public:
    struct SceneInfo {
        void* Name;        // +0x00
        uint32_t Offset;   // +0x08
        uint32_t NumFrames; // +0x0C
        void* Labels;      // +0x10
        UPInt LabelCount;  // +0x18
        UPInt LabelPolicy; // +0x20
        void* unk28;       // +0x28
        void* unk30;       // +0x30
    };
};
} // namespace GFx

template <class T, class Allocator, class SizePolicy> struct ArrayDataBase {
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;           // +0x00
    UPInt Size;        // +0x08
    SizePolicy Policy; // +0x10
};

// Changes the element count without constructing new elements: destroys the cut-off tail (shrinking the buffer when it
// drops below half its capacity) or grows the capacity by a quarter beyond the new size.
template <>
void ArrayDataBase<GFx::MovieDataDef::SceneInfo, AllocatorLH<GFx::MovieDataDef::SceneInfo, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(
    const void* pheapAddr, UPInt newSize) // src: PC_PDB_2019 0x1421fd3f0
{
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        AllocatorLH<GFx::MovieDataDef::SceneInfo, 2>::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1)) {
            Reserve(pheapAddr, newSize);
        }
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

} // namespace Scaleform
}   // namespace f4m_1421fd3f0

// @f4 0x1421fd490
namespace f4m_1421fd490 {
namespace Scaleform
{
namespace GFx
{
class Resource
{
public:
    __declspec(nothrow) void Release();
};

class MovieDefImpl : public Resource {};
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
struct AllocatorGH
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

typedef Ptr<GFx::MovieDefImpl> MovieDefPtr;

// src: PC_PDB_2019 0x1421fd490
template <>
void ArrayDataBase<MovieDefPtr, AllocatorGH<MovieDefPtr, 2>, ArrayDefaultPolicy>::
    ResizeNoConstruct(const void* pheapAddr, size_t newSize)
{
    if (newSize < Size)
    {
        AllocatorGH<MovieDefPtr, 2>::DestructArray(Data + newSize, Size - newSize);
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
}   // namespace f4m_1421fd490

// @f4 0x1421fd540
namespace f4m_1421fd540 {
namespace Scaleform
{
	typedef unsigned __int64 UPInt;

	struct ArrayDefaultPolicy
	{
		UPInt GetCapacity() const { return Capacity; }

		UPInt Capacity;
	};

	template <class T, int SID>
	struct AllocatorGH
	{
		static void DestructArray(T* prange, UPInt count)
		{
			prange += count - 1;
			for (UPInt i = 0; i < count; ++i, --prange)
			{
				prange->~T();
			}
		}
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase
	{
		typedef T ValueType;

		void Reserve(const void* pheapAddr, UPInt newCapacity);

		void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

		ValueType* Data;
		UPInt Size;
		SizePolicy Policy;
	};

	namespace GFx
	{
		class Resource
		{
		public:
			void Release();
		};

		class MovieDefImpl : public Resource
		{
		};
	}

	template <class C>
	class Ptr
	{
	public:
		~Ptr()
		{
			if (pObject)
			{
				pObject->Release();
			}
		}

		C* pObject;
	};
}

// src: PC_PDB_2019 0x1421fd540
template <class T, class Allocator, class SizePolicy>
void Scaleform::ArrayDataBase<T, Allocator, SizePolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
	UPInt oldSize = Size;
	if (newSize < oldSize)
	{
		Allocator::DestructArray(Data + newSize, oldSize - newSize);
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

template void Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 264>, Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
}   // namespace f4m_1421fd540

// @f4 0x1421fd5f0
namespace f4m_1421fd5f0 {
namespace Scaleform
{
namespace GFx
{
class Resource
{
public:
    __declspec(nothrow) void Release();
};

class MovieDefImpl : public Resource {};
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
struct AllocatorLH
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

typedef Ptr<GFx::MovieDefImpl> MovieDefPtr;

// src: PC_PDB_2019 0x1421fd5f0
template <>
void ArrayDataBase<MovieDefPtr, AllocatorLH<MovieDefPtr, 264>, ArrayDefaultPolicy>::
    ResizeNoConstruct(const void* pheapAddr, size_t newSize)
{
    if (newSize < Size)
    {
        AllocatorLH<MovieDefPtr, 264>::DestructArray(Data + newSize, Size - newSize);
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
}   // namespace f4m_1421fd5f0

// @f4 0x1421fd6a0
namespace f4m_1421fd6a0 {
// src: PC_PDB_2019 0x1421fd6a0 (function name, parameter names)
// src: PDB 1.10.155 (class templates, structs, members and layout of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class MemoryHeap, the virtual Free slot; the earlier slots are the heap's own)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t id, void* sysAlloc) = 0;
        virtual void DestroyArena(size_t id) = 0;
        virtual bool ArenaIsEmpty(size_t id) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
        virtual void SetLimitHandler(void* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const void* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const void* info) = 0;
        virtual void* Realloc(void* p, size_t newSize) = 0;
        virtual void Free(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* DAT_146577eb0;

    // src: PDB 1.10.155 (the atomic operation templates, written after the Scaleform GFx 4.3 source)
    struct AtomicOpsRawBase
    {
    };

    struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
    {
        typedef long T;
        static long ExchangeAdd_NoSync(volatile long* p, long val) { return _InterlockedExchangeAdd(p, val); }
    };

    template <class Impl>
    struct AtomicOpsRaw_DefImpl : public Impl
    {
    };

    template <int Width>
    struct AtomicOpsRaw
    {
    };

    template <>
    struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
    {
    };

    template <class Elem>
    class AtomicOps
    {
        typedef AtomicOpsRaw<sizeof(Elem)> Ops;
        typedef typename Ops::T T;
        typedef volatile typename Ops::T* PT;
        union C2T_union
        {
            Elem c;
            T t;
        };

    public:
        static Elem ExchangeAdd_NoSync(volatile Elem* p, Elem val)
        {
            C2T_union u;
            u.c = val;
            u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
            return u.c;
        }
    };

    // src: PDB 1.10.155 (class String, DataDesc with RefCount, GetData, destructor)
    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            volatile long RefCount;
            char Data[1];

            void Release()
            {
                if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                    DAT_146577eb0->Free(this);
            }
        };

        String(const String& src) : HeapTypeBits(src.HeapTypeBits) { AtomicOps<long>::ExchangeAdd_NoSync(&GetData()->RefCount, 1); }
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(size_t)3); }

        size_t HeapTypeBits;
    };

    // src: PDB 1.10.155 (struct, the array policy: the capacity member)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}
        size_t GetMinCapacity() const { return 0; }
        size_t GetGranularity() const { return 4; }
        bool NeverShrinking() const { return 0; }
        size_t GetCapacity() const { return Capacity; }
        void SetCapacity(size_t c) { Capacity = c; }

    private:
        size_t Capacity;
    };

    // src: PDB 1.10.155 (struct, the allocation info passed to the heap: the statistics id)
    struct AllocInfo
    {
        AllocInfo() : StatId(0) {}
        AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId) {}
        AllocInfo(const AllocInfo& src) : StatId(src.StatId) {}

        unsigned StatId;
    };

    // The library's Memory class wraps the global heap; its pointer has no name in the shared map.
    class Memory
    {
    public:
        static void* Alloc(size_t size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
        static void* Realloc(void* p, size_t newSize) { return DAT_146577eb0->Realloc(p, newSize); }
        static void Free(void* p) { DAT_146577eb0->Free(p); }
    };

    // src: PDB 1.10.155 (allocator class template, the global-heap array allocator)
    template <int id>
    class AllocatorBaseGH
    {
    public:
        static void* Alloc(const void*, size_t size, const char*, unsigned) { return Memory::Alloc(size, AllocInfo(id, 0, 0)); }
        static void* Realloc(void* p, size_t newSize, const char*, unsigned) { return Memory::Realloc(p, newSize); }
        static void Free(void* p)
        {
            if (p)
                Memory::Free(p);
        }
    };

    template <class Elem, int id>
    struct AllocatorGH : public AllocatorBaseGH<id>
    {
        static void DestructArray(Elem* pdata, size_t count)
        {
            pdata += count - 1;
            for (size_t i = 0; i < count; ++i, --pdata)
                pdata->~Elem();
        }

        static bool IsMovable() { return true; }
        static void Construct(void* p, const Elem& source) { ::new (p) Elem(source); }
        static void Destruct(Elem* p) { p->~Elem(); }
    };

    // src: PDB 1.10.155 (class template, members Data, Size, Policy; GetCapacity, Reserve, ResizeNoConstruct)
    template <class Elem, class Alloc, class Pol>
    class ArrayDataBase
    {
    public:
        size_t GetCapacity() const { return Policy.GetCapacity(); }
        void Reserve(const void* pheapAddr, size_t newCapacity)
        {
            if (Policy.NeverShrinking() && newCapacity < GetCapacity())
                return;
            if (newCapacity < Policy.GetMinCapacity())
                newCapacity = Policy.GetMinCapacity();

            if (newCapacity == 0)
            {
                if (Data)
                {
                    Alloc::Free(Data);
                    Data = 0;
                }
                Policy.SetCapacity(0);
            }
            else
            {
                size_t gran = Policy.GetGranularity();
                newCapacity = (newCapacity + gran - 1) / gran * gran;
                if (Data)
                {
                    if (Alloc::IsMovable())
                    {
                        Data = (Elem*)Alloc::Realloc(Data, sizeof(Elem) * newCapacity, 0, 0);
                    }
                    else
                    {
                        Elem* newData = (Elem*)Alloc::Alloc(pheapAddr, sizeof(Elem) * newCapacity, 0, 0);
                        size_t i, s;
                        s = (Size < newCapacity) ? Size : newCapacity;
                        for (i = 0; i < s; ++i)
                        {
                            Alloc::Construct(&newData[i], Data[i]);
                            Alloc::Destruct(&Data[i]);
                        }
                        for (i = s; i < Size; ++i)
                            Alloc::Destruct(&Data[i]);
                        Alloc::Free(Data);
                        Data = newData;
                    }
                }
                else
                {
                    Data = (Elem*)Alloc::Alloc(pheapAddr, sizeof(Elem) * newCapacity, 0, 0);
                }
                Policy.SetCapacity(newCapacity);
            }
        }
        void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

        Elem* Data;
        size_t Size;
        Pol Policy;
    };

    // The target is an explicit specialization of the array base's member for this instance.
    template <>
    void ArrayDataBase<String, AllocatorGH<String, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, size_t newSize)
    {
        size_t oldSize = Size;

        if (newSize < oldSize)
        {
            AllocatorGH<String, 2>::DestructArray(Data + newSize, oldSize - newSize);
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
}
}   // namespace f4m_1421fd6a0

// @f4 0x1421fdda0
namespace f4m_1421fdda0 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void FUN_1421ee090(void*, void*, void*);

void FUN_1421fdda0(void* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    tmp.m8 = apArg3;
    tmp.m0 = apArg2;
    FUN_1421ee090(apArg1, apArg1, &tmp);
}
}   // namespace f4m_1421fdda0

// @f4 0x1421fddc0
namespace f4m_1421fddc0 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void FUN_1421ee1c0(void*, void*, void*);

void FUN_1421fddc0(void* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    tmp.m8 = apArg3;
    tmp.m0 = apArg2;
    FUN_1421ee1c0(apArg1, apArg1, &tmp);
}
}   // namespace f4m_1421fddc0

// @f4 0x1421fddf0
namespace f4m_1421fddf0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
class Mutex
{
public:
    uint8_t unknown000[0x10];
    void DoLock();
    void Unlock();
};

class WaitCondition
{
public:
    void NotifyAll();
};
}

struct TaskSystem
{
    uint8_t unknown000[0x10];
    Scaleform::Mutex mutex;
    uint8_t unknown020[0x18];
    Scaleform::WaitCondition condition;
};

struct BindTaskData
{
    uint8_t unknown000[0xe0];
    uint32_t bindState;
    TaskSystem* taskSystem;
};

void FUN_1421fddf0(BindTaskData* object, unsigned int state)
{
    TaskSystem* taskSystem = object->taskSystem;
    if (taskSystem)
    {
        taskSystem->mutex.DoLock();
        object->bindState = state;
        object->taskSystem->condition.NotifyAll();
        taskSystem->mutex.Unlock();
    }
    else
        object->bindState = state;
}
}   // namespace f4m_1421fddf0

// @f4 0x1421fdee0
namespace f4m_1421fdee0 {
struct StringData_1421fdee0 {
    uint64_t header;
    uint32_t unk08;
    char data[1];
};

struct StringRef_1421fdee0 {
    uintptr_t tagged;
};

struct KeyValue_1421fdee0 {
    const StringRef_1421fdee0* key;
    const uint8_t* value;
};

struct Table_1421fdee0 {
    uint64_t unk00;
    int64_t indexMask;
    uint8_t unk10[0x18];
    uint8_t entries[1];
};

struct Container_1421fdee0 {
    Table_1421fdee0* table;
};

extern "C" uint64_t FUN_142124630(const void* text, uint64_t length, uint32_t seed);
extern "C" int64_t FUN_1421efce0(Container_1421fdee0* container, const StringRef_1421fdee0* const* key, uint64_t maskedHash);
extern "C" void FUN_1421ef180(Container_1421fdee0* container, Container_1421fdee0* context, const KeyValue_1421fdee0* pair, uint64_t hash);

static inline uint64_t Hash_1421fdee0(const StringRef_1421fdee0* ref)
{
    StringData_1421fdee0* data = (StringData_1421fdee0*)(ref->tagged & ~3);
    const char* text = data->data;
    uint64_t length = data->header & 0x7fffffffffffffff;
    return FUN_142124630(text, length, 0x1505);
}

void FUN_1421fdee0(Container_1421fdee0* container, const StringRef_1421fdee0* key, const uint8_t* value)
{
    const StringRef_1421fdee0* keySlot = key;
    if (container->table != 0) {
        uint64_t hash = Hash_1421fdee0(key);
        int64_t index = FUN_1421efce0(container, &keySlot, container->table->indexMask & hash);
        if (index >= 0 && container->table != 0 && index <= container->table->indexMask) {
            container->table->entries[index * 0x20] = *value;
            return;
        }
    }
    KeyValue_1421fdee0 pair;
    pair.key = key;
    pair.value = value;
    StringData_1421fdee0* __restrict data = (StringData_1421fdee0*)(key->tagged & ~3);
    uint64_t hash = FUN_142124630(data->data, data->header & 0x7fffffffffffffff, 5381);
    FUN_1421ef180(container, container, &pair, hash);
}
}   // namespace f4m_1421fdee0

// @f4 0x1421fdfc0
namespace f4m_1421fdfc0 {
namespace Scaleform {

class String { // src: PC_PDB_2019 0x1421fdfc0
public:
    struct NoCaseHashFunctor {};
    struct NoCaseKey {
        const String& Key;

        explicit NoCaseKey(const String& key) : Key(key) {}
    };

    static size_t BernsteinHashFunctionCIS(const void* data, size_t size, size_t seed);

    const char* ToCStr() const { return GetData()->Data; }
    size_t GetSize() const { return GetData()->Size & INT64_MAX; }

    // src: reasoned from the string size, character data, and heap tag.
    struct DataDesc {
        size_t Size;
        int32_t RefCount;
        char Data[1];
    };

    const DataDesc* GetData() const
    {
        return reinterpret_cast<const DataDesc*>(HeapTypeBits & ~uintptr_t(3));
    }

private:
    union {
        DataDesc* pData;
        uintptr_t HeapTypeBits;
    };
};

// src: PC_PDB_2019 0x1421fdfc0
template <class T, class HashF>
struct StringLH_HashNode {
    struct NodeHashF {};
    struct NodeAltHashF {};

    struct NodeRef {
        const String& Key;
        const T& Value;

        NodeRef(const String& key, const T& value) : Key(key), Value(value) {}
    };

    String Key;
    T Value;
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    ptrdiff_t NextInChain; // src: reasoned from the cached hash entry layout.
    size_t HashValue;
    T Value;
};

template <class T, int SID>
struct AllocatorLH;

template <class T, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    bool SetAlt(const String::NoCaseKey& key, const unsigned int& value)
    {
        if (pTable) {
            size_t hash = String::BernsteinHashFunctionCIS(key.Key.ToCStr(), key.Key.GetSize(), 5381);
            ptrdiff_t index = findIndexCore(key, hash & pTable->SizeMask);
            if (index >= 0 && pTable && index <= static_cast<ptrdiff_t>(pTable->SizeMask)) {
                pTable->Entries[index].Value.Value = value;
                return true;
            }
        }
        return false;
    }

    void Add(void* heap, const typename T::NodeRef& node, size_t hash)
    {
        add(heap, node, hash);
    }

private:
    // src: reasoned from the hash mask and entry layout.
    struct TableType {
        size_t EntryCount;
        size_t SizeMask;
        Entry Entries[1];
    };

    TableType* pTable;

    template <class K>
    ptrdiff_t findIndexCore(const K& key, size_t bucket) const;

    template <class Ref>
    void add(void* heap, const Ref& node, size_t hash);
};

template <class T, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<T, HashF, AltHashF, Allocator, Entry> {};

template <class T, int SID, class HashF, class Node, class Entry>
class StringHashLH {
public:
    void SetCaseInsensitive(const String& key, const T& value);

private:
    HashSet<Node, typename Node::NodeHashF, typename Node::NodeAltHashF, AllocatorLH<T, SID>, Entry> mHash;
};

typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> UIntHashNode;

// src: PC_PDB_2019 0x1421fdfc0
template <>
void StringHashLH<unsigned int, 2, String::NoCaseHashFunctor, UIntHashNode,
    HashsetCachedNodeEntry<UIntHashNode, UIntHashNode::NodeHashF> >::
    SetCaseInsensitive(const String& key, const unsigned int& value)
{
    String::NoCaseKey lookupKey(key);
    if (!mHash.SetAlt(lookupKey, value)) {
        const String::DataDesc* data = key.GetData();
        mHash.Add(this, UIntHashNode::NodeRef(key, value),
            String::BernsteinHashFunctionCIS(data->Data, data->Size & INT64_MAX, 5381));
    }
}

} // namespace Scaleform
}   // namespace f4m_1421fdfc0
