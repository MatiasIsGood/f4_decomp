// src/f4staging/f4blk_140630000_b_o2_mhkvolatile.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKVOLATILE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14063be50
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
namespace f4m_14063be50 {
#define HKVOLATILE_SPECIAL_MEMBERS

class NiAVObject;

class hkSphere
{
public:
    float getRadius() const { return m_pos(3); }
    const hkVector4f& getPosition() const { return m_pos; }
private:
    hkVector4f m_pos;
};

class hknpShape : public hkReferencedObject
{
public:
    virtual ~hknpShape();
    hknpShape(hkUint8 dispatchType, float convexRadius)
        : m_flags(0), m_numShapeKeyBits(0), m_dispatchType(dispatchType), m_convexRadius(convexRadius), m_properties(0)
    {
        m_userData = 0;
    }
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    hkUint64 m_pad28;
};

class hknpConvexShape : public hknpShape
{
public:
    virtual ~hknpConvexShape();
    hknpConvexShape(const hkVector4f& center, float radius) : hknpShape(1, radius)
    {
        m_flags |= 0x111;
        m_vertices[0] = center;
        m_vertices[1] = center;
        m_vertices[2] = center;
        m_vertices[3] = center;
        m_vertices[0].setInt24W(0);
        m_vertices[1].setInt24W(0);
        m_vertices[2].setInt24W(0);
        m_vertices[3].setInt24W(0);
        m_numVertices = 4;
        m_vertexOffset = 16;
    }
    hkUint16 m_numVertices;
    hkUint16 m_vertexOffset;
    hkUint8 m_vertexStoragePadding[12];
    hkVector4f m_vertices[4];
};

class hknpSphereShape : public hknpConvexShape
{
public:
    virtual ~hknpSphereShape();
    hknpSphereShape(const hkVector4f& center, float radius) : hknpConvexShape(center, radius) {}
    static inline hknpSphereShape* createInPlace(void* buf, const hkVector4f& center, float radius)
    {
        hknpSphereShape* s = new (buf) hknpSphereShape(center, radius);
        s->setMemorySizeAndFlags(0);
        return s;
    }
};

extern "C" void FUN_14063f600(NiAVObject*, const void*);
template<typename F> inline void Traverse(NiAVObject* root, const F& f) { FUN_14063f600(root, &f); }

namespace TESHavokUtilities
{
    // src: PC_PDB_2019 0x14063be50
    NiAVObject* GetClosestBipedAVObject(NiAVObject* apRoot, const hkSphere& arSphere, bool abIgnoreHead)
    {
        __declspec(align(16)) hkUint8 shapeBuffer[256];
        NiAVObject* pclosestBipedAV = 0;
        float fclosestDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>().getReal();
        hknpSphereShape* psphere = hknpSphereShape::createInPlace(shapeBuffer, arSphere.getPosition(), arSphere.getRadius());
        Traverse(apRoot, [&](NiAVObject*) { (void)abIgnoreHead; (void)psphere; (void)fclosestDistance; (void)pclosestBipedAV; });
        return pclosestBipedAV;
    }
}
}   // namespace f4m_14063be50
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
