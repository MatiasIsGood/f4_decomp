// src/f4staging/f4blk_141dd0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141dd7e10
namespace f4m_141dd7e10 {
// src: PC_PDB_2019 0x141dd7e10 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};

class hknpWorldCinfo
{
public:
    hknpWorldCinfo(hkFinishLoadedObjectFlag);
    ~hknpWorldCinfo();

    uint8_t data[0x100];
};

class hknpWorldSnapshot : public hkReferencedObject
{
public:
    hknpWorldSnapshot(hkFinishLoadedObjectFlag);

    hknpWorldCinfo m_worldCinfo;   // 10
    uint8_t m_bodies[0x10];   // 110 hkArray<hknpBody,hkContainerHeapAllocator>
    uint8_t m_bodyNames[0x10];   // 120 hkArray<hkStringPtr,hkContainerHeapAllocator>
    uint8_t m_motions[0x10];   // 130 hkArray<hknpMotion,hkContainerHeapAllocator>
    uint8_t m_constraints[0x10];   // 140 hkArray<hknpConstraintCinfo,hkContainerHeapAllocator>
};

hknpWorldSnapshot::hknpWorldSnapshot(hkFinishLoadedObjectFlag flag)
    : m_worldCinfo(flag)
{
}
}   // namespace f4m_141dd7e10

// @f4 0x141dd7e40
namespace f4m_141dd7e40 {
extern "C" {
    extern char DAT_14382a4d0[];
}

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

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
class hkRefPtr {
public:
    T* m_pntr;

    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    __forceinline T* operator->() const { return m_pntr; }
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    ~hkStringPtr();
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline void clear() {
        m_size = 0;
    }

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
struct hkObjectArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline void clear() {
        T* p = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            p[i].~T();
        }
        m_size = 0;
    }

    __forceinline void deallocate() {
        int32_t cap = m_capacityAndFlags;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkObjectArray() {
        clear();
        deallocate();
    }
};

class hknpShape : public hkReferencedObject {};
class hkpConstraintData : public hkReferencedObject {};

struct hknpWorldCinfo {
    uint8_t m_prefix[0x30];
    hkReferencedObject* m_materialLibrary;
    hkReferencedObject* m_motionPropertiesLibrary;
    hkReferencedObject* m_qualityLibrary;
    hkReferencedObject* m_shapeTagCodec;
    uint8_t m_suffix[0xb0];

    ~hknpWorldCinfo();
};

struct hknpBody {
    uint8_t m_prefix[0x48];
    hknpShape* m_shape;
    uint8_t m_suffix[0x40];
};

struct hknpMotion {
    uint8_t m_data[0x80];
};

struct hknpConstraintCinfo {
    hkRefPtr<hkpConstraintData> m_constraintData;
    uint8_t m_rest[0x10];
};

// src: PC_PDB_2019 0x141dd7e40
class hknpWorldSnapshot : public hkReferencedObject {
public:
    virtual ~hknpWorldSnapshot();

    hknpWorldCinfo m_worldCinfo;
    hkPodArray<hknpBody> m_bodies;
    hkObjectArray<hkStringPtr> m_bodyNames;
    hkPodArray<hknpMotion> m_motions;
    hkObjectArray<hknpConstraintCinfo> m_constraints;
};

// src: PC_PDB_2019 0x141dd7e40
hknpWorldSnapshot::~hknpWorldSnapshot() {
    for (int i = 0, n = m_bodies.m_size; i < n; ++i) {
        if (m_bodies.m_data[i].m_shape) {
            m_bodies.m_data[i].m_shape->removeReference();
        }
    }
    m_bodies.clear();
    m_bodyNames.clear();
    m_motions.clear();

    if (m_worldCinfo.m_materialLibrary) {
        m_worldCinfo.m_materialLibrary->removeReference();
    }
    if (m_worldCinfo.m_motionPropertiesLibrary) {
        m_worldCinfo.m_motionPropertiesLibrary->removeReference();
    }
    if (m_worldCinfo.m_qualityLibrary) {
        m_worldCinfo.m_qualityLibrary->removeReference();
    }
    if (m_worldCinfo.m_shapeTagCodec) {
        m_worldCinfo.m_shapeTagCodec->removeReference();
    }

    for (int i = 0; i < m_constraints.m_size; ++i) {
        m_constraints.m_data[i].m_constraintData->removeReference();
    }
    m_constraints.clear();
}
}   // namespace f4m_141dd7e40
