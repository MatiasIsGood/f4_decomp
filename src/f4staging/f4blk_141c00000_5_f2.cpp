// src/f4staging/f4blk_141c00000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141c05eb0
namespace f4m_141c05eb0 {
// src: PC_PDB_2019 0x141c05eb0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, layouts, virtual slots)
class NiOBBRoot;

// src: PDB 1.10.155 (members, constructors, assignment, the difference, operator-=, Cross, Unitize)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& pt) const
    {
        NiPoint3 difference(*this);
        difference -= pt;
        return difference;
    }

    NiPoint3& operator-=(const NiPoint3& pt)
    {
        x -= pt.x;
        y -= pt.y;
        z -= pt.z;
        return *this;
    }
    NiPoint3 Cross(const NiPoint3& pt) const { return NiPoint3(y * pt.z - z * pt.y, z * pt.x - x * pt.z, x * pt.y - y * pt.x); }

    // scaled to unit length, or the zero vector when too short to scale
    void Unitize()
    {
        float length = sqrtf(x * x + y * y + z * z);
        if (length > 1e-06f)
        {
            float inverse = 1.0f / length;
            x *= inverse;
            y *= inverse;
            z *= inverse;
        }
        else
        {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
    }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (class): only its size is used here
class NiTransform
{
private:
    uint8_t unknown000[0x34];
};

// src: PDB 1.10.155 (members, GetWorldTransform): only the world transform is used here
class NiAVObject
{
public:
    const NiTransform& GetWorldTransform() const { return m_kWorld; }

private:
    uint8_t unknown000[0x70];
    NiTransform m_kWorld;
};

// src: PDB 1.10.155 (nested classes, members, GetFrontOnly, GetReturnNormal, Add, the record's setters, AddNew, the
// results' virtual destructor)
class NiPick
{
public:
    class Record
    {
    public:
        void SetIntersection(const NiPoint3& kIntersect) { m_intersect = kIntersect; }
        void SetNormal(const NiPoint3& kNormal) { m_normal = kNormal; }
        void SetDistance(float fDistance) { m_fDistance = fDistance; }

    private:
        uint8_t unknown000[0x8];
        NiPoint3 m_intersect;
        NiPoint3 m_normal;
        float m_fDistance;
    };

    class Results
    {
    public:
        virtual ~Results();

        Record* AddNew(NiAVObject* pkObject);

    private:
        uint8_t unknown008[0x10];
        unsigned int m_uiValidResults;
    };

    bool GetFrontOnly() const { return m_bFrontOnly; }
    bool GetReturnNormal() const { return m_bReturnNormal; }
    Record* Add(NiAVObject* pkObject) { return m_pickResults.AddNew(pkObject); }

private:
    uint8_t unknown000[0x10];
    bool m_bFrontOnly;
    uint8_t unknown011[0xF];
    Results m_pickResults;
    uint8_t unknown040[0x9];
    bool m_bReturnNormal;
};

namespace NiCollisionUtils
{
    // src: PDB 1.10.155 (parameters)
    bool IntersectTriangle(const NiPoint3& kOrigin, const NiPoint3& kDir, const NiPoint3& kV1, const NiPoint3& kV2,
                           const NiPoint3& kV3, bool bCull, NiPoint3& kIntersect, float& r, float& s, float& t);
}

// src: PDB 1.10.155 (members, Transform and its parameter)
class NiOBBox
{
public:
    void Transform(const NiTransform& xform);

private:
    NiPoint3 m_center;
    NiPoint3 m_basis[3];
    float m_extent[3];
    NiPoint3 m_wCenter;
    NiPoint3 m_wBasis[3];
    float m_wExtent[3];
    NiOBBRoot* m_pRoot;
};

// src: PDB 1.10.155 (members, virtual slots 0 to 4 and their names)
class NiOBBNode
{
public:
    virtual ~NiOBBNode();

    virtual bool IsLeaf();
    virtual bool TestCollision(NiOBBNode*, NiAVObject*, NiAVObject*, int, int, unsigned int, unsigned int);
    virtual int FindCollisions(NiOBBNode*, NiAVObject*, NiAVObject*, NiAVObject*, NiAVObject*, int, int, unsigned int,
                               unsigned int, bool&);
    virtual int FindIntersections(const NiPoint3&, const NiPoint3&, NiPick&, bool&, NiAVObject*, unsigned int);

protected:
    NiOBBox m_box;
    NiOBBNode* m_pLeft;
    NiOBBNode* m_pRight;
    unsigned int m_uiChangeStamp;
};

// src: PDB 1.10.155 (base, member, the overrides, FindIntersections and its parameters)
class NiOBBLeaf : public NiOBBNode
{
public:
    virtual bool IsLeaf();
    virtual bool TestCollision(NiOBBNode*, NiAVObject*, NiAVObject*, int, int, unsigned int, unsigned int);
    virtual int FindCollisions(NiOBBNode*, NiAVObject*, NiAVObject*, NiAVObject*, NiAVObject*, int, int, unsigned int,
                               unsigned int, bool&);
    virtual int FindIntersections(const NiPoint3& origin, const NiPoint3& dir, NiPick& pick, bool& bIntersects,
                                  NiAVObject* pObj, unsigned int uiChangeStamp);

private:
    const NiPoint3* m_pWorldVertex[3];
};

// The pick of this leaf's triangle by the ray from origin along dir: the box brought up to the object's world transform
// when its change stamp is old, and on a hit a pick record with the point, the distance along the ray and, when the pick
// asks for it, the triangle's unit normal. The search always goes on (0).
int NiOBBLeaf::FindIntersections(const NiPoint3& origin, const NiPoint3& dir, NiPick& pick, bool& bIntersects,
                                 NiAVObject* pObj, unsigned int uiChangeStamp)
{
    if (uiChangeStamp != m_uiChangeStamp)
    {
        m_box.Transform(pObj->GetWorldTransform());
        m_uiChangeStamp = uiChangeStamp;
    }

    NiPoint3 intersect;
    float fLineParam;
    float fTriParam1;
    float fTriParam2;

    bIntersects = NiCollisionUtils::IntersectTriangle(origin, dir, *m_pWorldVertex[0], *m_pWorldVertex[1],
                                                      *m_pWorldVertex[2], pick.GetFrontOnly(), intersect, fLineParam,
                                                      fTriParam1, fTriParam2);

    if (bIntersects)
    {
        NiPick::Record* pHitRecord = pick.Add(pObj);
        pHitRecord->SetIntersection(intersect);
        pHitRecord->SetDistance(fLineParam);

        if (pick.GetReturnNormal())
        {
            NiPoint3 firstEdge = *m_pWorldVertex[1];
            firstEdge -= *m_pWorldVertex[0];
            NiPoint3 secondEdge = *m_pWorldVertex[2];
            secondEdge -= *m_pWorldVertex[0];
            NiPoint3 faceNormal = firstEdge.Cross(secondEdge);
            faceNormal.Unitize();
            pHitRecord->SetNormal(faceNormal);
        }
    }

    return 0;
}
}   // namespace f4m_141c05eb0
