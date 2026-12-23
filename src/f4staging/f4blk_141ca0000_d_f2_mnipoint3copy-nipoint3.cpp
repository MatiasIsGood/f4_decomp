// src/f4staging/f4blk_141ca0000_d_f2_mnipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include <math.h>

// @f4 0x141cad180
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141cad180 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141cad180. Layouts from Mathisto edec9b8.
// Virtual slot order inferred from local calls and packet nm_e703945432cc46759af9.
class NiBound {
public:
    NiBound() : m_kCenter(NiPoint3::ZERO), m_iRadiusAsInt(0) {}
    NiPoint3 m_kCenter;
    union { float m_fRadius; int m_iRadiusAsInt; };
};

class NiPlane {
public:
    NiPlane();
    void Set(const NiPoint4& row, const NiPoint3& center) {
        m_kNormal = NiPoint3(row.v.x, row.v.y, row.v.z);
        m_fConstant = m_kNormal.Dot(center);
    }
    float Distance(const NiPoint3& point) const {
        return m_kNormal.Dot(point) - m_fConstant;
    }
    NiPoint3 m_kNormal;
    float m_fConstant;
};

class BSMultiBound;
class BSMultiBoundShape : public NiRefObject {
public:
    enum BSMBIntersectResult { partial, outside, inside };
    virtual void unk010();
    virtual void unk018();
    virtual void unk020();
    virtual void unk028();
    virtual void unk030();
    virtual void unk038();
    virtual void unk040();
    virtual void unk048();
    virtual void unk050();
    virtual void unk058();
    virtual void unk060();
    virtual void unk068();
    virtual void unk070();
    virtual void unk078();
    virtual void unk080();
    virtual void unk088();
    virtual void unk090();
    virtual void unk098();
    virtual void unk0a0();
    virtual void unk0a8();
    virtual void unk0b0();
    virtual void unk0b8();
    virtual void unk0c0();
    virtual void unk0c8();
    virtual void unk0d0();
    virtual void unk0d8();
    virtual void unk0e0();
    virtual void unk0e8();
    virtual void unk0f0();
    virtual void unk0f8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual int GetType() const;
    virtual void unk148();
    virtual BSMBIntersectResult CheckBound(const NiBound&) const;
    virtual BSMBIntersectResult CheckBound(const BSMultiBound&) const;
    virtual void unk160();
    virtual void unk168();
    virtual void GetBound(NiBound&) const;
    unsigned int kCullResult;
};

class BSMultiBound : public NiRefObject {
public:
    unsigned int uiBoundFrameCount;
    BSMultiBoundShape* spShape;
};
class BSMultiBoundAABB : public BSMultiBoundShape {
public:
    void GetVertices(NiPoint3*) const;
    __declspec(align(16)) NiPoint3A Center;
    NiPoint3A HalfExtents;
};
class BSMultiBoundOBB : public BSMultiBoundAABB {
public:
    using BSMultiBoundShape::CheckBound;
    virtual BSMBIntersectResult CheckBound(const BSMultiBound&) const;
    void GetVertices(NiPoint3*) const;
    NiMatrix3 Axis;
};
static_assert(sizeof(BSMultiBoundOBB) == 112, "OBB size");

BSMultiBoundShape::BSMBIntersectResult BSMultiBoundOBB::CheckBound(const BSMultiBound& aTargetBound) const
{
    int type = aTargetBound.spShape->GetType();
    if (type == 2) {
        NiPoint3 kOBBPoint[8];
        static_cast<const BSMultiBoundOBB*>(aTargetBound.spShape)->GetVertices(kOBBPoint);
        NiPlane kOBBPlane[3];
        kOBBPlane[0].Set(Axis.m_pEntry[0], Center);
        kOBBPlane[1].Set(Axis.m_pEntry[1], Center);
        kOBBPlane[2].Set(Axis.m_pEntry[2], Center);
        for (int i = 0; i < 8; ++i) {
            const NiPoint3& p(kOBBPoint[i]);
            if (fabsf(kOBBPlane[0].Distance(p)) - HalfExtents.x > 0.0f)
                return partial;
            if (fabsf(kOBBPlane[1].Distance(p)) - HalfExtents.y > 0.0f)
                return partial;
            if (fabsf(kOBBPlane[2].Distance(p)) - HalfExtents.z > 0.0f)
                return partial;
        }
        return inside;
    }
    if (type == 1) {
        NiPoint3 kAABBPoint[8];
        static_cast<const BSMultiBoundAABB*>(aTargetBound.spShape)->GetVertices(kAABBPoint);
        NiPlane kOBBPlane[3];
        kOBBPlane[0].Set(Axis.m_pEntry[0], Center);
        kOBBPlane[1].Set(Axis.m_pEntry[1], Center);
        kOBBPlane[2].Set(Axis.m_pEntry[2], Center);
        for (int i = 0; i < 8; ++i) {
            const NiPoint3& p(kAABBPoint[i]);
            if (fabsf(kOBBPlane[0].Distance(p)) - HalfExtents.x > 0.0f)
                return partial;
            if (fabsf(kOBBPlane[1].Distance(p)) - HalfExtents.y > 0.0f)
                return partial;
            const NiPoint3& n = kOBBPlane[2].m_kNormal;
            NiPoint3 d = p;
            d.y *= n.y;
            d.x *= n.x;
            d.z *= n.z;
            if (fabsf(d.x + d.y + d.z - kOBBPlane[2].m_fConstant) - HalfExtents.z > 0.0f)
                return partial;
        }
        return inside;
    }
    if (type == 3) {
        BSMultiBoundShape* shape = aTargetBound.spShape;
        NiBound kBound;
        shape->GetBound(kBound);
        return CheckBound(kBound);
    }
    return partial;
}
}   // namespace f4m_141cad180
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
