// src/f4staging/f4blk_141640000_d_f4_mhkvolatile.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKVOLATILE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14164d170
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
namespace f4m_14164d170 {
#define HKVOLATILE_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14164d170. Partial type views, enum names inferred.
struct hkStridedVertices {
    const float* m_vertices;
    int m_numVertices, m_striding;
    __forceinline void read(int i, hkVector4f& v) const {
        const float* p = hkAddByteOffsetConst(m_vertices, i*m_striding);
        v.set(p[0],p[1],p[2],m_striding >= 16 ? p[3] : 0.f);
    }
};
struct hkDiagonalizedMassProperties {
    float m_volume, m_mass;
    unsigned char m_padding[8];
    hkVector4f m_centerOfMass, m_inertiaTensor;
    hkQuaternionf m_majorAxisSpace;
};
class hkCompressedMassProperties {
public:
    hkPackedVector3 m_centerOfMass, m_inertia;
    hkPackedUnitVector<4> m_majorAxisSpace;
    float m_mass, m_volume;
    void pack(const hkDiagonalizedMassProperties&);
};
class hknpShapeMassProperties : public hkReferencedObject {
public:
    hkCompressedMassProperties m_compressedMassProperties;
    virtual ~hknpShapeMassProperties();
};
class hkRefCountedProperties {
public:
    struct Entry {
        hkRefPtr<hkReferencedObject> m_object;
        hkUint16 m_key, m_flags;
    };
    hkArray<Entry> m_entries;
    enum ReferenceCountHandling { INCREMENT = 0 };
    hkRefCountedProperties();
    __forceinline void* operator new(hk_size_t size) {
        return hkMemoryRouter::getInstance().heap().blockAlloc(int(size));
    }
    __forceinline void operator delete(void* ptr) {
        hkMemoryRouter::getInstance().heap().blockFree(ptr,sizeof(hkRefCountedProperties));
    }
    hkReferencedObject* accessProperty(hkUint16 key) const;
    __forceinline void addProperty(hkUint16 key,hkReferencedObject* obj) {
        addPropertyInternal(key,obj,INCREMENT);
    }
protected:
    void addPropertyInternal(hkUint16,hkReferencedObject*,ReferenceCountHandling);
};
class hknpShape : public hkReferencedObject {
public:
    struct MassConfig {
        enum Quality { DEFAULT_QUALITY };
        Quality m_quality;
        float m_inertiaFactor, m_massOrNegativeDensity;
    };
    enum FlagsEnum { CONVEX_FLAG = 1, SINGLE_VERTEX = 16 };
    hkFlags<FlagsEnum,hkUint16> m_flags;
    hkUint8 m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    hkUint64 pad28;
    __forceinline hknpShape(float radius) : m_properties(0) {
        m_flags.setAll(CONVEX_FLAG);
        m_numShapeKeyBits = 0;
        m_dispatchType = 1;
        m_convexRadius = radius;
        m_userData = 0;
    }
    __forceinline hkReferencedObject* getProperty(hkUint16 key) const {
        if (!m_properties) return 0;
        return m_properties->accessProperty(key);
    }
    __forceinline void setMass(const MassConfig& config) {
        hkDiagonalizedMassProperties properties;
        // src: 0x1416511d0 and hknpConvexShape virtual table, slot 27.
        typedef void (*BuildMassProperties)(const hknpShape*,const MassConfig&,hkDiagonalizedMassProperties&);
        (*reinterpret_cast<BuildMassProperties**>(this))[27](this,config,properties);
        const hkUint16 key = 0xf100;
        hkReferencedObject* old = getProperty(key);
        hknpShapeMassProperties* prop = old ? (hknpShapeMassProperties*)old : new hknpShapeMassProperties;
        prop->m_compressedMassProperties.pack(properties);
        if (!m_properties) m_properties = new hkRefCountedProperties;
        m_properties->addProperty(key,prop);
        if (!old) prop->removeReference();
    }
};
template<class T> class hkRelArray {
public:
    hkUint16 m_size, m_offset;
    __forceinline T* begin() { return reinterpret_cast<T*>(reinterpret_cast<char*>(this)+m_offset); }
};
class hkcdVertex : public hkVector4f {};
class __declspec(align(16)) hknpConvexShape : public hknpShape {
public:
    struct BuildConfig {
        float m_simplificationTolerance;
        hkBool m_shrinkByRadius;
        float m_featurePreservationFactor;
        hkBool m_buildFaces, m_buildMassProperties;
        MassConfig m_massConfig;
        hkTransformf* m_extraTransform;
        unsigned m_sizeOfBaseClass, m_maxNumVertices;
        hkBool m_checkForDegenerateFaces, m_verbose;
    };
    hkRelArray<hkcdVertex> m_vertices;
    __forceinline hknpConvexShape(int n,float radius,int base) : hknpShape(radius) {
        m_vertices.m_offset = hkUint16(((base+15)&~15) - 48);
        m_vertices.m_size = hkUint16(n);
    }
    virtual ~hknpConvexShape();
    static hknpConvexShape* createFromVertices(const hkStridedVertices&,float,const BuildConfig&);
};
class hknpConvexPolytopeShape : public hknpConvexShape {
    friend class hknpConvexShape;
    static hknpConvexPolytopeShape* createFromVerticesInternal(const hkStridedVertices&,float,const BuildConfig&);
};
class hknpSphereShape : public hknpConvexShape {
public:
    static hknpSphereShape* createSphereShape(const hkVector4f&,float);
};
class hknpCapsuleShape : public hknpConvexPolytopeShape {
public:
    static hknpCapsuleShape* createCapsuleShape(const hkVector4f&,const hkVector4f&,float);
};
class hknpTriangleShape : public hknpConvexPolytopeShape {
public:
    static hknpTriangleShape* createEmptyTriangleShape(float);
    void setVertices(const hkVector4f&,const hkVector4f&,const hkVector4f&);
};
static_assert(sizeof(hknpShape)==48, "base");
static_assert(sizeof(hknpConvexShape)==64, "convex");
static_assert(sizeof(hknpConvexShape::BuildConfig)==56 && sizeof(hknpShapeMassProperties)==48, "properties");

hknpConvexShape* hknpConvexShape::createFromVertices(const hkStridedVertices& verticesIn,float radius,const BuildConfig& config0)
{
    BuildConfig config = config0;
    if (config.m_extraTransform) {
        hkArray<hkVector4f> transformedVertices(verticesIn.m_numVertices);
        for (int i=0; i<verticesIn.m_numVertices; ++i) {
            hkVector4f& v = transformedVertices[i];
            verticesIn.read(i,v);
            v.setTransformedPos(*config.m_extraTransform,v);
        }
        config.m_extraTransform = 0;
        hkStridedVertices points = {reinterpret_cast<const float*>(transformedVertices.begin()),transformedVertices.getSize(),16};
        return createFromVertices(points,radius,config);
    }
    if (config.m_buildFaces) {
        hknpConvexShape* shape = 0;
        switch (verticesIn.m_numVertices) {
        case 1: {
            hkVector4f center;
            verticesIn.read(0,center);
            shape = hknpSphereShape::createSphereShape(center,radius);
            if (shape && config.m_buildMassProperties) shape->setMass(config.m_massConfig);
            break;
        }
        case 2: {
            hkVector4f posA,posB;
            verticesIn.read(0,posA);
            verticesIn.read(1,posB);
            shape = hknpCapsuleShape::createCapsuleShape(posA,posB,radius);
            if (shape && config.m_buildMassProperties) shape->setMass(config.m_massConfig);
            break;
        }
        case 3: {
            hkVector4f a,b,c;
            verticesIn.read(0,a);
            verticesIn.read(1,b);
            verticesIn.read(2,c);
            hknpTriangleShape* tri = hknpTriangleShape::createEmptyTriangleShape(radius);
            tri->setVertices(a,b,c);
            shape = tri;
            if (shape && config.m_buildMassProperties) shape->setMass(config.m_massConfig);
            break;
        }
        default:
            shape = hknpConvexPolytopeShape::createFromVerticesInternal(verticesIn,radius,config);
            break;
        }
        if (shape) return shape;
    }

    config.m_sizeOfBaseClass = sizeof(hknpConvexShape);
    const int capacity = (verticesIn.m_numVertices + 3) & ~3;
    const int blockBytes = (64*(capacity >> 2) + 15) & ~15;
    const int bytes = (blockBytes + config.m_sizeOfBaseClass) & ~15;
    void* mem = hkMemoryRouter::getInstance().heap().blockAlloc(bytes);
    hknpConvexShape* shape = new (mem) hknpConvexShape(capacity,radius,config.m_sizeOfBaseClass);
    shape->setMemorySizeAndFlags(bytes);
    if (verticesIn.m_numVertices == 1)
        shape->m_flags.orWith(SINGLE_VERTEX);

    hkcdVertex* vertices = shape->m_vertices.begin();
    const float* p = verticesIn.m_vertices;
    int i = 0;
    for (; i<verticesIn.m_numVertices; ++i) {
        vertices[i].load<3,HK_IO_NATIVE_ALIGNED>(p);
        vertices[i].setInt24W(i);
        p = hkAddByteOffsetConst(p,verticesIn.m_striding);
    }
    while (i&3)
        vertices[i++] = vertices[verticesIn.m_numVertices-1];
    if (config.m_buildMassProperties)
        shape->setMass(config.m_massConfig);
    return shape;
}
}   // namespace f4m_14164d170
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
