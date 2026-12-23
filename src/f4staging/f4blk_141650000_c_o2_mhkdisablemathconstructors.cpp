// src/f4staging/f4blk_141650000_c_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <string.h>

// @f4 0x14165c6d0
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14165c6d0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS

class hkRefCountedProperties;
struct hknpCollisionDispatchType { enum Enum : int; };

class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum : int;

protected:
    __declspec(align(16)) hkFlags<FlagsEnum, unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, unsigned char> m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};

template<class T>
struct hknpSparseCompactMap
{
    hkUint32 uiUnknown00;  // meaning unknown
    hkUint32 uiUnknown04;  // meaning unknown
    hkArray<hkUint16> uiUnknown08;  // meaning unknown
    hkArray<T> uiUnknown18;  // meaning unknown
};

class hknpCompositeShape : public hknpShape
{
protected:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;
    unsigned int m_shapeTagCodecInfo;
};

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

struct hknpShapeInstance
{
    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<const hknpShape> m_shape;
    unsigned short m_shapeTag;
    unsigned short m_destructionTag;
    unsigned char m_padding[30];  // Holds the free-list link and is cleared on allocation.

    hknpShapeInstance& operator=(const hknpShapeInstance&);
};

template<class T>
struct hkFreeListArrayElement
{
    T uiUnknown00;  // meaning unknown
};

template<class T, class Index, int Growth, class Operations>
struct hkFreeListArray
{
    hkArray<hkFreeListArrayElement<T> > uiUnknown00;  // meaning unknown
    int uiUnknown10;  // meaning unknown

    void grow(int);
    // @f4-second-body 0x14165d010
    unsigned int isFull() const { return uiUnknown10 == -1; }

    Index allocate();
};

// @f4-second-body 0x14165cf30
template<>
inline hknpShapeInstanceId hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance>::allocate()
{
    if (uiUnknown10 < 0)
        grow(8);
    int index = uiUnknown10;
    hknpShapeInstance& slot = uiUnknown00[hknpShapeInstanceId(index).value()].uiUnknown00;
    memcpy(&uiUnknown10, slot.m_padding, sizeof(uiUnknown10));
    memcpy(&slot.m_transform, &hkTransformf::getIdentity(), sizeof(slot.m_transform));
    _mm_storeu_ps(slot.m_scale.m_quad.m128_f32, hkVector4f::getConstant<HK_QUADREAL_1>().m_quad);
    slot.m_shape.unsetAndDontDecrementRefCount();
    slot.m_shapeTag = 0xFFFF;
    slot.m_destructionTag = 0xFFFF;
    slot.m_transform.getColumn(0).setInt24W(0x40);
    hkString::memSet(slot.m_padding, 0, sizeof(slot.m_padding));
    return hknpShapeInstanceId(index);
}

template<class T>
struct hkSignal1
{
    hkUlong uiUnknown00;  // meaning unknown
    void fire(T);
};

class hknpShapeSignals
{
public:
    hkSignal1<unsigned char> uiUnknown00;  // meaning unknown
};

class hknpCompoundShape : public hknpCompositeShape
{
protected:
    hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance> m_instances;
    hkAabb m_aabb;
    hkBool m_isMutable;
    hknpShapeSignals m_mutationSignals;
};

class hknpDynamicCompoundShape : public hknpCompoundShape
{
public:
    virtual void UnknownVirtual20(), UnknownVirtual28();
    virtual void UnknownVirtual30(), UnknownVirtual38(), UnknownVirtual40(), UnknownVirtual48();
    virtual void UnknownVirtual50(), UnknownVirtual58(), UnknownVirtual60(), UnknownVirtual68();
    virtual void UnknownVirtual70(), UnknownVirtual78(), UnknownVirtual80(), UnknownVirtual88();
    virtual void UnknownVirtual90(), UnknownVirtual98(), UnknownVirtualA0(), UnknownVirtualA8();
    virtual void UnknownVirtualB0(), UnknownVirtualB8(), UnknownVirtualC0(), UnknownVirtualC8();
    virtual void UnknownVirtualD0(), UnknownVirtualD8(), UnknownVirtualE0(), UnknownVirtualE8();
    virtual bool updateAabb();

    void addInstances(const hknpShapeInstance* instances, int numInstances, hknpShapeInstanceId* instanceIdsOut);

protected:
    void addInstancesToBoundingVolume(const hknpShapeInstanceId* instanceIds, int numInstances);
};

// src: PC_PDB_2019 0x14165c6d0
void hknpDynamicCompoundShape::addInstances(const hknpShapeInstance* instances,
    int numInstances, hknpShapeInstanceId* instanceIdsOut)
{
    hknpShapeInstanceId* instanceIds = instanceIdsOut ? instanceIdsOut
        : hkAllocateStack<hknpShapeInstanceId>(numInstances);

    if (numInstances > 0)
    {
        const hknpShapeInstance* source = instances;
        hknpShapeInstanceId* output = instanceIds;
        for (int i = 0; numInstances > i; ++i)
        {
            if (m_instances.isFull())
                *output = hknpShapeInstanceId::invalid();
            else
            {
                hknpShapeInstanceId id(m_instances.allocate());
                hknpShapeInstance& destination = m_instances.uiUnknown00[id.value()].uiUnknown00;
                *output = id;
                destination = *source;
            }
            ++source;
            ++output;
        }
    }

    addInstancesToBoundingVolume(instanceIds, numInstances);
    if (!instanceIdsOut)
        hkDeallocateStack(instanceIds, numInstances);

    unsigned char mutationFlags = 2;
    if (updateAabb())
        mutationFlags = 3;
    m_mutationSignals.uiUnknown00.fire(mutationFlags);
}
}   // namespace f4m_14165c6d0
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
