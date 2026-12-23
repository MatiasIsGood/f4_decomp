// src/f4staging/f4blk_140060000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x1400602c0
namespace f4m_1400602c0 {
// src: PC_PDB_2019 0x1400602c0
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

struct Elem_1400602c0
{
	char m_head[0x20];
	hkStringPtr m_str;
	char m_mid[0x30];
	hkReferencedObject* m_ref;

	~Elem_1400602c0()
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

// src: PC_PDB_2019 0x1400602c0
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
template hkArray<Elem_1400602c0, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_1400602c0

// @f4 0x1400606f0
namespace f4m_1400606f0 {
// src: PC_PDB_2019 0x1400606f0
// Grows a Havok array of physics materials by one default-constructed element
// and returns a reference to the new element.

class hkMemoryAllocator;

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int numElems);
};

// The container heap allocator instance the array template grows from.
extern hkMemoryAllocator DAT_14382a4d0;

struct hkStringPtr
{
    const char* m_string;
};

struct hknpCollisionFlags
{
    unsigned int m_storage;
};

struct hkHalf
{
    unsigned short m_value;
};

struct hkBool
{
    unsigned char m_value;
};

struct hknpSurfaceVelocity;

class hknpMaterial
{
public:
    hkStringPtr m_name;                            // 0
    unsigned int m_isExclusive;                    // 8
    hknpCollisionFlags m_flags;                    // 12
    unsigned char m_triggerType;                   // 16
    unsigned char m_triggerManifoldTolerance;      // 17
    hkHalf m_dynamicFriction;                      // 18
    hkHalf m_staticFriction;                       // 20
    hkHalf m_restitution;                          // 22
    unsigned char m_frictionCombinePolicy;         // 24
    unsigned char m_restitutionCombinePolicy;      // 25
    hkHalf m_weldingTolerance;                     // 26
    float m_maxContactImpulse;                     // 28
    float m_fractionOfClippedImpulseToApply;       // 32
    unsigned char m_massChangerCategory;           // 36
    hkHalf m_massChangerHeavyObjectFactor;         // 38
    hkHalf m_softContactForceFactor;               // 40
    hkHalf m_softContactDampFactor;                // 42
    unsigned char m_softContactSeperationVelocity; // 44
    hknpSurfaceVelocity* m_surfaceVelocity;        // 48
    hkHalf m_disablingCollisionsBetweenCvxCvDynamicObjectsDistance;  // 56
    unsigned __int64 m_userData;                   // 64
    hkBool m_isShared;                             // 72

    hknpMaterial();
};

template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff
    };

    T* m_data;                        // 0
    int m_size;                       // 8
    unsigned int m_capacityAndFlags;  // 12
};

struct hkContainerHeapAllocator;

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    T& expandOne();
};

template <>
hknpMaterial& hkArray<hknpMaterial, hkContainerHeapAllocator>::expandOne()
{
    if (this->m_size == (this->m_capacityAndFlags & hkArrayBase<hknpMaterial>::CAPACITY_MASK))
    {
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(hknpMaterial));
    }
    new (&this->m_data[this->m_size]) hknpMaterial();
    return this->m_data[this->m_size++];
}
}   // namespace f4m_1400606f0

// @f4 0x140060b00
namespace f4m_140060b00 {
// src: PC_PDB_2019 0x140060b00
// Appends a body descriptor to a Havok array, growing the storage first when
// the array is full, and copy-constructs the new element in place.

class hkMemoryAllocator;

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int numElems);
};

// The container heap allocator instance the array template grows from.
extern hkMemoryAllocator DAT_14382a4d0;

struct hknpShape;

struct hknpBodyId
{
    unsigned int m_value;
};

struct hknpMotionId
{
    unsigned int m_value;
};

struct hknpBodyQualityId
{
    unsigned short m_value;
};

struct hknpMaterialId
{
    unsigned short m_value;
};

struct hkCollisionFlags
{
    unsigned int m_storage;
};

struct hkStringPtr
{
    const char* m_string;
};

struct hkVector4f
{
    float m_quad[4];
};

struct hkQuaternionf
{
    float m_vec[4];
};

struct hknpBodySpuFlags
{
    unsigned char m_storage;
};

struct hkLocalFrame;

template <typename T>
struct hkRefPtr
{
    T* m_ptr;
};

struct hknpBodyCinfo
{
    const hknpShape* m_shape;             // 0
    hknpBodyId m_reservedBodyId;          // 8
    hknpMotionId m_motionId;              // 12
    hknpBodyQualityId m_qualityId;        // 16
    hknpMaterialId m_materialId;          // 18
    unsigned int m_collisionFilterInfo;   // 20
    hkCollisionFlags m_flags;             // 24
    float m_collisionLookAheadDistance;   // 28
    hkStringPtr m_name;                   // 32
    unsigned __int64 m_userData;          // 40
    hkVector4f m_position;                // 48
    hkQuaternionf m_orientation;          // 64
    hknpBodySpuFlags m_spuFlags;          // 80
    hkRefPtr<hkLocalFrame> m_localFrame;  // 88

    hknpBodyCinfo(const hknpBodyCinfo& other);
};

template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff
    };

    T* m_data;                        // 0
    int m_size;                       // 8
    unsigned int m_capacityAndFlags;  // 12
};

struct hkContainerHeapAllocator;

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& e);
};

template <>
void hkArray<hknpBodyCinfo, hkContainerHeapAllocator>::pushBack(const hknpBodyCinfo& e)
{
    if (this->m_size == (this->m_capacityAndFlags & hkArrayBase<hknpBodyCinfo>::CAPACITY_MASK))
    {
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(hknpBodyCinfo));
    }
    new (&this->m_data[this->m_size]) hknpBodyCinfo(e);
    this->m_size++;
}
}   // namespace f4m_140060b00
