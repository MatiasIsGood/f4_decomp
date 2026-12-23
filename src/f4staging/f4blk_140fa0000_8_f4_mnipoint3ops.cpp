// src/f4staging/f4blk_140fa0000_8_f4_mnipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "OBJ_REFR.h"

// @f4 0x140fa8b20
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_140fa8b20 {
#define NIPOINT3OPS_SPECIAL_MEMBERS

class bhkWorld;
class bhkCharacterController;
class TESObjectCELL;
class hknpBSWorld;

extern const float DAT_145ad6c58;

class CFilter
{
public:
    CFilter() {}
    CFilter(unsigned int aFilter) : uiFilter(aFilter) {}
    union
    {
        unsigned int uiFilter;
        struct
        {
            unsigned short usLayer;
            unsigned short usGroup;
        };
    };
};

class bhkNPCollisionObject
{
public:
    CFilter GetCollisionFilterInfo() const;
};

class hknpBSWorld : public hkReferencedObject
{
};

class bhkPickData
{
public:
    bhkPickData(CFilter aFilter, const NiPoint3& aStart, const NiPoint3& aEnd);
    void SetStartEnd(const hkVector4f& aStart, const hkVector4f& aEnd)
    {
        hkVector4f direction;
        direction.setSub(aEnd, aStart);
        direction.setXYZ_W(direction, hkVector4f::getConstant<HK_QUADREAL_1>());
        direction.zeroIfTrue(direction.equalZero());
        hkVector4f invDirection;
        invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(direction);
        invDirection.setInt24W(int(direction.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
        ray.m_direction = direction;
        ray.m_invDirection = invDirection;
        ray.m_origin = aStart;
    }

    unsigned char unknown000[0x20];
    hkcdRay ray;
    unsigned char unknown050[0xc0 - 0x50];
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    unsigned char unknown0d0[0xe0 - 0xd0];
};

class TESObjectREFR : public TESForm
{
public:
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;

    unsigned char unknown020[0xb8 - 0x20];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    unsigned char unknown0f0[0x110 - 0xf0];
};

class Actor : public TESObjectREFR
{
public:
    bhkCharacterController* GetCharController() const;
};

class ConeProjectile
{
private:
    bool DoPick(TESObjectREFR* apCollidee, bhkWorld* apWorld, bhkPickData& aPickData);
    bool CheckLOS(TESObjectREFR* apCollidee, bhkWorld* apWorld, const NiPoint3& aCollisionLocation);

    unsigned char unknown000[0x280];

public:
    NiPoint3 Origin;
};

// Q14: loads a scaled point into a Havok vector with a zero w
static inline void ToHkVector(const NiPoint3& arPoint, hkVector4f& arVector)
{
    arVector.m_quad.m128_f32[0] = arPoint.x;
    arVector.m_quad.m128_f32[1] = arPoint.y;
    arVector.m_quad.m128_f32[2] = arPoint.z;
    arVector.m_quad.m128_f32[3] = 0.0f;
}

// Q14: scales a game-unit point into a Havok vector with a zero w
static inline void ToHkScaled(const NiPoint3& arPoint, hkVector4f& arVector)
{
    arVector.m_quad.m128_f32[0] = arPoint.x * DAT_145ad6c58;
    arVector.m_quad.m128_f32[1] = arPoint.y * DAT_145ad6c58;
    arVector.m_quad.m128_f32[2] = arPoint.z * DAT_145ad6c58;
    arVector.m_quad.m128_f32[3] = 0.0f;
}

// src: PC_PDB_2019 0x140fa8b20
bool ConeProjectile::CheckLOS(TESObjectREFR* apCollidee, bhkWorld* apWorld, const NiPoint3& aCollisionLocation)
{
    CFilter aFilter(0x60000);
    Actor* apActor = 0;
    if (apCollidee)
        apActor = apCollidee->cFormType == 0x41 ? (Actor*)apCollidee : 0;
    if (apActor && apActor->GetCharController())
    {
        aFilter.uiFilter = ((bhkNPCollisionObject*)apActor->GetCharController())->GetCollisionFilterInfo().usGroup << 16;
    }
    bhkPickData pd(aFilter, Origin, aCollisionLocation);
    pd.CustomCollideLayers = 0x22606;
    bool bResult = DoPick(apCollidee, apWorld, pd);
    if (apActor && !bResult)
    {
        NiPoint3 kLocation = apCollidee->data.Location;
        float fHalfHeight = (apCollidee->GetBoundMax().z - apCollidee->GetBoundMin().z) * 0.5f;
        kLocation.z += fHalfHeight;
        hkVector4f kEnd;
        ToHkScaled(kLocation, kEnd);
        hkVector4f kStart;
        ToHkScaled(Origin, kStart);
        pd.SetStartEnd(kStart, kEnd);
        bResult = DoPick(apCollidee, apWorld, pd);
        if (!bResult)
        {
            kLocation.z += fHalfHeight;
            // Q14: the second retry scales through NiPoint3's operator* before the load; the first scales inside the load
            hkVector4f kEnd2;
            ToHkVector(kLocation * DAT_145ad6c58, kEnd2);
            hkVector4f kStart2;
            ToHkVector(Origin * DAT_145ad6c58, kStart2);
            pd.SetStartEnd(kStart2, kEnd2);
            bResult = DoPick(apCollidee, apWorld, pd);
        }
    }
    return bResult;
}
}   // namespace f4m_140fa8b20
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
