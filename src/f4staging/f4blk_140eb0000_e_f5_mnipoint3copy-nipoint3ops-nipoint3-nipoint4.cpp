// src/f4staging/f4blk_140eb0000_e_f5_mnipoint3copy-nipoint3ops-nipoint3-nipoint4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include <DirectXMath.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140ebe600
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace f4m_140ebe600 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

inline __m128 LoadEntry(const NiPoint4& kEntry)
{
    return _mm_load_ps(kEntry.m_pt);
}

inline void StoreEntry(NiPoint4& kEntry, __m128 kValue)
{
    _mm_store_ps(kEntry.m_pt, kValue);
}

struct NiSimd
{
    __m128 m;
};

inline __m128 Mul(NiSimd a, NiSimd b)
{
    return _mm_mul_ps(a.m, b.m);
}

inline void AddMul(__m128& r, NiSimd a, NiSimd b)
{
    r = _mm_add_ps(r, _mm_mul_ps(a.m, b.m));
}

class NiMatrix3
{
public:
    NiMatrix3() {}

    float GetEntry(unsigned int uiRow, unsigned int uiCol) const { return m_pEntry[uiCol].m_pt[uiRow]; }

    void SetRows(const DirectX::XMMATRIX& kMatrix)
    {
        StoreEntry(m_pEntry[0], kMatrix.r[0]);
        StoreEntry(m_pEntry[1], kMatrix.r[1]);
        StoreEntry(m_pEntry[2], kMatrix.r[2]);
    }

    void MakeXRotation(float fAngle)
    {
        SetRows(DirectX::XMMatrixRotationX(-fAngle));
    }

    void MakeYRotation(float fAngle)
    {
        SetRows(DirectX::XMMatrixRotationY(-fAngle));
    }

    void MakeZRotation(float fAngle)
    {
        SetRows(DirectX::XMMatrixRotationZ(-fAngle));
    }

    // Q14: each row names its x, y and z splats as NiSimd values, so the x product is evaluated first; the split
    // only decides the operand order of the row products.
    NiMatrix3 operator*(const NiMatrix3& mat) const
    {
        NiMatrix3 result;
        struct { __m128 r0, r1, r2; } kRows;
        const NiSimd kEntry0 = { LoadEntry(m_pEntry[0]) };
        const NiSimd kEntry2 = { LoadEntry(m_pEntry[2]) };
        const NiSimd kEntry1 = { LoadEntry(m_pEntry[1]) };
        const __m128 aEntry0 = LoadEntry(mat.m_pEntry[0]);
        const __m128 aEntry1 = LoadEntry(mat.m_pEntry[1]);
        const __m128 aEntry2 = LoadEntry(mat.m_pEntry[2]);
        const NiSimd kX0 = { DirectX::XMVectorSplatX(aEntry0) };
        const NiSimd kY0 = { DirectX::XMVectorSplatY(aEntry0) };
        const NiSimd kZ0 = { DirectX::XMVectorSplatZ(aEntry0) };
        kRows.r0 = _mm_add_ps(_mm_add_ps(Mul(kX0, kEntry0), Mul(kY0, kEntry1)), Mul(kZ0, kEntry2));
        const NiSimd kX1 = { DirectX::XMVectorSplatX(aEntry1) };
        const NiSimd kY1 = { DirectX::XMVectorSplatY(aEntry1) };
        const NiSimd kZ1 = { DirectX::XMVectorSplatZ(aEntry1) };
        kRows.r1 = _mm_add_ps(_mm_add_ps(Mul(kX1, kEntry0), Mul(kY1, kEntry1)), Mul(kZ1, kEntry2));
        const NiSimd kX2 = { DirectX::XMVectorSplatX(aEntry2) };
        const NiSimd kY2 = { DirectX::XMVectorSplatY(aEntry2) };
        const NiSimd kZ2 = { DirectX::XMVectorSplatZ(aEntry2) };
        kRows.r2 = _mm_add_ps(_mm_add_ps(Mul(kX2, kEntry0), Mul(kY2, kEntry1)), Mul(kZ2, kEntry2));
        StoreEntry(result.m_pEntry[0], kRows.r0);
        StoreEntry(result.m_pEntry[1], kRows.r1);
        StoreEntry(result.m_pEntry[2], kRows.r2);
        return result;
    }

    NiMatrix3& operator*=(const NiMatrix3& mat)
    {
        *this = *this * mat;
        return *this;
    }

    void MultiplyTranspose(const NiPoint3& kPt, NiPoint3& kResult) const
    {
        float fX = GetEntry(0, 0) * kPt.x + GetEntry(1, 0) * kPt.y + GetEntry(2, 0) * kPt.z;
        float fY = GetEntry(0, 1) * kPt.x + GetEntry(1, 1) * kPt.y + GetEntry(2, 1) * kPt.z;
        float fZ = GetEntry(0, 2) * kPt.x + GetEntry(1, 2) * kPt.y + GetEntry(2, 2) * kPt.z;
        kResult.x = fX;
        kResult.y = fY;
        kResult.z = fZ;
    }

    NiPoint3 operator*(const NiPoint3& pt) const
    {
        NiPoint3 kResult;
        kResult.x = m_pEntry[0].v.x * pt.x + m_pEntry[1].v.x * pt.y + m_pEntry[2].v.x * pt.z;
        kResult.y = m_pEntry[0].v.y * pt.x + m_pEntry[1].v.y * pt.y + m_pEntry[2].v.y * pt.z;
        kResult.z = m_pEntry[0].v.z * pt.x + m_pEntry[1].v.z * pt.y + m_pEntry[2].v.z * pt.z;
        return kResult;
    }

    NiMatrix3& operator=(const NiMatrix3& arOther)
    {
        for (unsigned int i = 0; i < 3; i++)
            m_pEntry[i] = arOther.m_pEntry[i];
        return *this;
    }

    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiAVObject
{
public:
    virtual ~NiAVObject();

    const NiPoint3& GetWorldTranslate() const { return m_WorldTransform.m_Translate; }
    const NiMatrix3& GetWorldRotate() const { return m_WorldTransform.m_Rotate; }

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    NiTransform m_LocalTransform;
    NiTransform m_WorldTransform;
};

class NiNode : public NiAVObject
{
};

class NiLight : public NiAVObject
{
};

class bhkCharacterController
{
public:
    float GetPitchAngle() const { return fPitchAngle; }
    float GetRollAngle() const { return fRollAngle; }

    uint8_t unk000[0x334];
    float fPitchAngle;
    float fRollAngle;
};

class BGSBodyPart : public BSFixedString
{
};

class BGSBodyPartDefs
{
public:
    enum LIMB_ENUM
    {
        LIMB_EYE = 0x12
    };
};

class BGSBodyPartData
{
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM eLimb) const;
};

class ActorPrimary
{
public:
    virtual ~ActorPrimary();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class Actor : public ActorPrimary, public BSHandleRefObject
{
public:
    virtual ~Actor();

    float GetLooking() const;
    BGSBodyPartData* GetBodyPartData() const;
    bool IsOnMount() const;
    bool GetMount(NiPointer<Actor>& spMount) const;
    bhkCharacterController* GetCharController() const;

    uint8_t unk030[0xd0 - 0x30];
    NiPoint3 Location;
    uint8_t unk0dc[0x490 - 0xdc];
};

class PlayerCamera
{
public:
    bool IsCameraDrivingLooking() const;
    void Get1stPersonCameraPosition(NiPoint3& kPosition);
    void Get1stPersonGeometryOffset(NiPoint3& kOffset) const;
};

class VATS
{
public:
    float GetPlayerUpdateMult() const;
};

class hkbBlendCurveUtils
{
public:
    static float evaluateBlendCurve(int iMode, float fValue);
};

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* pRoot, const BSFixedString& kName, bool bSearch, bool bRecursive);
};

class TESObjectLIGH
{
public:
    static NiNode* GetLightAttachNode(NiAVObject* pObject);
};

extern VATS* DAT_1458e2a30;
extern float DAT_145b5b6d0;
extern float DAT_143796058;
extern bool DAT_145ac7ba8;
extern PlayerCamera* DAT_1458ceb28;

class PlayerCharacter : public Actor
{
public:
    virtual ~PlayerCharacter();
    virtual void unknown008(); virtual void unknown010(); virtual void unknown018(); virtual void unknown020();
    virtual void unknown028(); virtual void unknown030(); virtual void unknown038(); virtual void unknown040();
    virtual void unknown048(); virtual void unknown050(); virtual void unknown058(); virtual void unknown060();
    virtual void unknown068(); virtual void unknown070(); virtual void unknown078(); virtual void unknown080();
    virtual void unknown088(); virtual void unknown090(); virtual void unknown098(); virtual void unknown0a0();
    virtual void unknown0a8(); virtual void unknown0b0(); virtual void unknown0b8(); virtual void unknown0c0();
    virtual void unknown0c8(); virtual void unknown0d0(); virtual void unknown0d8(); virtual void unknown0e0();
    virtual void unknown0e8(); virtual void unknown0f0(); virtual void unknown0f8(); virtual void unknown100();
    virtual void unknown108(); virtual void unknown110(); virtual void unknown118(); virtual void unknown120();
    virtual void unknown128(); virtual void unknown130(); virtual void unknown138(); virtual void unknown140();
    virtual void unknown148(); virtual void unknown150(); virtual void unknown158(); virtual void unknown160();
    virtual void unknown168(); virtual void unknown170(); virtual void unknown178(); virtual void unknown180();
    virtual void unknown188(); virtual void unknown190(); virtual void unknown198(); virtual void unknown1a0();
    virtual void unknown1a8(); virtual void unknown1b0(); virtual void unknown1b8(); virtual void unknown1c0();
    virtual void unknown1c8(); virtual void unknown1d0(); virtual void unknown1d8(); virtual void unknown1e0();
    virtual void unknown1e8(); virtual void unknown1f0(); virtual void unknown1f8(); virtual void unknown200();
    virtual void unknown208(); virtual void unknown210(); virtual void unknown218(); virtual void unknown220();
    virtual void unknown228(); virtual void unknown230(); virtual void unknown238(); virtual void unknown240();
    virtual void unknown248(); virtual void unknown250(); virtual void unknown258(); virtual void unknown260();
    virtual void unknown268(); virtual void unknown270(); virtual void unknown278(); virtual void unknown280();
    virtual void unknown288(); virtual void unknown290(); virtual void unknown298(); virtual void unknown2a0();
    virtual void unknown2a8(); virtual void unknown2b0(); virtual void unknown2b8(); virtual void unknown2c0();
    virtual void unknown2c8(); virtual void unknown2d0(); virtual void unknown2d8(); virtual void unknown2e0();
    virtual void unknown2e8(); virtual void unknown2f0(); virtual void unknown2f8(); virtual void unknown300();
    virtual void unknown308(); virtual void unknown310(); virtual void unknown318(); virtual void unknown320();
    virtual void unknown328(); virtual void unknown330(); virtual void unknown338(); virtual void unknown340();
    virtual void unknown348(); virtual void unknown350(); virtual void unknown358(); virtual void unknown360();
    virtual void unknown368(); virtual void unknown370(); virtual void unknown378(); virtual void unknown380();
    virtual void unknown388(); virtual void unknown390(); virtual void unknown398(); virtual void unknown3a0();
    virtual void unknown3a8(); virtual void unknown3b0(); virtual void unknown3b8(); virtual void unknown3c0();
    virtual void unknown3c8(); virtual void unknown3d0(); virtual void unknown3d8(); virtual void unknown3e0();
    virtual void unknown3e8(); virtual void unknown3f0(); virtual void unknown3f8(); virtual void unknown400();
    virtual void unknown408(); virtual void unknown410(); virtual void unknown418(); virtual void unknown420();
    virtual void unknown428(); virtual void unknown430(); virtual void unknown438(); virtual void unknown440();
    virtual void unknown448(); virtual void unknown450();
    virtual NiAVObject* Get3D(bool bFirstPerson) const;
    virtual void unknown460();
    virtual void unknown468();
    virtual bool Is3rdPersonVisible() const;
    virtual void unknown478(); virtual void unknown480(); virtual void unknown488(); virtual void unknown490();
    virtual void unknown498(); virtual void unknown4a0(); virtual void unknown4a8(); virtual void unknown4b0();
    virtual void unknown4b8(); virtual void unknown4c0(); virtual void unknown4c8(); virtual void unknown4d0();
    virtual void unknown4d8(); virtual void unknown4e0(); virtual void unknown4e8(); virtual void unknown4f0();
    virtual void unknown4f8(); virtual void unknown500(); virtual void unknown508(); virtual void unknown510();
    virtual void unknown518(); virtual void unknown520(); virtual void unknown528(); virtual void unknown530();
    virtual void unknown538(); virtual void unknown540(); virtual void unknown548(); virtual void unknown550();
    virtual void unknown558(); virtual void unknown560(); virtual void unknown568(); virtual void unknown570();
    virtual void unknown578(); virtual void unknown580(); virtual void unknown588(); virtual void unknown590();
    virtual void unknown598(); virtual void unknown5a0(); virtual void unknown5a8(); virtual void unknown5b0();
    virtual void unknown5b8(); virtual void unknown5c0(); virtual void unknown5c8(); virtual void unknown5d0();
    virtual void unknown5d8(); virtual void unknown5e0(); virtual void unknown5e8(); virtual void unknown5f0();
    virtual void unknown5f8(); virtual void unknown600(); virtual void unknown608(); virtual void unknown610();
    virtual void unknown618(); virtual void unknown620(); virtual void unknown628(); virtual void unknown630();
    virtual float GetHeading() const;

    bool IsBlendingOutFirstPersonOffset() const { return bBlendOutFirstPersonOffset; }

protected:
    virtual void UpdateActor3DPosition();

public:
    uint8_t unk490[0xc40 - 0x490];
    NiPointer<NiLight> spNiPipboyLight;
    uint8_t unkc48[0xd54 - 0xc48];
    float fTimeBlendingOutFirstPersonOffset;
    uint8_t unkd58[0xe01 - 0xd58];
    bool bUpdateAutoAimActor : 1;
    bool bAutoReload : 1;
    bool bUsingScopeWithOverlay : 1;
    bool bSteadyingWeapon : 1;
    bool bSpeechChallengeReward : 1;
    bool bBlendOutFirstPersonOffset : 1;
    bool bDialogueCameraConsiderResume : 1;
    bool bShouldFollowerSupressIdleChatter : 1;
};

// src: PC_PDB_2019 0x140ebe600
void PlayerCharacter::UpdateActor3DPosition()
{
    NiAVObject* p3D = Get3D(true);
    NiMatrix3 rot;
    rot.MakeZRotation(GetHeading());

    if (p3D)
    {
        float fBlend = 1.0f;
        float fLooking = GetLooking();
        if (IsBlendingOutFirstPersonOffset())
        {
            float fDelta = DAT_145b5b6d0;
            fTimeBlendingOutFirstPersonOffset += DAT_1458e2a30->GetPlayerUpdateMult() * fDelta;
            if (fTimeBlendingOutFirstPersonOffset >= DAT_143796058)
            {
                bBlendOutFirstPersonOffset = false;
                DAT_145ac7ba8 = false;
            }
            else
            {
                fBlend = 1.0f - hkbBlendCurveUtils::evaluateBlendCurve(0, fTimeBlendingOutFirstPersonOffset / DAT_143796058);
                if (DAT_145ac7ba8)
                    fBlend = 1.0f - fBlend;
            }
            fLooking *= fBlend;
        }

        NiMatrix3 firstPersonRot;
        if (DAT_1458ceb28->IsCameraDrivingLooking() && !IsBlendingOutFirstPersonOffset())
        {
            p3D->m_LocalTransform.m_Rotate = rot;
        }
        else
        {
            firstPersonRot.MakeXRotation(fLooking);
            firstPersonRot = rot * firstPersonRot;
            p3D->m_LocalTransform.m_Rotate = firstPersonRot;
        }

        NiAVObject* pAttach = p3D;
        BGSBodyPartData* pBodyPartData = GetBodyPartData();
        if (pBodyPartData)
        {
            BGSBodyPart* pBodyPart = pBodyPartData->GetBodyPart(BGSBodyPartDefs::LIMB_EYE);
            if (pBodyPart)
            {
                NiAVObject* pNamed = BSUtilities::GetObjectByName(p3D, *pBodyPart, true, true);
                if (pNamed)
                    pAttach = pNamed;
            }
        }

        NiPoint3 kTranslate = NiPoint3::ZERO;
        if (!DAT_1458ceb28->IsCameraDrivingLooking() || IsBlendingOutFirstPersonOffset())
        {
            NiPoint3 camPivotPos = NiPoint3::ZERO;
            DAT_1458ceb28->Get1stPersonCameraPosition(camPivotPos);
            NiPoint3 geometryOffset = NiPoint3::ZERO;
            DAT_1458ceb28->Get1stPersonGeometryOffset(geometryOffset);

            const NiTransform& kAttach = pAttach->m_WorldTransform;
            camPivotPos += geometryOffset;
            camPivotPos -= kAttach.m_Translate;
            kAttach.m_Rotate.MultiplyTranspose(camPivotPos, camPivotPos);
            NiPoint3 kPlanar(camPivotPos.x, camPivotPos.y, 0.0f);
            camPivotPos -= kPlanar;
            NiPoint3 kOffset = camPivotPos - firstPersonRot * camPivotPos;
            // Q14: the two sums are written per component, the second one from z to x; the order only decides which
            // xmm registers the components get.
            NiPoint3 kRotatedPlanar = firstPersonRot * kPlanar;
            kOffset.x += kRotatedPlanar.x;
            kOffset.y += kRotatedPlanar.y;
            kOffset.z += kRotatedPlanar.z;
            kOffset.z += geometryOffset.z;
            kOffset.y += geometryOffset.y;
            kOffset.x += geometryOffset.x;
            if (IsBlendingOutFirstPersonOffset())
                kTranslate += fBlend * kOffset;
            else
                kTranslate += kOffset;
        }
        p3D->m_LocalTransform.m_Translate = kTranslate;
    }

    NiAVObject* pShown = Get3D(false);
    if (pShown)
        pShown->m_LocalTransform.m_Translate = Location;

    NiPointer<Actor> spmount;
    bhkCharacterController* pController = 0;
    if (IsOnMount())
    {
        if (GetMount(spmount))
            pController = spmount->GetCharController();
    }
    else
    {
        pController = GetCharController();
    }

    if (pController)
    {
        NiMatrix3 rotMod;
        if (pController->GetPitchAngle() != 0.0f)
        {
            rotMod.MakeXRotation(pController->GetPitchAngle());
            rot = rot * rotMod;
        }
        if (pController->GetRollAngle() != 0.0f)
        {
            rotMod.MakeYRotation(pController->GetRollAngle());
            rot = rot * rotMod;
        }
    }

    if (pShown)
        pShown->m_LocalTransform.m_Rotate = rot;

    if (spNiPipboyLight && !Is3rdPersonVisible())
    {
        NiNode* pAttachNode = TESObjectLIGH::GetLightAttachNode(p3D);
        spNiPipboyLight->m_WorldTransform.m_Translate = Location + pAttachNode->GetWorldTranslate();
        spNiPipboyLight->m_WorldTransform.m_Rotate = pAttachNode->GetWorldRotate();
    }
}
}   // namespace f4m_140ebe600
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
