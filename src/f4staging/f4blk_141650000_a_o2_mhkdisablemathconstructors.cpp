// src/f4staging/f4blk_141650000_a_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <atomic>

// @f4 0x14165a330
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14165a330 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
struct hknpShapeCollector;
// The constructor clears two pointer-sized slots. The destructor calls hkSignal::destroy
// for each slot, and the deleting destructor frees a 16-byte object.
class hknpShapeSignals
{
public:
    hknpShapeSignals();
    ~hknpShapeSignals();
private:
    void* m_slotHeads[2];
};
struct hknpShapeKeyMask;
struct hknpCdBody;
class hknpShapeProperties;
class hkcdVertex;
template <typename T>
class hkBlockStream
{
public:
    class Writer;
};
struct hknpShapeType
{
    enum Enum : int;
};
struct hkcdGsk
{
    struct Cache;
};
class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    enum ScaleMode
    {
        SCALE_SURFACE,
        SCALE_VERTICES
    };
    enum DispatchType
    {
        DISPATCH_CONVEX = 1,
        DISPATCH_COMPOSITE = 2
    };
    enum Flags
    {
        IS_CONVEX_SHAPE = 1
    };
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(const hkVector4f&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(const unsigned char*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex*) const;
    virtual int getSupportingFace(const hkVector4f&, const hkVector4f&, const hkcdGsk::Cache*, bool,
        unsigned int, hkVector4f&, int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const SdfQuery&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(const hknpCdBody&, float, int, hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, const GetShapeKeysConfig&) const;
    virtual int getLeafShapes(const unsigned int* keys, int numKeys, hknpShapeCollector* collector) const;
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits;
    unsigned char m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hknpShapeProperties> m_properties;
};
class hknpCompositeShape : public hknpShape
{
    hkPointerMap<unsigned int, unsigned char> m_edgeWeldingMap;
    hkArray<unsigned char, hkContainerHeapAllocator> m_edgeWeldingInfo;
    hkArray<unsigned int, hkContainerHeapAllocator> m_shapeTagTable;
    unsigned int m_shapeTagCodecInfo;
};
struct hknpShapeInstance
{
    enum Flags
    {
        HAS_TRANSLATION = 2,
        HAS_ROTATION = 4,
        SCALE_SURFACE = 32
    };
    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    unsigned short m_shapeTag;
    unsigned short m_destructionTag;
    hkAabb m_aabb;
};
template <typename T, typename Handle, int BlockSize, typename FreeListOps>
class hkFreeListArray
{
public:
    const T& operator[](Handle handle) const
    {
        return m_elements[handle.value()];
    }
private:
    hkArray<T, hkContainerHeapAllocator> m_elements;
    int m_firstFree;
    int m_peakIndex;
};
struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;
class hknpCompoundShape : public hknpCompositeShape
{
public:
    virtual int getLeafShapes(const unsigned int* keys, int numKeys, hknpShapeCollector* collector) const;
    hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance> m_instances;
    hkAabb m_aabb;
    hkBool m_isMutable;
    hknpShapeSignals m_mutationSignals;
};
class hknpConvexShape : public hknpShape
{
};
class hknpScaledConvexShapeBase : public hknpShape
{
public:
    hknpScaledConvexShapeBase(const hknpConvexShape*, const hkVector4f&, hknpShape::ScaleMode) throw();
    virtual ~hknpScaledConvexShapeBase();
};
class hknpTriangleShape;
extern const unsigned int DAT_142dbe8c0[33];
struct hknpShapeKeyPath
{
    void appendSubKey(unsigned int instanceIndex, int numSubKeyBits)
    {
        // The mask keeps the high bits of the path. The new suffix ends in all ones.
        // Q14: Saving both fields before composing the child keeps the width loads in order.
        const unsigned int oldKey = m_key;
        const int oldLen = m_numBits;
        const unsigned char shift = static_cast<unsigned char>(sizeof(unsigned int) * 8 - (numSubKeyBits + oldLen));
        const unsigned int child = ((instanceIndex + 1) << shift) - 1;
        m_key = (oldKey & DAT_142dbe8c0[oldLen]) | child;
        m_numBits = numSubKeyBits + oldLen;
    }
    unsigned int m_key;
    int m_numBits;
};
struct hknpShapeTagPathEntry
{
    unsigned short m_shapeTag;
    const hknpShape* m_parentShape;
    unsigned int m_shapeKey;
    const hknpShape* m_shape;
};
template <typename T, int Capacity>
class hkFixedInplaceArray
{
public:
    T& expandOne()
    {
        return m_elements[m_size++];
    }
private:
    T m_elements[Capacity];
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
    __forceinline void transformBy(const hkTransformf& transform)
    {
        const unsigned int flags = m_flags;
        if (flags & TRANSFORM_IS_IDENTITY)
        {
            m_transformOut = transform;
        }
        else if (flags & ROTATION_IS_IDENTITY)
        {
            m_transformOut.setRotation(transform.getRotation());
            m_transformOut.getTranslation().add(transform.getTranslation());
        }
        else
        {
            hkTransformf instanceToWorld;
            hkVector4Util::rotatePoints(m_transformOut.getRotation(),
                &transform.getColumn<0>(), 4, &instanceToWorld.getColumn(0));
            instanceToWorld.getTranslation().add(m_transformOut.getTranslation());
            m_transformOut = instanceToWorld;
        }
    }
    __forceinline void translateBy(const hkVector4f& translation)
    {
        if (m_flags & ROTATION_IS_IDENTITY)
        {
            m_transformOut.getTranslation().add(translation);
        }
        else
        {
            hkVector4f rotated;
            rotated._setRotatedDir(m_transformOut.getRotation(), translation);
            m_transformOut.getTranslation().add(rotated);
        }
    }
    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    unsigned int m_flags;
    const hknpShape* m_shapeOut;
    unsigned short m_shapeTagOut;
    hknpTriangleShape* m_triangleShapePrototype;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_parentShapeKeyPath;
    hkFixedInplaceArray<hknpShapeTagPathEntry, 8> m_shapeTagPath;
    hkVector4f m_vertices[40];
    unsigned short m_shapeTags[10];
    unsigned short m_trianglesFlags[10];
    float m_convexRadius;
    __declspec(align(16)) unsigned char m_shapeBuffer[2048];
    int m_debugNumShapesStored;
};
// src: PC_PDB_2019 0x14165a330
int hknpCompoundShape::getLeafShapes(
    const unsigned int* keys, int numKeys, hknpShapeCollector* collector) const
{
    unsigned int subKeys[10];
    // Q14: The width is promoted to int before the size_t shift calculation.
    const int keyWidth = m_numShapeKeyBits;
    const size_t instanceKeyShift = static_cast<size_t>(sizeof(unsigned int) * 8 - keyWidth);
    const unsigned int index = keys[0] >> instanceKeyShift;
    const hknpShapeInstanceId instanceId(static_cast<short>(index));
    const hknpShapeInstance* instance = &m_instances[instanceId];
    const int flags = instance->m_transform.getColumn<0>().getInt24W();
    const hknpShape* shape = instance->m_shape;
    unsigned char* const shapeBuffer = collector->m_shapeBuffer;
    bool transformed = true;
    unsigned int transformFlags;
    if (flags & hknpShapeInstance::HAS_ROTATION)
    {
        hkTransformf instanceToCompound;
        instanceToCompound.setRotation(instance->m_transform.getRotation());
        instanceToCompound.getTranslation().setMul(instance->m_transform.getTranslation(), collector->m_scaleOut);
        collector->transformBy(instanceToCompound);
        transformFlags = collector->m_flags & ~(hknpShapeCollector::TRANSFORM_IS_IDENTITY | hknpShapeCollector::ROTATION_IS_IDENTITY);
    }
    else if (flags & hknpShapeInstance::HAS_TRANSLATION)
    {
        hkVector4f translation;
        translation.setMul(instance->m_transform.getTranslation(), collector->m_scaleOut);
        collector->translateBy(translation);
        transformFlags = collector->m_flags & ~hknpShapeCollector::TRANSFORM_IS_IDENTITY;
    }
    else
    {
        transformed = false;
    }
    if (transformed)
    {
        collector->m_flags = transformFlags | hknpShapeCollector::TRANSFORM_MODIFIED;
    }
    hkVector4f scale;
    scale.setMul(instance->m_scale, collector->m_scaleOut);
    collector->m_parentShape = this;
    collector->m_scaleOut = scale;
    if (shape->m_dispatchType == hknpShape::DISPATCH_COMPOSITE)
    {
        int numSubKeys = 1;
        hknpShapeKeyPath& path = collector->m_parentShapeKeyPath;
        path.appendSubKey(static_cast<unsigned int>(instanceId.value()), m_numShapeKeyBits);
        hkFixedInplaceArray<hknpShapeTagPathEntry, 8>& tagPath = collector->m_shapeTagPath;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        hknpShapeTagPathEntry& entry = tagPath.expandOne();
        const size_t numShapeKeyBits = m_numShapeKeyBits;
        entry.m_shapeTag = instance->m_shapeTag;
        entry.m_shapeKey = path.m_key;
        const unsigned int firstSubKey = keys[0] << numShapeKeyBits;
        entry.m_parentShape = this;
        entry.m_shape = shape;
        subKeys[0] = firstSubKey;
        const int maxKeys = hkMath::min2(numKeys, 10);
        for (int i = numSubKeys; i < maxKeys; ++i)
        {
            const unsigned int key = keys[i];
            if (hknpShapeInstanceId(key >> (static_cast<size_t>(32) - numShapeKeyBits)) != instanceId)
            {
                break;
            }
            subKeys[numSubKeys++] = key << static_cast<unsigned int>(numShapeKeyBits);
        }
        return shape->getLeafShapes(subKeys, numSubKeys, collector);
    }
    if (!collector->m_scaleOut.equal(hkVector4f::getConstant<HK_QUADREAL_1>())
            .allAreSet<hkVector4ComparisonMask::MASK_XYZ>() &&
        shape->m_dispatchType == hknpShape::DISPATCH_CONVEX)
    {
        const hknpShape::ScaleMode scaleMode = (flags & hknpShapeInstance::SCALE_SURFACE) ? hknpShape::SCALE_SURFACE : hknpShape::SCALE_VERTICES;
        collector->m_shapeOut = reinterpret_cast<hknpScaledConvexShapeBase*>(shapeBuffer);
        // Q14: Initialize the optional convex view before the placement constructor.
        const hknpConvexShape* convex = 0;
        if (shape->m_flags & hknpShape::IS_CONVEX_SHAPE)
            convex = static_cast<const hknpConvexShape*>(shape);
        hknpScaledConvexShapeBase* scaled = new (shapeBuffer)
            hknpScaledConvexShapeBase(convex, collector->m_scaleOut, scaleMode);
        scaled->setMemorySizeAndFlags(0);
        collector->m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
    }
    else
    {
        collector->m_shapeOut = shape;
    }
    collector->m_shapeTags[0] = instance->m_shapeTag;
    collector->m_flags &= ~hknpShapeCollector::COLLECTOR_HAS_BEEN_RESET;
    return 1;
}
static_assert(sizeof(hknpCompoundShape) == 192, "compound size");
static_assert(sizeof(hknpShapeCollector) == 3152, "collector size");
static_assert(sizeof(hknpShapeSignals) == 0x10, "mutation signals");
static_assert(offsetof(hknpCompoundShape, m_aabb) == 0x80, "compound bounds");
static_assert(offsetof(hknpCompoundShape, m_isMutable) == 0xa0, "mutable");
static_assert(offsetof(hknpCompoundShape, m_mutationSignals) == 0xa8, "signals");
static_assert(offsetof(hknpShapeCollector, m_debugNumShapesStored) == 0xc40, "stored count");
static_assert(offsetof(hknpShape, m_dispatchType)==0x13, "dispatch");
static_assert(offsetof(hknpShape, m_numShapeKeyBits)==0x12, "key width");
static_assert(offsetof(hknpCompoundShape, m_instances)==0x60, "instances");
static_assert(sizeof(hknpShapeInstance)==0x80, "instance stride");
static_assert(offsetof(hknpShapeInstance, m_scale)==0x40, "instance scale");
static_assert(offsetof(hknpShapeInstance, m_shape)==0x50, "instance shape");
static_assert(offsetof(hknpShapeInstance, m_shapeTag)==0x58, "instance tag");
static_assert(offsetof(hknpShapeCollector, m_scaleOut)==0x40, "scale");
static_assert(offsetof(hknpShapeCollector, m_flags)==0x50, "collector flags");
static_assert(offsetof(hknpShapeCollector, m_shapeOut)==0x58, "leaf");
static_assert(offsetof(hknpShapeCollector, m_parentShape)==0x70, "parent");
static_assert(offsetof(hknpShapeCollector, m_parentShapeKeyPath)==0x78, "key path");
static_assert(offsetof(hknpShapeCollector, m_shapeTagPath)==0x80, "tag path");
static_assert(offsetof(hknpShapeCollector, m_shapeTags)==0x410, "shape tags");
static_assert(offsetof(hknpShapeCollector, m_shapeBuffer)==0x440, "shape buffer");
static_assert(sizeof(hknpShapeTagPathEntry)==0x20, "tag stride");
}   // namespace f4m_14165a330
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
