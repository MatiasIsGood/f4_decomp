// src/f4staging/f4blk_140820000_b_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "NiPoint2.h"
#include "Setting.h"
#include "hkPlanarPrelude.h"

// @f4 0x14082ba50
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14082ba50 {
#define HK_DISABLE_MATH_CONSTRUCTORS
namespace hknpCollisionDispatchType {
enum Enum { CONVEX = 1 };
}
class __declspec(align(16)) hknpShape : public hkReferencedObject {
  public:
    enum FlagsEnum { ConvexShape = 1, SinglePointManifold = 16, SmallFaceIndices = 256 };
    struct Header {
        hkUint16 m_flags;
        hkUint8 m_numShapeKeyBits;
        hkUint8 m_dispatchType;
    };
    // The base initializes the whole dispatch word. The sphere replaces just the flag bits.
    union {
        Header m_header;
        hkUint32 m_shapeInfo;
    };
    hkReal m_convexRadius;
    hkUlong m_userData;
    class hkRefCountedProperties *m_properties;
    hknpShape(hknpCollisionDispatchType::Enum dispatchType, float radius) : m_convexRadius(radius) {
        m_shapeInfo = ConvexShape | (static_cast<hkUint32>(dispatchType) << 24);
        m_properties = 0;
        m_userData = 0;
    }
};
template <class T> struct hkRelArray {
    hkUint16 m_size, m_offset;
    T *begin() { return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset); }
};
class hkcdVertex : public hkVector4f {
  public:
    void setPosition(const hkVector4f &pos) { hkVector4f::operator=(pos); }
    void setId(int id) { setInt24W(id); }
};
class hknpConvexShape : public hknpShape {
  public:
    __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
    hknpConvexShape(int numVertices, float radius) : hknpShape(hknpCollisionDispatchType::CONVEX, radius) {
        m_vertices.m_offset = static_cast<hkUint16>(hkGetByteOffset(&m_vertices, this + 1));
        m_vertices.m_size = static_cast<hkUint16>(numVertices);
    }
    hkcdVertex *getVertices() { return m_vertices.begin(); }
};
class hknpSphereShape : public hknpConvexShape {
  public:
    hknpSphereShape(const hkVector4f &center, float radius) : hknpConvexShape(4, radius) {
        m_header.m_flags = ConvexShape | SinglePointManifold | SmallFaceIndices;
        hkcdVertex *v = getVertices();
        v[0].setPosition(center);
        v[1].setPosition(center);
        v[2].setPosition(center);
        v[3].setPosition(center);
        v[0].setId(0);
        v[1].setId(0);
        v[2].setId(0);
        v[3].setId(0);
    }
    static __forceinline hknpSphereShape *createInPlace(const hkVector4f &center, float radius,
                                                        unsigned char *buffer, int bufferSize) {
        hknpSphereShape *sphere = new (buffer) hknpSphereShape(center, radius);
        sphere->setMemorySizeAndFlags(0);
        return sphere;
    }
};
struct bhkCollisionQueryResultHandle {
    unsigned __int64 ullData;
    bhkCollisionQueryResultHandle() : ullData(~0ull) {}
};
extern const NiPoint2 DAT_145c08fd8;
namespace BSSpring {
template <class T> struct SpringState {
    T position, velocity;
    float scale;
    SpringState() : position(DAT_145c08fd8), velocity(DAT_145c08fd8), scale(1.0f) {}
    void Reset() {
        position = DAT_145c08fd8;
        velocity = DAT_145c08fd8;
        scale = 1.0f;
    }
};
} // namespace BSSpring
class CFilter {
  public:
    union {
        unsigned value;
        struct {
            unsigned short layer, group;
        };
    };
    CFilter() {}
    explicit CFilter(unsigned data) : value(data) {}
};
class Actor;
// The member call passes the actor first and the filter result address second.
extern CFilter *FUN_140d961b0(const Actor *actor, CFilter *result);
extern Actor *DAT_145aa4388;
extern const float DAT_14374c508;
static const float DAT_145a58970 = 1.0f / DAT_14374c508;
extern SettingT<INISettingCollection> fCameraCollisionRigSphereRadius;
class CameraCollisionRigImpl {
  public:
    __declspec(align(16)) unsigned char QueryShapeBuffer[256];
    bhkCollisionQueryResultHandle SampleQueries[4][5];
    float SampleHitFractions[4][5];
    BSSpring::SpringState<NiPoint2> AdjustmentSpring;
    CFilter QueryFilter;
    hknpSphereShape *pQueryShape;
    float fSphereRadius;
    enum SAMPLE_STATE { Idle };
    SAMPLE_STATE eSampleState;
    CameraCollisionRigImpl();
};
// src: PC_PDB_2019 0x14082ba50
CameraCollisionRigImpl::CameraCollisionRigImpl() : QueryFilter(0), eSampleState(Idle) {
    fSphereRadius = fCameraCollisionRigSphereRadius.Float();
    pQueryShape = hknpSphereShape::createInPlace(hkVector4f::getZero(), fSphereRadius * DAT_145a58970,
                                                 QueryShapeBuffer, sizeof(QueryShapeBuffer));
    AdjustmentSpring.Reset();
    CFilter filter;
    QueryFilter.value = (static_cast<unsigned>(FUN_140d961b0(DAT_145aa4388, &filter)->group) << 16) | 0x27;
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 5; ++j) {
            SampleQueries[i][j].ullData = ~0ull;
            SampleHitFractions[i][j] = -1.0f;
        }
    }
}
}   // namespace f4m_14082ba50
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
