// src/f4staging/f4blk_1415d0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1415dec70
namespace f4m_1415dec70 {
struct Obj_1415dec70
{
    int FUN_1415dec70();
};

int Obj_1415dec70::FUN_1415dec70()
{
    return 0x20;
}
}   // namespace f4m_1415dec70

// @f4 0x1415dec80
namespace f4m_1415dec80 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void FUN_1415dec80(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_1415dec80

// @f4 0x1415dec90
namespace f4m_1415dec90 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void FUN_1415dec90(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_1415dec90

// @f4 0x1415deca0
namespace f4m_1415deca0 {
extern const __m128 DAT_143828660;

struct VectorState1415deca0_1415deca0
{
    uint64_t unk00;              
    uint32_t unk08;              
    uint32_t unk0c;              
    __m128 stored;               
    __m128 flipped;              
};

void FUN_1415deca0(VectorState1415deca0_1415deca0* object)
{
    object->unk08 = 0;
    __m128 value = DAT_143828660;
    __m128 zero = _mm_setzero_ps();
    (&object->stored)[0] = value;
    __m128i inserted = _mm_insert_epi16(_mm_castps_si128(zero), 0x8000, 1);
    __m128 mask = _mm_castsi128_ps(_mm_shuffle_epi32(inserted, 0));
    object->flipped = _mm_xor_ps(mask, object->stored);
}
}   // namespace f4m_1415deca0

// @f4 0x1415decd0
namespace f4m_1415decd0 {
// src: PC_PDB_2019 0x1415decd0
// Empties the compressed static tree: the node array loses its size and the domain box goes back to empty.

extern __m128 DAT_143828660;    // the largest finite value in every lane

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkAabb
{
public:
    hkVector4f m_min;   // 0x00
    hkVector4f m_max;   // 0x10

    void setEmpty()
    {
        // Every corner at the largest finite value; the maximum corner is the minimum with all sign bits flipped.
        m_min.m_quad = DAT_143828660;

        __m128i signBits = _mm_setzero_si128();
        signBits = _mm_insert_epi16(signBits, 0x8000, 1);
        m_max.m_quad = _mm_xor_ps(m_min.m_quad, _mm_castsi128_ps(_mm_shuffle_epi32(signBits, 0)));
    }
};

namespace hkcdStaticTree
{
    template <typename T>
    class hkArray
    {
    public:
        T* m_data;                 // 0x00
        int m_size;                // 0x08
        int m_capacityAndFlags;    // 0x0c

        void clear() { m_size = 0; }
    };

    class DynamicStorage5
    {
    public:
        hkArray<unsigned int> m_nodes;   // 0x00

        void setEmpty() { m_nodes.clear(); }
    };

    template <typename Storage>
    class Tree : public Storage
    {
    public:
        hkAabb m_domain;   // 0x10

        void clear();
    };

    template <typename Storage>
    void Tree<Storage>::clear()
    {
        setEmpty();
        m_domain.setEmpty();
    }

    template class Tree<DynamicStorage5>;
}
}   // namespace f4m_1415decd0

// @f4 0x1415ded00
namespace f4m_1415ded00 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void FUN_1415ded00(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_1415ded00

// @f4 0x1415ded10
namespace f4m_1415ded10 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void FUN_1415ded10(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_1415ded10

// @f4 0x1415ded20
namespace f4m_1415ded20 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void FUN_1415ded20(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_1415ded20

// @f4 0x1415ded30
namespace f4m_1415ded30 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void FUN_1415ded30(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_1415ded30

// @f4 0x1415ded40
namespace f4m_1415ded40 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void FUN_1415ded40(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_1415ded40

// @f4 0x1415ded50
namespace f4m_1415ded50 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void FUN_1415ded50(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_1415ded50

// @f4 0x1415ded60
namespace f4m_1415ded60 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void FUN_1415ded60(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_1415ded60

// @f4 0x1415ded70
namespace f4m_1415ded70 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void FUN_1415ded70(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_1415ded70

// @f4 0x1415ded80
namespace f4m_1415ded80 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void FUN_1415ded80(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_1415ded80

// @f4 0x1415ded90
namespace f4m_1415ded90 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void FUN_1415ded90(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_1415ded90

// @f4 0x1415deda0
namespace f4m_1415deda0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void FUN_1415deda0(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_1415deda0

// @f4 0x1415dedb0
namespace f4m_1415dedb0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void FUN_1415dedb0(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_1415dedb0

// @f4 0x1415dedc0
namespace f4m_1415dedc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void FUN_1415dedc0(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_1415dedc0

// @f4 0x1415dedd0
namespace f4m_1415dedd0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void FUN_1415dedd0(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_1415dedd0

// @f4 0x1415dede0
namespace f4m_1415dede0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void FUN_1415dede0(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_1415dede0

// @f4 0x1415dedf0
namespace f4m_1415dedf0 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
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
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x1415dedf0
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdStaticTree
{
    // A 4-byte compressed tree node.
    struct Codec3Axis4
    {
        unsigned char m_xyz[3];
        unsigned char m_data;
    };
}

class hkcdStaticMeshTreeBase
{
public:
    struct Section
    {
        hkArray<hkcdStaticTree::Codec3Axis4, hkContainerHeapAllocator> m_nodes;
        hkAabb                                                         m_domain;
        uint64_t                                                       unk30;
        uint64_t                                                       unk38;
        uint64_t                                                       unk40;
        uint64_t                                                       unk48;
        uint64_t                                                       unk50;
        uint64_t                                                       unk58;
    };
};

template void hkArrayBase<hkcdStaticMeshTreeBase::Section>::clear();
}   // namespace f4m_1415dedf0

// @f4 0x1415deee0
namespace f4m_1415deee0 {
// src: PC_PDB_2019 0x1415deee0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator DAT_14382a4d0;

struct BuildEdge
{
	char m_pad[12];
};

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

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x1415deee0
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<hkArray<BuildEdge, hkContainerHeapAllocator> >;
}   // namespace f4m_1415deee0
