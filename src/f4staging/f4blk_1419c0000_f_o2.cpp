// src/f4staging/f4blk_1419c0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x1419cf0f0
namespace f4m_1419cf0f0 {
// src: PC_PDB_2019 0x1419cf0f0

// Colour values of the engine: the channels pack into one 32-bit colour.
class hkColor
{
public:
    static unsigned int rgbFromChars(unsigned char red, unsigned char green, unsigned char blue,
                                     unsigned char alpha);
};

// Packs four channels into a colour, the alpha channel first.
unsigned int hkColor::rgbFromChars(unsigned char red, unsigned char green, unsigned char blue,
                                   unsigned char alpha)
{
    return (static_cast<unsigned int>(alpha) << 24) + (static_cast<unsigned int>(red) << 16) +
           (static_cast<unsigned int>(green) << 8) + blue;
}
}   // namespace f4m_1419cf0f0

// @f4 0x1419cf120
namespace f4m_1419cf120 {
class hkColor
{
public:
    static unsigned int rgbFromChars(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha);
    static unsigned int rgbFromFloats(float red, float green, float blue, float alpha);
};

// src: PC_PDB_2019 0x1419cf120
unsigned int hkColor::rgbFromFloats(float red, float green, float blue, float alpha)
{
    const hkUint8 redByte = static_cast<hkUint8>(hkMath::hkFloatToInt(red * 255.0f));
    const hkUint8 greenByte = static_cast<hkUint8>(hkMath::hkFloatToInt(green * 255.0f));
    const hkUint8 alphaByte = static_cast<hkUint8>(hkMath::hkFloatToInt(alpha * 255.0f));
    const hkUint8 blueByte = static_cast<hkUint8>(hkMath::hkFloatToInt(blue * 255.0f));
    return rgbFromChars(redByte, greenByte, blueByte, alphaByte);
}
}   // namespace f4m_1419cf120

// @f4 0x1419cf190
namespace f4m_1419cf190 {
__declspec(noalias) void _HSVtoRGB(float& red, float& green, float& blue, float hue, float saturation, float value);

class hkColor
{
public:
    static unsigned int rgbFromFloats(float red, float green, float blue, float alpha);
    static unsigned int rgbFromHSV(float hue, float saturation, float value, float alpha);
};

// src: PC_PDB_2019 0x1419cf190
unsigned int hkColor::rgbFromHSV(float hue, float saturation, float value, float alpha)
{
    float red, green, blue;
    _HSVtoRGB(red, green, blue, hue, saturation, value);
    return rgbFromFloats(red, green, blue, alpha);
}
}   // namespace f4m_1419cf190

// @f4 0x1419cf220
namespace f4m_1419cf220 {
// src: PC_PDB_2019 0x1419cf220

class hkPseudoRandomGenerator
{
public:
    unsigned int m_seed;
    unsigned int m_current;

    float getRandReal01();
};

class hkColor
{
public:
    static unsigned int rgbFromFloats(float r, float g, float b, float alpha);
    static unsigned int getRandomColor(hkPseudoRandomGenerator& rand);
};

unsigned int hkColor::getRandomColor(hkPseudoRandomGenerator& rand)
{
    float r = rand.getRandReal01();
    float g = rand.getRandReal01();
    float b = rand.getRandReal01();
    return rgbFromFloats(r, g, b, 1.0f);
}
}   // namespace f4m_1419cf220

// @f4 0x1419cf560
namespace f4m_1419cf560 {
float FUN_141891cc0();

float FUN_1419cf560(float a, float b, float c)
{
    float t = FUN_141891cc0();
    return b + t * (c - b);
}
}   // namespace f4m_1419cf560

// @f4 0x1419cf680
namespace f4m_1419cf680 {
// src: Havok 2014.1.0 SDK, Common/Visualize/hkDebugDisplayHandler.h, Common/Base/Math/Matrix/hkMatrix4f.h,
// Common/Base/Math/Vector/hkVector4f.h, Common/Base/Math/Types/Sse/hkSseMathTypes.h, Common/Base/Types/hkBaseTypes.h,
// Common/Base/Types/hkBaseDefs.h, Common/Base/Types/Color/hkColor.h, Common/Base/Types/Geometry/hkGeometry.h

typedef unsigned __int64 hkUlong;
typedef __m128 hkQuadFloat32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

class hkBool;
class hkTransformf;
class hkQsTransformf;
class hkDisplayGeometry;
template <typename T>
class hkArrayBase;

class hkColor
{
public:
    typedef unsigned int Argb;
};

struct hkGeometry
{
    enum GeometryType
    {
        GEOMETRY_STATIC,
        GEOMETRY_DYNAMIC_VERTICES,
    };
};

class hkVector4f
{
public:
    hkQuadFloat32 m_quad;
};

class hkMatrix4f
{
public:
    hkMatrix4f() {}

    // src: PC_PDB_2019 0x14197d8d0
    void set(const hkQsTransformf& qt);

    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler() {}

    virtual hkResult addGeometry(hkDisplayGeometry* geometry, hkUlong id, int tag, hkUlong shapeIdHint);
    virtual hkResult addGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, const hkTransformf& transform,
                                 hkUlong id, int tag, hkUlong shapeIdHint,
                                 hkGeometry::GeometryType createDyanamicGeometry) = 0;
    virtual hkResult addGeometryInstance(hkUlong origianalGeomId, const hkTransformf& transform, hkUlong id, int tag,
                                         hkUlong shapeIdHint) = 0;
    virtual hkResult setGeometryPickable(hkBool isPickable, hkUlong id, int tag) = 0;
    virtual hkResult setGeometryVisibility(int geometryIndex, bool isEnabled, hkUlong id, int tag) = 0;
    virtual hkResult setGeometryColor(hkColor::Argb color, hkUlong id, int tag) = 0;
    virtual hkResult setGeometryTransparency(float alpha, hkUlong id, int tag) = 0;
    virtual hkResult updateGeometry(const hkTransformf& transform, hkUlong id, int tag) = 0;
    virtual hkResult updateGeometry(const hkMatrix4f& transform, hkUlong id, int tag) = 0;
    // src: PC_PDB_2019 0x1419cf680
    hkResult updateGeometry(const hkQsTransformf& transform, hkUlong id, int tag);
};

// src: PC_PDB_2019 0x1419cf680 (function name)
// src: PDB 1.10.155 (local name)
hkResult hkDebugDisplayHandler::updateGeometry(const hkQsTransformf& transform, hkUlong id, int tag)
{
    hkMatrix4f transformAsMatrix;
    transformAsMatrix.set(transform);
    return updateGeometry(transformAsMatrix, id, tag);
}
}   // namespace f4m_1419cf680

// @f4 0x1419cf6e0
namespace f4m_1419cf6e0 {
// src: Havok 2014.1.0 SDK, Common/Visualize/hkDebugDisplayHandler.h, Common/Base/Math/Matrix/hkTransformf.h,
// Common/Base/Math/Matrix/hkRotationf.h, Common/Base/Math/Matrix/hkMatrix3f.h, Common/Base/Math/Vector/hkVector4f.h,
// Common/Base/Math/Types/Sse/hkSseMathTypes.h, Common/Base/Types/hkBaseTypes.h, Common/Base/Types/hkBaseDefs.h,
// Common/Base/Types/Color/hkColor.h, Common/Base/Types/Geometry/hkGeometry.h

typedef unsigned __int64 hkUlong;
typedef __m128 hkQuadFloat32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    bool operator==(hkResultEnum e) const { return m_enum == e; }

    hkResultEnum m_enum;
};

class hkBool;
class hkMatrix4f;
class hkDisplayGeometry;
template <typename T>
class hkArrayBase;

class hkColor
{
public:
    typedef unsigned int Argb;
};

struct hkGeometry
{
    enum GeometryType
    {
        GEOMETRY_STATIC,
        GEOMETRY_DYNAMIC_VERTICES,
    };
};

class hkVector4f
{
public:
    hkQuadFloat32 m_quad;
};

class hkMatrix3f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler() {}

    virtual hkResult addGeometry(hkDisplayGeometry* geometry, hkUlong id, int tag, hkUlong shapeIdHint);
    virtual hkResult addGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, const hkTransformf& transform,
                                 hkUlong id, int tag, hkUlong shapeIdHint,
                                 hkGeometry::GeometryType createDyanamicGeometry) = 0;
    virtual hkResult addGeometryInstance(hkUlong origianalGeomId, const hkTransformf& transform, hkUlong id, int tag,
                                         hkUlong shapeIdHint) = 0;
    virtual hkResult setGeometryPickable(hkBool isPickable, hkUlong id, int tag) = 0;
    virtual hkResult setGeometryVisibility(int geometryIndex, bool isEnabled, hkUlong id, int tag) = 0;
    virtual hkResult setGeometryColor(hkColor::Argb color, hkUlong id, int tag) = 0;
    virtual hkResult setGeometryTransparency(float alpha, hkUlong id, int tag) = 0;
    virtual hkResult updateGeometry(const hkTransformf& transform, hkUlong id, int tag) = 0;
    virtual hkResult updateGeometry(const hkMatrix4f& transform, hkUlong id, int tag) = 0;
    // src: PC_PDB_2019 0x1419cf6e0
    virtual hkResult updateGeometries(const hkTransformf* transforms, const hkUlong* ids, int numIds, int tag);
};

// src: PC_PDB_2019 0x1419cf6e0 (function name)
// src: PDB 1.10.155 (parameter names)
hkResult hkDebugDisplayHandler::updateGeometries(const hkTransformf* transforms, const hkUlong* ids, int numIds, int tag)
{
    for (int i = 0; i < numIds; i++)
    {
        if (updateGeometry(transforms[i], ids[i], tag) == HK_FAILURE)
        {
            return HK_FAILURE;
        }
    }
    return HK_SUCCESS;
}
}   // namespace f4m_1419cf6e0

// @f4 0x1419cf790
namespace f4m_1419cf790 {
class hkDebugDisplayHandler {
public:
    virtual hkResult v0() = 0;
    virtual hkResult v1() = 0;
    virtual hkResult v2() = 0;
    virtual hkResult v3() = 0;
    virtual hkResult v4() = 0;
    virtual hkResult v5() = 0;
    virtual hkResult v6() = 0;
    virtual hkResult v7() = 0;
    virtual hkResult v8() = 0;
    virtual hkResult v9() = 0;
    virtual hkResult v10() = 0;
    virtual hkResult skinGeometry(hkUint64* ids, int numIds, const hkMatrix4f* poseModel, int numPoseModel, const hkMatrix4f& worldFromModel, int tag) = 0;

    hkResult skinGeometry(hkUint64* ids, int numIds, const hkQsTransformf* poseModel, int numPoseModel, const hkQsTransformf& worldFromModel, int tag);
};

// src: PC_PDB_2019 0x1419cf790
hkResult hkDebugDisplayHandler::skinGeometry(hkUint64* ids, int numIds, const hkQsTransformf* poseModel, int numPoseModel, const hkQsTransformf& worldFromModel, int tag)
{
    hkMatrix4f* poseModelAsMatrix = hkAllocateStack<hkMatrix4f>(numPoseModel);
    for (int i = 0; i < numPoseModel; i++)
        poseModelAsMatrix[i].set(poseModel[i]);
    hkMatrix4f worldFromModelAsMatrix;
    worldFromModelAsMatrix.set(worldFromModel);
    hkResult res = skinGeometry(ids, numIds, poseModelAsMatrix, numPoseModel, worldFromModelAsMatrix, tag);
    hkDeallocateStack(poseModelAsMatrix, numPoseModel);
    return res;
}
}   // namespace f4m_1419cf790

// @f4 0x1419cf930
namespace f4m_1419cf930 {
typedef uint32_t hkUint32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResultEnum m_enum;
};

namespace hkColor
{
    typedef hkUint32 Argb;
}

class hkTransformf;
class hkQsTransformf;

class hkVector4f
{
public:
    void setTransformedPos(const hkTransformf& t, const hkVector4f& v);
    void setTransformedPos(const hkQsTransformf& t, const hkVector4f& v);

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void setZero() { m_quad = _mm_setzero_ps(); }
    __forceinline void set(float a, float b, float c, float d) { m_quad = _mm_setr_ps(a, b, c, d); }
    __forceinline float& operator()(int i) { return m_quad.m128_f32[i]; }
    __forceinline void setAdd(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }
    __forceinline void setSub(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_sub_ps(a.m_quad, b.m_quad); }

    __m128 m_quad;
};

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

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrix3f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hkQsTransformf
{
public:
    // hkQsTransformf::setFromTransformNoScale
    void FUN_141871230(const hkTransformf& t);

    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

// hkColor::RED, hkColor::GREEN, hkColor::BLUE
extern const hkColor::Argb DAT_142def818;
extern const hkColor::Argb DAT_142def918;
extern const hkColor::Argb DAT_142def87c;

class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual hkResult displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);

    void displayArrow(const hkVector4f& from, const hkVector4f& dir, hkColor::Argb color, int id, int tag);
    void displayFrame(const hkQsTransformf& worldFromLocal, float size, int id, int tag);

};

class hkDebugDisplay : public hkReferencedObject
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    void displayStar(const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag);

    hkArray<hkDebugDisplayHandler*, hkContainerHeapAllocator> m_debugDisplayHandlers;
};

// The three local axes of the frame as red, green and blue arrows of the given length.
// src: PC_PDB_2019 0x1419cf930
void hkDebugDisplayHandler::displayFrame(const hkQsTransformf& worldFromLocal, float size, int id, int tag)
{
    hkVector4f v;
    v.setZero();
    hkVector4f pt0; pt0.setTransformedPos(worldFromLocal, v);
    v.set(size, 0, 0, 0);
    hkVector4f pt1; pt1.setTransformedPos(worldFromLocal, v);
    v.set(0, size, 0, 0);
    hkVector4f pt2; pt2.setTransformedPos(worldFromLocal, v);
    v.set(0, 0, size, 0);
    hkVector4f pt3; pt3.setTransformedPos(worldFromLocal, v);

    hkVector4f dir1; dir1.setSub(pt1, pt0);
    hkVector4f dir2; dir2.setSub(pt2, pt0);
    hkVector4f dir3; dir3.setSub(pt3, pt0);

    displayArrow(pt0, dir1, DAT_142def818, id, tag);
    displayArrow(pt0, dir2, DAT_142def918, id, tag);
    displayArrow(pt0, dir3, DAT_142def87c, id, tag);
}
}   // namespace f4m_1419cf930

// @f4 0x1419cfa90
namespace f4m_1419cfa90 {
typedef uint32_t hkUint32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResultEnum m_enum;
};

namespace hkColor
{
    typedef hkUint32 Argb;
}

class hkTransformf;
class hkQsTransformf;

class hkVector4f
{
public:
    void setTransformedPos(const hkTransformf& t, const hkVector4f& v);
    void setTransformedPos(const hkQsTransformf& t, const hkVector4f& v);

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void setZero() { m_quad = _mm_setzero_ps(); }
    __forceinline float& operator()(int i) { return m_quad.m128_f32[i]; }
    __forceinline void setAdd(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }
    __forceinline void setSub(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_sub_ps(a.m_quad, b.m_quad); }

    __m128 m_quad;
};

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

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrix3f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hkQsTransformf
{
public:
    // hkQsTransformf::setFromTransformNoScale
    void FUN_141871230(const hkTransformf& t);

    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual hkResult displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    void displayFrame(const hkQsTransformf& worldFromLocal, float size, int id, int tag);
    void displayFrame(const hkTransformf& worldFromLocal, float size, int id, int tag);
};

class hkDebugDisplay : public hkReferencedObject
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    void displayStar(const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag);


    hkArray<hkDebugDisplayHandler*, hkContainerHeapAllocator> m_debugDisplayHandlers;
};

// src: PC_PDB_2019 0x1419cfa90
void hkDebugDisplayHandler::displayFrame(const hkTransformf& worldFromLocal, float size, int id, int tag)
{
    hkQsTransformf t;
    t.FUN_141871230(worldFromLocal);
    displayFrame(t, size, id, tag);
}
}   // namespace f4m_1419cfa90

// @f4 0x1419cfaf0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419cfaf0 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

class hkDisplayGeometry;
class hkDebugDisplayHandler {
public:
    virtual ~hkDebugDisplayHandler();
    virtual hkResult addGeometry(hkDisplayGeometry*, hkUlong, int, hkUlong);
    virtual hkResult addGeometry(const hkArrayBase<hkDisplayGeometry*>&, const hkTransformf&, hkUlong, int, hkUlong, int);
    virtual hkResult addGeometryInstance(hkUlong,const hkTransformf&,hkUlong,int,hkUlong);
    virtual hkResult setGeometryPickable(hkBool,hkUlong,int);
    virtual hkResult setGeometryVisibility(int,bool,hkUlong,int);
    virtual hkResult setGeometryColor(unsigned,hkUlong,int);
    virtual hkResult setGeometryTransparency(float,hkUlong,int);
    virtual hkResult updateGeometry(const hkTransformf&,hkUlong,int);
    virtual hkResult updateGeometry(const hkMatrix4f&,hkUlong,int);
    virtual hkResult updateGeometries(const hkTransformf*,const hkUlong*,int,int);
    virtual hkResult skinGeometry(hkUlong*,int,const hkMatrix4f*,int,const hkMatrix4f&,int);
    virtual void addTextureSearchPath(const char*);
    virtual void displayOperation13();
    virtual hkResult removeGeometry(hkUlong,int,hkUlong);
    virtual hkResult updateCamera(const hkVector4f&,const hkVector4f&,const hkVector4f&,float,float,float,const char*);
    virtual hkResult displayPoint(const hkVector4f&,unsigned,int,int);
    virtual hkResult displayLine(const hkVector4f&,const hkVector4f&,unsigned,int,int)=0;
    void displayArrow(const hkVector4f&,const hkVector4f&,unsigned,int,int);
};
// src: PC_PDB_2019 0x1419cfaf0
void hkDebugDisplayHandler::displayArrow(const hkVector4f& from, const hkVector4f& dir, unsigned color, int id, int tag) {
    if (dir.lengthSquared<3>().getReal() >= 1.192092896e-7f) {
        hkVector4f to, perp, cross, center, p0, p1, p2, p3;
        to.setAdd(from,dir);
        hkVector4fUtil::calculatePerpendicularVector(dir,perp);
        perp.normalize<3>();
        cross.setCross(dir,perp);
        perp.mul(dir.length<3>());
        hkSimdFloat32 fraction=hkSimdFloat32::fromFloat(0.85f);
        hkSimdFloat32 width=hkSimdFloat32::fromFloat(1.0f-0.85f);
        center.setInterpolate(from,to,fraction);
        p0.setAddMul(center,perp,width);
        p1.setAddMul(center,perp,-width);
        p2.setAddMul(center,cross,width);
        p3.setAddMul(center,cross,-width);
        displayLine(from,to,color,id,tag);
        displayLine(to,p0,color,id,tag);
        displayLine(to,p1,color,id,tag);
        displayLine(to,p2,color,id,tag);
        displayLine(to,p3,color,id,tag);
    }
}
}   // namespace f4m_1419cfaf0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419cfe60
namespace f4m_1419cfe60 {
typedef uint32_t hkUint32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResultEnum m_enum;
};

namespace hkColor
{
    typedef hkUint32 Argb;
}

class hkVector4f
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void setZero() { m_quad = _mm_setzero_ps(); }
    __forceinline float& operator()(int i) { return m_quad.m128_f32[i]; }
    __forceinline void setAdd(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }
    __forceinline void setSub(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_sub_ps(a.m_quad, b.m_quad); }

    __m128 m_quad;
};

class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual hkResult displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);

    void displayStar(const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag);
};

// Three axis-aligned lines of length 2*scale crossing at position.
// src: PC_PDB_2019 0x1419cfe60
void hkDebugDisplayHandler::displayStar(const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag)
{
    for (int k = 0; k < 3; k++)
    {
        hkVector4f star;
        star.setZero();
        star(k) = scale;
        hkVector4f pt1;
        pt1.setAdd(position, star);
        hkVector4f pt2;
        pt2.setSub(position, star);
        displayLine(pt1, pt2, color, id, tag);
    }
}
}   // namespace f4m_1419cfe60
