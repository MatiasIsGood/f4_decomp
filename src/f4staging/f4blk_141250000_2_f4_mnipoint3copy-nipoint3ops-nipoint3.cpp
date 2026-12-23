// src/f4staging/f4blk_141250000_2_f4_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x141252c90
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141252c90 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class HandleManager;
class BGSKeyword;
class TBO_InstanceData;
class NiNode;

struct NiPoint4 {
    float x;   // 0x0
    float y;   // 0x4
    float z;   // 0x8
    float w;   // 0xc
};

class NiMatrix3 {
public:
    NiPoint4 m_pEntry[3];   // 0x0
};

struct NiTransform {
    NiMatrix3 m_Rotate;      // 0x0
    NiPoint3 m_Translate;    // 0x30
    float m_fScale;          // 0x3c
};

class NiAVObject {
public:
    virtual ~NiAVObject();

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    NiNode* m_pkParent;      // 0x28
    NiTransform m_kLocal;    // 0x30
    NiTransform m_kWorld;    // 0x70
};

class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

// vtable stand-ins: only the slots this function calls are named
class TESForm {
public:
    virtual ~TESForm();
    virtual void Unk001();

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
};

class TESObjectREFRSink30 { public: virtual ~TESObjectREFRSink30(); };
class TESObjectREFRSink38 { public: virtual ~TESObjectREFRSink38(); };
class TESObjectREFRSink40 { public: virtual ~TESObjectREFRSink40(); };
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;   // slot 1 (+0x8)
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public TESObjectREFRSink30, public TESObjectREFRSink38,
                      public TESObjectREFRSink40, public IAnimationGraphManagerHolder, public IKeywordFormBase {
public:
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual NiAVObject* Get3D(bool abFirstPerson) const;   // slot 139 (+0x458)

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    TBO_InstanceData* GetInstanceData() const { return spExtraList->GetInstanceData(); }

    uint64_t uiUnk58;   // 0x58
    uint64_t uiUnk60;   // 0x60
    uint64_t uiUnk68;   // 0x68
    uint64_t uiUnk70;   // 0x70
    uint64_t uiUnk78;   // 0x78
    uint64_t uiUnk80;   // 0x80
    uint64_t uiUnk88;   // 0x88
    uint64_t uiUnk90;   // 0x90
    uint64_t uiUnk98;   // 0x98
    uint64_t uiUnkA0;   // 0xa0
    uint64_t uiUnkA8;   // 0xa8
    uint64_t uiUnkB0;   // 0xb0
    uint64_t uiUnkB8;   // 0xb8
    NiPoint3 kAngle;      // 0xc0 (data.angle)
    float fPadCC;         // 0xcc
    NiPoint3 kLocation;   // 0xd0 (data.location)
    float fPadDC;         // 0xdc
    uint64_t uiUnkE0;   // 0xe0
    uint64_t uiUnkE8;   // 0xe8
    uint64_t uiUnkF0;   // 0xf0
    uint64_t uiUnkF8;   // 0xf8
    ExtraDataList* spExtraList;   // 0x100 (BSTSmartPointer<ExtraDataList>)
};

struct MiddleHighProcessData {
    uint64_t uiUnk00;   // 0x0
    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    unsigned int uiUnk28;   // 0x28
    unsigned int uiFlags;   // 0x2c
};

class AIProcess {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > FUN_140e75370() const;   // AIProcess::GetOccupiedFurniture

    uint64_t uiUnk00;   // 0x0
    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    uint64_t uiUnk28;   // 0x28
    uint64_t uiUnk30;   // 0x30
    uint64_t uiUnk38;   // 0x38
    uint64_t uiUnk40;   // 0x40
    uint64_t uiUnk48;   // 0x48
    uint64_t uiUnk50;   // 0x50
    MiddleHighProcessData* pMiddleHigh;   // 0x58
};

class Actor : public TESObjectREFR {
public:
    bool IsOnMount() const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetMountHandle() const;
    float GetEyeLevel() const;

    uint64_t uiUnk108;   // 0x108
    uint64_t uiUnk110;   // 0x110
    uint64_t uiUnk118;   // 0x118
    uint64_t uiUnk120;   // 0x120
    uint64_t uiUnk128;   // 0x128
    uint64_t uiUnk130;   // 0x130
    uint64_t uiUnk138;   // 0x138
    uint64_t uiUnk140;   // 0x140
    uint64_t uiUnk148;   // 0x148
    uint64_t uiUnk150;   // 0x150
    uint64_t uiUnk158;   // 0x158
    uint64_t uiUnk160;   // 0x160
    uint64_t uiUnk168;   // 0x168
    uint64_t uiUnk170;   // 0x170
    uint64_t uiUnk178;   // 0x178
    uint64_t uiUnk180;   // 0x180
    uint64_t uiUnk188;   // 0x188
    uint64_t uiUnk190;   // 0x190
    uint64_t uiUnk198;   // 0x198
    uint64_t uiUnk1A0;   // 0x1a0
    uint64_t uiUnk1A8;   // 0x1a8
    uint64_t uiUnk1B0;   // 0x1b0
    uint64_t uiUnk1B8;   // 0x1b8
    uint64_t uiUnk1C0;   // 0x1c0
    uint64_t uiUnk1C8;   // 0x1c8
    uint64_t uiUnk1D0;   // 0x1d0
    uint64_t uiUnk1D8;   // 0x1d8
    uint64_t uiUnk1E0;   // 0x1e0
    uint64_t uiUnk1E8;   // 0x1e8
    uint64_t uiUnk1F0;   // 0x1f0
    uint64_t uiUnk1F8;   // 0x1f8
    uint64_t uiUnk200;   // 0x200
    uint64_t uiUnk208;   // 0x208
    uint64_t uiUnk210;   // 0x210
    uint64_t uiUnk218;   // 0x218
    uint64_t uiUnk220;   // 0x220
    uint64_t uiUnk228;   // 0x228
    uint64_t uiUnk230;   // 0x230
    uint64_t uiUnk238;   // 0x238
    uint64_t uiUnk240;   // 0x240
    uint64_t uiUnk248;   // 0x248
    uint64_t uiUnk250;   // 0x250
    uint64_t uiUnk258;   // 0x258
    uint64_t uiUnk260;   // 0x260
    uint64_t uiUnk268;   // 0x268
    uint64_t uiUnk270;   // 0x270
    uint64_t uiUnk278;   // 0x278
    uint64_t uiUnk280;   // 0x280
    uint64_t uiUnk288;   // 0x288
    uint64_t uiUnk290;   // 0x290
    uint64_t uiUnk298;   // 0x298
    uint64_t uiUnk2A0;   // 0x2a0
    uint64_t uiUnk2A8;   // 0x2a8
    uint64_t uiUnk2B0;   // 0x2b0
    uint64_t uiUnk2B8;   // 0x2b8
    uint64_t uiUnk2C0;   // 0x2c0
    uint64_t uiUnk2C8;   // 0x2c8
    uint64_t uiUnk2D0;   // 0x2d0
    uint64_t uiUnk2D8;   // 0x2d8
    uint64_t uiUnk2E0;   // 0x2e0
    uint64_t uiUnk2E8;   // 0x2e8
    uint64_t uiUnk2F0;   // 0x2f0
    uint64_t uiUnk2F8;   // 0x2f8
    AIProcess* pCurrentProcess;   // 0x300
};

class PlayerCamera;
class TESCamera;

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer(const NiPointer& arPointer) : m_pObject(arPointer.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// BSPointerHandleManager<>::HandleEntry (0x10)
struct HandleEntry {
    unsigned int iBits;            // 0x0
    unsigned int uiPad04;          // 0x4
    BSHandleRefObject* pObject;    // 0x8
};
extern HandleEntry DAT_1438cd030[];

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
bool FUN_14000ac90(const ObjectRefHandle& arHandle, NiPointer<TESObjectREFR>& arSmartPointer)
{
    const unsigned int uiBits = arHandle.iBits;
    if (uiBits) {
        const unsigned int uiIndex = uiBits & 0x1FFFFF;
        const unsigned int uiAge = uiBits & 0x3E00000;
        HandleEntry& rEntry = DAT_1438cd030[uiIndex];
        arSmartPointer = static_cast<TESObjectREFR*>(rEntry.pObject);
        if (!(rEntry.iBits & 0x4000000) || (rEntry.iBits & 0x3E00000) != uiAge
            || (static_cast<BSHandleRefObject*>(arSmartPointer.m_pObject)->m_uiRefCount >> 11) != uiIndex)
            arSmartPointer = 0;
    } else {
        arSmartPointer = 0;
    }
    return arSmartPointer != 0;
}

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        return FUN_14000ac90(arHandle, arSmartPointer);
    }
};

template <class T>
inline NiPointer<T> LookupSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    NiPointer<T> spObject;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arHandle, spObject);
    return spObject;
}

class PlayerCamera {
public:
    bool GetCameraTarget(NiPointer<Actor>& arTarget) const;
};

class TESCameraState {
public:
    virtual ~TESCameraState();

    uint64_t uiUnk08;    // 0x8
    uint64_t uiUnk10;    // 0x10
    PlayerCamera* pCamera;   // 0x18
    unsigned int uiId;   // 0x20
    unsigned int uiUnk24;   // 0x24
};

struct NiQuaternion {
    float w;   // 0x0
    float x;   // 0x4
    float y;   // 0x8
    float z;   // 0xc
};

struct NiPoint2 {
    float x;   // 0x0
    float y;   // 0x4
};

class ThirdPersonState : public TESCameraState {
protected:
    void UpdateTranslation(const NiMatrix3& arRotation, NiAVObject* apTargetBone);
    void HandleCameraCollision(NiAVObject* apTargetBone);

public:
    NiQuaternion Rotation;                  // 0x28
    NiQuaternion AnimationRotation;         // 0x38
    NiPoint3 Translation;                   // 0x48
    NiPoint3 PreCollisionTranslation;       // 0x54
    NiPoint3 TargetShoulderOffset;          // 0x60
    NiPoint3 CurrentShoulderOffset;         // 0x6c
    NiPoint3 AnimationTranslation;          // 0x78
    NiPoint3 LastTranslation;               // 0x84
    NiPoint3 RootOffset;                    // 0x90
    NiPoint3 SideOffsetCollisionBlend;      // 0x9c
    NiPoint3 NearestHit;                    // 0xa8
    NiPoint3 NearestHitDir;                 // 0xb4
    NiPoint2 FreeRotation;                  // 0xc0
    uint64_t AnimatedBoneName;              // 0xc8 (BSFixedString)
    NiAVObject* p3rdPersonCameraObj;        // 0xd0
    NiNode* p3rdPersonFOVControl;           // 0xd8
    uint64_t spAnimatedBone;                // 0xe0 (NiPointer<NiAVObject>)
    float fTargetZoomOffset;                // 0xe8
    float fCurrentZoomOffset;               // 0xec
    float fTargetYaw;                       // 0xf0
    float fCurrentYaw;                      // 0xf4
    float fCameraHeightAdjust;              // 0xf8
    float fSavedZoomOffset;                 // 0xfc
    float fPitchZoomOffset;                 // 0x100
    float fZoomChange;                      // 0x104
    NiPoint2 _StartTogglePOVFreeRot;        // 0x108
    float fCollisionRecoveryFactor;         // 0x110
    float fSavedCollisionPercent;           // 0x114
    float fAnimationBlend;                  // 0x118
    float fAnimationBlendDirection;         // 0x11c
    float fSearchDistanceBlend;             // 0x120
    float fSearchLastCameraYaw;             // 0x124
    bool bFreeRotationEnabled;              // 0x128
    bool bZoomingInto1st;                   // 0x129
    bool bShow3rdPersonModel;               // 0x12a
    bool bPreserveRotation;                 // 0x12b
    bool bAnimatorMode;                     // 0x12c
    bool bApplyOffsets;                     // 0x12d
};

struct PlayerPointer {
    operator Actor*() const { return pPlayer; }
    Actor* operator->() const { return pPlayer; }
    Actor* pPlayer;   // 0x0
};
extern PlayerPointer DAT_145aa4388;   // the player
extern Actor* DAT_1459d6fd0;
extern BGSKeyword* DAT_145a01530;
extern SettingT<INISettingCollection> fVanityModeMinDist_G;
extern SettingT<INISettingCollection> fVanityModeMaxDist_G;
extern SettingT<INISettingCollection> fVertibirdVanityModeMinDist_G;
extern SettingT<INISettingCollection> fVertibirdVanityModeMaxDist_G;

template <class T, class U>
inline bool operator==(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arLHS, const BSPointerHandle<U, BSUntypedPointerHandle<21, 5> >& arRHS)
{
    return arLHS.iBits == arRHS.iBits;
}

inline NiPoint3 operator*(const NiPoint3& arPoint, const NiMatrix3& arMatrix)
{
    return NiPoint3(arPoint.x * arMatrix.m_pEntry[0].x + arPoint.y * arMatrix.m_pEntry[1].x + arPoint.z * arMatrix.m_pEntry[2].x,
                    arPoint.x * arMatrix.m_pEntry[0].y + arPoint.y * arMatrix.m_pEntry[1].y + arPoint.z * arMatrix.m_pEntry[2].y,
                    arPoint.x * arMatrix.m_pEntry[0].z + arPoint.y * arMatrix.m_pEntry[1].z + arPoint.z * arMatrix.m_pEntry[2].z);
}

// src: PC_PDB_2019 0x141252c90
void ThirdPersonState::UpdateTranslation(const NiMatrix3& arRotation, NiAVObject* apTargetBone)
{
    NiPointer<Actor> sptarget;
    if (pCamera->GetCameraTarget(sptarget)) {
        if (DAT_145aa4388->IsOnMount() && DAT_145aa4388->GetMountHandle() == sptarget->GetHandle()) {
            MiddleHighProcessData* pMiddleHigh = sptarget->pCurrentProcess->pMiddleHigh;
            if (pMiddleHigh)
                pMiddleHigh->uiFlags &= ~0x200;
        }
        NiAVObject* p3D = sptarget->Get3D(false);
        NiPoint3& rkTranslation = Translation;
        if (p3D) {
            rkTranslation.x = p3D->m_kWorld.m_Translate.x + rkTranslation.x;
            rkTranslation.y = p3D->m_kWorld.m_Translate.y + rkTranslation.y;
            rkTranslation.z = p3D->m_kWorld.m_Translate.z + rkTranslation.z;
        } else {
            rkTranslation.x = sptarget->kLocation.x + rkTranslation.x;
            rkTranslation.y = sptarget->kLocation.y + rkTranslation.y;
            rkTranslation.z = sptarget->kLocation.z + rkTranslation.z;
        }
        NiPointer<TESObjectREFR> spfurniture = LookupSmartPointer(sptarget.m_pObject->pCurrentProcess->FUN_140e75370());
        if (spfurniture && DAT_145a01530 && spfurniture->HasKeyword(DAT_145a01530, spfurniture->GetInstanceData())) {
            Translation.z += sptarget->GetEyeLevel();
        } else if (bApplyOffsets) {
            Translation.z += sptarget->GetEyeLevel();
            NiPoint3 kOffset = CurrentShoulderOffset;
            if (sptarget == DAT_1459d6fd0)
                kOffset.y -= (fVanityModeMaxDist_G.uValue.f - fVanityModeMinDist_G.uValue.f) * fCurrentZoomOffset + fVanityModeMinDist_G.uValue.f;
            else
                kOffset.y -= (fVertibirdVanityModeMaxDist_G.uValue.f - fVertibirdVanityModeMinDist_G.uValue.f) * fCurrentZoomOffset + fVertibirdVanityModeMinDist_G.uValue.f;
            kOffset.y -= fPitchZoomOffset;
            Translation += kOffset * arRotation;
        }
        PreCollisionTranslation = Translation;
        HandleCameraCollision(apTargetBone);
    }
}
}   // namespace f4m_141252c90
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
