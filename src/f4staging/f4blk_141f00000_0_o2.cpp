// src/f4staging/f4blk_141f00000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <emmintrin.h>
#include <cstdint>

// @f4 0x141f001f0
namespace f4m_141f001f0 {
// src: PC_PDB_2019 0x141f001f0
struct Storage {
    unsigned int* volatile data;
    int size;
};

typedef unsigned int (__cdecl *BitOp)(unsigned int, unsigned int);

void FUN_141f001f0(Storage* ret, const Storage* a, BitOp op)
{
    __int64 n = a->size;
    unsigned int* base = ret->data;
    unsigned int* src = a->data;
    if (n == 0)
        return;
    unsigned int* end = base + n;
    unsigned char* delta = (unsigned char*)((unsigned char*)src - (unsigned char*)base);
    do {
        unsigned int av = *(unsigned int*)(delta + (unsigned long long)end - 4);
        unsigned int rv = end[-1];
        --end;
        *end = op(rv, av);
    } while (--n);
}
}   // namespace f4m_141f001f0

// @f4 0x141f003b0
namespace f4m_141f003b0 {
namespace hkTrait {
template <int N>
struct TraitBool {};
}

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

class hkcdPlanarGeometry : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* object;

    hkRefPtr(const hkRefPtr& other)
    {
        hkRefPtr& src = const_cast<hkRefPtr&>(other);
        if (src.object)
            src.object->addReference();
        object = src.object;
    }
};

struct hkcdPlanarCsgOperand {
    struct GeomSource {
        hkRefPtr<hkcdPlanarGeometry> m_geometry;
        int m_materialOffset;
        int m_numMaterialIds;
        unsigned int m_flipPolygons;
    };
};

class hkArrayUtil {
public:
    static void constructWithArray(hkcdPlanarCsgOperand::GeomSource* t, int n, const hkcdPlanarCsgOperand::GeomSource* tcopy, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x141f003b0
void hkArrayUtil::constructWithArray(hkcdPlanarCsgOperand::GeomSource* t, int n, const hkcdPlanarCsgOperand::GeomSource* tcopy, hkTrait::TraitBool<0>)
{
    for (int i = 0; i < n; i++)
        new (&t[i]) hkcdPlanarCsgOperand::GeomSource(tcopy[i]);
}
}   // namespace f4m_141f003b0

// @f4 0x141f00580
namespace f4m_141f00580 {
void FUN_141efb670(void* entry);

struct Entry_141f00580 {
    char unk00[0x18];
};

struct Table_141f00580 {
    Entry_141f00580 entries[1];
};

void FUN_141f00580(Table_141f00580* table, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        FUN_141efb670(&table->entries[index]);
    }
}
}   // namespace f4m_141f00580

// @f4 0x141f005d0
namespace f4m_141f005d0 {
// src: PC_PDB_2019 0x141f005d0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = DAT_14382a4d0;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct CellLike_141f005d0
{
	hkArray<int, hkContainerHeapAllocator> m_items;
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x141f005d0
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

template void hkArrayUtil::destruct<CellLike_141f005d0>(CellLike_141f005d0* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_141f005d0

// @f4 0x141f00650
namespace f4m_141f00650 {
// FUN_141f00650: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void FUN_141f00650(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::FUN_141f00650<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace f4m_141f00650

// @f4 0x141f00710
namespace f4m_141f00710 {
// src: PC_PDB_2019 0x141f00710

class hkBool {
    char m_bool;
public:
    __forceinline hkBool() {}
    __forceinline hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    __forceinline operator bool() const { return m_bool != 0; }
};

template <typename TYPE, uint32_t INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    TYPE m_value;
    __forceinline hkHandle() {}
    __forceinline hkHandle& operator=(hkHandle other) {
        m_value = other.m_value;
        return *this;
    }
};

struct __declspec(align(16)) hkVector4f {
    __m128 m_quad;
};

struct hkcdPlanarGeometryPolygonCollection { struct PolygonIdDiscriminant {}; };
namespace hkcdOperandImpl { struct SrcPoly { hkHandle<uint32_t, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> m_polyId; uint32_t m_uid; }; }
typedef bool (*CmpFn)(const hkcdOperandImpl::SrcPoly&, const hkcdOperandImpl::SrcPoly&);

namespace hkAlgorithm {

template <typename T>
class less {
public:
    __forceinline int operator()(const T& a, const T& b) const {
        return (a < b);
    }
};

template <typename T, typename L>
void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

template <>
void quickSortRecursive<hkcdOperandImpl::SrcPoly, CmpFn>(hkcdOperandImpl::SrcPoly* pArr, int d, int h, CmpFn cmpLess) {
    int i, j;
    __declspec(align(16)) hkcdOperandImpl::SrcPoly str;

begin:
    i = h;
    j = d;

    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) {
            j++;
        }
        while (cmpLess(str, pArr[i])) {
            i--;
        }
        if (i >= j) {
            if (i != j) {
                hkcdOperandImpl::SrcPoly zal;
                zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}

} // namespace hkAlgorithm
}   // namespace f4m_141f00710

// @f4 0x141f00e00
namespace f4m_141f00e00 {
struct ArrayMgr_141f00e00 {
    const void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint8_t unk20[0xd70];
    uint64_t unkd90;
    uint32_t unkd98;
    uint8_t unkd9c[8];
};

void FUN_141f036d0(ArrayMgr_141f00e00* object);

extern const char DAT_142ea1728;

ArrayMgr_141f00e00* FUN_141f00e00(ArrayMgr_141f00e00* object)
{
    object->unk08 = 0xffff0001u;
    object->unk10 = 0;
    object->unk18 = 0;
    object->unk1c = 0x80000000u;
    const void** vtableSlot = &object->vtable;
    *vtableSlot = &DAT_142ea1728;
    object->unkd90 = 0;
    object->unkd98 = 0;
    *(uint64_t*)&object->unkd9c[0] = 0xffffffff80000000ull;
    FUN_141f036d0(object);
    return object;
}
}   // namespace f4m_141f00e00

// @f4 0x141f00ed0
namespace f4m_141f00ed0 {
extern uint8_t DAT_142ea1750[];
extern void FUN_141f036d0(void);

uint64_t * FUN_141f00ed0(uint64_t *argument1)
{
  *(uint32_t *)(argument1 + 1) = 0xffff0001;
  *(uint32_t *)((int64_t)argument1 + 0x1c) = 0x80000000;
  argument1[2] = 0;
  *(uint32_t *)(argument1 + 3) = 0;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ea1750);
  FUN_141f036d0();
  return argument1;
}
}   // namespace f4m_141f00ed0

// @f4 0x141f00f10
namespace f4m_141f00f10 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f00f10)

struct hkMemoryAllocator_141f00f10 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f00f10 {
    uint64_t f;
};

template <typename T>
struct hkArray_141f00f10 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f00f10*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f00f10<Elem_141f00f10>;
}   // namespace f4m_141f00f10

// @f4 0x141f00f70
namespace f4m_141f00f70 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void FUN_141f00f70(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &DAT_14382a4d0;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141f00f70

// @f4 0x141f00fd0
namespace f4m_141f00fd0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f00fd0)

struct hkMemoryAllocator_141f00fd0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f00fd0 {
    uint32_t f;
};

template <typename T>
struct hkArray_141f00fd0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f00fd0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f00fd0<Elem_141f00fd0>;
}   // namespace f4m_141f00fd0
