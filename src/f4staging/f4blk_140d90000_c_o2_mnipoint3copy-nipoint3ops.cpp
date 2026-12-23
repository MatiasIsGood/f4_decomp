// src/f4staging/f4blk_140d90000_c_o2_mnipoint3copy-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"

// @f4 0x140d9c8e0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_140d9c8e0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern const float DAT_145ac66f4;  // bhkConvert fBS2HkScaleSC (.data, dynamic init)

class NiNode;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void* GetRTTI();
    virtual void* Unused4();
    virtual NiNode* IsNode();
    char unk08[0x98];
    NiPoint3 translate;
};

class hkSphere
{
public:
    hkSphere() {}
    void setPosition(const hkVector4& newPos) { m_pos.setXYZ(newPos); }
    void setRadius(hkReal newRadius) { m_pos(3) = newRadius; }
    hkVector4 m_pos;
};

class TESObjectREFR
{
public:
    virtual NiAVObject* Get3D() const;
};

class Actor : public TESObjectREFR
{
public:
    NiNode* GetClosestBone(NiPoint3& arImpactLocation, NiPoint3 const& arMovementDirection);
};

void FUN_140df4090(NiPoint3& v);

class Projectile { public: static NiAVObject* PickSceneGraph(NiAVObject* root, const NiPoint3& origin, const NiPoint3& dir, float& length, bool b); };
namespace TESHavokUtilities { NiAVObject* GetClosestBipedAVObject(NiAVObject* root, const hkSphere& sphere, bool b); }

static inline hkVector4 NiToHk(const NiPoint3& p)
{
    hkVector4 v;
    v(0) = p.x * DAT_145ac66f4;
    v(1) = p.y * DAT_145ac66f4;
    v(2) = p.z * DAT_145ac66f4;
    v(3) = 0.0f;
    return v;
}

// src: PC_PDB_2019 0x140d9c8e0
NiNode* Actor::GetClosestBone(NiPoint3& arImpactLocation, NiPoint3 const& arMovementDirection)
{
    NiAVObject* p3D = TESObjectREFR::Get3D();
    float fpickLength = 512.0f;
    NiPoint3 dir = arMovementDirection;
    FUN_140df4090(dir);
    NiPoint3 pos = dir * fpickLength;
    pos *= 0.5f;
    NiPoint3 origin = arImpactLocation - pos;
    NiAVObject* pObj = Projectile::PickSceneGraph(p3D, origin, dir, fpickLength, false);
    if (pObj) {
        arImpactLocation = dir * fpickLength + origin;
    } else {
        hkSphere hitSphere;
        hitSphere.setPosition(NiToHk(arImpactLocation));
        hitSphere.setRadius(200.0f);
        pObj = TESHavokUtilities::GetClosestBipedAVObject(p3D, hitSphere, false);
        if (pObj) arImpactLocation = pObj->translate;
    }
    return pObj ? pObj->IsNode() : 0;
}
}   // namespace f4m_140d9c8e0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
