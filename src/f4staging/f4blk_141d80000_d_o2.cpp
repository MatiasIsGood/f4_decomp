// src/f4staging/f4blk_141d80000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141d8d020
namespace f4m_141d8d020 {
// FUN_141d8d020: starts a recursive walk of a scene object's tree (FUN_141d91ef0) with a fresh visitor, and returns
// the walk's answer. The visitor is a private stand-in: it holds no state (its work is inlined in the walk).

struct WalkVisitor
{
};

int FUN_141d91ef0(void* object, const WalkVisitor& visitor);   // the recursive walk

int FUN_141d8d020(void* object)
{
    return FUN_141d91ef0(object, WalkVisitor());
}
}   // namespace f4m_141d8d020

// @f4 0x141d8d040
namespace f4m_141d8d040 {
// Walks up from the node through its parents (+0x28) until it reaches `stop`; returns the last node on the way that
// has a body (+0x100), or `stop` when none has one.
char* FUN_141d8d040(char* node, char* stop)
{
    char* found = stop;
    if (node && stop) {
        do {
            if (*reinterpret_cast<void**>(node + 0x100)) {
                found = node;
            }
            if (node == stop) {
                break;
            }
            node = *reinterpret_cast<char**>(node + 0x28);
        } while (node);
    }
    return found;
}
}   // namespace f4m_141d8d040

// @f4 0x141d8d080
namespace f4m_141d8d080 {
struct Object_141d8d080;
struct ShapeArray_141d8d080;

struct CollisionObject_141d8d080
{
    virtual void unk00_141d8d080();
    virtual void unk08_141d8d080();
    virtual void unk10_141d8d080();
    virtual void unk18_141d8d080();
    virtual void unk20_141d8d080();
    virtual void unk28_141d8d080();
    virtual void unk30_141d8d080();
    virtual void unk38_141d8d080();
    virtual void unk40_141d8d080();
    virtual void unk48_141d8d080();
    virtual void unk50_141d8d080();
    virtual void unk58_141d8d080();
    virtual void unk60_141d8d080();
    virtual void unk68_141d8d080();
    virtual void unk70_141d8d080();
    virtual void unk78_141d8d080();
    virtual void unk80_141d8d080();
    virtual void unk88_141d8d080();
    virtual void unk90_141d8d080();
    virtual void unk98_141d8d080();
    virtual void unka0_141d8d080();
    virtual void unka8_141d8d080();
    virtual void unkb0_141d8d080();
    virtual void unkb8_141d8d080();
    virtual void unkc0_141d8d080();
    virtual CollisionObject_141d8d080* unkc8_141d8d080();
    virtual void unkd0_141d8d080();
    virtual void unkd8_141d8d080();
    virtual void unke0_141d8d080();
    virtual void unke8_141d8d080();
    virtual void unkf0_141d8d080();
    virtual void unkf8_141d8d080();
    virtual void unk100_141d8d080();
    virtual void unk108_141d8d080();
    virtual void unk110_141d8d080();
    virtual void unk118_141d8d080();
    virtual void unk120_141d8d080();
    virtual void unk128_141d8d080();
    virtual void unk130_141d8d080();
    virtual void unk138_141d8d080();
    virtual void unk140_141d8d080(Object_141d8d080* other);

    long refCount;                           
    Object_141d8d080* unk10;                 
};

struct Object_141d8d080
{
    virtual void unk00_141d8d080();
    virtual void unk08_141d8d080();
    virtual void unk10_141d8d080();
    virtual void unk18_141d8d080();
    virtual ShapeArray_141d8d080* unk20_141d8d080();

    void* unk08;                             
    void* unk10;                             
    uint8_t unk18[0xe8];                     
    CollisionObject_141d8d080* collision;    
};

struct ShapeArray_141d8d080
{
    uint8_t unk00[0x128];                    
    Object_141d8d080** shapes;               
    uint16_t unk130;                         
    uint16_t count;                          
};

void FUN_141d8d080(Object_141d8d080* from, Object_141d8d080* to)
{
    if (!from)
        return;
    if (!to)
        return;

    CollisionObject_141d8d080* saved = from->collision;
    if (saved)
        _InterlockedIncrement(&saved->refCount);

    CollisionObject_141d8d080* previous = from->collision;
    if (previous)
    {
        from->collision = 0;
        long count0 = _InterlockedDecrement(&previous->refCount);
        if (count0 == 0)
            previous->unk08_141d8d080();
    }

    CollisionObject_141d8d080* current = from->collision;
    if (current && current->unk10 != from)
        current->unk140_141d8d080(from);

    CollisionObject_141d8d080* previousTo = to->collision;
    if (previousTo)
    {
        to->collision = 0;
        if (_InterlockedDecrement(&previousTo->refCount) == 0)
            previousTo->unk08_141d8d080();
    }

    CollisionObject_141d8d080* currentTo = to->collision;
    if (currentTo && currentTo->unk10 != to)
        currentTo->unk140_141d8d080(to);

    if (saved && from->unk10 == to->unk10)
    {
        CollisionObject_141d8d080* linked = saved->unkc8_141d8d080();
        if (linked)
            linked->unk140_141d8d080(to);
    }

    ShapeArray_141d8d080* fromShapes = from->unk20_141d8d080();
    ShapeArray_141d8d080* toShapes = to->unk20_141d8d080();

    if (fromShapes && toShapes)
    {
        for (uint32_t index = 0; fromShapes->count > index; ++index)
        {
            Object_141d8d080* left = fromShapes->count <= index ? 0 : fromShapes->shapes[index];
            Object_141d8d080* right = toShapes->count <= index ? 0 : toShapes->shapes[index];
            if (left && right)
                FUN_141d8d080(left, right);
        }
    }

    if (saved && _InterlockedDecrement(&saved->refCount) == 0)
        saved->unk08_141d8d080();
}
}   // namespace f4m_141d8d080

// @f4 0x141d8d220
#pragma push_macro("g_vectorfConstants")
namespace f4m_141d8d220 {
#define g_vectorfConstants DAT_143828450
#undef g_vectorfConstants

class hknpShape;
class hknpCompositeShape;
class hknpWorld;
struct hknpShapeCollector;
class hknpTriangleShape;
class hknpBody;
class hkcdVertex;
class hknpShapeSignals;
class hknpShapeKeyMask;
class hkAabb;
class hknpCdBody;
template <class T> struct hkBlockStream;

// src: Havok 2014.1.0 SDK, hkRelArray.h
template <typename T>
class hkRelArray
{
public:
    __forceinline hkRelArray() {}
    __forceinline hkRelArray(unsigned short size, const void* ptr) : m_size(size)
    {
        m_offset = static_cast<unsigned short>(reinterpret_cast<const char*>(ptr) - reinterpret_cast<const char*>(this));
    }
    __forceinline void set(unsigned short size, const void* ptr)
    {
        m_size = size;
        m_offset = static_cast<unsigned short>(reinterpret_cast<const char*>(ptr) - reinterpret_cast<const char*>(this));
    }
    __forceinline T& operator[](int index) const
    {
        const T* ptr = reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset);
        return const_cast<T&>(ptr[index]);
    }
    __forceinline T& operator[](int index)
    {
        T* ptr = reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset);
        return ptr[index];
    }
    __forceinline unsigned short getSize() const { return m_size; }
    __forceinline unsigned short getOffset() const { return m_offset; }
    __forceinline const T* begin() const
    {
        return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset);
    }
    __forceinline T* begin()
    {
        return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset);
    }
    __forceinline void _setSize(int size) { m_size = static_cast<unsigned short>(size); }
    __forceinline void _setOffset(int offset) { m_offset = static_cast<unsigned short>(offset); }

protected:
    unsigned short m_size;
    unsigned short m_offset;
};

// src: PDB 1.10.155 (class, the base, the assignment and assign)
class hkcdVertex : public hkVector4f
{
public:
    hkcdVertex& operator=(const hkcdVertex& other)
    {
        hkVector4f::operator=(other);
        return *this;
    }
    void assign(const hkVector4f& v) { hkVector4f::operator=(v); }
    int getId() const { return getInt24W(); }
};

// src: PDB 1.10.155 (struct, the discriminant, the base)
struct hknpBodyIdBaseDiscriminant {};
struct hknpBodyId : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
    hknpBodyId(int v) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(v) {}
    hknpBodyId(const hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>& h) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(h) {}
};

// src: PDB 1.10.155 (struct, the discriminant, the base)
struct hknpMaterialIdBaseDiscriminant {};
struct hknpMaterialId : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
};

// src: PDB 1.10.155 (class, the lock calls, the size, 0x38)
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
    void setEnabled(bool enabled);
    static unsigned int getThreadId();

    // src: PDB 1.10.155 (the scoped accessor and its reference member; access 0 is the read access)
    template <int ACCESS>
    struct Accessor
    {
        Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
        ~Accessor() { m_owner.releaseReadAccess(); }

        hknpThreadSafetyCheck& m_owner;
    };

    unsigned char unknown000[0x38];
};

// src: PDB 1.10.155 (class template, the members at their offsets, the size, 0x108)
template <class T, int N>
class hkFixedInplaceArray
{
public:
    __forceinline void clear() { m_size = 0; }
    void setSize(int size) { m_size = size; }
    int getSize() const { return m_size; }
    T& operator[](int index) { return m_data[index]; }
    const T& operator[](int index) const { return m_data[index]; }
    T* begin() { return m_data; }
    const T* begin() const { return m_data; }

    T m_data[N];
    int m_size;
};

// src: PDB 1.10.155 (enum hknpCollisionQueryType::Enum, struct)
struct hknpCollisionQueryType
{
    enum Enum
    {
    };
};

// src: PDB 1.10.155 (struct, the nested BodyInfo, the members at their offsets, the size, 0x60)
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<unsigned int> m_shapeKey;
        hkPadSpu<unsigned int> m_shapeCollisionFilterInfo;
        hkPadSpu<unsigned __int64> m_shapeUserData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<unsigned int> m_hitResult;
};

// src: PDB 1.10.155 (struct, the base, the size, 0x60)
struct hknpShapeCastQueryResult : hknpCollisionResult
{
    __forceinline hknpBodyId getHitBodyId() const { return m_hitBodyInfo.m_bodyId; }
    __forceinline unsigned int getHitShapeKey() const { return m_hitBodyInfo.m_shapeKey.val(); }
    __forceinline const hkVector4f& getHitShapeContactNormal() const { return m_normal; }
};

// src: PDB 1.10.155 (struct, the base, the size, 0x60)
struct hknpRayCastQueryResult : hknpCollisionResult
{
    hknpBodyId getBodyId() const { return m_hitBodyInfo.m_bodyId; }
    unsigned int getShapeKey() const { return m_hitBodyInfo.m_shapeKey.val(); }
    const hkVector4f& getSurfaceNormal() const { return m_normal; }
    const hkVector4f& getPosition() const { return m_position; }
};

// src: PDB 1.10.155 (class, the base, the members used at their offsets, the size, 0x90)
class hknpBody
{
public:
    hkTransformf m_transform;
    unsigned char unknown040[0x8];
    const hknpShape* m_shape;
    unsigned char unknown050[0x40];
};

// src: PDB 1.10.155 (class, the members used at their offsets, the size, 0xc8)
class hknpBodyManager
{
public:
    hknpWorld* m_world;
    class hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    unsigned char unknown020[0xc8 - 0x20];

    __forceinline const hknpBody& getBody(hknpBodyId id) const { return m_bodies[(int)id.valueUnchecked()]; }
};

// src: PDB 1.10.155 (enum hknpShape::FlagsEnum, struct hknpShapeType, class, the base, virtual slots 0 to 21, the members at their offsets, the size, 0x30)
struct hknpShapeType
{
    enum Enum
    {
    };
};
struct hkcdGsk
{
    struct Cache;
};
template <class T>
struct hkBlockStream
{
    struct Writer;
};
class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum
    {
        IS_CONVEX_SHAPE = 1,
        IS_CONVEX_POLYTOPE_SHAPE = 2,
        IS_COMPOSITE_SHAPE = 4,
        IS_HEIGHT_FIELD_SHAPE = 8,
        USE_SINGLE_POINT_MANIFOLD = 0x10,
        IS_INTERIOR_TRIANGLE = 0x20,
        SUPPORTS_COLLISIONS_WITH_INTERIOR_TRIANGLES = 0x40,
        USE_NORMAL_TO_FIND_SUPPORT_PLANE = 0x80,
        USE_SMALL_FACE_INDICES = 0x100,
        NO_GET_SHAPE_KEYS_ON_SPU = 0x200,
        SHAPE_NOT_SUPPORTED_ON_SPU = 0x400,
        IS_TRIANGLE_OR_QUAD_SHAPE = 0x800,
        IS_QUAD_SHAPE = 0x1000
    };
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex* vertices, int maxNumberOfVertices) const;
    virtual void getSupportingVertex(const hkVector4f& direction, hkcdVertex* vertex) const;
    virtual void convertVertexIdsToVertices(const unsigned char* vertexIds, int numVertices, hkcdVertex* vertices) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int faceIndex, hkVector4f& faceNormal, int& numFaceVertices) const;
    virtual int getFaceVertices(int faceIndex, hkVector4f& planeEquation, hkcdVertex* vertices) const;
    virtual int getSupportingFace(const hkVector4f& direction, const hkVector4f& translation, const hkcdGsk::Cache* cache, bool onlyThisFace, unsigned int faceIndex, hkVector4f& planeEquation, int& numFaceVertices) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const SdfQuery& query, SdfContactPoint* contacts) const;
    virtual int getSignedDistanceContacts(const hknpCdBody& cdBody, float signedDistanceTolerance, int maxContacts, hkBlockStream<SdfContactPoint>::Writer& writer) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int* shapeKeys, int maxNumShapeKeys, unsigned int shapeKeyFilter, const GetShapeKeysConfig& config) const;
    virtual int getLeafShapes(const unsigned int* shapeKeys, int numShapeKeys, hknpShapeCollector* collector) const;

    __forceinline const hknpCompositeShape* asCompositeShape() const { return (m_flags.get() & IS_COMPOSITE_SHAPE) != 0 ? reinterpret_cast<const hknpCompositeShape*>(this) : 0; }

    hkFlags<FlagsEnum, unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    unsigned char m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    class hkRefCountedProperties* m_properties;
    unsigned char unknown028[0x8];
};

// src: PDB 1.10.155 (class, the base, the size, 0x60)
class hknpCompositeShape : public hknpShape
{
public:
    unsigned char unknown030[0x30];
};

// src: PDB 1.10.155 (class, the base, the member at its offset, the size, 0x40)
class hknpConvexShape : public hknpShape
{
public:
    hkRelArray<hkcdVertex> m_vertices;
    unsigned char unknown034[0xc];
};

// src: PDB 1.10.155 (class, the base, the nested Face, the members at their offsets, the size, 0x50)
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face
    {
        unsigned short m_firstIndex;
        unsigned char m_numIndices;
        unsigned char m_minHalfAngle;
    };

    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<unsigned char> m_indices;
};

// src: PDB 1.10.155 (class, the base, _setVertices with its parameters a, b, c and d, the size, 0x50)
class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    __forceinline void _setVertices(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkVector4f& d)
    {
        hkVector4f* verts = m_vertices.begin();
        hkVector4f* planes = m_planes.begin();
        hkVector4f normal;
        hkVector4UtilImpl<float>::setNormalOfTriangle(normal, a, b, c);
        hkVector4f plane;
        plane.setXYZ_W(normal, -a.dot<3>(normal));
        plane.mul(normal.lengthInverse<3>());
        verts[0] = a;
        verts[1] = b;
        verts[2] = c;
        verts[3] = d;
        verts[0].setInt24W(0);
        verts[1].setInt24W(1);
        verts[2].setInt24W(2);
        verts[3].setInt24W(3);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }
};

// src: PDB 1.10.155 (class, the radius constructor, the size, 0xf0)
class hknpInplaceTriangleShape
{
public:
    hknpInplaceTriangleShape(float radius);

    unsigned char m_buffer[240];
};

// src: PDB 1.10.155 (struct, the members, reset)
struct hknpShapeKeyPath
{
    __forceinline void reset()
    {
        m_key = 0xffffffff;
        m_size = 0;
    }

    unsigned int m_key;
    int m_size;
};

// src: PDB 1.10.155 (struct, the tag path entry)
struct hknpShapeTagPathEntry
{
    unsigned short m_shapeTag;
    unsigned char unknown002[0x6];
    const hknpShape* m_parentShape;
    unsigned int m_shapeKey;
    unsigned int unknown014[0x1];
    const hknpShape* m_shape;
};

// src: PDB 1.10.155 (enum hknpShapeCollector::Flags, struct, the constructor, reset and prepareShape with their parameters, the members at their offsets, the size, 0xc50)
struct hknpShapeCollector
{
    enum Flags
    {
        TRANSFORM_IS_IDENTITY = 1,
        TRANSFORM_MODIFIED = 2,
        ROTATION_IS_IDENTITY = 4,
        COLLECTOR_HAS_BEEN_RESET = 8,
        COLLECTOR_STORES_TRIANGLES = 0x10
    };

    hknpShapeCollector(hknpTriangleShape* triangleShapePrototype) : m_triangleShapePrototype(triangleShapePrototype)
    {
        m_parentShapeKeyPath.reset();
        m_shapeTagPath.clear();
    }

    __forceinline void reset(const hkTransformf& transform, int numTriangles)
    {
        m_transformOut = transform;
        m_scaleOut.setConstant<HK_QUADREAL_1>();
        m_shapeOut = 0;
        m_parentShape = 0;
        m_parentShapeKeyPath.reset();
        m_shapeTagPath.clear();
        m_flags = COLLECTOR_HAS_BEEN_RESET;
        if (transform.getRotation().isApproximatelyEqualSimd(hkRotationf::getIdentity(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
        {
            m_flags |= ROTATION_IS_IDENTITY;
            hkVector4f translation;
            translation.setSub(transform.getTranslation(), hkVector4f::getZero());
            translation.setAbs(translation);
            if (translation.lessEqual(hkVector4f::getConstant<HK_QUADREAL_EPS>()).allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
                m_flags |= TRANSFORM_IS_IDENTITY;
        }
        for (int i = 0; i < numTriangles; ++i)
            m_shapeTags[i] = 0xffff;
    }

    __forceinline void prepareShape(int index)
    {
        if ((m_flags & COLLECTOR_STORES_TRIANGLES) != 0)
        {
            const unsigned short triangleFlags = m_trianglesFlags[index];
            hknpTriangleShape* triangleShape = m_triangleShapePrototype;
            triangleShape->_setVertices(m_vertices[index * 4], m_vertices[index * 4 + 1], m_vertices[index * 4 + 2], m_vertices[index * 4 + 3]);
            triangleShape->m_flags = triangleFlags;
            triangleShape->m_convexRadius = m_convexRadius;
            triangleShape->m_userData = m_parentShape->m_userData;
            if ((triangleFlags & hknpShape::IS_QUAD_SHAPE) == 0)
            {
                hkcdVertex* vertices = triangleShape->m_vertices.begin();
                vertices[3] = vertices[0];
            }
            m_shapeOut = triangleShape;
            m_shapeTagOut = m_shapeTags[index];
        }
        else
        {
            m_shapeTagOut = m_shapeTags[0];
        }
    }

    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    unsigned int m_flags;
    const hknpShape* m_shapeOut;
    unsigned short m_shapeTagOut;
    unsigned short unknown062[0x3];
    hknpTriangleShape* m_triangleShapePrototype;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_parentShapeKeyPath;
    hkFixedInplaceArray<hknpShapeTagPathEntry, 8> m_shapeTagPath;
    hkVector4f m_vertices[40];
    unsigned short m_shapeTags[10];
    unsigned short m_trianglesFlags[10];
    float m_convexRadius;
    unsigned char unknown43c[0x4];
    unsigned char m_shapeBuffer[2048];
    int m_debugNumShapesStored;
    unsigned char unknownc44[0xc];
};

// src: PDB 1.10.155 (struct, the base, the default constructor, the member at its offset, the size, 0xd40)
struct hknpShapeCollectorWithInplaceTriangle : hknpShapeCollector
{
    hknpShapeCollectorWithInplaceTriangle() : hknpShapeCollector(reinterpret_cast<hknpTriangleShape*>(&m_inplaceTriangleShape)), m_inplaceTriangleShape(0.01f) {}

    hknpInplaceTriangleShape m_inplaceTriangleShape;
};

// src: PDB 1.10.155 (class, the base, the members used at their offsets, getBodyUnchecked with its parameter, the size, 0x6d0)
class hknpWorld : public hkReferencedObject
{
public:
    hknpBodyManager m_bodyManager;
    unsigned char unknown0d8[0x690 - 0xd8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
    unsigned char unknown6c8[0x8];

    __forceinline const hknpBody& getBodyUnchecked(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> accessor(m_threadSafetyCheck);
        return m_bodyManager.getBody(bodyId);
    }
};

// src: PDB 1.10.155 (class, the base, the member at its offset, the size, 0x730)
class hknpBSWorld : public hknpWorld
{
public:
    unsigned char unknown6d0[0x730 - 0x6d0];
};

// src: PDB 1.10.155 (class, the static GetDotProductAgainstShape with its parameters)
class hknpBackfaceCollisionModifier
{
public:
    static hkSimdFloat32 GetDotProductAgainstShape(const hknpTriangleShape& shape, const hkRotationf& rotation, const hkVector4f& normal);
};

// src: PDB 1.10.155 (class, the base, the member at its offset, the size, 0x180, AccessNPWorld)
class bhkWorld
{
public:
    unsigned char unknown000[0x60];
    hkRefPtr<hknpBSWorld> spWorldNP;
    unsigned char unknown068[0x180 - 0x68];

    hknpBSWorld* AccessNPWorld() const;
};

// src: PC_PDB_2019 0x141d8d220 (function name and the locals)
namespace bhkUtilFunctions
{
bool IsRaycastResultBackfaceHit(const hknpRayCastQueryResult& arResult, const bhkWorld& arWorld)
{
    const hknpBody& body = arWorld.spWorldNP->getBodyUnchecked(arResult.getBodyId()); // the hit body, read again for its transform after the leaf-shape call
    const hknpCompositeShape* compositeShape = body.m_shape->asCompositeShape(); // the hit body's composite shape, read again as the leaf-shape receiver
    bool isInsideHit = ((arResult.m_hitResult.val() >> 2) & 1) != 0;
    bool isBackfaceHit = false; // the accumulator returned together with the inside-hit flag
    if (!isInsideHit && compositeShape && arResult.getShapeKey() != 0xffffffff)
    {
        hknpShapeCollectorWithInplaceTriangle leafShapeCollector;
        leafShapeCollector.reset(hkTransformf::getIdentity(), 10);

        unsigned int key = arResult.getShapeKey();
        compositeShape->getLeafShapes(&key, 1, &leafShapeCollector);

        if ((leafShapeCollector.m_flags & hknpShapeCollector::COLLECTOR_STORES_TRIANGLES) != 0)
        {
            if (!leafShapeCollector.m_shapeOut)
                leafShapeCollector.prepareShape(0);

            hkSimdFloat32 fdot = hknpBackfaceCollisionModifier::GetDotProductAgainstShape(
                *static_cast<const hknpTriangleShape*>(leafShapeCollector.m_shapeOut), body.m_transform.getRotation(), arResult.getSurfaceNormal());
            isBackfaceHit = (fdot < hkSimdFloat32(0.0f));
        }
    }
    return isBackfaceHit || isInsideHit;
}
}
}   // namespace f4m_141d8d220
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141d8d5e0
#pragma push_macro("g_vectorfConstants")
namespace f4m_141d8d5e0 {
#define g_vectorfConstants DAT_143828450

struct hknpShapeCollector;
struct hknpShapeKeyIteratorState;

typedef hkUint32 hknpShapeKey;

struct hknpShapeKeyPath {
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}
    void reset() {
        m_key = 0xffffffff;
        m_size = 0;
    }
    hknpShapeKey m_key;
    int m_size;
};

template <class T> class hkRelArray {
public:
    T *begin() { return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset); }
    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject {
public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual int getNextShapeKeys(hknpShapeKey *keysOut, int maxKeys, hknpShapeKey previousKey,
                                 hknpShapeKeyIteratorState *state) const;
    virtual int getLeafShapes(const hknpShapeKey *keys, int numKeys,
                              hknpShapeCollector *collector) const;

    enum Flags { IS_COMPOSITE = 4 };
    hkFlags<Flags, hkUint16> m_flags;
    hkReal m_convexRadius;
    hkUlong m_userData;
    void *m_properties;

    hkUlong getUserData() const { return m_userData; }
};

class hknpTriangleShape : public hknpShape {
public:
    hkVector4f *getVertices() { return m_vertices.begin(); }
    hkVector4f *getPlanes() { return m_planes.begin(); }

    __forceinline static void buildPlane(hkVector4f &plane, const hkVector4f &a,
                                         const hkVector4f &b, const hkVector4f &c) {
        hkVector4f normal;
        hkVector4Util::setNormalOfTriangle(normal, a, b, c);
        const hkSimdFloat32 invLength = normal.lengthInverse<3>();
        plane.setXYZ_W(normal, -a.dot<3>(normal));
        plane.mul(invLength);
    }

    __forceinline void _setVertices(const hkVector4f &a, const hkVector4f &b, const hkVector4f &c,
                                    const hkVector4f &d) {
        hkVector4f *vertices = getVertices();
        hkVector4f *planes = getPlanes();
        hkVector4f plane;
        buildPlane(plane, a, b, c);
        vertices[0] = a;
        vertices[1] = b;
        vertices[2] = c;
        vertices[3] = d;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(3);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }

    char m_convexData[8];
    hkRelArray<hkVector4f> m_vertices;
    char m_polytopeData[0xc];
    hkRelArray<hkVector4f> m_planes;
};

class hknpInplaceTriangleShape {
public:
    hknpInplaceTriangleShape(hkReal radius);
    __declspec(align(16)) hkUint8 m_buffer[0xf0];
};

struct hknpShapeCollector {
    enum Flags { IS_IDENTITY = 1, ROTATION_IDENTITY = 4, SCALE_IDENTITY = 8, TRIANGLES = 0x10 };

    hknpShapeCollector(hknpTriangleShape *prototype)
        : m_triangleShapePrototype(prototype), m_numShapeTags(0) {}

    __forceinline void reset(const hkTransformf &transform, int numShapes) {
        m_shapeOut = 0;
        m_parentShape = 0;
        m_parentShapeKeyPath.reset();
        m_transformOut = transform;
        m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
        m_numShapeTags = 0;
        m_flags.setAll(SCALE_IDENTITY);
        if (transform.getRotation().isApproximatelyEqualSimd(
                hkRotationf::getIdentity(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
            m_flags.orWith(ROTATION_IDENTITY);
            if (transform.getTranslation().allEqual<3>(
                    hkVector4f::getConstant<HK_QUADREAL_0>(),
                    hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
                m_flags.orWith(IS_IDENTITY);
            }
        }
        for (int i = 0; i < numShapes; ++i) {
            m_shapeTags[i] = 0xffff;
        }
    }

    __forceinline void prepareShape(int index) {
        if (m_flags.anyIsSet(TRIANGLES)) {
            hknpTriangleShape *triangle = m_triangleShapePrototype;
            const hkUint16 triangleFlags = m_trianglesFlags[index];
            triangle->_setVertices(m_vertices[index * 4], m_vertices[index * 4 + 1],
                                   m_vertices[index * 4 + 2], m_vertices[index * 4 + 3]);
            triangle->m_flags.setAll(triangleFlags);
            triangle->m_convexRadius = m_convexRadius;
            triangle->m_userData = m_parentShape->getUserData();
            if (!(triangleFlags & 0x1000)) {
                hkVector4f *vertices = triangle->getVertices();
                vertices[3] = vertices[0];
            }
            m_shapeOut = triangle;
        }
        m_shapeTagOut = m_shapeTags[index];
    }

    bool hasShape() const { return m_shapeOut != 0; }

    __forceinline const hknpShape *getShape(int index) {
        if (!hasShape()) {
            prepareShape(index);
        }
        return m_shapeOut;
    }

    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    hkFlags<Flags, hkUint32> m_flags;
    const hknpShape *m_shapeOut;
    hkUint16 m_shapeTagOut;
    hknpTriangleShape *m_triangleShapePrototype;
    const hknpShape *m_parentShape;
    hknpShapeKeyPath m_parentShapeKeyPath;
    char m_shapeTagPath[0x100];
    int m_numShapeTags;
    hkVector4f m_vertices[40];
    hkUint16 m_shapeTags[10];
    hkUint16 m_trianglesFlags[10];
    hkReal m_convexRadius;
    __declspec(align(16)) hkUint8 m_shapeBuffer[2048];
    int m_debugNumShapesStored;
};

struct hknpShapeCollectorWithInplaceTriangle : hknpShapeCollector {
    hknpShapeCollectorWithInplaceTriangle()
        : hknpShapeCollector(reinterpret_cast<hknpTriangleShape *>(&m_inplaceTriangle)),
          m_inplaceTriangle(0.01f) {}
    hknpInplaceTriangleShape m_inplaceTriangle;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
};
struct hknpBody {
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const hknpShape *m_shape;
    char boundsAndMotion[0x90 - 0x50];
};
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};
struct hknpBodyManager {
    char bodyPoolState[0x10];
    hkArray<hknpBody> m_bodies;
};
class hknpWorld : public hkReferencedObject {
public:
    hknpBodyManager m_bodyManager;
    char simulationState[0x690 - sizeof(hkReferencedObject) - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    struct ReadAccess {
        hknpThreadSafetyCheck &check;
        __forceinline ReadAccess(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
        __forceinline ~ReadAccess() { check.releaseReadAccess(); }
    };
    __forceinline const hknpBody &getBody(hknpBodyId aBodyId) const {
        ReadAccess access(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[int(aBodyId.value())];
    }
};
class hknpBSWorld : public hknpWorld {};
class bhkWorld {
public:
    char worldState[0x60];
    hkRefPtr<hknpBSWorld> spWorldNP;
    hknpWorld *GetWorldNP() const { return spWorldNP.val(); }
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hkUint16 m_shapeMaterialId;
        hkPadSpu<hknpShapeKey> m_shapeKey;
        hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUlong> m_shapeUserData;
    };

    hkVector4f m_position, m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo, m_hitBodyInfo;
    int m_queryType;
    const hkVector4f &getNormal() const { return m_normal; }
};

struct hknpShapeCastQueryResult : hknpCollisionResult {};

class hknpBackfaceCollisionModifier {
public:
    static hkSimdFloat32 GetDotProductAgainstShape(const hknpTriangleShape &arTri,
                                                   const hkRotationf &arTriRot,
                                                   const hkVector4f &arContactNormWS);
};

namespace bhkUtilFunctions {
// src: PC_PDB_2019 0x141d8d5e0
bool IsShapecastResultBackfaceHit(const hknpShapeCastQueryResult &arResult,
                                  const bhkWorld &arWorld) {
    const hknpBody &body = arWorld.GetWorldNP()->getBody(arResult.m_hitBodyInfo.m_bodyId);
    const hknpShape *shape = body.m_shape;
    bool result;
    if (shape->m_flags.anyIsSet(hknpShape::IS_COMPOSITE) &&
        arResult.m_hitBodyInfo.m_shapeKey.val() != 0xffffffff) {

        hknpShapeCollectorWithInplaceTriangle leafShapeCollector;
        leafShapeCollector.reset(hkTransformf::getIdentity(), 10);
        hknpShapeKey key = arResult.m_hitBodyInfo.m_shapeKey.val();
        shape->getLeafShapes(&key, 1, &leafShapeCollector);
        if (leafShapeCollector.m_flags.anyIsSet(hknpShapeCollector::TRIANGLES)) {

            const hknpTriangleShape *triangle =
                static_cast<const hknpTriangleShape *>(leafShapeCollector.getShape(0));
            hkSimdFloat32 fdot = hknpBackfaceCollisionModifier::GetDotProductAgainstShape(
                *triangle, body.m_transform.getRotation(), arResult.getNormal());
            result = fdot.isLessZero() != 0;
        } else {
            result = false;
        }
    } else {
        result = false;
    }
    return result;
}
} // namespace bhkUtilFunctions
}   // namespace f4m_141d8d5e0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141d8da30
namespace f4m_141d8da30 {
void FUN_141d92520(void* object, const uint32_t* value);

// Hands a local copy of the 32-bit value, by address, to FUN_141d92520.
void FUN_141d8da30(void* object, uint32_t value)
{
    uint32_t copy = value;
    FUN_141d92520(object, &copy);
}
}   // namespace f4m_141d8da30

// @f4 0x141d8da50
namespace f4m_141d8da50 {
struct Pair_141d8da50
{
    uint32_t first;
    uint32_t second;
};

void FUN_141d92360(void* self, Pair_141d8da50* pair);

void FUN_141d8da50(void* self, uint32_t first, uint32_t second)
{
    if (first || second)
    {
        Pair_141d8da50 pair;
        pair.first = first;
        pair.second = second;
        FUN_141d92360(self, &pair);
    }
}
}   // namespace f4m_141d8da50

// @f4 0x141d8da80
namespace f4m_141d8da80 {
struct Pair_141d8da80 {
    uint32_t value;
    bool flag;
};

void FUN_141d926d0(void* object, const Pair_141d8da80* pair);

// Hands the value and the flag, packed in a local pair, to FUN_141d926d0.
void FUN_141d8da80(void* object, uint32_t value, bool flag)
{
    Pair_141d8da80 pair;
    pair.value = value;
    pair.flag = flag;
    FUN_141d926d0(object, &pair);
}
}   // namespace f4m_141d8da80

// @f4 0x141d8dab0
namespace f4m_141d8dab0 {
void FUN_141d91fe0(void* object, const float* value);

// Hands a local copy of a positive value, by address, to FUN_141d91fe0; ignores values that are not positive.
void FUN_141d8dab0(void* object, float value)
{
    if (value > 0.0f) {
        float copy = value;
        FUN_141d91fe0(object, &copy);
    }
}
}   // namespace f4m_141d8dab0

// @f4 0x141d8dae0
namespace f4m_141d8dae0 {
struct Lock_141d8dae0 {
    void FUN_1414b2500() throw();
    void FUN_1414b2640() throw();
};

struct Guard_141d8dae0 {
    explicit Guard_141d8dae0(Lock_141d8dae0* l) throw() : lock(l) { lock->FUN_1414b2500(); }
    ~Guard_141d8dae0() throw() { lock->FUN_1414b2640(); }
    Lock_141d8dae0* lock;
};

struct Entry_141d8dae0 {
    char pad00[0x40];
    uint32_t flags;             // 0x40
    char pad44[0x68 - 0x44];
    uint32_t value;             // 0x68
    char pad6c[0x90 - 0x6c];
};

struct Index_141d8dae0 {
    int v;
};

struct Items_141d8dae0 {
    void* data;
    uint32_t size;
};

struct World_141d8dae0 {
    char pad00[0x20];
    Entry_141d8dae0* entries;   // 0x20
    char pad28[0x690 - 0x28];
    Lock_141d8dae0 lock;        // 0x690

    void FUN_141d8dae0(Index_141d8dae0 index, Items_141d8dae0* items);
};

void FUN_141d6d830(World_141d8dae0* w, int index, void* data, uint32_t size, int mode);
float FUN_141d8dbc0(World_141d8dae0* w, int index);
void FUN_1414bff50(World_141d8dae0* w, uint32_t value, int arg);
void FUN_141d6d630(World_141d8dae0* w, int index, float v);

void World_141d8dae0::FUN_141d8dae0(Index_141d8dae0 idx, Items_141d8dae0* items) {
    if (items->size == 0)
        return;
    FUN_141d6d830(this, idx.v, items->data, items->size, 2);
    Entry_141d8dae0* e;
    {
        Guard_141d8dae0 g(&lock);
        e = &entries[idx.v];
    }
    if (e->flags & 5)
        return;
    float v = FUN_141d8dbc0(this, idx.v);
    Entry_141d8dae0* e2;
    {
        Guard_141d8dae0 g(&lock);
        e2 = &entries[idx.v];
    }
    FUN_1414bff50(this, e2->value, 0);
    FUN_141d6d630(this, idx.v, v);
}
}   // namespace f4m_141d8dae0

// @f4 0x141d8dbc0
namespace f4m_141d8dbc0 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpAutoReadAccess
{
public:
    explicit hknpAutoReadAccess(hknpThreadSafetyCheck* c) : check(c) { check->acquireReadAccess(); }
    ~hknpAutoReadAccess() { check->releaseReadAccess(); }
    hknpThreadSafetyCheck* check;
};

struct hknpBodyId
{
    int m_value;
};

class hknpBody
{
public:
    char pad00[0x64];
    hknpBodyId m_nextAttachedBodyId;    // 0x64
    int m_motionId;                     // 0x68
    char pad6c[0x90 - 0x6c];
};

class hknpMotion
{
public:
    char pad00[0x28];
    hknpBodyId m_firstAttachedBodyId;   // 0x28
    char pad2c[0x80 - 0x2c];
};

class hknpBSWorld
{
public:
    char pad00[0x20];
    hknpBody* m_bodies;                 // 0x20
    char pad28[0xe0 - 0x28];
    hknpMotion* m_motions;              // 0xe0
    char padE8[0x690 - 0xe8];
    hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690

    const hknpBody& getBody(const hknpBodyId& id) const
    {
        hknpAutoReadAccess access(const_cast<hknpThreadSafetyCheck*>(&m_threadSafetyCheck));
        return m_bodies[id.m_value];
    }
    const hknpBody& getBodyById(hknpBodyId id) const
    {
        hknpAutoReadAccess access(const_cast<hknpThreadSafetyCheck*>(&m_threadSafetyCheck));
        return m_bodies[id.m_value];
    }
    const hknpMotion& getMotion(int motionId) const
    {
        hknpAutoReadAccess access(const_cast<hknpThreadSafetyCheck*>(&m_threadSafetyCheck));
        return m_motions[motionId];
    }
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBSWorld* world, const hknpBodyId& bodyId);
    float GetMassFromSystemData() const;
};

namespace bhkUtilFunctions {

// src: PC_PDB_2019 0x141d8dbc0
float ComputeAttachedBodySystemMass(const hknpBSWorld& arPhysicsWorld, hknpBodyId aBodyId)
{
    float mass = 0.0f;
    const hknpBody* pBody = &arPhysicsWorld.getBody(aBodyId);
    const hknpMotion* pMotion = &arPhysicsWorld.getMotion(pBody->m_motionId);
    hknpBodyId firstBodyId = pMotion->m_firstAttachedBodyId;
    hknpBodyId attachedBodyId = firstBodyId;
    do
    {
        const bhkNPCollisionObject* pCollisionObject = bhkNPCollisionObject::Getbhk(&arPhysicsWorld, attachedBodyId);
        if (pCollisionObject)
            mass += pCollisionObject->GetMassFromSystemData();
        pBody = &arPhysicsWorld.getBodyById(attachedBodyId);
        attachedBodyId = pBody->m_nextAttachedBodyId;
    } while (attachedBodyId.m_value != firstBodyId.m_value);
    return mass;
}

}
}   // namespace f4m_141d8dbc0
