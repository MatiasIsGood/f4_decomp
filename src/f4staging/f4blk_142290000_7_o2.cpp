// src/f4staging/f4blk_142290000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <math.h>

// @f4 0x142297410
namespace f4m_142297410 {
namespace Scaleform
{
namespace Render
{
template <typename T>
class Point
{
public:
    T x;
    T y;

    Point(T x, T y) : x(x), y(y) {}
};
} // namespace Render

template <class T, int SID>
struct AllocatorLH
{
};

struct ArrayDefaultPolicy
{
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    size_t Size;
    size_t Capacity;

    void Reserve(const void* pheapAddr, size_t newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, size_t newSize)
    {
        size_t oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Capacity >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Capacity)
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    void PushBack(const T& val);
};
} // namespace Scaleform

// src: PC_PDB_2019 0x142297410
void Scaleform::ArrayData<Scaleform::Render::Point<float>, Scaleform::AllocatorLH<Scaleform::Render::Point<float>, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::Render::Point<float> const& val)
{
    this->ResizeNoConstruct(this, this->Size + 1);
    new (this->Data + this->Size - 1) Scaleform::Render::Point<float>(val.x, val.y);
}
}   // namespace f4m_142297410

// @f4 0x1422974a0
namespace f4m_1422974a0 {
struct Outer_142297c60;

struct Inner_1422974a0
{
    void* unk00; 
    void* unk08; 
    void* unk10; 
    void* unk18; 
    void* unk20; 
    void* unk28; 
    void* unk30; 
    void* unk38; 
    void* unk40; 
    void* unk48; 
    void* unk50; 
    void* unk58; 
    void* unk60; 
    void* unk68; 
    void* unk70; 
    void* unk78; 
    void* unk80; 
    void* unk88; 
    void* unk90; 
    void* unk98; 
    void* unka0; 
    void* unka8; 
    void* unkb0; 
    void* unkb8; 
    void* unkc0; 
    void* unkc8; 
    void* unkd0; 
    void* unkD8; 
};

struct Object_1422974a0
{
    void* unk00; 
    void* unk08; 
    void* unk10; 
    void* unk18; 
    void* unk20; 
    void* unk28; 
    void* unk30; 
    void* unk38; 
    void* unk40; 
    void* unk48; 
    void* unk50; 
    void* unk58; 
    void* unk60; 
    void* unk68; 
    void* unk70; 
    void* unk78; 
    void* unk80; 
    void* unk88; 
    void* unk90; 
    void* unk98; 
    void* unka0; 
    void* unka8; 
    void* unkb0; 
    void* unkb8; 
    void* unkc0; 
    void* unkc8; 
    void* unkd0; 
    void* unkd8; 
    Inner_1422974a0* unkE0; 
};

void FUN_1423f0540(void* ptr);
void* FUN_1421e6400(Outer_142297c60*);
void* FUN_1423f2a90(void*);

void FUN_1422974a0(Object_1422974a0* obj)
{
    Inner_1422974a0* inner = obj->unkE0;
    void* ptr = inner->unkD8;
    if (ptr != 0) {
        FUN_1423f0540(ptr);
        void* result = FUN_1421e6400((Outer_142297c60*)obj);
        FUN_1423f2a90(result);
    }
}
}   // namespace f4m_1422974a0

// @f4 0x142297520
namespace f4m_142297520 {
// src: PC_PDB_2019 0x142297520
//
// Scaleform::ArrayBase<...>::RemoveAt. It releases the reference-counted zone of
// the entry, slides the entries above it down by one and shrinks the array; an
// array that holds that single entry is handed back to the resizer instead.

namespace Scaleform
{
	class RefCountNTSImpl
	{
	public:
		void Release() const;
	};

	// One CSS url zone entry: the byte range it covers, the zone it belongs to and
	// a second reference-counted pointer.
	struct UrlZone
	{
		const char*      m_pStart;   // +0x00
		const char*      m_pEnd;     // +0x08
		RefCountNTSImpl* m_pZone;    // +0x10
		void*            m_pOwner;   // +0x18
	};

	template <typename T>
	class ArrayData
	{
	public:
		T*      m_pData;      // +0x00
		size_t  m_size;       // +0x08
		size_t  m_capacity;   // +0x10
	};

	template <typename T>
	class ArrayBase
	{
	public:
		void RemoveAt(size_t index);

		ArrayData<T> Data;    // +0x00
	};
}

// The array resizer, reached through the address its original code lives at.
void FUN_142297a70(void* a_self, const void* a_pData, size_t a_newSize);

// The block move the array uses to close the gap.
void FUN_142936d6e(void* a_dest, const void* a_src, size_t a_size);

template <typename T>
void Scaleform::ArrayBase<T>::RemoveAt(size_t index)
{
	if (Data.m_size == 1)
	{
		FUN_142297a70(this, this, 0);
		return;
	}

	if (Data.m_pData[index].m_pZone)
		Data.m_pData[index].m_pZone->Release();
	FUN_142936d6e(&Data.m_pData[index], &Data.m_pData[index + 1],
		(Data.m_size - index - 1) * sizeof(T));
	--Data.m_size;
}

// The url-zone array the text field keeps; its RemoveAt is the definition above.
template class Scaleform::ArrayBase<Scaleform::UrlZone>;
}   // namespace f4m_142297520

// @f4 0x1422975a0
namespace f4m_1422975a0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x120];
    void* m120; // +0x120
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(Object2*);
};


extern Object3* DAT_146577eb0;
void FUN_142122cc0(void*);
void FUN_14228e9c0(void*, void*);

void FUN_1422975a0(Object* apArg1)
{
    void* tmp;
    if (apArg1->m120 != 0)
    {
        FUN_142122cc0(&tmp);
        FUN_14228e9c0(apArg1->m120, &tmp);
        Object2* sub = (Object2*)(((unsigned __int64)tmp) & 0xfffffffffffffffc);
        if (_InterlockedDecrement((long*)&sub->m8) == 0)
        {
            DAT_146577eb0->vf12(sub);
        }
    }
}
}   // namespace f4m_1422975a0

// @f4 0x1422976d0
namespace f4m_1422976d0 {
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
namespace Render {
template <class T>
class Point
{
    T x, y;
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1422976d0
template <>
void ArrayDataBase<Scaleform::Render::Point<float>, AllocatorLH<Scaleform::Render::Point<float>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::Point<float>, 2> Allocator;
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
            Data = (Scaleform::Render::Point<float>*)Allocator::Realloc(Data, sizeof(Scaleform::Render::Point<float>) * newCapacity);
        } else {
            Data = (Scaleform::Render::Point<float>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::Point<float>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1422976d0

// @f4 0x142297770
namespace f4m_142297770 {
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

	namespace GFx { namespace TextField { struct CSSHolderBase { struct UrlZone { char data[16]; }; }; } }
	template <class T> class RangeData { public: char data[32]; };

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

	// src: PC_PDB_2019 0x142297770
	template <>
	void ArrayDataBase<RangeData<GFx::TextField::CSSHolderBase::UrlZone>, AllocatorGH<RangeData<GFx::TextField::CSSHolderBase::UrlZone>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				AllocatorGH<RangeData<GFx::TextField::CSSHolderBase::UrlZone>, 2>::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			newCapacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (RangeData<GFx::TextField::CSSHolderBase::UrlZone>*)AllocatorGH<RangeData<GFx::TextField::CSSHolderBase::UrlZone>, 2>::Realloc(Data, sizeof(RangeData<GFx::TextField::CSSHolderBase::UrlZone>) * newCapacity);
			else
				Data = (RangeData<GFx::TextField::CSSHolderBase::UrlZone>*)AllocatorGH<RangeData<GFx::TextField::CSSHolderBase::UrlZone>, 2>::Alloc(pheapAddr, sizeof(RangeData<GFx::TextField::CSSHolderBase::UrlZone>) * newCapacity);
			Policy.SetCapacity(newCapacity);
		}
	}
}
}   // namespace f4m_142297770

// @f4 0x142297810
namespace f4m_142297810 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
    unsigned char m8; // +0x8
};

struct Object2
{
    virtual void vf0(int, unsigned char);
};


void FUN_142297810(Object* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg1->m0 != apArg2)
    {
        if (apArg1->m0 != 0)
        {
            if (apArg1->m8 != 0)
            {
                Object2* value = apArg1->m0;
                apArg1->m8 = 0;
                value->vf0(1, apArg3);
            }
        }
        apArg1->m0 = (Object2*)apArg2;
    }
    if (apArg2 != 0)
    {
        if (apArg3 != 0)
        {
            apArg1->m8 = 1;
            return;
        }
    }
    apArg1->m8 = 0;
}
}   // namespace f4m_142297810

// @f4 0x142297880
namespace f4m_142297880 {
struct Outer_142297c60;

struct Inner_142297880 {
    virtual void unk00();
    virtual void unk08();
    virtual bool unk10();
};

struct Holder_142297880 {
    uint8_t unk000[0xd8];
    Inner_142297880* inner;   
};

struct Outer_142297880 {
    uint8_t unk000[0xe0];
    Holder_142297880* holder; 
};

void FUN_1423f07a0(Inner_142297880* inner, uint8_t a, uint8_t b);
void* FUN_1421e6400(Outer_142297c60*);
void* FUN_1423f2a90(void*);

void FUN_142297880(Outer_142297880* outer, uint8_t a, uint8_t b)
{
    Inner_142297880* inner = outer->holder->inner;
    if (inner != 0 && !inner->unk10())
    {
        FUN_1423f07a0(outer->holder->inner, a, b);
        FUN_1423f2a90(FUN_1421e6400((Outer_142297c60*)outer));
    }
}
}   // namespace f4m_142297880

// @f4 0x142297910
namespace f4m_142297910 {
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

    void Resize(UPInt newSize);
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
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
class Point
{
    T x, y;
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142297910
template <>
void ArrayData<Scaleform::Render::Point<float>, AllocatorLH<Scaleform::Render::Point<float>, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize)
{
    UPInt oldSize = this->Size;
    BaseType::ResizeNoConstruct(this, newSize);
    if (newSize > oldSize)
        AllocatorType::ConstructArray(this->Data + oldSize, newSize - oldSize);
}
}
}   // namespace f4m_142297910

// @f4 0x142297990
namespace f4m_142297990 {
// src: PC_PDB_2019 0x142297990
// Scaleform ArrayData<RangeData<TextField::CSSHolderBase::UrlZone>>::Resize: resizes the storage without
// constructing, then default-constructs (zeroes) any newly added url-zone ranges.

namespace Scaleform
{
namespace GFx
{
class TextField
{
public:
    class CSSHolderBase
    {
    public:
        struct UrlZone
        {
            UrlZone() : pUrl(0), uiA(0), uiB(0) {}

            void* pUrl;
            unsigned int uiA;
            unsigned int uiB;
        };
    };
};
}

template <class T>
class RangeData
{
public:
    RangeData() : Index(0), Length(0) {}

    __int64 Index;
    unsigned __int64 Length;
    T Data;
};

template <class T, int SID>
struct AllocatorGH
{
    static void Construct(void* p) { ::new (p) T(); }
    static void ConstructArray(void* p, unsigned __int64 count)
    {
        unsigned char* pdata = (unsigned char*)p;
        for (unsigned __int64 i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
};

struct ArrayDefaultPolicy
{
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(unsigned __int64 newSize);
};

typedef RangeData<GFx::TextField::CSSHolderBase::UrlZone> UrlZoneRange;

template <>
void ArrayData<UrlZoneRange, AllocatorGH<UrlZoneRange, 2>, ArrayDefaultPolicy>::Resize(unsigned __int64 newSize)
{
    unsigned __int64 oldSize = this->Size;
    BaseType::ResizeNoConstruct(this, newSize);
    if (newSize > oldSize)
        AllocatorGH<UrlZoneRange, 2>::ConstructArray(this->Data + oldSize, newSize - oldSize);
}
}
}   // namespace f4m_142297990

// @f4 0x142297a10
namespace f4m_142297a10 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_1422976d0(ArrData* self, void* heap, uint64_t newCap);

void target_142297a10(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_1422976d0(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_1422976d0(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_142297a10

// @f4 0x142297a70
namespace f4m_142297a70 {
namespace Scaleform
{
class RefCountNTSImpl
{
public:
    void Release() const;
};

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

namespace GFx
{
namespace TextField
{
namespace CSSHolderBase
{
struct UrlZone
{
    unsigned char m_pad[4];
};
}
}
}

template <class T>
class RangeData
{
    unsigned char m_pad[0x10];
    Ptr<RefCountNTSImpl> m_ptr;
    unsigned char m_pad2[8];
};

template <class T, int Stat>
struct AllocatorGH
{
    static void DestructArray(T* first, size_t count)
    {
        uintptr_t last = reinterpret_cast<uintptr_t>(first) + count * sizeof(T) - sizeof(T);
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

typedef RangeData<GFx::TextField::CSSHolderBase::UrlZone> UrlZoneRange;

// src: PC_PDB_2019 0x142297a70
template <>
void ArrayDataBase<UrlZoneRange, AllocatorGH<UrlZoneRange, 2>, ArrayDefaultPolicy>::
    ResizeNoConstruct(const void* pheapAddr, size_t newSize)
{
    if (newSize < Size)
    {
        AllocatorGH<UrlZoneRange, 2>::DestructArray(Data + newSize, Size - newSize);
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
}   // namespace f4m_142297a70

// @f4 0x142297b30
namespace f4m_142297b30 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void FUN_14228eb00(void*, void*, void*);

void FUN_142297b30(void* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    tmp.m8 = apArg3;
    tmp.m0 = apArg2;
    FUN_14228eb00(apArg1, apArg1, &tmp);
}
}   // namespace f4m_142297b30

// @f4 0x142297b60
namespace f4m_142297b60 {
extern "C" float FUN_142936c7a(float value);
extern "C" float FUN_142936c80(float value);

namespace Scaleform
{
namespace Render
{
struct BlurFilterPoint
{
    float x;
    float y;
};

class BlurFilterImpl
{
public:
    void SetAngleDistance(float angle, float distance);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    BlurFilterPoint Offset;
    uint64_t unk30;
    uint32_t unk38;
    float Distance;
    float Angle;
};
}
}

// src: PC_PDB_2019 0x142297b60
void Scaleform::Render::BlurFilterImpl::SetAngleDistance(float angle, float distance)
{
    Angle = angle;
    Distance = distance;
    float cosValue = FUN_142936c7a(angle) * distance;
    float sinValue = FUN_142936c80(angle) * distance;
    Offset.x = cosValue;
    Offset.y = sinValue;
}
}   // namespace f4m_142297b60

// @f4 0x142297bd0
namespace f4m_142297bd0 {
namespace Scaleform {
namespace Render {
class Color {
    unsigned char Blue, Green, Red, Alpha;

public:
    explicit Color(unsigned long color) { memcpy(this, &color, sizeof(color)); }
    void SetAlpha(unsigned char alpha) { Alpha = alpha; }
    unsigned long ToColor32() const { return *reinterpret_cast<const unsigned long*>(this); }
};

class TreeNode {};
class TreeText : public TreeNode {
public:
    void NotifyLayoutChanged();
};

namespace Text {
class DocView {
    unsigned long& BackgroundColor()
    {
        return *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0x13c);
    }

public:
    Color GetBackgroundColor() { return Color(BackgroundColor()); }
    void SetBackgroundColor(const Color& color) { BackgroundColor() = color.ToColor32(); }
};
}
}

namespace GFx {
class DisplayObjectBase {
public:
    Render::TreeNode* GetRenderNode() const;
};
class DisplayObject : public DisplayObjectBase {};
class InteractiveObject : public DisplayObject {};

class TextField : public InteractiveObject {
    Render::Text::DocView* GetDocView() const
    {
        return *reinterpret_cast<Render::Text::DocView* const*>(
            reinterpret_cast<const char*>(this) + 0xe0);
    }

    Render::TreeText* GetTextNode() const { return static_cast<Render::TreeText*>(GetRenderNode()); }

public:
    void SetBackground(bool enabled);
    void SetBackgroundColor(const Render::Color& color)
    {
        GetDocView()->SetBackgroundColor(color);
        GetTextNode()->NotifyLayoutChanged();
    }
};

// src: PC_PDB_2019 0x142297bd0
void TextField::SetBackground(bool enabled)
{
    Render::Color color = GetDocView()->GetBackgroundColor();
    color.SetAlpha(enabled ? 255 : 0);
    SetBackgroundColor(color);
    GetTextNode()->NotifyLayoutChanged();
}
}
}
}   // namespace f4m_142297bd0

// @f4 0x142297c30
namespace f4m_142297c30 {
extern uint64_t FUN_1421e6400(void);
extern void FUN_1423f2a90(uint64_t);

void FUN_142297c30(int64_t argument1,uint32_t *argument2)
{
  uint64_t value1;

  *(uint32_t *)(*(int64_t *)(argument1 + 0xe0) + 0x13c) = *argument2;
  value1 = FUN_1421e6400();
  FUN_1423f2a90((uint64_t)(value1));
  return;
}
}   // namespace f4m_142297c30

// @f4 0x142297c60
namespace f4m_142297c60 {
struct Inner_142297c60 {
    uint8_t unk00[0x13c]; 
    uint32_t flags : 24;  
};

struct Outer_142297c60 {
    uint8_t unk00[0xe0];     
    Inner_142297c60* inner;  
};

void* FUN_1421e6400(Outer_142297c60* outer);
void* FUN_1423f2a90(void* value);

void* FUN_142297c60(Outer_142297c60* outer, uint32_t value)
{
    outer->inner->flags = value;
    return FUN_1423f2a90(FUN_1421e6400(outer));
}
}   // namespace f4m_142297c60

// @f4 0x142297ca0
namespace f4m_142297ca0 {
struct Outer_142297c60;

union Flags_142297ca0 {
    uint32_t value;                       
    struct {
        uint8_t unk00;                    
        uint8_t unk01;                    
        uint8_t unk02;                    
        uint8_t flag;                     
    } fields;
};

struct State_142297ca0 {
    uint8_t unk00_pad[0x138];             
    Flags_142297ca0 flags;                
};

struct Owner_142297ca0 {
    uint8_t unk00_pad[0xe0];              
    State_142297ca0* state;               
};
void* FUN_1421e6400(Outer_142297c60*);
void* FUN_1423f2a90(void* value);

void* FUN_142297ca0(Owner_142297ca0* self, bool enable)
{
    State_142297ca0* state = self->state;
    Flags_142297ca0 flags = state->flags;
    flags.fields.flag = enable ? -1 : 0;
    state->flags = flags;
    void* first = FUN_1421e6400((Outer_142297c60*)self);
    FUN_1423f2a90(first);
    void* second = FUN_1421e6400((Outer_142297c60*)self);
    return FUN_1423f2a90(second);
}
}   // namespace f4m_142297ca0

// @f4 0x142297d00
namespace f4m_142297d00 {
extern uint64_t FUN_1421e6400(void);
extern void FUN_1423f2a90(uint64_t);

void FUN_142297d00(int64_t argument1,uint32_t *argument2)
{
  uint64_t value1;

  *(uint32_t *)(*(int64_t *)(argument1 + 0xe0) + 0x138) = *argument2;
  value1 = FUN_1421e6400();
  FUN_1423f2a90((uint64_t)(value1));
  return;
}
}   // namespace f4m_142297d00

// @f4 0x142297d30
namespace f4m_142297d30 {
extern uint64_t FUN_1421e6400(void);
extern void FUN_1423f2a90(uint64_t);

void FUN_142297d30(int64_t argument1,uint32_t argument2)
{
  uint32_t *value1;
  uint64_t value2;

  value1 = (uint32_t *)(*(int64_t *)(argument1 + 0xe0) + 0x138);
  *value1 = *value1 ^ (*(uint32_t *)(*(int64_t *)(argument1 + 0xe0) + 0x138) ^ argument2) & 0xffffff;
  value2 = FUN_1421e6400();
  FUN_1423f2a90((uint64_t)(value2));
  return;
}
}   // namespace f4m_142297d30

// @f4 0x142297d70
namespace f4m_142297d70 {
typedef void (*Callback2V)(uint64_t, uint64_t);

void FUN_142297d70(int64_t argument1,uint64_t *argument2)
{
  uint64_t *value1;

  value1 = *(uint64_t **)(argument1 + 0x108);
  if (value1 != argument2) {
    if ((value1 != (uint64_t *)0x0) && (*(char *)(argument1 + 0x110) != '\0')) {
      *(uint8_t *)(argument1 + 0x110) = 0;
      ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(1));
    }
    *(uint64_t **)(argument1 + 0x108) = argument2;
  }
  *(bool *)(argument1 + 0x110) = argument2 != (uint64_t *)0x0;
  return;
}
}   // namespace f4m_142297d70

// @f4 0x142297de0
namespace f4m_142297de0 {
namespace Scaleform
{
struct RefCountVTable;
extern const RefCountVTable DAT_142edf9d0;

// src: reasoned layout of the engine reference count and virtual dispatch pointer
class RefCountVImpl
{
public:
    void Release() throw();

protected:
    const RefCountVTable* pVTable;

private:
    long RefCount;
};

template<class T>
class Ptr
{
public:
    Ptr() throw() : pObject(0) {}
    enum PickType { PickValue };
    Ptr(T* object, PickType) throw() : pObject(object) {}
    explicit Ptr(T* object) throw()
    {
        if (object)
            object->AddRef();
        pObject = object;
    }
    Ptr(const Ptr& other) throw()
    {
        if (other.pObject)
            other.pObject->AddRef();
        pObject = other.pObject;
    }
    ~Ptr() throw()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const throw() { return pObject; }
    T* operator->() const { return pObject; }
    void Pick(T* object) throw()
    {
        if (pObject)
            pObject->Release();
        pObject = object;
    }

private:
    T* pObject;
};

// src: reasoned layout of the heap allocation and release slots
struct AllocInfo;

class MemoryHeap
{
public:
    struct HeapDesc;
    struct LimitHandler;

    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* AllocSysDirect(size_t bytes);
    virtual void FreeSysDirect(void* block, size_t bytes);
    virtual MemoryHeap* GetAllocHeap(const void* block);
    virtual size_t GetUsableSize(const void* block) const;
    virtual void* Alloc(size_t bytes, size_t alignment, const AllocInfo* info);
    virtual void* Alloc(size_t bytes, const AllocInfo* info = 0) throw();
    virtual void Free(void* block) throw();
};

extern MemoryHeap* DAT_146577eb0;

class String
{
public:
    String(const String& other) throw();
    ~String() throw()
    {
        GetData()->Release();
    }

    const char* ToCStr() const throw() { return GetData()->Data; }

private:
    struct DataDesc
    {
        size_t Size;
        long RefCount;
        char Data[1];

        void Release() throw()
        {
            long count = _InterlockedExchangeAdd(&RefCount, -1);
            if (--count == 0)
                DAT_146577eb0->Free(this);
        }
    };

    DataDesc* GetData() const throw() { return reinterpret_cast<DataDesc*>(DataAndType & ~uintptr_t(3)); }
    uintptr_t DataAndType;
};

namespace GFx
{
namespace Text
{
class EditorKit
{
public:
    size_t GetCursorPos() const throw();
};
}
}

namespace Render
{
class Font;

struct RectF
{
    float x1;
    float y1;
    float x2;
    float y2;
};

namespace Text
{
class FontManagerBase;
class ParagraphFormat;

// src: reasoned layout from the font access and style tests
class TextFormat
{
public:
    const String& GetFontList() const throw();
    bool IsBold() const { return (Flags & 1) != 0; }
    bool IsItalic() const { return (Flags & 2) != 0; }

private:
    void* pAllocator;
    void* pFontHandle;
    void* pImageDesc;
    String FontList;
    String URL;
    String Target;
    unsigned int Color;
    float FontSize;
    float LetterSpacing;
    unsigned int PresentMask;
    unsigned int Leading;
    unsigned int Kerning;
    unsigned char Flags;
};

class StyledText
{
public:
    bool GetTextAndParagraphFormat(const TextFormat** textFormat,
                                   const ParagraphFormat** paragraphFormat, size_t position) throw();
};

// src: reasoned layout of the document and editor pointers
class DocView : public RefCountVImpl
{
public:
    StyledText* pDocument;
    void* pTextAllocator;
    void* pDocumentListener;
    void* pImageSubstitutor;
    void* pHighlighter;
    void* pTextFilter;
    void* pDefaultParagraphFormat;
    void* pDefaultTextFormat;
    RectF ViewBounds;
    RectF TextBounds;
    RectF VisibleBounds;
    RectF ScrollBounds;
    void* pLineBuffer;
    void* pFormatAllocator;
    void* pLineCache;
    void* pTextMeshProvider;
    void* pRenderNode;
    void* pFontManager;
    void* pDrawTextManager;
    void* pWordWrapHelper;
    void* pDocumentText;
    GFx::Text::EditorKit* pEditorKit;
};

// src: PC_PDB_2019 0x14226b010
class FontHandle : public RefCountVImpl
{
public:
    FontHandle(FontManagerBase* manager, Font* font, const char* name, unsigned int flags) throw();

    Font* GetFont() const throw() { return pFont; }

private:
    FontManagerBase* pFontManager;
    String FontName;
    unsigned int Flags;
    unsigned int FontFlags;
    void* pFontCache;
    Font* pFont;
};
}
}

namespace GFx
{
class Resource
{
public:
    void AddRef() throw();
    void Release() throw();
};

class MovieDef : public Resource
{
};

// src: PC_PDB_2019 0x14226afc0
class FontHandle : public Render::Text::FontHandle
{
public:
    FontHandle(Render::Text::FontManagerBase* manager, Render::Font* font,
               const char* name, unsigned int flags, MovieDef* source) throw()
        : Render::Text::FontHandle(manager, font, name, flags),
          pSourceMovieDef(InitSourceMovieDef(source))
    {
    }

    void* operator new(size_t bytes, MemoryHeap* heap) throw() { return heap->Alloc(bytes); }
    void operator delete(void* block, MemoryHeap* heap) throw() { heap->Free(block); }

    const Ptr<MovieDef>& GetSourceMovieDef() const throw() { return pSourceMovieDef; }

private:
    MovieDef* InitSourceMovieDef(MovieDef* source) throw()
    {
        // Install the GFx dispatch table after the Render base is constructed.
        pVTable = &DAT_142edf9d0;
        return source;
    }

    Ptr<MovieDef> pSourceMovieDef;
};

// src: PC_PDB_2019 0x1422e0300
class FontManager
{
public:
    virtual ~FontManager();
    virtual FontHandle* CreateFontHandle(const char* name, unsigned int flags, bool allowDevice,
                                         void* searchPath) throw();

    void* pWeakLibrary;
    void* pFontLibrary;
    void* pFontMap;
    void* pFontProvider;
    void* pCache;
    MovieDef* pMovieDef;
};

// src: reasoned names for the movie and display-object links
class MovieImpl
{
public:
    void* pInterface;
    void* pStateBag;
    void* pViewport;
    void* pMovieDef;
    void* pLevels;
    void* pActionQueue;
    void* pRenderContext;
    void* pMovieRoot;
    MemoryHeap* pHeap;
};

class ASMovieRootBase
{
public:
    void* pInterface;
    void* pMemoryContext;
    MovieImpl* pMovieImpl;
};

class DisplayObjectBase : public RefCountVImpl
{
    struct FontManagerDispatch
    {
        FontManager* (*Get)(const DisplayObjectBase*) throw();
    };

public:
    void* pWeakProxy;
    void* pScriptObject;
    ASMovieRootBase* pASRoot;
    void* pRenderNode;
    void* pResource;
    DisplayObjectBase* pParent;

    FontManager* GetFontManager() const throw()
    {
        enum { GetFontManagerSlot = 67 };
        const FontManagerDispatch* methods = reinterpret_cast<const FontManagerDispatch*>(pVTable);
        return methods[GetFontManagerSlot].Get(this);
    }
};

// src: reasoned partial layout of the interactive object base
class InteractiveObject : public DisplayObjectBase
{
private:
    void* pGeomData;
    void* pPerspectiveData;
    void* pNameHandle;
    void* pMaskCharacter;
    void* pScrollRect;
    void* pScale9Grid;
    void* pAvmObject;
    void* pHitArea;
    void* pDisplayList;
    void* pNextUnloaded;
    void* pPlayListNext;
    void* pPlayListPrev;
    void* pOptimizedPlayListNext;
    void* pOptimizedPlayListPrev;
    void* pPlayListParent;
    unsigned int Id;
    unsigned int CreateFrame;
    unsigned int ClipDepth;
    unsigned int FocusGroupMask;
    unsigned int Flags;
    unsigned int InteractiveFlags;
    unsigned int RolloverCount;
    unsigned int TabIndex;
};

class DisplayObjContainer : public InteractiveObject
{
};

class Sprite : public DisplayObjContainer
{
public:
    MemoryHeap* GetMovieHeap() const throw() { return pASRoot->pMovieImpl->pHeap; }
    void SetIMECandidateListFont(FontHandle* font) throw();
};

class TextFieldDef;

// src: PC_PDB_2019 0x142297de0
class TextField : public InteractiveObject
{
public:
    void SetCandidateListFont(Sprite* psprite) throw();

private:
    Ptr<TextFieldDef> pDef;
    Ptr<Render::Text::DocView> pDocument;
};

void TextField::SetCandidateListFont(Sprite* psprite) throw()
{
    using Render::Text::ParagraphFormat;
    using Render::Text::TextFormat;

    Ptr<FontHandle> candidateFont;
    const TextFormat* ptextFormat;
    const ParagraphFormat* pparaFormat;
    GFx::Text::EditorKit* editor = pDocument->pEditorKit;
    size_t cursorPos = editor ? editor->GetCursorPos() : size_t(-1);
    pDocument->pDocument->GetTextAndParagraphFormat(&ptextFormat, &pparaFormat, cursorPos);

    String fontList = ptextFormat->GetFontList();
    enum FontStyle { Italic = 1, Bold = 2 };
    unsigned int style = (ptextFormat->IsBold() ? Bold : 0) | (ptextFormat->IsItalic() ? Italic : 0);
    if (pParent)
    {
        FontManager* fontManager = pParent->GetFontManager();
        Ptr<FontHandle> font(fontManager->CreateFontHandle(fontList.ToCStr(), style, true, 0),
                             Ptr<FontHandle>::PickValue);
        if (font.GetPtr())
        {
            MemoryHeap* heap = psprite->GetMovieHeap();
            candidateFont.Pick(new (heap) FontHandle(
                0, font->GetFont(), "$IMECandidateListFont", 0,
                (font->GetSourceMovieDef().GetPtr() ? Ptr<MovieDef>(font->GetSourceMovieDef())
                                                    : Ptr<MovieDef>(fontManager->pMovieDef)).GetPtr()));
            psprite->SetIMECandidateListFont(candidateFont.GetPtr());
        }
    }
}
}
}
}   // namespace f4m_142297de0
