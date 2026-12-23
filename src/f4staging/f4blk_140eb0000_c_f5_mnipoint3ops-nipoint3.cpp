// src/f4staging/f4blk_140eb0000_c_f5_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <math.h>
#include <xmmintrin.h>

// @f4 0x140ebc6c0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("V16")
#pragma push_macro("V4")
namespace f4m_140ebc6c0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class AIProcess;
class Actor;
class BGSEncounterZone;
class BGSTerrainManager;
class BSAudioManager;
class BSCullingProcess;
class DynamicNavmesh;
class IOManager;
class ImageSpaceManager;
class MagicTarget;
class MoviePlayer;
class NiCamera;
class NiDirectionalLight;
class PlayerCamera;
class PlayerCharacter;
class PlayerControls;
class ProcessLists;
class ShadowSceneNode;
class Sky;
class TES;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
class bhkWorld;
class hknpBSWorld;
class hknpWorld;
struct ImageSpaceBaseData;

#define V4(n) virtual void n##a(); virtual void n##b(); virtual void n##c(); virtual void n##d();
#define V16(n) V4(n##a) V4(n##b) V4(n##c) V4(n##d)

// The per-thread memory context of the allocator, and the flag that says the thread already holds the world lock.
extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern __declspec(thread) bool DAT_146a8d539;

// Tags allocations made in its scope.
struct MemoryContextScope {
    unsigned int uiPrevious;
    MemoryContextScope(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
};

extern void FUN_141d6d890(hknpBSWorld const* self); // hknpBSWorld::markForWrite
extern void FUN_141d6d8f0(hknpBSWorld const* self); // hknpBSWorld::unmarkForRead
extern void FUN_141d6d8b0(hknpBSWorld const* self); // hknpBSWorld::unmarkForWrite

// Holds the physics world for writing unless the thread already has it.
struct WorldLock {
    enum Mode { Read, Write, None };
    hknpBSWorld* pWorld;
    Mode eMode;
    WorldLock(hknpBSWorld* apWorld) : pWorld(apWorld), eMode(Write)
    {
        if (!DAT_146a8d539) {
            if (pWorld)
                FUN_141d6d890(pWorld);
        } else {
            pWorld = 0;
            eMode = None;
        }
    }
    ~WorldLock()
    {
        if (pWorld) {
            if (eMode == Read)
                FUN_141d6d8f0(pWorld);
            else
                FUN_141d6d8b0(pWorld);
        }
    }
};

extern void FUN_14018a1b0(float* pSin, float* pCos, float Value); // DirectX::XMScalarSinCos
extern const __m128 DAT_142c5af30; // (-1, 1, 1, 1)
extern const __m128 DAT_142c5aed0; // row 2 of the identity
extern const __m128 DAT_142c5aeb0; // row 0 of the identity
extern const __m128 DAT_142c86a60; // (1, -1, 1, 1)

struct XMMATRIX {
    __m128 r[4];
};

inline XMMATRIX XMMatrixRotationZ(float Angle)
{
    float SinAngle;
    float CosAngle;
    FUN_14018a1b0(&SinAngle, &CosAngle, Angle);
    __m128 vSin = _mm_set_ss(SinAngle);
    __m128 vCos = _mm_set_ss(CosAngle);
    vCos = _mm_unpacklo_ps(vCos, vSin);
    XMMATRIX M;
    M.r[0] = vCos;
    vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 2, 0, 1));
    vCos = _mm_mul_ps(vCos, DAT_142c5af30);
    M.r[1] = vCos;
    M.r[2] = DAT_142c5aed0;
    M.r[3] = _mm_set_ps(1, 0, 0, 0);
    return M;
}

inline XMMATRIX XMMatrixRotationX(float Angle)
{
    float SinAngle;
    float CosAngle;
    FUN_14018a1b0(&SinAngle, &CosAngle, Angle);
    __m128 vSin = _mm_set_ss(SinAngle);
    __m128 vCos = _mm_set_ss(CosAngle);
    vCos = _mm_shuffle_ps(vCos, vSin, _MM_SHUFFLE(3, 0, 0, 3));
    XMMATRIX M;
    M.r[0] = DAT_142c5aeb0;
    M.r[1] = vCos;
    vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 1, 2, 0));
    vCos = _mm_mul_ps(vCos, DAT_142c86a60);
    M.r[2] = vCos;
    M.r[3] = _mm_set_ps(1, 0, 0, 0);
    return M;
}

struct NiPoint4 {
    float x;
    float y;
    float z;
    float w;
    NiPoint4& operator=(const NiPoint4& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        w = arOther.w;
        return *this;
    }
};

inline void XMStoreFloat3x4A(NiPoint4* pDestination, const XMMATRIX& M)
{
    _mm_store_ps(&pDestination[0].x, M.r[0]);
    _mm_store_ps(&pDestination[1].x, M.r[1]);
    _mm_store_ps(&pDestination[2].x, M.r[2]);
}

class __declspec(align(16)) NiMatrix3 {
public:
    NiPoint4 entry[3];

    void MakeZRotation(float afAngle) { XMStoreFloat3x4A(entry, XMMatrixRotationZ(-afAngle)); }
    void MakeXRotation(float afAngle) { XMStoreFloat3x4A(entry, XMMatrixRotationX(-afAngle)); }
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    char pad0C[0x24];
    NiMatrix3 kLocalRotate;       // 0x30
};

struct NiUpdateData {
    explicit NiUpdateData(float afTime) : fTime(afTime), pCamera(0), uiFlags(1), uiRenderObjects(0) {}
    float fTime;                  // 0x00
    NiCamera* pCamera;            // 0x08
    unsigned __int64 uiFlags;     // 0x10
    unsigned int uiRenderObjects; // 0x18
};

struct BGSEquipIndex {
    unsigned int uiIndex;
};

struct CameraOwner {
    char pad00[0x140];
    NiCamera* pCamera;
};

struct GameState {
    char pad00[0x360];
    unsigned int uiFlags;
    bool QLoading() const { return ((uiFlags >> 1) & 1) != 0; }
};

struct LoadedRefData {
    char pad00[0x18];
    float fWaterHeight;
};

class TESObjectCELL {
public:
    bool IsInterior() const { return (cellFlags & 1) != 0; }
    bool QAllowsFollowers() const { return ((formFlags >> 4) & 1) != 0; }
    char pad00[0x10];
    unsigned int formFlags;       // 0x10
    char pad14[0x2c];
    unsigned char cellFlags;      // 0x40
    char pad41[0x87];
    TESWorldSpace* pWorldSpace;   // 0xc8
};

struct bhkWorldData {
    char pad00[0x60];
    hknpBSWorld* pWorld;
};

struct SkyData {
    char pad00[0x394];
    unsigned int uiFlags;
};

// Callee declarations. Where a first parameter or a return type departs from the PDB it is a layout-equal stand-in and
// the listing passes the same pointer either way: the player (r14, or the player global) goes to the Actor and
// TESObjectREFR members as PlayerCharacter*; the magic target is this+0x110 passed as a plain pointer; Sky::GetInstance
// returns the stand-in whose flags word the listing ors at +0x394; GetbhkWorld returns the stand-in whose +0x60 is the
// physics world; commitAddBodies takes that same world pointer; BGSTerrainManager::Update takes its update type by
// const reference (the listing passes the address of a stack slot holding 2). FUN_1400f7a90 is not in the PDB mapping
// and is declared from its call site (rcx TES, rdx the cell's world space, r8b 1).
extern void FUN_140f435a0(PlayerControls* self); // PlayerControls::SetupHeldStatesForForceRelease
extern void FUN_140f43620(PlayerControls* self); // PlayerControls::ForceReleaseHeldStateHandlers
extern void FUN_140e01170(PlayerCharacter* self, BGSEquipIndex aEquipIndex); // Actor::StopAttack
extern bool FUN_1427ae1a0(void* self, NiPoint3 const& arPosition, float aBuffer); // MultiCellVisibilityData::IsPointInBounds
extern void FUN_1427adec0(void* self); // MultiCellVisibilityData::ClearCurrentVisibilityData
extern void FUN_140c6b820(void* self, int aeID, Actor* apCaster); // MagicTarget::Dispel
extern void FUN_140f0efd0(ProcessLists* self); // ProcessLists::RemoveDetectionEventsOnActors
extern void FUN_1424d7f40(DynamicNavmesh* self); // DynamicNavmesh::ForceUpdate
extern SkyData* FUN_140128cb0(); // Sky::GetInstance
extern TESWorldSpace* FUN_14040f290(PlayerCharacter const* self); // TESObjectREFR::GetWorldSpace
extern void FUN_1404936d0(TESWorldSpace* self, NiPoint3& aMapCoord, bool abInverse); // TESWorldSpace::AdjustMapMarkerCoord
extern BGSEncounterZone* FUN_1403b3400(TESObjectCELL const* self); // TESObjectCELL::GetEncounterZone
extern void FUN_140ec4e50(BGSEncounterZone* apNewZone); // SetZoneAttachDetachTimes
extern bool FUN_142485570(MoviePlayer* self); // MoviePlayer::GetPlayingSequence
extern void FUN_1403b6420(TESObjectCELL* self, PlayerCharacter* apRef); // TESObjectCELL::RemoveReference
extern void FUN_140da8ba0(PlayerCharacter* self, NiPoint3 const& arRot); // Actor::SetRotation
extern BSAudioManager& FUN_141ac9a70(); // BSAudioManager::QPlatformInstance
extern void FUN_141acce10(BSAudioManager* self, NiPoint3 const& arNewPosition); // BSAudioManager::PositionListener
extern void FUN_141acce40(BSAudioManager* self, NiPoint3 const& arFront, NiPoint3 const& arTop); // BSAudioManager::OrientListener
extern void FUN_140d69b30(); // Main::ResetTextureUpdate
extern void FUN_140d3c220(); // Main::DoBeforeNewOrLoad
extern void FUN_140e49230(AIProcess* self); // AIProcess::ClearCachedPathingLocation
extern void FUN_14040f310(PlayerCharacter* self, TESObjectCELL* apCell); // TESObjectREFR::SetParentCell
extern void FUN_1400f7d50(TES* self, TESObjectCELL* apNewInterior, NiPoint3 const* apPos); // TES::LoadInterior
extern void FUN_1400f7a90(TES* self, TESWorldSpace* apWorldSpace, bool abFlag); // sets the TES world space
extern void FUN_1400f8250(TES* self, NiPoint3 const* apPos); // TES::LeaveInterior
extern void FUN_14064d540(SkyData* self, bool abOn); // Sky::SetFastTravel
extern void FUN_1403df920(TESObjectCELL* self, PlayerCharacter* apRef, bool abOnTop); // TESObjectCELL::AddReference
extern void FUN_1400f9460(TES* self); // TES::RemoveAllGrass
extern void FUN_1400f9360(TES* self); // TES::LoadAllGrass
extern void FUN_141ca3a10(IOManager* self, int aePriority); // IOManager::LoadQueuedPriority
extern float FUN_140410b80(PlayerCharacter const* self); // TESObjectREFR::GetRelevantWaterHeight
extern bool FUN_1403b4d90(TESObjectCELL* self, NiPoint3 const& arPos, float& arHeight, void* aphOutWaterRef); // TESObjectCELL::GetWaterHeight
extern void FUN_1428101e0(ShadowSceneNode* self, BSCullingProcess* apCullingProcess); // ShadowSceneNode::ProcessQueuedLights
extern bool FUN_1403b4b60(TESObjectCELL* self, NiPoint3 const& arPos, float& arHeight); // TESObjectCELL::GetLandHeight
extern bhkWorldData* FUN_1403b49a0(TESObjectCELL const* self); // TESObjectCELL::GetbhkWorld
extern void FUN_1414be430(hknpBSWorld* self); // hknpWorld::commitAddBodies
extern bool FUN_140d7d980(PlayerCharacter* self); // Actor::SettleActorAtLocation
extern void FUN_141ba3be0(NiAVObject* self, NiUpdateData& arData); // NiAVObject::Update
extern void FUN_140d7b020(PlayerCharacter* self, float afDelta); // Actor::Update
extern void FUN_140e9e4d0(PlayerCharacter* self); // PlayerCharacter::UpdateCamera
extern TESWorldSpace* FUN_1407c2e00(TESObjectCELL const* apCurrentCell); // BGSTerrainManager::GetLODWorld
extern BGSTerrainManager* FUN_140493070(TESWorldSpace* self, bool abAllowCreate); // TESWorldSpace::GetTerrainManager
extern void FUN_1407c1800(BGSTerrainManager* self, NiPoint3 const& aViewPos, int const& aeUpdateType, bool abExteriorPreload); // BGSTerrainManager::Update
extern void FUN_142811650(ShadowSceneNode* self, NiDirectionalLight* apLight); // ShadowSceneNode::SetLocalSunLight
extern void FUN_140eb12e0(PlayerCharacter* self); // PlayerCharacter::ReAddLights
extern ImageSpaceBaseData const& FUN_1403b5280(TESObjectCELL* self); // TESObjectCELL::GetImageSpaceBaseData
extern void FUN_1427daa70(ImageSpaceManager* self, ImageSpaceBaseData const* apBaseData); // ImageSpaceManager::SetUnderwaterBaseData
extern void FUN_14124d000(PlayerCamera* self); // PlayerCamera::UpdateCameraRigidBodyPos
extern void FUN_142485670(MoviePlayer* self); // MoviePlayer::WaitForSequenceToEnd
extern void FUN_1400fd980(TES* self); // TES::SetupTemporaryParticleCache
extern bool FUN_1403b5780(TESObjectCELL const* self); // TESObjectCELL::PlayerFollowersCantWarpHere
extern void FUN_140d852d0(PlayerCharacter* self, NiPoint3 const& aLocation, float afAngle, float afPitch, TESObjectCELL* apCell, TESWorldSpace* apWorldspace, bool abUseFollowerSpacing, bool abMoveFollowersEvenIfVisible); // Actor::WarpFollowers

extern const NiPoint3 DAT_1438487c0; // NiPoint3::UNIT_Z
extern PlayerControls* DAT_1459da218;
extern BGSEquipIndex DAT_1436e000c;
extern PlayerCharacter* DAT_145aa4388;
extern void* DAT_1458d0aa8;
extern float DAT_142c8692c;
extern float DAT_142c4b1a0;
extern ProcessLists* DAT_1458cee98;
extern DynamicNavmesh* DAT_1458e0ae8;
extern MoviePlayer* DAT_146593be8;
extern float DAT_142c52e94;
extern TES* DAT_145aa4288;
extern GameState* DAT_145a73360;
extern IOManager* DAT_145fff088;
extern float DAT_145ac7c10;
extern float DAT_145ac7c14;
extern float DAT_142c4b1f4;
extern ShadowSceneNode* DAT_146721b70;
extern float DAT_142c66a64;
extern CameraOwner* DAT_145aa4358;
extern float DAT_1458d08b4;
struct NiColor {
    float r;
    float g;
    float b;
    NiColor& operator=(const NiColor& arOther)
    {
        r = arOther.r;
        g = arOther.g;
        b = arOther.b;
        return *this;
    }
};
extern NiColor DAT_145c08da0;
extern NiColor DAT_146721d0c;
extern NiColor DAT_146721d18;
extern NiAVObject* DAT_146721d28;
extern ImageSpaceManager* DAT_1467220e8;
extern PlayerCamera* DAT_1458ceb28;

// Updates a scene node for the given time and camera, with the allocations it makes tagged. The game inlines it at
// both call sites; the compiler declines to on its own here, so it is forced.
__forceinline void UpdateSceneNode(NiAVObject* apObject, float afTime, NiCamera* apCamera)
{
    MemoryContextScope kMemoryContext(0x66);
    NiUpdateData kData(afTime);
    kData.pCamera = apCamera;
    FUN_141ba3be0(apObject, kData);
}

class PlayerCharacter {
public:
    V16(p0)
    V16(p1)
    V16(p2)
    V16(p3)
    V16(p4)
    V16(p5)
    V16(p6)
    V16(p7)
    V4(p8)
    V4(p9)
    virtual void pAa();
    virtual void pAb();
    virtual void pAc();
    virtual NiAVObject* Get3D1(bool abFirstPerson) const; // slot 139: Get3D(bool)
    virtual NiAVObject* Get3D2() const;                   // slot 140: Get3D()
    V16(pB)
    V16(pC)
    V16(pD)
    V4(pE)
    V4(pF)
    virtual void pGa();
    virtual void pGb();
    virtual float GetHeading() const;                     // slot 199
    virtual void pHa();
    virtual void pHb();
    virtual void SetPosition(const NiPoint3& arPos, bool abUpdate); // slot 202
    V16(pI)
    V16(pJ)
    V16(pK)
    V16(pL)
    V16(pM)
    V4(pN)
    V4(pO)
    V4(pP)
    virtual void pQa();
    virtual void pQb();
    virtual void pQc();
    virtual void Update3DPosition();                      // slot 298

protected:
    void PositionPlayer(const NiPoint3& aPos, const NiPoint3& aAngle, TESObjectCELL* apCell, bool abResetWeather);

public:
    char pad08[0xb0];
    TESObjectCELL* pParentCell;   // 0xb8
    char padC0[0x10];
    NiPoint3 kLocation;           // 0xd0
    char padDC[0x14];
    LoadedRefData* pLoadedData;   // 0xf0
    char padF8[0x18];
    char kMagicTarget[0x1f0];     // 0x110
    AIProcess* pCurrentProcess;   // 0x300
    char pad308[0x5b0];
    NiPoint3 kExteriorPosition;   // 0x8b8
    char pad8C4[0x2b4];
    void* pBiped;                 // 0xb78
    char padB80[0x10];
    float fEyeHeight;             // 0xb90
};

// The land height plus the standing clearance.
inline bool LandHeightAbove(TESObjectCELL* apCell, const NiPoint3& arPos, float& arHeight)
{
    float fLand = 0.0f;
    if (!FUN_1403b4b60(apCell, arPos, fLand))
        return false;
    arHeight = fLand + DAT_142c66a64;
    return true;
}
// src: PC_PDB_2019 0x140ebc6c0
void PlayerCharacter::PositionPlayer(const NiPoint3& aPos, const NiPoint3& aAngle, TESObjectCELL* apCell, bool abResetWeather)
{
    NiPoint3 realPos = aPos;
    realPos.z += DAT_142c52e94;
    FUN_140f435a0(DAT_1459da218);
    FUN_140f43620(DAT_1459da218);
    FUN_140e01170(DAT_145aa4388, DAT_1436e000c);
    if (!FUN_1427ae1a0(DAT_1458d0aa8, aPos, DAT_142c4b1a0 * DAT_142c8692c))
        FUN_1427adec0(DAT_1458d0aa8);
    FUN_140c6b820(kMagicTarget, 0x19, 0);
    FUN_140f0efd0(DAT_1458cee98);

    bool bWasInterior = !pParentCell || pParentCell->IsInterior();
    bool bIsInterior = apCell->IsInterior();
    if (apCell != pParentCell)
        FUN_1424d7f40(DAT_1458e0ae8);
    if (bIsInterior ^ bWasInterior) {
        FUN_140128cb0()->uiFlags |= 0x1000000;
        if (!bWasInterior && bIsInterior) {
            kExteriorPosition = kLocation;
            TESWorldSpace* pWorldSpace = FUN_14040f290(this);
            if (pWorldSpace)
                FUN_1404936d0(pWorldSpace, kExteriorPosition, false);
        }
    }
    FUN_140ec4e50(FUN_1403b3400(apCell));
    bool bMoviePlaying = FUN_142485570(DAT_146593be8);
    if (pParentCell)
        FUN_1403b6420(pParentCell, this);
    SetPosition(realPos, true);
    FUN_140da8ba0(this, aAngle);
    float fHeading = GetHeading();
    FUN_141acce10(&FUN_141ac9a70(), NiPoint3(fEyeHeight * DAT_1438487c0.x + realPos.x, fEyeHeight * DAT_1438487c0.y + realPos.y, fEyeHeight * DAT_1438487c0.z + realPos.z));
    FUN_141acce40(&FUN_141ac9a70(), NiPoint3(sinf(fHeading), cosf(fHeading), 0.0f), DAT_1438487c0);
    FUN_140d69b30();
    FUN_140d3c220();
    FUN_140e49230(pCurrentProcess);
    FUN_14040f310(this, apCell);
    if (apCell->IsInterior()) {
        FUN_1400f7d50(DAT_145aa4288, apCell, &realPos);
    } else {
        FUN_1400f7a90(DAT_145aa4288, apCell->pWorldSpace, true);
        FUN_1400f8250(DAT_145aa4288, &realPos);
    }
    if (abResetWeather)
        FUN_14064d540(FUN_140128cb0(), true);
    FUN_14040f310(this, 0);
    FUN_1403df920(apCell, this, false);
    if (FUN_14040f290(this)) {
        FUN_1400f9460(DAT_145aa4288);
        FUN_1400f9360(DAT_145aa4288);
    }
    if (!DAT_145a73360->QLoading())
        FUN_141ca3a10(DAT_145fff088, 5);

    float fAngleZ = aAngle.z;
    float fAngleX = aAngle.x;
    float fAngleY = aAngle.y;
    while (fAngleZ > DAT_145ac7c10)
        fAngleZ -= DAT_145ac7c14;
    while (fAngleZ < -DAT_145ac7c10)
        fAngleZ += DAT_145ac7c14;
    NiMatrix3 rot;
    rot.MakeZRotation(fAngleZ);
    if (fAngleZ >= 0.0f)
        rot.MakeXRotation(fAngleX - fAngleY);
    else
        rot.MakeXRotation(fAngleY + fAngleX);
    if (Get3D2())
        Get3D2()->kLocalRotate = rot;

    float fwaterHeight = DAT_142c4b1f4;
    float fOldWaterHeight = FUN_140410b80(DAT_145aa4388);
    if (DAT_145aa4388->pLoadedData && FUN_1403b4d90(apCell, kLocation, fwaterHeight, 0))
        DAT_145aa4388->pLoadedData->fWaterHeight = fwaterHeight;

    if (pBiped) {
        FUN_1428101e0(DAT_146721b70, 0);
        if (!DAT_145a73360->QLoading()) {
            NiPoint3 kSettlePos;
            kSettlePos.x = kLocation.x;
            kSettlePos.y = kLocation.y;
            kSettlePos.z = kLocation.z;
            if (!apCell->IsInterior()) {
                float fheight;
                if (LandHeightAbove(apCell, kSettlePos, fheight)) {
                    if (fheight > kSettlePos.z) {
                        kSettlePos.z = fheight;
                        SetPosition(kSettlePos, true);
                    }
                }
            }
            if (pParentCell) {
                bhkWorldData* pbhkWorld = FUN_1403b49a0(pParentCell);
                if (pbhkWorld) {
                    hknpBSWorld* pWorld = pbhkWorld->pWorld;
                    if (pWorld) {
                        MemoryContextScope kMemoryContext(0x32);
                        WorldLock kLock(pWorld);
                        FUN_1414be430(pWorld);
                    }
                }
            }
            if (!FUN_140d7d980(this))
                SetPosition(kSettlePos, true);
        }
        Update3DPosition();
        NiAVObject* pThirdPerson = Get3D1(false);
        NiAVObject* pFirstPerson = Get3D1(true);
        if (pThirdPerson)
            UpdateSceneNode(pThirdPerson, DAT_1458d08b4, DAT_145aa4358->pCamera);
        if (pFirstPerson)
            UpdateSceneNode(pFirstPerson, DAT_1458d08b4, DAT_145aa4358->pCamera);
        FUN_140d7b020(this, 0.0f);
        FUN_140e9e4d0(this);
        TESWorldSpace* pLODWorld = FUN_1407c2e00(pParentCell);
        if (pLODWorld && FUN_140493070(pLODWorld, false)) {
            int eUpdateType = 2;
            FUN_1407c1800(FUN_140493070(pLODWorld, false), realPos, eUpdateType, false);
        } else {
            DAT_146721d0c = DAT_145c08da0;
            DAT_146721d18 = DAT_145c08da0;
            if (DAT_146721d28) {
                NiAVObject* pOld = DAT_146721d28;
                DAT_146721d28 = 0;
                if (_InterlockedDecrement(&pOld->m_uiRefCount) == 0)
                    pOld->DeleteThis();
            }
            FUN_142811650(DAT_146721b70, 0);
        }
    }
    LoadedRefData* pLoadedData = DAT_145aa4388->pLoadedData;
    if (pLoadedData)
        pLoadedData->fWaterHeight = fOldWaterHeight;
    if (!DAT_145a73360->QLoading())
        FUN_140eb12e0(DAT_145aa4388);
    FUN_1427daa70(DAT_1467220e8, &FUN_1403b5280(apCell));
    FUN_14124d000(DAT_1458ceb28);
    if (bMoviePlaying)
        FUN_142485670(DAT_146593be8);
    FUN_1400fd980(DAT_145aa4288);
    if (apCell->QAllowsFollowers() && !FUN_1403b5780(apCell)) {
        TESWorldSpace* pWorldSpace = 0;
        PlayerCharacter* pPlayer = DAT_145aa4388;
        if (!apCell->IsInterior())
            pWorldSpace = apCell->pWorldSpace;
        FUN_140d852d0(pPlayer, pPlayer->kLocation, pPlayer->GetHeading(), 0.0f, apCell, pWorldSpace, true, true);
    }
}
}   // namespace f4m_140ebc6c0
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("V16")
#pragma pop_macro("V4")
