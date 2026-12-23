// src/f4staging/f4blk_141f50000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <new>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141f59050
namespace f4m_141f59050 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_141f59050(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141f59050

// @f4 0x141f590b0
namespace f4m_141f590b0 {
// FUN_141f590b0: empties an array of 16-byte entries that each hold a reference-counted object pointer, releasing each
// reference from the last entry to the first, and gives the buffer back to the given allocator unless the array does
// not own it.
// Written after the Havok 2014.1.0 SDK headers (hkArrayBase, hkArrayUtil, hkRefPtr, hkReferencedObject,
// hkMemoryAllocator), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until
// include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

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
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void FUN_141f590b0(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
void hkArrayBase<T>::FUN_141f590b0(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        int numBytes = getCapacity() * sizeof(T);
        alloc.bufFree(m_data, numBytes);
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

struct Entry
{
    hkRefPtr<hkReferencedObject> object;
    uint8_t unknown008[0x8];
};

template void hkArrayBase<Entry>::FUN_141f590b0(hkMemoryAllocator& alloc);
}   // namespace f4m_141f590b0

// @f4 0x141f59180
namespace f4m_141f59180 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141f59180)

struct hkMemoryAllocator_141f59180 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141f59180 {
    uint32_t f;
};

template <typename T>
struct hkArrayBase_141f59180 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141f59180& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141f59180<Elem_141f59180>;
}   // namespace f4m_141f59180

// @f4 0x141f591e0
namespace f4m_141f591e0 {
// src: PC_PDB_2019 0x141f591e0

struct hkMemoryAllocator_141f591e0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141f591e0 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_141f591e0(hkArrayBase_141f591e0* self, hkMemoryAllocator_141f591e0* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_141f591e0

// @f4 0x141f59290
namespace f4m_141f59290 {
struct IntArray_141f59770;

struct IntArray_141f59290
{
    int32_t* data;      
    int32_t size;       
    uint32_t flags;     
};
void FUN_1414d7200(void*,IntArray_141f59770*,uint32_t);

int32_t* FUN_141f59290(IntArray_141f59290* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(lock, (IntArray_141f59770*)array, 4);

    return array->data + array->size++;
}
}   // namespace f4m_141f59290

// @f4 0x141f59350
namespace f4m_141f59350 {
struct HashSlot_141f544f0;
struct HashTable_141f544f0;

struct HashSlot_141f59350
{
    uint32_t value;
};

struct HashTable_141f59350
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141f544f0*,void*,HashTable_141f544f0*,int,int);

HashSlot_141f59350* FUN_141f59350(HashTable_141f59350* table, HashSlot_141f59350* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141f544f0*)slot, key, (HashTable_141f544f0*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141f59350

// @f4 0x141f593a0
namespace f4m_141f593a0 {
// src: PC_PDB_2019 0x141f593a0


class hkMeshShape;

class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
};

struct hkResult
{
	enum Result
	{
		RESULT_OK = 0,
		RESULT_FAILURE = 1
	};

	hkResult(Result r = RESULT_OK) : m_result(r) {}
	hkResult(const hkResult& other) : m_result(other.m_result) {}

	Result m_result;
};

class hkArrayUtil
{
public:
	static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int n, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
	void _setSize(hkMemoryAllocator& alloc, int n);

	int getAllocatedSize() const { return m_capacityAndFlags & 0x3fffffff; }

private:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

template <>
void hkArrayBase<hkMeshShape const*>::_setSize(hkMemoryAllocator& alloc, int n)
{
	const int capacity = getAllocatedSize();
	if (capacity < n)
	{
		int newCapacity = n;
		if (newCapacity < capacity * 2)
			newCapacity = capacity * 2;
		hkArrayUtil::_reserve(alloc, this, newCapacity, sizeof(hkMeshShape const*));
	}
	m_size = n;
}
}   // namespace f4m_141f593a0

// @f4 0x141f59400
namespace f4m_141f59400 {
// Empty stub: returns immediately without touching any state.
void FUN_141f59400() {
}
}   // namespace f4m_141f59400

// @f4 0x141f59410
namespace f4m_141f59410 {
uint16_t& FUN_141f59410(void* location, uint16_t& value)
{
    value = 0xffff;
    return value;
}
}   // namespace f4m_141f59410

// @f4 0x141f59420
namespace f4m_141f59420 {
// Empty stub: returns immediately without touching any state.
void FUN_141f59420() {
}
}   // namespace f4m_141f59420

// @f4 0x141f59430
namespace f4m_141f59430 {
struct Obj_141f59430
{
    void* f;
    void* FUN_141f59430();
};

void* Obj_141f59430::FUN_141f59430()
{
    return f;
}
}   // namespace f4m_141f59430

// @f4 0x141f59440
namespace f4m_141f59440 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void FUN_141f59440(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_141f59440

// @f4 0x141f59450
namespace f4m_141f59450 {
// src: PC_PDB_2019 0x141f59450
class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

namespace hkSkinnedMeshShape
{
	struct BoneSection
	{
		hkReferencedObject* m_ptr;
		char m_pad[8];

		~BoneSection()
		{
			if (m_ptr != 0)
				m_ptr->removeReference();
			m_ptr = 0;
		}
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x141f59450
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<hkSkinnedMeshShape::BoneSection>;
}   // namespace f4m_141f59450

// @f4 0x141f59520
namespace f4m_141f59520 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f59520)

struct hkMemoryAllocator_141f59520 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f59520 {
    uint64_t f;
};

template <typename T>
struct hkArray_141f59520 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f59520*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f59520<Elem_141f59520>;
}   // namespace f4m_141f59520

// @f4 0x141f59580
namespace f4m_141f59580 {
// src: PC_PDB_2019 0x141f59580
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

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

struct Elem_141f59580
{
	hkReferencedObject* m_ref;
	char m_tail[8];

	~Elem_141f59580()
	{
		if (m_ref != 0)
			m_ref->removeReference();
		m_ref = 0;
	}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141f59580
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem_141f59580, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141f59580

// @f4 0x141f59650
namespace f4m_141f59650 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f59650)

struct hkMemoryAllocator_141f59650 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f59650 {
    uint32_t f;
};

template <typename T>
struct hkArray_141f59650 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f59650*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f59650<Elem_141f59650>;
}   // namespace f4m_141f59650

// @f4 0x141f596b0
namespace f4m_141f596b0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141f596b0)

struct hkMemoryAllocator_141f596b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f596b0 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_141f596b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141f596b0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f596b0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f596b0<Elem_141f596b0>;
}   // namespace f4m_141f596b0

// @f4 0x141f59770
namespace f4m_141f59770 {
struct IntArray_141f59770
{
    int32_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t DAT_14382a4d0;

void FUN_1414d7200(void* lockBase, IntArray_141f59770* array, uint32_t allocatorTag);

int32_t* FUN_141f59770(IntArray_141f59770* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 4);

    int64_t index = (int64_t)(int32_t)array->size;
    int32_t* slot = array->data + index;
    array->size = (int32_t)array->size + 1;
    return slot;
}
}   // namespace f4m_141f59770

// @f4 0x141f59800
namespace f4m_141f59800 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_141f59800();
};

int BGSActionData::FUN_141f59800() {
    return 0;
}
}   // namespace f4m_141f59800

// @f4 0x141f59810
namespace f4m_141f59810 {
struct Obj_141f59810
{
    char pad[8];
    int f;
    int FUN_141f59810();
};

int Obj_141f59810::FUN_141f59810()
{
    return f;
}
}   // namespace f4m_141f59810

// @f4 0x141f59820
namespace f4m_141f59820 {
struct Obj_141f59820
{
    char pad[8];
    int f;
    int FUN_141f59820();
};

int Obj_141f59820::FUN_141f59820()
{
    return f;
}
}   // namespace f4m_141f59820

// @f4 0x141f59830
namespace f4m_141f59830 {
struct Obj_141f59830
{
    char pad[8];
    int f;
    int FUN_141f59830();
};

int Obj_141f59830::FUN_141f59830()
{
    return f;
}
}   // namespace f4m_141f59830

// @f4 0x141f59840
namespace f4m_141f59840 {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
};


Object* FUN_141f59840(Object* apArg1)
{
    apArg1->m0 = 0xffff;
    return apArg1;
}
}   // namespace f4m_141f59840

// @f4 0x141f59850
namespace f4m_141f59850 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    unsigned short m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned short m10; // +0x10
};


bool FUN_141f59850(Object2* apArg1, Object* apArg2)
{
    return (apArg1->m10 < apArg2->m10);
}
}   // namespace f4m_141f59850

// @f4 0x141f59860
namespace f4m_141f59860 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkSkinnedMeshShape
{
public:
    __declspec(align(16)) struct Part
    {
        uint8_t m_data[0x30];
    };
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void pushBack(const Element& e);
};

// src: PC_PDB_2019 0x141f59860
template <>
void hkArray<hkSkinnedMeshShape::Part, hkContainerHeapAllocator>::pushBack(const hkSkinnedMeshShape::Part& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(hkSkinnedMeshShape::Part));
    }
    new (m_data + m_size) hkSkinnedMeshShape::Part(e);
    ++m_size;
}
}   // namespace f4m_141f59860

// @f4 0x141f598d0
namespace f4m_141f598d0 {
// Empty stub: returns immediately without touching any state.
void FUN_141f598d0() {
}
}   // namespace f4m_141f598d0

// @f4 0x141f598e0
namespace f4m_141f598e0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141f598e0 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141f598e0 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141f598e0
template <>
void hkArray<Elem_141f598e0, Alloc_141f598e0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141f598e0::get(), this, newCap, static_cast<int>(sizeof(Elem_141f598e0)));
    }
    m_size = n;
}
}   // namespace f4m_141f598e0

// @f4 0x141f59940
namespace f4m_141f59940 {
// Empty stub: returns immediately without touching any state.
void FUN_141f59940() {
}
}   // namespace f4m_141f59940

// @f4 0x141f59950
namespace f4m_141f59950 {
struct Obj_141f59950
{
    __int64 f;
    __int64 FUN_141f59950();
};

__int64 Obj_141f59950::FUN_141f59950()
{
    return f;
}
}   // namespace f4m_141f59950

// @f4 0x141f59960
namespace f4m_141f59960 {
struct Obj_141f59960
{
    unsigned short f;
    unsigned short FUN_141f59960();
};

unsigned short Obj_141f59960::FUN_141f59960()
{
    return f;
}
}   // namespace f4m_141f59960

// @f4 0x141f59970
namespace f4m_141f59970 {
extern __m128 DAT_143828480;
extern __m128 DAT_143828650;
extern "C" {
    extern void* DAT_142ea39a8[];
}

void FUN_1414b0120(void* base);

struct BaseSubobject_141f59970
{
    uint64_t unk00;               
};

struct MeshMaterial_141f59970
{
    void* vtable;                 
    uint32_t unk08;               
    uint32_t unk0c;               
    BaseSubobject_141f59970 base; 
    uint64_t unk18;               
    uint32_t unk20;               
    uint32_t unk24;               
    uint64_t unk28;               
    __m128 unk30;                 
    __m128 unk40;                 
    __m128 unk50;                 
    __m128 unk60;                 
    uint64_t unk70;               
    uint64_t unk78;               
};

MeshMaterial_141f59970* FUN_141f59970(MeshMaterial_141f59970* material)
{
    material->vtable = DAT_142ea39a8;
    material->unk08 = 0xffff0001;
    FUN_1414b0120(&material->base);
    material->unk24 = 0x80000000;
    memset(&material->unk18, 0, 8);
    material->unk20 = 0;
    memset(&material->unk70, 0, 8);
    memset(&material->unk78, 0, 8);
    material->unk30 = DAT_143828480;
    material->unk40 = DAT_143828650;
    material->unk50 = DAT_143828650;
    material->unk60 = _mm_setzero_ps();
    return material;
}
}   // namespace f4m_141f59970

// @f4 0x141f59b10
namespace f4m_141f59b10 {
// Assigning a memory mesh material: name, colors, displacement and tessellation settings, then the texture list
// is emptied and refilled with the source's textures.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

class hkMeshTexture : public hkReferencedObject
{
};

class hkMeshMaterial : public hkReferencedObject
{
};

class hkMemoryMeshMaterial : public hkMeshMaterial
{
public:
    hkMemoryMeshMaterial& operator=(const hkMemoryMeshMaterial& other);

    hkStringPtr m_materialName;
    hkArray<hkRefPtr<hkMeshTexture>, ContainerHeap> m_textures;
    hkVector4f m_diffuseColor;
    hkVector4f m_ambientColor;
    hkVector4f m_specularColor;
    hkVector4f m_emissiveColor;
    hkUlong m_userData;
    hkReal m_tesselationFactor;
    hkReal m_displacementAmount;
};

// src: PC_PDB_2019 0x141f59b10
hkMemoryMeshMaterial& hkMemoryMeshMaterial::operator=(const hkMemoryMeshMaterial& other)
{
    m_materialName = other.m_materialName;
    m_diffuseColor = other.m_diffuseColor;
    m_ambientColor = other.m_ambientColor;
    m_specularColor = other.m_specularColor;
    m_emissiveColor = other.m_emissiveColor;
    m_displacementAmount = other.m_displacementAmount;
    m_tesselationFactor = other.m_tesselationFactor;

    m_textures.setSize(0);
    m_textures.append(other.m_textures);
    return *this;
}
}   // namespace f4m_141f59b10

// @f4 0x141f59c70
namespace f4m_141f59c70 {
struct Object;

struct Object
{
    int m0; // +0x0
};

void FUN_141ac7ae0(void*, void*, void*, void*);

void* FUN_141f59c70(void* apArg1, Object* apArg2, void* apArg3, void* apArg4)
{
    FUN_141ac7ae0(apArg4, apArg3, apArg3, apArg4);
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_141f59c70

// @f4 0x141f59ca0
namespace f4m_141f59ca0 {
struct Obj
{
    unsigned __int64 m_data;
    unsigned short m_low;
    unsigned short m_state;
};

// src: PC_PDB_2019 0x141f59ca0
Obj* FUN_141f59ca0(void* self, Obj* value)
{
    if (value->m_state != 0)
    {
        long* counter = (long*)&value->m_low;
        unsigned long expected;
        unsigned long desired;
        do
        {
            expected = *(unsigned long*)counter;
            unsigned long mixed = (expected + 1) ^ expected;
            desired = (mixed & 0xffff) ^ expected;
        } while (_InterlockedCompareExchange(counter, (long)desired, (long)expected) != (long)expected);
    }
    return value;
}
}   // namespace f4m_141f59ca0

// @f4 0x141f59ce0
namespace f4m_141f59ce0 {
typedef uint64_t (*Callback1R)(uint64_t);
extern uint8_t DAT_14656db00[];
extern void FUN_1414ff3c0(uint64_t, uint64_t);

void FUN_141f59ce0(uint64_t argument1,int64_t *argument2)
{
  uint64_t value1;

  value1 = ((Callback1R)(*(uint64_t *)(*argument2 + 0x10)))((uint64_t)(argument2));
  FUN_1414ff3c0((uint64_t)(DAT_14656db00), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141f59ce0

// @f4 0x141f59e50
namespace f4m_141f59e50 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_1414b01e0(void*);

void FUN_141f59e50(Object* apArg1)
{
    FUN_1414b01e0(&apArg1->m10);
}
}   // namespace f4m_141f59e50

// @f4 0x141f59e60
namespace f4m_141f59e60 {
struct UnkObject_141f59e60 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

uint64_t FUN_141f59e60(UnkObject_141f59e60* obj)
{
    return obj->unk10 & ~(uint64_t)1;
}
}   // namespace f4m_141f59e60

// @f4 0x141f59e70
namespace f4m_141f59e70 {
// src: PC_PDB_2019 0x141f59e70
class hkMemoryMeshMaterial {
public:
    virtual int getNumTextures() const;
};

int hkMemoryMeshMaterial::getNumTextures() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x20);
}
}   // namespace f4m_141f59e70

// @f4 0x141f59e80
namespace f4m_141f59e80 {
struct TableHolder_141f59e80
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    void** items;        
};

void* FUN_141f59e80(TableHolder_141f59e80* holder, int index)
{
    return holder->items[index];
}
}   // namespace f4m_141f59e80

// @f4 0x141f59ea0
namespace f4m_141f59ea0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_141f59fe0(void);

void FUN_141f59ea0(int64_t *argument1,uint64_t argument2)
{
  uint32_t value1;

  value1 = (uint32_t)FUN_141f59fe0();
                     ((Callback3V)(*(uint64_t *)(*argument1 + 0x68)))((uint64_t)(argument1), (uint64_t)(value1), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_141f59ea0

// @f4 0x141f59ee0
namespace f4m_141f59ee0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_141f59ee0(Object* apArg1, int apArg2, void* apArg3)
{
    Object2* value3 = (Object2*)((uint8_t*)apArg1->m18 + (__int64)apArg2 * 8);
    if (apArg3 != 0)
    {
        void* value2 = (uint8_t*)apArg1->m18 + (__int64)apArg2 * 8;
        HkAddReference(apArg3);
        value3 = (Object2*)value2;
    }
    if (value3->m0 != 0)
    {
        HkRemoveReference(value3->m0);
    }
    value3->m0 = apArg3;
}
}   // namespace f4m_141f59ee0

// @f4 0x141f59f80
namespace f4m_141f59f80 {
struct Matrix_141f59f80
{
    uint8_t unk00[0x30];       
    __m128 row0;               
    __m128 row1;               
    __m128 row2;               
    __m128 row3;               
};

void FUN_141f59f80(const Matrix_141f59f80* src, __m128* out0, __m128* out1, __m128* out2, __m128* out3)
{
    *out0 = src->row0;
    *out1 = src->row1;
    *out2 = src->row2;
    *out3 = src->row3;
}
}   // namespace f4m_141f59f80

// @f4 0x141f59fb0
namespace f4m_141f59fb0 {
struct Target_141f59fb0 {
    uint8_t unk00[0x30];
    __m128 a;   
    __m128 b;   
    __m128 c;   
    __m128 d;   
};

void FUN_141f59fb0(Target_141f59fb0* target, const __m128* a, const __m128* b,
                   const __m128* c, const __m128* d)
{
    target->a = *a;
    target->b = *b;
    target->c = *c;
    target->d = *d;
}
}   // namespace f4m_141f59fb0
