// src/f4staging/f4blk_141f50000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x141f56040
namespace f4m_141f56040 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    unsigned char m9; // +0x9
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    unsigned char m9; // +0x9
};

void FUN_1414b0180(void*, void*);

void* FUN_141f56040(Object2* apArg1, Object* apArg2)
{
    FUN_1414b0180(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    apArg1->m9 = apArg2->m9;
    return apArg1;
}
}   // namespace f4m_141f56040

// @f4 0x141f56080
namespace f4m_141f56080 {
void FUN_1414b0100(void*);

void* FUN_141f56080(void* apArg1)
{
    FUN_1414b0100(apArg1);
    return apArg1;
}
}   // namespace f4m_141f56080

// @f4 0x141f560a0
namespace f4m_141f560a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    unsigned char mc; // +0xc
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    unsigned char mc; // +0xc
};

void FUN_1414b0180(void*, void*);

void* FUN_141f560a0(Object2* apArg1, Object* apArg2)
{
    FUN_1414b0180(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    apArg1->mc = apArg2->mc;
    return apArg1;
}
}   // namespace f4m_141f560a0

// @f4 0x141f560d0
namespace f4m_141f560d0 {
void FUN_1414b0100(void*);

void* FUN_141f560d0(void* apArg1)
{
    FUN_1414b0100(apArg1);
    return apArg1;
}
}   // namespace f4m_141f560d0

// @f4 0x141f560f0
namespace f4m_141f560f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    unsigned char mc; // +0xc
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    unsigned char mc; // +0xc
};

void FUN_1414b0180(void*, void*);

void* FUN_141f560f0(Object2* apArg1, Object* apArg2)
{
    FUN_1414b0180(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    apArg1->mc = apArg2->mc;
    return apArg1;
}
}   // namespace f4m_141f560f0

// @f4 0x141f56120
namespace f4m_141f56120 {
void FUN_1414b0100(void*);

void* FUN_141f56120(void* apArg1)
{
    FUN_1414b0100(apArg1);
    return apArg1;
}
}   // namespace f4m_141f56120

// @f4 0x141f56140
namespace f4m_141f56140 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    unsigned char m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    unsigned char m18; // +0x18
};

void FUN_1414b0180(void*, void*);

void* FUN_141f56140(Object2* apArg1, Object* apArg2)
{
    FUN_1414b0180(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    apArg1->mc = apArg2->mc;
    apArg1->m10 = apArg2->m10;
    apArg1->m14 = apArg2->m14;
    apArg1->m18 = apArg2->m18;
    return apArg1;
}
}   // namespace f4m_141f56140

// @f4 0x141f56190
namespace f4m_141f56190 {
void FUN_1414b0100(void*);

void* FUN_141f56190(void* apArg1)
{
    FUN_1414b0100(apArg1);
    return apArg1;
}
}   // namespace f4m_141f56190

// @f4 0x141f56330
namespace f4m_141f56330 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };
class hkStringPtr { public: ~hkStringPtr(); const char* m_stringAndFlag; };
template <typename T, typename Allocator>
class hkArray {
public:
    ~hkArray();
    void clear() {
        T* p = m_data;
        for (int i = m_size - 1; i >= 0; --i)
            p[i].~T();
        m_size = 0;
    }
    void releaseMemory() {
        if ((m_capacityAndFlags & 0x80000000) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkVariableTweakingHelper {
public:
    struct Vector4VariableInfo {
        hkStringPtr m_name;
        uint64_t m_unk08;
        uint64_t m_unk10;
        uint64_t m_unk18;
    };
};
typedef hkVariableTweakingHelper::Vector4VariableInfo V4Info;

// src: PC_PDB_2019 0x141f56330
template <>
hkArray<V4Info, hkContainerHeapAllocator>::~hkArray() {
    clear();
    releaseMemory();
}
}   // namespace f4m_141f56330

// @f4 0x141f56430
namespace f4m_141f56430 {
// src: PC_PDB_2019 0x141f56430
class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkVariableTweakingHelper
{
	struct BoolVariableInfo
	{
		hkStringPtr m_name;
		unsigned __int64 m_rest;
	};

	void FUN_141d87e90(void* apElement);

}

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkVariableTweakingHelper::BoolVariableInfo>;
}   // namespace f4m_141f56430

// @f4 0x141f564c0
namespace f4m_141f564c0 {
// src: PC_PDB_2019 0x141f564c0
class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkVariableTweakingHelper
{
	struct IntVariableInfo
	{
		hkStringPtr m_name;
		unsigned __int64 m_rest;
	};

	void FUN_141d87e90(void* apElement);

}

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkVariableTweakingHelper::IntVariableInfo>;
}   // namespace f4m_141f564c0

// @f4 0x141f56550
namespace f4m_141f56550 {
// src: PC_PDB_2019 0x141f56550
class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkVariableTweakingHelper
{
	struct RealVariableInfo
	{
		hkStringPtr m_name;
		unsigned __int64 m_rest;
	};

	void FUN_141d87e90(void* apElement);

}

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkVariableTweakingHelper::RealVariableInfo>;
}   // namespace f4m_141f56550

// @f4 0x141f565e0
namespace f4m_141f565e0 {
// src: PC_PDB_2019 0x141f565e0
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct Elem_141f565e0
{
	hkStringPtr m_str;
	char m_pad[0x18];

	~Elem_141f565e0() {}
};

template <typename T>
class hkArrayBase_141f565e0
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <typename T>
void hkArrayBase_141f565e0<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template class hkArrayBase_141f565e0<Elem_141f565e0>;
}   // namespace f4m_141f565e0

// @f4 0x141f56670
namespace f4m_141f56670 {
struct IntArray_141f59770;
struct Object_141f566e0;

struct Entry16_141f56670
{
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint32_t unk0c;
};

struct Entry16Array_141f56670
{
    Entry16_141f56670* data;
    int32_t size;
    uint32_t capacityBits;
};
void FUN_1414d7200(void*,IntArray_141f59770*,uint32_t);
void FUN_1414b0180(Object_141f566e0*,const Object_141f566e0*);

void FUN_141f56670(Entry16Array_141f56670* array, void* lock, const Entry16_141f56670* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(lock, (IntArray_141f59770*)array, 0x10);

    Entry16_141f56670* slot = array->data + array->size;
    if (slot != 0)
    {
        FUN_1414b0180((Object_141f566e0*)slot, (const Object_141f566e0*)entry);
        slot->unk08 = entry->unk08;
        slot->unk09 = entry->unk09;
    }

    array->size++;
}
}   // namespace f4m_141f56670

// @f4 0x141f566e0
namespace f4m_141f566e0 {
struct IntArray_141f59770;

struct Object_141f566e0
{
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t unk0d;
    uint16_t unk0e;
};

struct EntryArray_141f566e0
{
    Object_141f566e0* data;
    int32_t size;
    uint32_t capacityBits;
};
void FUN_1414d7200(void*,IntArray_141f59770*,uint32_t);
void FUN_1414b0180(Object_141f566e0* dest, const Object_141f566e0* src);

void FUN_141f566e0(EntryArray_141f566e0* array, void* lock, const Object_141f566e0* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(lock, (IntArray_141f59770*)array, 0x10);

    Object_141f566e0* slot = &array->data[array->size];
    if (slot != 0)
    {
        FUN_1414b0180(slot, entry);
        slot->unk08 = entry->unk08;
        slot->unk0c = entry->unk0c;
    }

    ++array->size;
}
}   // namespace f4m_141f566e0

// @f4 0x141f56750
namespace f4m_141f56750 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

struct Object2
{
    void* m0;
    int m8;
    unsigned char mc;
};

struct Object3
{
    void* m0;
    int m8;
    unsigned char mc;
};

void FUN_1414d7200(void*, Object*, int);
void FUN_1414b0180(void*, void*);

void FUN_141f56750(Object* apArg1, void* apArg2, Object2* apArg3)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        FUN_1414d7200(apArg2, apArg1, 0x10);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 16) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 16);
        FUN_1414b0180(sub, apArg3);
        sub->m8 = apArg3->m8;
        sub->mc = apArg3->mc;
    }
    ++apArg1->m8;
}
}   // namespace f4m_141f56750

// @f4 0x141f567c0
namespace f4m_141f567c0 {
struct IntArray_141f59770;
struct Object_141f566e0;

struct Object_141f567c0
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint8_t unk18;
};

struct EntryArray_141f567c0
{
    Object_141f567c0* data;
    int32_t size;
    uint32_t capacityBits;
};
void FUN_1414d7200(void*,IntArray_141f59770*,uint32_t);
void FUN_1414b0180(Object_141f566e0*,const Object_141f566e0*);

void FUN_141f567c0(EntryArray_141f567c0* array, void* lock, const Object_141f567c0* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(lock, (IntArray_141f59770*)array, 0x20);

    Object_141f567c0* slot = array->data + array->size;
    if (slot != 0)
    {
        FUN_1414b0180((Object_141f566e0*)slot, (const Object_141f566e0*)entry);
        slot->unk08 = entry->unk08;
        slot->unk0c = entry->unk0c;
        slot->unk10 = entry->unk10;
        slot->unk14 = entry->unk14;
        slot->unk18 = entry->unk18;
    }

    array->size++;
}
}   // namespace f4m_141f567c0

// @f4 0x141f56840
namespace f4m_141f56840 {
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x141f56840
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkVariableTweakingHelper { struct BoolVariableInfo
{
    hkStringPtr m_name;
    uint64_t unk08;
};
} 

template void hkArrayBase<hkVariableTweakingHelper::BoolVariableInfo>::clear();
}   // namespace f4m_141f56840

// @f4 0x141f56890
namespace f4m_141f56890 {
struct hkStringPtr
{
    const char* m_stringAndFlag;

    ~hkStringPtr();
};

namespace hkVariableTweakingHelper
{
struct IntVariableInfo
{
    hkStringPtr m_name;
    int m_value;
    int m_tweakOn;
};
}

template <typename T>
struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

void hkArrayBase<hkVariableTweakingHelper::IntVariableInfo>::clear()  // src: PC_PDB_2019 0x141f56890
{
    hkVariableTweakingHelper::IntVariableInfo* data = m_data;
    for (int index = m_size - 1; index >= 0; --index)
        data[index].m_name.~hkStringPtr();
    m_size = 0;
}
}   // namespace f4m_141f56890

// @f4 0x141f568e0
namespace f4m_141f568e0 {
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x141f568e0
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkVariableTweakingHelper { struct RealVariableInfo
{
    hkStringPtr m_name;
    uint64_t unk08;
};
} 

template void hkArrayBase<hkVariableTweakingHelper::RealVariableInfo>::clear();
}   // namespace f4m_141f568e0

// @f4 0x141f56930
namespace f4m_141f56930 {
// src: PC_PDB_2019 0x0x141f56930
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

struct hkStringMapOperations
{
};

template <typename OPS, typename ALLOC>
class hkCachedHashMap
{
public:
	~hkCachedHashMap();

	char m_pad[24];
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

// src: PC_PDB_2019 0x0x141f56930
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

struct Elem_141f56930
{
	hkStringPtr m_str;
	char m_pad[0x18];

	~Elem_141f56930() {}
};

template <typename T>
class hkArrayBase_141f56930
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

template <typename T>
void hkArrayBase_141f56930<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}
template class hkArrayBase_141f56930<Elem_141f56930>;
}   // namespace f4m_141f56930

// @f4 0x141f56980
namespace f4m_141f56980 {
class hkStringPtr
{
public:
	~hkStringPtr();
	const char* m_stringAndFlag;
};

class hkVariableTweakingHelper
{
public:
	struct BoolVariableInfo
	{
		hkStringPtr m_name;  // 00
		bool m_value;        // 08
	};
};

class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void bufFree(void* p, int numBytes);  // 20
};

extern hkMemoryAllocator DAT_14382a4d0;  // container heap allocator

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

template <class T, class Allocator> class hkArray
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
	void clear()
	{
		T* data = m_data;
		for (int i = m_size - 1; i >= 0; --i)
			data[i].~T();
		m_size = 0;
	}
	void releaseMemory()
	{
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
			Allocator::get().bufFree(m_data, getCapacity() * sizeof(T));
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}
	void clearAndDeallocate();

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141f56980
template <>
void hkArray<hkVariableTweakingHelper::BoolVariableInfo, hkContainerHeapAllocator>::clearAndDeallocate()
{
	clear();
	releaseMemory();
}
}   // namespace f4m_141f56980

// @f4 0x141f56b00
namespace f4m_141f56b00 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get();
};
extern hkMemoryAllocator DAT_14382a4d0;
inline hkMemoryAllocator& hkContainerHeapAllocator::get() { return DAT_14382a4d0; }

class hkStringPtr
{
public:
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

struct hkVariableTweakingHelper
{
    struct Vector4VariableInfo
    {
        hkStringPtr m_name;
        float m_value[4];
        char pad[8];
    };
};

template <class T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class A>
class hkArray : public hkArrayBase<T>
{
public:
    void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141f56b00
template <>
void hkArray<hkVariableTweakingHelper::Vector4VariableInfo, hkContainerHeapAllocator>::clearAndDeallocate()
{
    hkVariableTweakingHelper::Vector4VariableInfo* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~Vector4VariableInfo();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkVariableTweakingHelper::Vector4VariableInfo));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141f56b00

// @f4 0x141f56c00
namespace f4m_141f56c00 {
struct IntArray_141f59770;
struct Object_141f566e0;

struct Object_141f56c00
{
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint32_t unk0c;
};

struct EntryArray_141f56c00
{
    Object_141f56c00* data;
    int32_t size;
    uint32_t capacityBits;
};

extern uint32_t DAT_14382a4d0;
void FUN_1414d7200(void*,IntArray_141f59770*,uint32_t);
void FUN_1414b0180(Object_141f566e0*,const Object_141f566e0*);

void FUN_141f56c00(EntryArray_141f56c00* array, const Object_141f56c00* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (IntArray_141f59770*)array, 0x10);

    Object_141f56c00* slot = &array->data[array->size];
    if (slot != 0)
    {
        FUN_1414b0180((Object_141f566e0*)slot, (const Object_141f566e0*)entry);
        slot->unk08 = entry->unk08;
        slot->unk09 = entry->unk09;
    }

    array->size++;
}
}   // namespace f4m_141f56c00

// @f4 0x141f56c70
namespace f4m_141f56c70 {
struct IntArray_141f59770;
struct Object_141f566e0;

struct Object_141f56c70
{
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0c;
};

struct EntryArray_141f56c70
{
    Object_141f56c70* data;
    int32_t size;
    uint32_t capacityBits;
};

extern uint32_t DAT_14382a4d0;
void FUN_1414d7200(void*, IntArray_141f59770*, uint32_t);
void FUN_1414b0180(Object_141f566e0*, const Object_141f566e0*);

void FUN_141f56c70(EntryArray_141f56c70* array, const Object_141f56c70* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(reinterpret_cast<uint8_t*>(&DAT_14382a4d0), reinterpret_cast<IntArray_141f59770*>(array), 0x10);

    Object_141f56c70* slot = array->data + array->size;
    if (slot != 0)
    {
        FUN_1414b0180(reinterpret_cast<Object_141f566e0*>(slot), reinterpret_cast<const Object_141f566e0*>(entry));
        slot->unk08 = entry->unk08;
        slot->unk0c = entry->unk0c;
    }

    array->size++;
}
}   // namespace f4m_141f56c70

// @f4 0x141f56ce0
namespace f4m_141f56ce0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

struct Object2
{
    void* m0;
    int m8;
    unsigned char m10;
};

struct Object3
{
    void* m0;
    int m8;
    unsigned char m10;
};

extern unsigned char DAT_14382a4d0[];
void FUN_1414d7200(void*, Object*, int);
void FUN_1414b0180(void*, void*);

void FUN_141f56ce0(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        FUN_1414d7200(DAT_14382a4d0, apArg1, 0x10);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 16) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 16);
        FUN_1414b0180(sub, apArg2);
        sub->m8 = apArg2->m8;
        sub->m10 = apArg2->m10;
    }
    ++apArg1->m8;
}
}   // namespace f4m_141f56ce0

// @f4 0x141f56d50
namespace f4m_141f56d50 {
struct IntArray_141f59770;
struct Object_141f566e0;

struct Object_141f56d50
{
    uint64_t unk00;     
    uint32_t unk08;     
    uint32_t unk0c;     
    uint32_t unk10;     
    uint32_t unk14;     
    uint8_t unk18;      
};

struct EntryArray_141f56d50
{
    Object_141f56d50* data;  
    int32_t size;           
    uint32_t capacityBits;  
};

extern uint32_t DAT_14382a4d0;
void FUN_1414d7200(void*,IntArray_141f59770*,uint32_t);
void FUN_1414b0180(Object_141f566e0*,const Object_141f566e0*);

void FUN_141f56d50(EntryArray_141f56d50* array, const Object_141f56d50* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (IntArray_141f59770*)array, 0x20);

    Object_141f56d50* slot = array->data + array->size;
    if (slot != 0)
    {
        FUN_1414b0180((Object_141f566e0*)slot, (const Object_141f566e0*)entry);
        slot->unk08 = entry->unk08;
        slot->unk0c = entry->unk0c;
        slot->unk10 = entry->unk10;
        slot->unk14 = entry->unk14;
        slot->unk18 = entry->unk18;
    }

    ++array->size;
}
}   // namespace f4m_141f56d50

// @f4 0x141f56de0
namespace f4m_141f56de0 {
// src: PC_PDB_2019 0x141f56de0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hkRefPtr_hkMeshShape
{
    hkRefPtr_hkMeshShape() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkHandle_unsigned_short_65535_hkSkinnedMeshShape_d4e0
{
    hkHandle_unsigned_short_65535_hkSkinnedMeshShape_d4e0() : unk00((uint16_t)0xffff) {}

    uint16_t unk00;   // 00
};

namespace hkSkinnedMeshShape {
class BoneSection
{
public:
    BoneSection();

    hkRefPtr_hkMeshShape m_meshBuffer;   // 00 hkRefPtr<hkMeshShape>
    hkHandle_unsigned_short_65535_hkSkinnedMeshShape_d4e0 m_startBoneSetId;   // 08 hkHandle<unsigned short,65535,hkSkinnedMeshShape::BoneSetIdDiscriminant>
    short m_numBoneSets;   // 0A
};
}


hkSkinnedMeshShape::BoneSection::BoneSection()
    : m_meshBuffer(), m_startBoneSetId(), m_numBoneSets(0)
{
}
}   // namespace f4m_141f56de0

// @f4 0x141f56e00
namespace f4m_141f56e00 {
// src: PC_PDB_2019 0x141f56e00
class hkFinishLoadedObjectFlag { public: int m_finishing; };
namespace hkSkinnedMeshShape {
class BoneSection {
public:
    BoneSection(class hkFinishLoadedObjectFlag);
};
}

hkSkinnedMeshShape::BoneSection::BoneSection(class hkFinishLoadedObjectFlag)
{
}
}   // namespace f4m_141f56e00

// @f4 0x141f56e10
namespace f4m_141f56e10 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142ea3658[];

Object* FUN_141f56e10(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142ea3658;
    return apArg1;
}
}   // namespace f4m_141f56e10

// @f4 0x141f56e30
namespace f4m_141f56e30 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ea3658[];

Object* FUN_141f56e30(Object* apArg1)
{
    apArg1->m0 = DAT_142ea3658;
    return apArg1;
}
}   // namespace f4m_141f56e30

// @f4 0x141f56e50
namespace f4m_141f56e50 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141f56e50(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141f56e50
