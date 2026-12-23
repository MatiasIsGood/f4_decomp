// src/f4staging/f4blk_142320000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <new>
#include <intrin.h>

// @f4 0x14232e0e0
namespace f4m_14232e0e0 {
struct Allocator_142326900;

struct ListNode_14232e0e0
{
    ListNode_14232e0e0* prev;   
    ListNode_14232e0e0* next;   
};

struct ManagedObject_14232e0e0
{
    ListNode_14232e0e0* headA;  
    ListNode_14232e0e0* tailA;  
    ListNode_14232e0e0* headB;  
    ListNode_14232e0e0* tailB;  
    uint64_t countB;            
};

struct GlobalObject_14232e0e0
{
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
    virtual void unk60(ManagedObject_14232e0e0* object);
};

extern Allocator_142326900* DAT_146577eb0;

static inline void unlinkList_14232e0e0(ListNode_14232e0e0** head, ListNode_14232e0e0** tail)
{
    (*head)->next = *tail;
    (*tail)->prev = *head;
    *head = (ListNode_14232e0e0*)-1;
    *tail = (ListNode_14232e0e0*)-1;
}

void FUN_14232e0e0(ManagedObject_14232e0e0* object)
{
    unlinkList_14232e0e0(&object->headA, &object->tailA);

    if (object->countB != 0)
    {
        unlinkList_14232e0e0(&object->headB, &object->tailB);
        object->countB = 0;
    }

    (*reinterpret_cast<GlobalObject_14232e0e0**>(&DAT_146577eb0))->unk60(object);
}
}   // namespace f4m_14232e0e0

// @f4 0x14232e150
namespace f4m_14232e150 {
extern "C" void *memmove(void *dst, const void *src, size_t count);
extern void FUN_14232cc80(uint64_t, uint64_t);
extern void FUN_14232e9c0(uint64_t, uint64_t, uint64_t);

void FUN_14232e150(int64_t *argument1,int64_t argument2,int64_t argument3)
{
  if (argument1[1] == argument3) {
    FUN_14232e9c0((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(0));
    return;
  }
  FUN_14232cc80((uint64_t)(*argument1 + argument2 * 0x10), (uint64_t)(argument3));
  memmove((void *)(*argument1 + argument2 * 0x10), (const void *)((argument2 + argument3) * 0x10 + *argument1), (size_t)(((argument1[1] - argument2) - argument3) * 0x10));
  argument1[1] -= argument3;
  return;
}
}   // namespace f4m_14232e150

// @f4 0x14232e1f0
namespace f4m_14232e1f0 {
extern "C" void* FUN_142936d6e(void* dst, const void* src, size_t size);
extern uint64_t DAT_143873020;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
};

struct ArrayDefaultPolicy
{
};

namespace Render {
namespace MatrixPoolImpl {

struct DataHeader
{
    void Release();
};

void FUN_14233f900(DataHeader* self);

struct MatrixHeader
{
    DataHeader* pData;
};

class HMatrix
{
public:
    MatrixHeader* pHeader;

    ~HMatrix()
    {
        if (pHeader != reinterpret_cast<MatrixHeader*>(&DAT_143873020))
        {
            FUN_14233f900(pHeader->pData);
        }
    }
};

}
}

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    uint64_t Size;
    uint64_t Capacity;
};

void FUN_14232eb70(void* self, const void* pheapAddr, uint64_t newSize);

template <class T, class Allocator, class SizePolicy>
struct ArrayData : public ArrayDataBase<T, Allocator, SizePolicy>
{
};

template <class ArrayDataType>
class ArrayBase
{
public:
    ArrayDataType Data;

    void RemoveMultipleAt(uint64_t index, uint64_t num);
};

// src: PC_PDB_2019 0x14232e1f0
template <>
void ArrayBase<ArrayData<Render::MatrixPoolImpl::HMatrix, AllocatorLH<Render::MatrixPoolImpl::HMatrix, 2>, ArrayDefaultPolicy> >::RemoveMultipleAt(uint64_t index, uint64_t num)
{
    if (Data.Size == num)
    {
        FUN_14232eb70(&Data, &Data, 0);
        return;
    }

    Render::MatrixPoolImpl::HMatrix* p = Data.Data + index + num - 1;
    for (uint64_t i = 0; i < num; ++i, --p)
    {
        p->~HMatrix();
    }

    FUN_142936d6e(Data.Data + index, Data.Data + index + num, (Data.Size - index - num) * sizeof(Render::MatrixPoolImpl::HMatrix));
    Data.Size -= num;
}

}
}   // namespace f4m_14232e1f0

// @f4 0x14232e370
namespace f4m_14232e370 {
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
namespace Render {
class PrimitiveFill;

struct VertexFormat;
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
namespace Render {
class ComplexMesh
{
public:
    struct FillRecord
    {
        Scaleform::Ptr<Scaleform::Render::PrimitiveFill> pFill;
        const Scaleform::Render::VertexFormat* pFormats[2];
        unsigned int IndexOffset;
        unsigned int IndexCount;
        unsigned __int64 VertexByteOffset;
        unsigned int VertexCount;
        unsigned int FillMatrixIndex[2];
        unsigned int MergeFlags;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x14232e370
template <>
void ArrayDataBase<Scaleform::Render::ComplexMesh::FillRecord, AllocatorLH<Scaleform::Render::ComplexMesh::FillRecord, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::ComplexMesh::FillRecord, 2> Allocator;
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
            Data = (Scaleform::Render::ComplexMesh::FillRecord*)Allocator::Realloc(Data, sizeof(Scaleform::Render::ComplexMesh::FillRecord) * newCapacity);
        } else {
            Data = (Scaleform::Render::ComplexMesh::FillRecord*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::ComplexMesh::FillRecord) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_14232e370

// @f4 0x14232e410
namespace f4m_14232e410 {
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

namespace Scaleform { namespace Render { namespace Primitive { struct MeshEntry { char pad[16]; }; }}}
namespace Scaleform {

// src: PC_PDB_2019 0x14232e410
template void ArrayDataBase<Render::Primitive::MeshEntry, AllocatorLH<Render::Primitive::MeshEntry, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity);

}
}   // namespace f4m_14232e410

// @f4 0x14232e4b0
namespace f4m_14232e4b0 {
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

	namespace Render { template <class T> struct Matrix2x4 { char data[32]; }; }

	template <class T, int Stat>
	struct AllocatorLH : AllocatorBaseLH<Stat> {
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

	// src: PC_PDB_2019 0x14232e4b0
	template <>
	void ArrayDataBase<Render::Matrix2x4<float>, AllocatorLH<Render::Matrix2x4<float>, 2>, ArrayDefaultPolicy >::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		typedef AllocatorLH<Render::Matrix2x4<float>, 2> Alloc;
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
				Data = (Render::Matrix2x4<float>*)Alloc::Realloc(Data, sizeof(Render::Matrix2x4<float>) * capacity);
			else
				Data = (Render::Matrix2x4<float>*)Alloc::Alloc(pheapAddr, sizeof(Render::Matrix2x4<float>) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace f4m_14232e4b0

// @f4 0x14232e550
namespace f4m_14232e550 {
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
class Image;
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
// src: PC_PDB_2019 0x14232e550
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::Render::Image>, AllocatorLH<Scaleform::Ptr<Scaleform::Render::Image>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Ptr<Scaleform::Render::Image>, 2> Allocator;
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
            Data = (Scaleform::Ptr<Scaleform::Render::Image>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::Render::Image>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::Render::Image>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::Render::Image>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_14232e550

// @f4 0x14232e5f0
namespace f4m_14232e5f0 {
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
class MatrixPoolImpl
{
public:
    struct EntryHandle;

    class HMatrix
    {
        EntryHandle* pHandle;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x14232e5f0
template <>
void ArrayDataBase<Scaleform::Render::MatrixPoolImpl::HMatrix, AllocatorLH<Scaleform::Render::MatrixPoolImpl::HMatrix, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::MatrixPoolImpl::HMatrix, 2> Allocator;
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
            Data = (Scaleform::Render::MatrixPoolImpl::HMatrix*)Allocator::Realloc(Data, sizeof(Scaleform::Render::MatrixPoolImpl::HMatrix) * newCapacity);
        } else {
            Data = (Scaleform::Render::MatrixPoolImpl::HMatrix*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::MatrixPoolImpl::HMatrix) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_14232e5f0

// @f4 0x14232e690
namespace f4m_14232e690 {
extern "C" void FUN_14232e900(void* self, void* a, uint64_t count);

struct Cls_14232e690 {
    uint8_t* data;
    uint64_t size;
};

extern "C" void FUN_14232e690(Cls_14232e690* self, uint64_t newSize)
{
    uint64_t oldSize = self->size;
    FUN_14232e900(self, self, newSize);
    if (newSize > oldSize) {
        uint8_t* p = self->data + oldSize * 0x38;
        uint64_t count = newSize - oldSize;
        if (count != 0) {
            do {
                if (p != nullptr) {
                    *reinterpret_cast<uint64_t*>(p) = 0;
                }
                p += 0x38;
            } while (--count);
        }
    }
}
}   // namespace f4m_14232e690

// @f4 0x14232e710
namespace f4m_14232e710 {
extern "C" void FUN_14232e900(void* self, void* a, uint64_t count);

struct Cls_14232e690 {
    uint8_t* data;
    uint64_t size;
};

extern "C" void FUN_14232e710(Cls_14232e690* self, uint64_t newSize)
{
    uint64_t oldSize = self->size;
    FUN_14232e900(self, self, newSize);
    if (newSize > oldSize) {
        uint8_t* p = self->data + oldSize * 0x38;
        uint64_t count = newSize - oldSize;
        if (count != 0) {
            do {
                if (p != nullptr) {
                    *reinterpret_cast<uint64_t*>(p) = 0;
                }
                p += 0x38;
            } while (--count);
        }
    }
}
}   // namespace f4m_14232e710

// @f4 0x14232e780
namespace f4m_14232e780 {
struct Entry
{
    void* unknown000;
    uint64_t unknown008;
};

struct Object
{
    Entry* entries;
    uint64_t count;
};

extern unsigned char DAT_143873020[];

void FUN_14232e9c0(Object* object, Object* other, uint64_t count);

void FUN_14232e780(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    FUN_14232e9c0(object, object, count);
    if (count > oldCount)
    {
        Entry* entry = object->entries + oldCount;
        count -= oldCount;
        while (count != 0)
        {
            if (entry)
            {
                entry->unknown000 = &DAT_143873020;
                entry->unknown008 = 0;
            }
            ++entry;
            --count;
        }
    }
}
}   // namespace f4m_14232e780

// @f4 0x14232e7f0
namespace f4m_14232e7f0 {
namespace Scaleform {
namespace Render {

// src: PDB 1.10.155 (Scaleform::Render::Matrix2x4<float>)
template <class T>
class Matrix2x4 {
public:
    Matrix2x4() {
        m[0][0] = 1.0f;
        m[0][1] = 0.0f;
        m[0][2] = 0.0f;
        m[0][3] = 0.0f;
        m[1][0] = 0.0f;
        m[1][1] = 1.0f;
        m[1][2] = 0.0f;
        m[1][3] = 0.0f;
    }
    T m[2][4];
};

} // namespace Render

// src: PDB 1.10.155
template <class T, int N>
struct AllocatorLH {
};

// src: PDB 1.10.155
struct ArrayDefaultPolicy {
};

// src: PDB 1.10.155 (Scaleform::ArrayDataBase)
template <class T, class A, class P>
class ArrayDataBase {
public:
    void Reserve(const void* p, size_t n);

    void* data;
    size_t size;
    size_t capacity;
};

} // namespace Scaleform

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

// src: PDB 1.10.155
void FUN_14232e7f0(Scaleform::ArrayDataBase<
                       Scaleform::Render::Matrix2x4<float>,
                       Scaleform::AllocatorLH<Scaleform::Render::Matrix2x4<float>, 2>,
                       Scaleform::ArrayDefaultPolicy>* self,
                   size_t newSize)
{
    typedef Scaleform::Render::Matrix2x4<float> Matrix;

    size_t oldSize = self->size;
    if (newSize < oldSize) {
        if (newSize < self->capacity / 2)
            self->Reserve(self, newSize);
    } else {
        if (newSize > self->capacity)
            self->Reserve(self, newSize + newSize / 4);
    }

    self->size = newSize;

    if (newSize > oldSize) {
        Matrix* p = static_cast<Matrix*>(self->data) + oldSize;
        size_t count = newSize - oldSize;
        for (size_t i = 0; i < count; ++i) {
            if (p)
                new (p) Matrix();
            ++p;
        }
    }
}
}   // namespace f4m_14232e7f0

// @f4 0x14232e890
namespace f4m_14232e890 {
struct ScriptValue;
extern ScriptValue DAT_143873020;

struct ScriptValueArray
{
    ScriptValue** values;
    size_t count;
    size_t capacity;

    void FUN_14232e890(size_t newCount);
};

void FUN_14232eb70(ScriptValueArray* array, ScriptValueArray* storage, size_t count);

void ScriptValueArray::FUN_14232e890(size_t newCount)
{
    size_t oldCount = count;
    FUN_14232eb70(this, this, newCount);
    if (newCount > oldCount)
    {
        ScriptValue** slot = values + oldCount;
        for (size_t remaining = newCount - oldCount; remaining; --remaining, ++slot)
        {
            new (slot) ScriptValue*(&DAT_143873020);
        }
    }
}
}   // namespace f4m_14232e890

// @f4 0x14232e9c0
namespace f4m_14232e9c0 {
uint64_t FUN_14232e410(uint64_t, uint64_t, uint64_t);
uint64_t FUN_14232cc80(uint64_t, uint64_t);

void FUN_14232e9c0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(arg3 >= value1)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t callResult1 = FUN_14232cc80(((arg3 << 4) + value2), (value1 - arg3));
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        if (!(arg3 >= (value4 >> 1))) {
            FUN_14232e410(arg1, arg2, arg3);
            *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg3;
            return;
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg3;
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(arg3 <= value2)) {
        const uint64_t callResult1 = FUN_14232e410(arg1, arg2, ((arg3 >> 2) + arg3));
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg3;
        return;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg3;
    return;
}
}   // namespace f4m_14232e9c0

// @f4 0x14232ea60
namespace f4m_14232ea60 {
// The storage of a growable array: its elements, their count and the capacity.
struct ArrayData {
    void FUN_14232e4b0(const void* heapAddress, size_t newCapacity);
    void FUN_14232ea60(const void* heapAddress, size_t newSize);

    void* data;
    size_t size;
    size_t capacity;
};

// Changes the element count without building or destroying elements. Shrinking below half the capacity gives the
// spare storage back; growing past the capacity reserves a quarter more than asked for.
void ArrayData::FUN_14232ea60(const void* heapAddress, size_t newSize)
{
    if (newSize < size) {
        if (newSize < (capacity >> 1)) {
            FUN_14232e4b0(heapAddress, newSize);
        }
    } else if (newSize > capacity) {
        FUN_14232e4b0(heapAddress, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace f4m_14232ea60

// @f4 0x14232eac0
namespace f4m_14232eac0 {
// Scaleform array storage (SF_Array.h): resizing an array without constructing new elements; shrinking destroys
// the dropped elements (last first) and may release memory, growing reserves 25% extra.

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

class RefCountNTSImpl
{
public:
    void Release() const;
};

template <class C>
class Ptr
{
public:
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
    static void Destruct(T* p) { p->~T(); }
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
    static void Destruct(T* p) { p->~T(); }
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
    static void Destruct(T* p) { p->~T(); }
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

namespace Render {
class Image
{
public:
    virtual void vf00();
    virtual void AddRef();
    virtual void Release();
};
}

// src: PC_PDB_2019 0x14232eac0
template void ArrayDataBase<Ptr<Render::Image>, AllocatorLH<Ptr<Render::Image>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

}
}   // namespace f4m_14232eac0

// @f4 0x14232eb70
namespace f4m_14232eb70 {
namespace Scaleform {

template<class T, int N> struct AllocatorLH {};
struct ArrayDefaultPolicy { uint64_t Capacity; };

namespace Render {
namespace MatrixPoolImpl {

class DataHeader
{
public:
    void Release() throw();
};

struct EntryHandle
{
    DataHeader* pHeader;
};

}
}

extern Render::MatrixPoolImpl::EntryHandle DAT_143873020;      // null handle

namespace Render {
namespace MatrixPoolImpl {

class HMatrix
{
public:
    ~HMatrix() throw()
    {
        if (pHandle != &Scaleform::DAT_143873020)
            pHandle->pHeader->Release();
    }
    EntryHandle* pHandle;
};

}
}

template<class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, uint64_t newCapacity) throw();
    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize) throw();
    T* Data;
    uint64_t Size;
    P Policy;
};

// src: PC_PDB_2019 0x14232eb70
template<>
void ArrayDataBase<Render::MatrixPoolImpl::HMatrix, AllocatorLH<Render::MatrixPoolImpl::HMatrix, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, uint64_t newSize) throw()
{
    if (newSize < Size)
    {
        uint64_t count = Size - newSize;
        Render::MatrixPoolImpl::HMatrix* p = Data + newSize - 1 + count;
        for (uint64_t n = count; n != 0; --n)
        {
            p->~HMatrix();
            --p;
        }
        if (newSize < (Policy.Capacity >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

}
}   // namespace f4m_14232eb70

// @f4 0x14232ec40
namespace f4m_14232ec40 {
struct Resource
{
    virtual ~Resource();
    virtual void Retain();
    virtual void Release();
};

struct ResourceSlot
{
    Resource* resource;

    void Replace(Resource* incoming)
    {
        if (incoming)
            incoming->Retain();
        if (resource)
            resource->Release();
        resource = incoming;
    }

    void Reset()
    {
        if (resource)
            resource->Release();
        resource = 0;
    }
};

struct ResourceOwner
{
    virtual ~ResourceOwner();
    virtual void ResetState(uint32_t flags);

    uint64_t ownerState[2];
    uint32_t mode;
    ResourceSlot slots[2];

    void FUN_14232ec40(uint32_t newMode, const ResourceSlot* source, uint32_t count);
};

void ResourceOwner::FUN_14232ec40(uint32_t newMode, const ResourceSlot* source, uint32_t count)
{
    mode = newMode;
    for (uint32_t index = 0; index < 2; ++index)
    {
        if (index < count && source)
            slots[index].Replace(source[index].resource);
        else
            slots[index].Reset();
    }

    if (newMode == 0)
        return ResetState(0);
}
}   // namespace f4m_14232ec40

// @f4 0x14232ed50
namespace f4m_14232ed50 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Primitive.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14232ed50
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
    void    RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<T*>(~UPInt(0));
        pNext = reinterpret_cast<T*>(~UPInt(0));
    }
};
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
          ValueType* GetFirst()       { return (ValueType*)Root.pNext; }
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    FUN_14210ebf0();
     void    FUN_14210ec90();
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline const Ptr<C>& operator = (C *psrc)
    {
        if (psrc) psrc->FUN_14210ebf0();
        if (pObject) pObject->FUN_14210ec90();
        pObject = psrc;
        return *this;
    }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class HMatrix;
}
    using MatrixPoolImpl::HMatrix;
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
class HMatrixConstants
{
};
class HMatrix : public HMatrixConstants
{
};
}}}
namespace Scaleform { namespace Render {
class HAL;
}}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
}}
namespace Scaleform { namespace Render {
struct AttributeType
{
};
struct VertexElement
{
};
struct VertexFormat
{
};
}}
namespace Scaleform { namespace Render {
class MeshCacheItem;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
};
class Mesh : public MeshBase
{
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class RenderQueueProcessor;
class RenderQueueItem
{
public:
    class Interface
    {
    public:
        virtual void             EmitToHAL(RenderQueueItem&, RenderQueueProcessor&) ;
    };
};
class Primitive : public RefCountBase<Primitive, StatRender_RenderPipeline_Mem>,
                  public RenderQueueItem::Interface
{
    friend class PrimitiveBatch;
public:
    HAL*                    pHAL;
    Ptr<PrimitiveFill>      pFill;
    List<PrimitiveBatch>    Batches;
    const UByte             MatricesPerMesh;
    struct MeshEntry
    {
        HMatrix   M;
        Ptr<Mesh> pMesh;
    };
    ArrayLH<MeshEntry> Meshes;
    void        SetMesh(unsigned index, Mesh* pmesh);
};
struct MeshCacheItemUseNode : public ListNode<MeshCacheItemUseNode>
{
    MeshCacheItem* pMeshItem;
    void        ClearMeshItem()
    {
        if (pMeshItem)
        {
            RemoveNode();
            pMeshItem = 0;
        }
    }
};
class PrimitiveBatch : public ListNode<PrimitiveBatch>
{
    friend class Primitive;
public:
    enum BatchType
    {
        DP_Single,
        DP_Batch,
        DP_Instanced,
        DP_Virtual,
        DP_Failed,
        DP_None,
        DP_DrawableCount = DP_Instanced+1,
    };
    MeshCacheItemUseNode MeshNode;
    BatchType            Type;
    const VertexFormat*  pFormat;
    bool                 LargeMesh;
protected:
    Primitive*  pPrimitive;
    unsigned    MeshCount;
public:
    void        ClearCacheItem()                { MeshNode.ClearMeshItem(); }
    PrimitiveBatch* GetNext()                { return pNext; }
};
}}
namespace Scaleform { namespace Render {
void Primitive::SetMesh(unsigned index, Mesh* pmesh)
{
    if (Meshes[index].pMesh == pmesh)
        return;
    Meshes[index].pMesh = pmesh;
    PrimitiveBatch *pbatch = Batches.GetFirst();
    unsigned        i = 0;
    while(index >= (i + pbatch->MeshCount))
    {
        i += pbatch->MeshCount;
        pbatch = pbatch->GetNext();
    }
    pbatch->Type = PrimitiveBatch::DP_Virtual;
    pbatch->ClearCacheItem();
}
}}
}   // namespace f4m_14232ed50

// @f4 0x14232ef90
namespace f4m_14232ef90 {
// Always false (a trivial override).
bool FUN_14232ef90()
{
    return false;
}
}   // namespace f4m_14232ef90

// @f4 0x14232efa0
namespace f4m_14232efa0 {
struct Member14232efa0 {
    uint64_t value;
};
struct Owner14232efa0 {
    uint8_t pad00[0x18];
    Member14232efa0 member;   // 0x18
};
void FUN_142329870(Member14232efa0* member, void* const* item);

void FUN_14232efa0(Owner14232efa0* owner, void* item)
{
    FUN_142329870(&owner->member, &item);
}
}   // namespace f4m_14232efa0

// @f4 0x14232efc0
namespace f4m_14232efc0 {
struct Member14232efc0 {
    uint64_t value;
};
struct Owner14232efc0 {
    uint8_t pad00[0x20];
    Member14232efc0 member;   // 0x20
};
void FUN_142329780(Member14232efc0* member, void* const* item);

void FUN_14232efc0(Owner14232efc0* owner, void* item)
{
    FUN_142329780(&owner->member, &item);
}
}   // namespace f4m_14232efc0

// @f4 0x14232efe0
namespace f4m_14232efe0 {
// Scaleform-style open hash set resize: allocates a table of the next power of two
// on the UI heap, marks every slot empty, moves the used slots across, frees the old table.

struct AllocInfo
{
	AllocInfo(uint32_t a_statId) : statId(a_statId) {}
	uint32_t statId;
};

class MemoryHeap
{
public:
	virtual void V00();
	virtual void V08();
	virtual void V10();
	virtual void V18();
	virtual void V20();
	virtual void V28();
	virtual void V30();
	virtual void V38();
	virtual void V40();
	virtual void V48();
	virtual void V50();
	virtual void* Realloc(void* a_old, size_t a_size);
	virtual void Free(void* a_mem);
	virtual void V68();
	virtual void* AllocAutoHeap(const void* a_heapAddr, size_t a_size, const AllocInfo* a_info);
};

extern MemoryHeap* DAT_146577eb0;

struct HashEntry
{
	int64_t next;
	uint64_t hash;
	void* value;
};

struct HashTable
{
	uint64_t entryCount;
	uint64_t sizeMask;
	HashEntry entries[1];
};

struct HashSet
{
	HashTable* pTable;

	void FUN_14232efe0(const void* a_heapAddr, size_t a_newSize);
};

int FUN_142040390(size_t a_value);
void FUN_14232bfd0(HashSet* a_set);
void FUN_142329550(HashSet* a_set, const void* a_heapAddr, void** a_value);

void HashSet::FUN_14232efe0(const void* a_heapAddr, size_t a_newSize)
{
	if (a_newSize == 0) {
		FUN_14232bfd0(this);
		return;
	}

	size_t count;
	if (a_newSize < 8)
		count = 8;
	else
		count = (size_t)1 << (FUN_142040390(a_newSize - 1) + 1);

	HashSet newSet;
	AllocInfo info(2);
	newSet.pTable = 0;
	newSet.pTable = (HashTable*)DAT_146577eb0->AllocAutoHeap(a_heapAddr, count * sizeof(HashEntry) + 0x10, &info);
	newSet.pTable->entryCount = 0;
	newSet.pTable->sizeMask = count - 1;
	for (size_t i = 0; i < count; ++i)
		newSet.pTable->entries[i].next = -2;

	if (pTable) {
		size_t mask = pTable->sizeMask;
		for (size_t i = 0; i <= mask; ++i) {
			HashEntry* e = &pTable->entries[i];
			if (e->next != -2) {
				FUN_142329550(&newSet, a_heapAddr, &e->value);
				e->next = -2;
			}
		}
		DAT_146577eb0->Free(pTable);
	}
	pTable = newSet.pTable;
}
}   // namespace f4m_14232efe0
