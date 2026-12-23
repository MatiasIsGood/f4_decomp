// src/f4staging/f4blk_1414b0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1414b17d0
namespace f4m_1414b17d0 {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef int32_t hkInt32;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    mutable hkUint32 m_memSizeAndRefCount;
};

namespace hkString
{
    int strCmp(const char* a, const char* b);
}

class hkStringPtr
{
public:
    enum StringFlag
    {
        OWNED_FLAG = 0x1
    };

    const char* cString() const
    {
        return reinterpret_cast<const char*>(reinterpret_cast<hkUint64>(m_stringAndFlag) & ~hkUint64(OWNED_FLAG));
    }

    // Like strCmp, but a null string sorts before any other.
    static int compare(const char* a, const char* b)
    {
        if (a)
        {
            if (b)
                return hkString::strCmp(a, b);
            return 1;
        }
        return b ? -1 : 0;
    }

    const char* m_stringAndFlag;
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    hkHandle() {}
    hkHandle(TYPE v) : m_value(v) {}

    TYPE m_value;
};

struct hknpMaterialIdBaseDiscriminant;

struct hknpMaterialId : public hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>
{
    hknpMaterialId() {}
    hknpMaterialId(hkUint16 v) : hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>(v) {}
};

class hkHalf
{
public:
    hkUint16 m_value;
};

class hkUFloat8
{
public:
    hkUint8 m_value;
};

class hknpSurfaceVelocity;

class hknpMaterial
{
public:
    struct FreeListArrayOperations
    {
        static bool isEmpty(const hknpMaterial& material) { return material.m_maxContactImpulse < 0.0f; }
    };

    hkStringPtr m_name;
    hkUint32 m_isExclusive;
    hkInt32 m_flags;
    hkUint8 m_triggerType;
    hkUFloat8 m_triggerManifoldTolerance;
    hkHalf m_dynamicFriction;
    hkHalf m_staticFriction;
    hkHalf m_restitution;
    hkUint8 m_frictionCombinePolicy;
    hkUint8 m_restitutionCombinePolicy;
    hkHalf m_weldingTolerance;
    float m_maxContactImpulse;
    float m_fractionOfClippedImpulseToApply;
    hkUint8 m_massChangerCategory;
    hkHalf m_massChangerHeavyObjectFactor;
    hkHalf m_softContactForceFactor;
    hkHalf m_softContactDampFactor;
    hkUFloat8 m_softContactSeperationVelocity;
    hknpSurfaceVelocity* m_surfaceVelocity;
    hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;
    hkUint64 m_userData;
    bool m_isShared;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename ID, int GROWTH, typename OPS>
class hkFreeListArray
{
public:
    int getCapacity() const { return m_elements.getSize(); }
    bool isAllocated(ID id) const { return !OPS::isEmpty(m_elements[id.m_value]); }
    const T& operator[](ID id) const { return m_elements[id.m_value]; }

    hkArray<T, hkContainerHeapAllocator> m_elements;
    int m_firstFree;
};

class hknpMaterialLibrary : public hkReferencedObject
{
public:
    struct MaterialAddedSignal { void* m_slots; };
    struct MaterialModifiedSignal { void* m_slots; };
    struct MaterialRemovedSignal { void* m_slots; };

    hknpMaterialId findEntryByName(const char* name) const;

    MaterialAddedSignal m_materialAddedSignal;
    MaterialModifiedSignal m_materialModifiedSignal;
    MaterialRemovedSignal m_materialRemovedSignal;
    hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial::FreeListArrayOperations> m_entries;
};

// Id of the first material in use with the given name (invalid when there is none).
// src: PC_PDB_2019 0x1414b17d0
hknpMaterialId hknpMaterialLibrary::findEntryByName(const char* name) const
{
    for (int i = 0; i < m_entries.getCapacity(); i++)
    {
        const hknpMaterialId id = hknpMaterialId(hkUint16(i));
        if (m_entries.isAllocated(id) && hkStringPtr::compare(m_entries[id].m_name.cString(), name) == 0)
            return id;
    }
    return hknpMaterialId(0xffff);
}
}   // namespace f4m_1414b17d0
