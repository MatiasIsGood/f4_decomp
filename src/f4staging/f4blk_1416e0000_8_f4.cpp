// src/f4staging/f4blk_1416e0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1416e83c0
namespace f4m_1416e83c0 {
// Havok: free-list array of body motion properties; grow() enlarges the storage and threads the new slots onto the free list.

// src: Havok (class name)
struct hkResult {
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;  // src: Havok
};

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;

// src: Havok (class name)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// src: Havok (class name)
class hkArrayUtil {
public:
    // src: PC_PDB_2019 0x1414d7140
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elementSize);
};

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF  // src: Havok
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void reserveExactly(int n)
    {
        if (getCapacity() < n) {
            hkArrayUtil::_reserve(Allocator::get(), this, n, int(sizeof(T)));
        }
    }

    void expandByUnchecked(int n) { m_size += n; }

    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
struct hknpMotionPropertiesId {
    // src: Havok
    enum Preset {
        STATIC = 0,
        DYNAMIC = 1,
        KEYFRAMED = 2,
        FROZEN = 3,
        DEBRIS = 4
    };

    explicit hknpMotionPropertiesId(int value) : m_value(static_cast<uint16_t>(value)) {}
    int value() const { return m_value; }

    uint16_t m_value;  // src: Havok
};

// src: Havok (class name)
class hknpMotionProperties {
public:
    // src: PC_PDB_2019 0x1414e0130
    hknpMotionProperties(hknpMotionPropertiesId::Preset preset = hknpMotionPropertiesId::DYNAMIC)
    {
        m_isExclusive = 0;
        setPreset(preset);
    }

    // src: PC_PDB_2019 0x1417bf070
    void setPreset(hknpMotionPropertiesId::Preset preset, float gravity = 9.81f, float objectScale = 1.0f);

    // src: Havok (nested type name)
    struct FreeListArrayOperations {
        static void setEmpty(hknpMotionProperties& properties, uint32_t next)
        {
            properties.unk38 = 0xFF;
            properties.m_isExclusive = next;
        }
    };

    uint32_t m_isExclusive;  // src: Havok
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
    uint8_t unk39;
    uint16_t unk3A;
    uint32_t unk3C;
};

// src: Havok (class name)
template <typename ELEMENT, typename INDEX, int GROWTH, typename OPERATIONS>
class hkFreeListArray {
public:
    void grow(int growth);

    hkArray<ELEMENT> m_elements;  // src: Havok
    int m_firstFree;              // src: Havok
};

// src: PC_PDB_2019 0x1416e83c0
template <typename ELEMENT, typename INDEX, int GROWTH, typename OPERATIONS>
void hkFreeListArray<ELEMENT, INDEX, GROWTH, OPERATIONS>::grow(int growth)
{
    const int oldCapacity = m_elements.getSize();
    int newCapacity = oldCapacity ? oldCapacity * 2 : 1;
    if (oldCapacity + growth > newCapacity) {
        newCapacity = oldCapacity + growth;
    }
    const int numAdded = newCapacity - oldCapacity;
    m_elements.reserveExactly(newCapacity);
    m_elements.expandByUnchecked(numAdded);

    // Link the new slots into the free list, the last one onto the old head.
    const int lastIndex = newCapacity - 1;
    for (int i = oldCapacity; i <= lastIndex; ++i) {
        ELEMENT* element = &m_elements[INDEX(i).value()];
        const int next = (i < lastIndex) ? i + 1 : m_firstFree;
        new (element) ELEMENT();
        OPERATIONS::setEmpty(*element, next);
    }
    m_firstFree = oldCapacity;
}

template void hkFreeListArray<hknpMotionProperties, hknpMotionPropertiesId, 8, hknpMotionProperties::FreeListArrayOperations>::grow(int);
}   // namespace f4m_1416e83c0

// @f4 0x1416e8620
namespace f4m_1416e8620 {
extern const float DAT_142dbc0e0;
extern const float DAT_142c48d60;
struct MotionPropertiesIdTag;
struct hknpMotionPropertiesId:hkHandle<unsigned short,0xffff,MotionPropertiesIdTag>{enum Preset { PRESET_DYNAMIC=1 };};
class hknpMotionProperties {public:
 struct FreeListArrayOperations;
 unsigned m_nextFree,field04;unsigned __int64 field08,field10,field18,field20,field28,field30;
 unsigned char m_emptyMarker,field39;unsigned short field3a;unsigned field3c;
 void setPreset(hknpMotionPropertiesId::Preset,float,float);
 __forceinline hknpMotionProperties():m_nextFree(0){setPreset(hknpMotionPropertiesId::PRESET_DYNAMIC,9.81f,1.0f);}
};
struct hknpMotionProperties::FreeListArrayOperations {
 __forceinline static void setEmpty(hknpMotionProperties& value,int next) {
  new(&value)hknpMotionProperties;
  value.m_nextFree=next;
  value.m_emptyMarker=0xff;
 }
};
template<class T,class ID,int BLOCK,class OPS> class hkFreeListArray {public:
 hkArray<T> m_elements;int m_firstFree;
 void release(ID index);
};
// src: PC_PDB_2019 0x1416e8620
template<> void hkFreeListArray<hknpMotionProperties,hknpMotionPropertiesId,8,hknpMotionProperties::FreeListArrayOperations>::release(hknpMotionPropertiesId index){
 hknpMotionProperties::FreeListArrayOperations::setEmpty(m_elements[index.value()],m_firstFree);
 m_firstFree=index.value();
}
}   // namespace f4m_1416e8620
