// src/f4staging/f4blk_141a60000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141a69050
namespace f4m_141a69050 {
// src: PC_PDB_2019 0x141a69050 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkxAttributeHolder
{
public:
    virtual ~hkxAttributeHolder();

    uint8_t pad08[0x18];
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x8];
};

namespace hkxMesh {
class UserChannelInfo : public hkxAttributeHolder
{
public:
    UserChannelInfo(hkFinishLoadedObjectFlag);

    hkStringPtr m_name;   // 20
    hkStringPtr m_className;   // 28
};
}


hkxMesh::UserChannelInfo::UserChannelInfo(hkFinishLoadedObjectFlag f)
    : m_name(f), m_className(f)
{
}
}   // namespace f4m_141a69050

// @f4 0x141a690a0
namespace f4m_141a690a0 {
// src: PC_PDB_2019 0x141a690a0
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

class RefHolder_141a690a0
{
public:
	hkReferencedObject* m_p;

	~RefHolder_141a690a0()
	{
		if (m_p != 0)
			m_p->removeReference();
		m_p = 0;
	}
};

struct Elem_141a690a0
{
	hkStringPtr m_str;
	RefHolder_141a690a0 m_ref;
};

template <typename T, typename A>
class hkArray_141a690a0
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray_141a690a0();
};

// src: PC_PDB_2019 0x141a690a0
template <typename T, typename A>
hkArray_141a690a0<T, A>::~hkArray_141a690a0()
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
template hkArray_141a690a0<Elem_141a690a0, hkContainerHeapAllocator>::~hkArray_141a690a0();
}   // namespace f4m_141a690a0

// @f4 0x141a69250
namespace f4m_141a69250 {
// The base of Havok's reference-counted objects.
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while ((uint32_t)_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        mutable uint32_t m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any Havok object.
class hkRefVariant : public hkRefPtr<hkReferencedObject> {};

// A string owned when the low bit of the pointer is set.
class hkStringPtr {
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

// A named attribute of an exported scene object.
class hkxAttribute {
public:
    ~hkxAttribute();

    hkStringPtr m_name;
    hkRefVariant m_value;
};

// src: PC_PDB_2019 0x141a69250
hkxAttribute::~hkxAttribute()
{
}
}   // namespace f4m_141a69250

// @f4 0x141a692b0
namespace f4m_141a692b0 {
// Havok 2014.1 hkxAttribute.h
struct hkxAttribute
{
	hkStringPtr m_name;
	hkRefVariant m_value;
};

// Havok 2014.1 hkxAttributeGroup.h
struct hkxAttributeGroup
{
	~hkxAttributeGroup();

	hkStringPtr m_name;
	hkArray<struct hkxAttribute> m_attributes;
};

// src: PC_PDB_2019 0x141a692b0
hkxAttributeGroup::~hkxAttributeGroup()
{
}
}   // namespace f4m_141a692b0

// @f4 0x141a69690
namespace f4m_141a69690 {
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

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x141a69690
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

class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

struct hkxAttribute
{
    hkStringPtr  m_name;
    hkRefVariant m_value;
};

template void hkArrayBase<hkxAttribute>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_141a69690

// @f4 0x141a69800
namespace f4m_141a69800 {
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
    // src: PC_PDB_2019 0x141a69800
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

class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

struct hkxAttribute
{
    hkStringPtr  m_name;
    hkRefVariant m_value;
};

template void hkArrayBase<hkxAttribute>::clear();
}   // namespace f4m_141a69800

// @f4 0x141a69920
namespace f4m_141a69920 {
// src: PC_PDB_2019 0x141a69920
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

class RefHolder_141a69920
{
public:
	hkReferencedObject* m_p;

	~RefHolder_141a69920()
	{
		if (m_p != 0)
			m_p->removeReference();
		m_p = 0;
	}
};

struct Elem_141a69920
{
	hkStringPtr m_str;
	RefHolder_141a69920 m_ref;
};

template <typename T, typename A>
class hkArray_141a69920
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray_141a69920();
};

// src: PC_PDB_2019 0x141a69920
template <typename T, typename A>
hkArray_141a69920<T, A>::~hkArray_141a69920()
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
template hkArray_141a69920<Elem_141a69920, hkContainerHeapAllocator>::~hkArray_141a69920();
}   // namespace f4m_141a69920

// @f4 0x141a69aa0
namespace f4m_141a69aa0 {
// src: PC_PDB_2019 0x141a69aa0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkReferencedObject
{
public:
    hkReferencedObject() : unk08((uint32_t)0xffff0001) {}
    virtual ~hkReferencedObject();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

struct hkRefPtr_hkxMesh
{
    hkRefPtr_hkxMesh() : unk00(0) {}

    uint64_t unk00;   // 00
};

class hkStringPtr
{
public:
    hkStringPtr();
    ~hkStringPtr();

    uint8_t data[0x8];
};

struct hkRefPtr_hkaSkeleton
{
    hkRefPtr_hkaSkeleton() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkArray_hkaMeshBinding_Mapping_hkContainerHeapAl_5bd9
{
    hkArray_hkaMeshBinding_Mapping_hkContainerHeapAl_5bd9() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkTransformf_hkContainerHeapAllocator
{
    hkArray_hkTransformf_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

class hkaMeshBinding : public hkReferencedObject
{
public:
    hkaMeshBinding();

    hkRefPtr_hkxMesh m_mesh;   // 10 hkRefPtr<hkxMesh>
    hkStringPtr m_originalSkeletonName;   // 18
    hkStringPtr m_name;   // 20
    hkRefPtr_hkaSkeleton m_skeleton;   // 28 hkRefPtr<hkaSkeleton>
    hkArray_hkaMeshBinding_Mapping_hkContainerHeapAl_5bd9 m_mappings;   // 30 hkArray<hkaMeshBinding::Mapping,hkContainerHeapAllocator>
    hkArray_hkTransformf_hkContainerHeapAllocator m_boneFromSkinMeshTransforms;   // 40 hkArray<hkTransformf,hkContainerHeapAllocator>
};

hkaMeshBinding::hkaMeshBinding()
    : m_mesh(), m_originalSkeletonName(), m_name(), m_skeleton(), m_mappings(), m_boneFromSkinMeshTransforms()
{
}
}   // namespace f4m_141a69aa0

// @f4 0x141a69b10
namespace f4m_141a69b10 {
// src: PC_PDB_2019 0x141a69b10

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char DAT_14382a4d0[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
struct hkRefPtr {
    T* m_pntr;

    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    ~hkStringPtr();
};

struct Elem64 {
    uint8_t b[64];
};

class hkaMeshBinding : public hkReferencedObject {
public:
    virtual ~hkaMeshBinding();
    hkRefPtr<hkReferencedObject> m_unk10; // +0x10
    hkStringPtr m_unk18;                  // +0x18
    hkStringPtr m_unk20;                  // +0x20
    hkRefPtr<hkReferencedObject> m_unk28; // +0x28
    hkObjArray<hkPodArray<uint16_t> > m_unk30; // +0x30
    hkPodArray<Elem64> m_unk40;           // +0x40
};

hkaMeshBinding::~hkaMeshBinding() {
}
}   // namespace f4m_141a69b10

// @f4 0x141a69cc0
namespace f4m_141a69cc0 {
// Passed to constructors that fix up objects loaded from packfiles.
class hkFinishLoadedObjectFlag {
public:
    int m_finishing;
};

// The base of Havok's reference-counted objects.
class hkReferencedObject {
public:
    hkReferencedObject(hkFinishLoadedObjectFlag) {}
    virtual ~hkReferencedObject();

    uint16_t m_memSizeAndFlags;
    uint16_t m_referenceCount;
};

template <class T>
class hkRefPtr {
public:
    T* m_pntr;
};

// A string owned when the low bit of the pointer is set.
class hkStringPtr {
public:
    hkStringPtr(hkFinishLoadedObjectFlag f);

    const char* m_stringAndFlag;
};

template <class T>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkxMesh;
class hkaSkeleton;

// Binds a skinned mesh to a skeleton.
class hkaMeshBinding : public hkReferencedObject {
public:
    struct Mapping {
        hkArray<short> m_mapping;
    };

    hkaMeshBinding(hkFinishLoadedObjectFlag f);
    virtual ~hkaMeshBinding();

    hkRefPtr<hkxMesh> m_mesh;
    hkStringPtr m_originalSkeletonName;
    hkStringPtr m_name;
    hkRefPtr<hkaSkeleton> m_skeleton;
    hkArray<Mapping> m_mappings;
    hkArray<char[64]> m_boneFromSkinMeshTransforms;
};

// src: PC_PDB_2019 0x141a69cc0
hkaMeshBinding::hkaMeshBinding(hkFinishLoadedObjectFlag f)
    : hkReferencedObject(f), m_originalSkeletonName(f), m_name(f)
{
}
}   // namespace f4m_141a69cc0
