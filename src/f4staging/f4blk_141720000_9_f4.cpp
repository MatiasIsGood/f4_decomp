// src/f4staging/f4blk_141720000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x141729680
namespace f4m_141729680 {
// Havok animation pose: releases the local and model pose buffers, bone flags and float slots.

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

// src: Havok (class name)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,          // src: Havok
        DONT_DEALLOCATE_FLAG = 0x80000000    // src: Havok
    };

    ~hkArray() { clearAndDeallocate(); }

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            Allocator::get().bufFree(m_data, getCapacity() * int(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
struct hkVector4 {
    __m128 m_quad;  // src: Havok
};

// src: Havok (class name)
struct hkQuaternion {
    hkVector4 m_vec;  // src: Havok
};

// src: Havok (class name)
struct hkQsTransform {
    hkVector4 m_translation;   // src: Havok
    hkQuaternion m_rotation;   // src: Havok
    hkVector4 m_scale;         // src: Havok
};

// src: Havok (class name)
class hkaSkeleton;

// src: Havok (class name)
class hkaPose {
public:
    ~hkaPose();

    const hkaSkeleton* m_skeleton;                 // src: Havok
    hkArray<hkQsTransform> m_localPose;            // src: Havok
    hkArray<hkQsTransform> m_modelPose;            // src: Havok
    hkArray<uint32_t> m_boneFlags;                 // src: Havok
    bool m_modelInSync;                            // src: Havok
    bool m_localInSync;                            // src: Havok
    hkArray<float> m_floatSlotValues;              // src: Havok
};

// src: PC_PDB_2019 0x141729680
hkaPose::~hkaPose()
{
}
}   // namespace f4m_141729680
