// src/f4staging/f4blk_141650000_a_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14165a090
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14165a090 {
// src: PC_PDB_2019 0x14165a090 hknpCompoundShape::getChildShape and related layouts
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
template<class T0> class hknpSparseCompactMap;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkSignal1;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0> class hkRelArray;
template<class T0, int V1> class hkFixedInplaceArray;
template<class T0> struct hkFreeListArrayElement;
class hkRefCountedProperties;
struct hkSignal;
struct hkSignal0;
struct hkSlot;
class hkcdVertex;
struct hknpCollisionDispatchType;
class hknpCompositeShape;
class hknpCompoundShape;
class hknpConvexShape;
class hknpDecoratorShape;
class hknpScaledConvexShapeBase;
class hknpShape;
struct hknpShapeCollector;
struct hknpShapeInstance;
struct hknpShapeInstanceIdDiscriminant;
struct hknpShapeKeyPath;
class hknpShapeSignals;
struct hknpShapeTagPathEntry;
class hknpTriangleShape;
template<> struct hkFreeListArray<hknpShapeInstance,hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,8,hknpShapeInstance>
{
    hkArray<hkFreeListArrayElement<hknpShapeInstance>,hkContainerHeapAllocator> m_elements;
    int m_firstFree;
};

struct hknpCollisionDispatchType
{
    enum Enum { CONVEX = 1 };
};

class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum { IS_CONVEX_SHAPE = 1 };
    const hknpConvexShape* asConvexShape() const;
    enum ScaleMode { SCALE_SURFACE = 0, SCALE_VERTICES = 1 };
    hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    hkRefCountedProperties* m_properties;
    unsigned char pad_0028[0x8];
};

template<> class hknpSparseCompactMap<unsigned short>
{
public:
    unsigned int m_secondaryKeyMask;
    unsigned int m_sencondaryKeyBits;
    hkArray<unsigned short,hkContainerHeapAllocator> m_primaryKeyToIndex;
    hkArray<unsigned short,hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};

class hknpCompositeShape : public hknpShape
{
public:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;
    unsigned int m_shapeTagCodecInfo;
};

struct hknpShapeInstance
{
    enum Flags { HAS_TRANSLATION = 2, HAS_ROTATION = 4, SCALE_SURFACE = 32 };
    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<hknpShape const > m_shape;
    unsigned short m_shapeTag;
    unsigned short m_destructionTag;
    unsigned char m_padding[30];
};

template<> class hkPtrAndInt<hkSlot,unsigned int,3>
{
public:
    unsigned __int64 m_ptrAndInt;
};

struct hkSlot
{
    virtual ~hkSlot();
    hkPtrAndInt<hkSlot,unsigned int,3> m_next;
    void* m_object;
};

struct hkSignal
{
    hkPtrAndInt<hkSlot,unsigned int,3> m_slots;
};

struct hkSignal0 : public hkSignal
{
};

template<> struct hkSignal1<unsigned char> : public hkSignal
{
};

class hknpShapeSignals
{
public:
    struct ShapeDestroyedSignal;
    struct ShapeMutatedSignal;
    struct ShapeMutatedSignal : public hkSignal1<unsigned char>
    {
    };
    struct ShapeDestroyedSignal : public hkSignal0
    {
    };
    hknpShapeSignals::ShapeMutatedSignal m_shapeMutated;
    hknpShapeSignals::ShapeDestroyedSignal m_shapeDestroyed;
};

class hknpCompoundShape : public hknpCompositeShape
{
public:
    unsigned int getChildShape(unsigned int key, hknpShapeCollector* collector) const;
    hkFreeListArray<hknpShapeInstance,hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,8,hknpShapeInstance> m_instances;
    hkAabb m_aabb;
    hkBool m_isMutable;
    hknpShapeSignals m_mutationSignals;
};

struct hknpShapeInstanceIdDiscriminant
{
};

struct hknpShapeTagPathEntry
{
    unsigned short m_shapeTag;
    const hknpShape* m_parentShape;
    unsigned int m_shapeKey;
    const hknpShape* m_shape;
};

template<> class hkFixedInplaceArray<hknpShapeTagPathEntry,8>
{
public:
    hknpShapeTagPathEntry m_data[8];
    int m_size;
};

struct hknpShapeKeyPath
{
    unsigned int m_key;
    int m_size;
};

struct hknpShapeCollector
{
    enum Flags
    {
        TRANSFORM_IS_IDENTITY = 1,
        TRANSFORM_MODIFIED = 2,
        ROTATION_IS_IDENTITY = 4,
        COLLECTOR_HAS_BEEN_RESET = 8
    };
    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    unsigned int m_flags;
    const hknpShape* m_shapeOut;
    unsigned short m_shapeTagOut;
    hknpTriangleShape* m_triangleShapePrototype;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_parentShapeKeyPath;
    hkFixedInplaceArray<hknpShapeTagPathEntry,8> m_shapeTagPath;
    hkVector4f m_vertices[40];
    unsigned short m_shapeTags[10];
    unsigned short m_trianglesFlags[10];
    float m_convexRadius;
    unsigned char pad_043c[0x4];
    unsigned char m_shapeBuffer[2048];
    int m_debugNumShapesStored;
};

template<> class hkRelArray<hkcdVertex>
{
public:
    unsigned short m_size;
    unsigned short m_offset;
};

class hkcdVertex : public hkVector4f
{
public:
};

class hknpConvexShape : public hknpShape
{
public:
    hkRelArray<hkcdVertex> m_vertices;
    unsigned char pad_0034[0xc];
};

class hknpDecoratorShape : public hknpShape
{
public:
    const hknpShape* m_coreShape;
    int m_coreShapeSize;
};

class hknpScaledConvexShapeBase : public hknpDecoratorShape
{
public:
    hknpScaledConvexShapeBase(hknpConvexShape const * childShape, hkVector4f const & scale, hknpShape::ScaleMode mode);
    hkVector4f m_scale;
    hkVector4f m_translation;
    static hknpScaledConvexShapeBase* createInPlace(const hknpConvexShape*, const hkVector4f&, hknpShape::ScaleMode, unsigned char*, int);
};

template<class V> struct hkFreeListArrayElement { V m_pod; };   // src: Havok 2014.1.0 Common/Base/Container/FreeListArray/hkFreeListArray.h (hkFreeListArrayElement)

inline const hknpConvexShape* hknpShape::asConvexShape() const
{
    // Q14: Use an early return for the convex case.
    if (m_flags.anyIsSet(IS_CONVEX_SHAPE))
        return static_cast<const hknpConvexShape*>(this);
    return 0;
}

inline hknpScaledConvexShapeBase* hknpScaledConvexShapeBase::createInPlace(
    const hknpConvexShape* child, const hkVector4f& scale, hknpShape::ScaleMode mode, unsigned char* buffer, int)
{
    hknpScaledConvexShapeBase* p = new (buffer) hknpScaledConvexShapeBase(child, scale, mode);
    p->setMemorySizeAndFlags(0);
    return p;
}

// src: Havok 2014.1.0 Common/Base/Math/Vector/hkVector4f.inl and Common/Base/Object/hkReferencedObject.inl
unsigned int hknpCompoundShape::getChildShape(unsigned int key, hknpShapeCollector* collector) const
{
    // src: Havok 2014.1.0 Common/Base/Types/hkBaseDefs.h (HK_RESTRICT)
    // Q14: The compound instance and the output collector occupy separate storage.
    const short instanceIndex = (short)(key >> (hkUint8)(32 - m_numShapeKeyBits));
    const hknpShapeInstance* __restrict instance = &m_instances.m_elements[instanceIndex].m_pod;
    const hkUint32 instFlags = instance->m_transform.getColumn<0>().getInt24W();

    // Q14: Both transform paths share the final flag store.
    hkUint32 transformFlags;
    if (instFlags & hknpShapeInstance::HAS_ROTATION)
    {
        hkTransformf instanceToCompound;
        hkTransformf instanceToWorld;
        instanceToCompound.setColumn<0>(instance->m_transform.getColumn<0>());
        instanceToCompound.setColumn<1>(instance->m_transform.getColumn<1>());
        instanceToCompound.setColumn<2>(instance->m_transform.getColumn<2>());
        instanceToCompound.getTranslation().setMul(instance->m_transform.getTranslation(), collector->m_scaleOut);
        if (collector->m_flags & hknpShapeCollector::TRANSFORM_IS_IDENTITY)
        {
            collector->m_transformOut = instanceToCompound;
        }
        else if (collector->m_flags & hknpShapeCollector::ROTATION_IS_IDENTITY)
        {
            collector->m_transformOut.setColumn<0>(instanceToCompound.getColumn<0>());
            collector->m_transformOut.setColumn<1>(instanceToCompound.getColumn<1>());
            collector->m_transformOut.setColumn<2>(instanceToCompound.getColumn<2>());
            collector->m_transformOut.getTranslation().add(instanceToCompound.getTranslation());
        }
        else
        {
            const hkRotationf rotation = collector->m_transformOut.getRotation();
            for (int i = 3; i >= 0; i--)
            {
                instanceToWorld.getColumn(i)._setRotatedDir(rotation, instanceToCompound.getColumn(i));
            }
            instanceToWorld.getTranslation().add(collector->m_transformOut.getTranslation());
            collector->m_transformOut = instanceToWorld;
        }
        transformFlags = collector->m_flags &
            ~(hknpShapeCollector::TRANSFORM_IS_IDENTITY | hknpShapeCollector::ROTATION_IS_IDENTITY);
    }
    else if (instFlags & hknpShapeInstance::HAS_TRANSLATION)
    {
        hkVector4f translation;
        translation.setMul(instance->m_transform.getTranslation(), collector->m_scaleOut);
        if (collector->m_flags & hknpShapeCollector::ROTATION_IS_IDENTITY)
        {
            collector->m_transformOut.getTranslation().add(translation);
        }
        else
        {
            hkVector4f worldTranslation;
            worldTranslation._setTransformedPos(collector->m_transformOut, translation);
            collector->m_transformOut.getTranslation() = worldTranslation;
        }
        transformFlags = collector->m_flags & ~hknpShapeCollector::TRANSFORM_IS_IDENTITY;
    }
    else
    {
        goto afterFlags;
    }
    collector->m_flags = transformFlags | hknpShapeCollector::TRANSFORM_MODIFIED;
afterFlags:

    // Q14: Store the parent before publishing the combined scale and the child tag.
    hkVector4f scale = instance->m_scale;
    scale.mul(collector->m_scaleOut);
    collector->m_parentShape = this;
    collector->m_scaleOut = scale;
    collector->m_shapeTags[0] = instance->m_shapeTag;
    const hknpShape* shape = instance->m_shape;

    if (shape->m_dispatchType == hknpCollisionDispatchType::CONVEX &&
        !scale.equal(hkVector4f::getConstant<HK_QUADREAL_1>()).allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
    {
        // Q14: Resolve the scale mode before preparing the in-place shape.
        const hknpShape::ScaleMode mode = (instFlags & hknpShapeInstance::SCALE_SURFACE)
            ? hknpShape::SCALE_SURFACE : hknpShape::SCALE_VERTICES;
        unsigned char* buffer = collector->m_shapeBuffer;
        collector->m_shapeOut = (const hknpShape*)buffer;
        hknpScaledConvexShapeBase::createInPlace(shape->asConvexShape(), collector->m_scaleOut,
            mode, buffer, sizeof(collector->m_shapeBuffer));
        collector->m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
    }
    else
    {
        collector->m_shapeOut = shape;
    }
    collector->m_flags &= ~hknpShapeCollector::COLLECTOR_HAS_BEEN_RESET;
    return ((key + 1) << m_numShapeKeyBits) - 1;
}
}   // namespace f4m_14165a090
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
