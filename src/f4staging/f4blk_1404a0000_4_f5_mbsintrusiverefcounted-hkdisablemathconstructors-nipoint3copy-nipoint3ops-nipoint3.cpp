// src/f4staging/f4blk_1404a0000_4_f5_mbsintrusiverefcounted-hkdisablemathconstructors-nipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "Setting.h"
#include "NiPointer.h"
#include "BSPointerHandle.h"
#include "BSFixedString.h"
#include "BaseFormComponent.h"
#include "hkPlanarPrelude.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "IAnimationGraphManagerHolder.h"
#include "BSIntrusiveRefCounted.h"
#include "Actor.h"
#include "AIProcess.h"
#include <intrin.h>
#include <math.h>
#include <xmmintrin.h>
#include <DirectXMath.h>

// @f4 0x1404a4050
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("DECLARE_SLOT")
#pragma push_macro("DECLARE_TEN")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1404a4050 {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const __m128 DAT_142c4a520;        // infinity in every lane
extern const __m128 DAT_1459d99d0;    // bhkConvert::vHk2BSScaleSC

// Q14: AlignedPoint and Load are our names. Use 16-byte alignment and packed loads and stores
// for aligned points, component copies for NiPoint3, and DirectX vector operations for arithmetic.
class __declspec(align(16)) AlignedPoint : public NiPoint3A
{
public:
    AlignedPoint() {}
    AlignedPoint(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }
    AlignedPoint(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    AlignedPoint(const NiPoint3A& pt) { _mm_store_ps(&x, _mm_load_ps(&pt.x)); }
    AlignedPoint(const AlignedPoint& pt) { _mm_store_ps(&x, pt); }
    AlignedPoint(const __m128& kV) { _mm_store_ps(&x, kV); }

    static __m128 Load(const NiPoint3A& pt) { return _mm_load_ps(&pt.x); }
    operator __m128() const { return _mm_load_ps(&x); }

    const AlignedPoint& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    const AlignedPoint& operator=(const AlignedPoint& pt) { _mm_store_ps(&x, pt); return *this; }
    const AlignedPoint& operator=(const __m128& kV) { _mm_store_ps(&x, kV); return *this; }

    AlignedPoint operator-() const { return AlignedPoint(DirectX::XMVectorSubtract(DirectX::XMVectorZero(), *this)); }
    AlignedPoint operator*(float fScalar) const { return AlignedPoint(DirectX::XMVectorScale(*this, fScalar)); }
    AlignedPoint& operator+=(const AlignedPoint& pt) { _mm_store_ps(&x, DirectX::XMVectorAdd(*this, pt)); return *this; }

    static DirectX::XMVECTOR NormalizeXM(const DirectX::XMVECTOR& kV)
    {
        using namespace DirectX;
        // Q14: Keep the squared length separate and mask zero before infinity.
        const XMVECTOR lengthSq = XMVector3Dot(kV, kV);
        const XMVECTOR length = XMVectorSqrt(lengthSq);
        XMVECTOR result = XMVectorDivide(kV, length);
        result = XMVectorAndInt(result, XMVectorNotEqual(length, XMVectorZero()));
        result = XMVectorAndInt(result, XMVectorNotEqual(length, DAT_142c4a520));
        return result;
    }
    void Unitize() { *this = NormalizeXM(*this); }
    AlignedPoint Cross(const AlignedPoint& pt) const { return AlignedPoint(DirectX::XMVector3Cross(*this, pt)); }
    float Length() const
    {
        using namespace DirectX;
        const XMVECTOR length = XMVector3Length(*this);
        return XMVectorGetX(XMVectorAndInt(length, XMVectorNotEqual(length, DAT_142c4a520)));
    }
};

inline AlignedPoint operator+(const NiPoint3A& a, const AlignedPoint& b)
{
    return AlignedPoint(DirectX::XMVectorAdd(AlignedPoint::Load(a), b));
}
inline AlignedPoint operator-(const NiPoint3A& a, const AlignedPoint& b)
{
    return AlignedPoint(DirectX::XMVectorSubtract(AlignedPoint::Load(a), b));
}
inline AlignedPoint operator-(const NiPoint3A& a, const NiPoint3A& b)
{
    return AlignedPoint(DirectX::XMVectorSubtract(AlignedPoint::Load(a), AlignedPoint::Load(b)));
}

// ---- scene graph (PC_PDB_2019 layouts) ----
class NiNode;
class NiCollisionObject;
class NiTimeController;
class NiExtraDataContainer;
class NiObject : public NiRefObject {};
class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;                  // 0x10
    NiTimeController* m_spControllers;      // 0x18
    NiExtraDataContainer* pExtra;           // 0x20
};
struct NiBound
{
    NiPoint3 m_kCenter;
    float m_fRadius;
};
class NiCamera;
class NiUpdateData;
class NiAVObject : public NiObjectNET
{
public:
    void Update(NiUpdateData& arData);
    const NiPoint3& GetWorldTranslate() const { return m_kWorld.m_Translate; }
    const NiPoint3& GetTranslate() const { return m_kLocal.m_Translate; }
    NiNode* m_pkParent;                     // 0x28
    NiTransform m_kLocal;                   // 0x30
    NiTransform m_kWorld;                   // 0x70
    NiBound m_kWorldBound;                  // 0xb0
    NiTransform m_kPreviousWorld;           // 0xc0
    NiCollisionObject* m_spCollisionObject; // 0x100
    unsigned __int64 m_uFlags;              // 0x108
    unsigned __int64 uiUserData;            // 0x110
    float fFadeAmount;                      // 0x118
    unsigned char eMultType;                // 0x11c
    unsigned char cMeshLODFadingLevel;      // 0x11d
    unsigned char ucCurrentMeshLODLevel;    // 0x11e
    unsigned char ucPreviousMeshLODLevel;   // 0x11f
};
// src: PDB 1.10.155 (NiUpdateData, its members and constructor)
class NiUpdateData
{
public:
    NiUpdateData(float afTime, unsigned int auiFlags) : fTime(afTime), pCamera(0), Flags(auiFlags), RenderObjects(0), FadeNodeDepth(0) {}

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

// src: PDB 1.10.155 (NiNode, NiTObjectArray, their members)
template <class T> class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};
class NiNode : public NiAVObject
{
public:
    NiAVObject* GetAt(unsigned int i) const { return m_kChildren.GetAt(i); }

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

// src: PDB 1.10.155 (NiFrustum, NiCamera, their members)
class NiFrustum
{
public:
    float m_fLeft, m_fRight, m_fTop, m_fBottom, m_fNear, m_fFar;
    bool m_bOrtho;
};
class NiCamera : public NiAVObject
{
public:
    const NiFrustum& GetViewFrustum() const { return m_kViewFrustum; }
    bool WorldPtToScreenPt3(const NiPoint3& kPt, float& fX, float& fY, float& fZ, float fZeroTolerance) const;

    float m_aafWorldToCam[4][4];        // 0x120
    NiFrustum m_kViewFrustum;           // 0x160
};

// ---- references ----
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
class bhkNPCollisionObject;

// The reference virtuals follow the shared form slots (74 of them) in the primary table; placeholders are ours.
#define DECLARE_SLOT(n) virtual void slot##n();
#define DECLARE_TEN(prefix) DECLARE_SLOT(prefix##0) DECLARE_SLOT(prefix##1) DECLARE_SLOT(prefix##2) DECLARE_SLOT(prefix##3) DECLARE_SLOT(prefix##4) DECLARE_SLOT(prefix##5) DECLARE_SLOT(prefix##6) DECLARE_SLOT(prefix##7) DECLARE_SLOT(prefix##8) DECLARE_SLOT(prefix##9)
class CameraReference : public TESObjectREFR
{
public:
    DECLARE_SLOT(74) DECLARE_SLOT(75) DECLARE_SLOT(76) DECLARE_SLOT(77) DECLARE_SLOT(78) DECLARE_SLOT(79)
    DECLARE_TEN(8) DECLARE_TEN(9) DECLARE_TEN(10) DECLARE_TEN(11)
    DECLARE_SLOT(120) DECLARE_SLOT(121) DECLARE_SLOT(122)
    virtual NiPoint3 GetLookingAtLocation() const;   // slot 123 (+0x3d8)
    DECLARE_SLOT(124) DECLARE_SLOT(125) DECLARE_SLOT(126) DECLARE_SLOT(127) DECLARE_SLOT(128) DECLARE_SLOT(129)
    DECLARE_TEN(13) DECLARE_TEN(14) DECLARE_TEN(15) DECLARE_TEN(16) DECLARE_TEN(17) DECLARE_TEN(18)
    DECLARE_SLOT(190) DECLARE_SLOT(191)
    virtual bool IsDead(bool abNotEssential) const;  // slot 192 (+0x600)

    ObjectRefHandle FUN_140411410();
};
#undef DECLARE_TEN
#undef DECLARE_SLOT
// Q14: CameraReference and Virtuals are our names for the reference with its missing methods.
static inline CameraReference* Virtuals(TESObjectREFR* apRef) { return static_cast<CameraReference*>(apRef); }

// HandleEntry and ObjectRefHandle are our names for the table slot and the reference handle.
struct HandleEntry
{
    unsigned iHandleEntryBits;
    BSHandleRefObject* pointer;
};
extern HandleEntry DAT_1438cd030[];

// Failed lookups clear the handle as well as the reference.
// @f4-second-body 0x14000ab60
bool FUN_14000ab60(ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
    unsigned bits = aHandle.iBits;
    if (bits)
    {
        unsigned index = bits & 0x1fffff;
        unsigned age = bits & 0x3e00000;
        HandleEntry& entry = DAT_1438cd030[index];
        spSmartPointerOut = static_cast<TESObjectREFR*>(entry.pointer);
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
            (spSmartPointerOut->m_uiRefCount >> 11) != index)
        {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    }
    else
    {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

// ---- animation graphs ----
// Q14: Keep the graph manager lookup and intrusive release policy inline. GraphRefCount, GraphSmartPointer,
// ManagerPointer and AnimationGraphHolder are our names.
class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
public:
    template<class TFunctor> void ForEachAnimationGraph(TFunctor& arFunctor);
};
template <class T> struct GraphRefCount
{
    static void Release(T* apObject)
    {
        if (apObject && apObject->DecRef() == 0)
            delete apObject;
    }
};
template <class T, template <class> class TRefCountPolicy> class GraphSmartPointer
{
public:
    GraphSmartPointer() : pPtr(0) {}
    ~GraphSmartPointer() { TRefCountPolicy<T>::Release(pPtr); }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

typedef GraphSmartPointer<BSAnimationGraphManager, GraphRefCount> ManagerPointer;
namespace RagdollSystemUtils {
struct GetRagdollPoseAABBFunctor
{
    hkAabb& rRagdollPoseAABB;
    bool bSuccess;
    GetRagdollPoseAABBFunctor(hkAabb& arAABB) : rRagdollPoseAABB(arAABB), bSuccess(false) {}
};
}
// The interface's first slots with the manager accessor named (slot 4).
class AnimationGraphHolder
{
public:
    virtual ~AnimationGraphHolder();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual bool GetAnimationGraphManagerImpl(ManagerPointer& aspManager) const;
    bool GetAnimationGraphManager(ManagerPointer& aspManager) const { return GetAnimationGraphManagerImpl(aspManager); }
    // Q14: Bind the output smart pointer to a temporary for the duration of the visit.
    template<class F> void ForEachAnimationGraph(F& arFunctor, ManagerPointer&& spManager = ManagerPointer()) const
    {
        if (GetAnimationGraphManager(spManager))
            spManager->ForEachAnimationGraph(arFunctor);
    }
};
// Q14: ReferenceBases is our view of the base subobjects. It reaches the holder at 0x48 without a second null test.
struct ReferenceBases
{
    TESForm kForm;                                           // 0x0
    BSHandleRefObject kHandleRefObject;                      // 0x20
    BSTEventSink<BSActiveGraphIfInactiveEvent> kGraphSink;   // 0x30
    BSTEventSink<BSAnimationGraphEvent> kAnimationSink;      // 0x38
    BSTEventSink<BGSInventoryListEvent::Event> kInventorySink;   // 0x40
    AnimationGraphHolder kAnimationHolder;                   // 0x48
};

// Q14: Construct both owners from handles. REFRHandleSmartPointer is our short name.
class REFRHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    REFRHandleSmartPointer(ObjectRefHandle& arHandle) { FUN_14000ab60(arHandle, *this); }
};

// Q14: Use free accessors for the location and angle, and a process getter in the actor conditional.
// AsActor and GetCurrentProcess are our names.
static inline const NiPoint3A& GetLocationOnReference(const TESObjectREFR* reference) { return reference->data.Location; }
static inline const NiPoint3A& GetAngleOnReference(const TESObjectREFR* reference) { return reference->data.Angle; }
static inline AIProcess* GetCurrentProcess(const Actor* actor) { return actor->pCurrentProcess; }
static inline Actor* AsActor(TESObjectREFR* reference) { return reference->cFormType == 0x41 ? static_cast<Actor*>(reference) : 0; }

class bhkNPCollisionObject
{
public:
    bool GetAabb(hkAabb& arAabb) const;
    bool IsAddedToWorld() const;
};
bhkNPCollisionObject* FUN_140e78eb0(const AIProcess* process);
bool FUN_140d72ae0(const Actor* actor, bool aCheckMinimumSpeed);
TESObjectREFR* FUN_140408580(NiAVObject* object);
void FUN_141b92030(const NiMatrix3& matrix, const NiPoint3& origin, unsigned int count, const NiPoint3* input, NiPoint3* output);
namespace MovementUtils
{
float ComputePitchFromVector(const NiPoint3& arVector);
float ComputeHeadingFromVector(const NiPoint3& arVector);
}

// Q14: CopyRotation is our name. Copy the three aligned matrix rows in a counted loop.
static inline void CopyRotation(NiMatrix3& dest, const NiMatrix3& src)
{
    for (unsigned int i = 0; i < 3; ++i)
        reinterpret_cast<__m128&>(dest.m_pEntry[i]) = reinterpret_cast<const __m128&>(src.m_pEntry[i]);
}

// PointSpring and FloatSpring are our aliases for the two specializations.
namespace BSSpring {
template<class T> struct SpringState
{
    T Position;
    T Velocity;
    float fSpringConstant;
};
}
typedef BSSpring::SpringState<NiPoint3> PointSpring;
typedef BSSpring::SpringState<float> FloatSpring;

extern "C" float expf(float);
// @f4-second-body 0x1404a68a0
void FUN_1404a68a0(FloatSpring* self, float deltaTime, const float& target)
{
    const float delta = self->Position - target;
    const float omega = sqrtf(self->fSpringConstant);
    const float decay = expf(-(omega * deltaTime));
    const float offset = (delta + (self->Velocity + omega * delta) * deltaTime) * decay;
    self->Velocity = (self->Velocity - (self->Velocity * omega + self->fSpringConstant * delta) * deltaTime) * decay;
    self->Position = target + offset;
}

// Q14: Scaled and Difference are our names. Copy the left point and update its coordinates in place.
static inline NiPoint3 Scaled(const NiPoint3& point, float scale)
{
    NiPoint3 result = point;
    result.x *= scale;
    result.y *= scale;
    result.z *= scale;
    return result;
}

static inline NiPoint3 Difference(const NiPoint3& left, const NiPoint3& right)
{
    NiPoint3 result = left;
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
}

// @f4-second-body 0x1404a6960
void FUN_1404a6960(PointSpring* self, float deltaTime, const NiPoint3& target)
{
    const float omega = sqrtf(self->fSpringConstant);
    const NiPoint3 delta(self->Position.x - target.x, self->Position.y - target.y, self->Position.z - target.z);
    const float decay = expf(-(omega * deltaTime));
    const NiPoint3 offset = Scaled(delta + Scaled(self->Velocity + Scaled(delta, omega), deltaTime), decay);
    self->Velocity = Scaled(Difference(self->Velocity,
        Scaled(Scaled(self->Velocity, omega) + Scaled(delta, self->fSpringConstant), deltaTime)), decay);
    self->Position = target + offset;
}

class BGSSynchronizedAnimationManager
{
public:
    static BGSSynchronizedAnimationManager& QInstance();
    // Q14: Pass the handle by const reference to model the indirect argument of the nontrivial value type.
    bool FUN_140811870(const ObjectRefHandle& ahReference) const;
};
// ---- camera shot ----
class TESModel : public BaseFormComponent
{
public:
    BSFixedString cModel;                   // 0x8
    void* pTexturesA;                       // 0x10
    void* pMaterialsA;                      // 0x18
    unsigned int* pAddonsA;                 // 0x20
    unsigned char uiNumTextures;            // 0x28
    unsigned char uiNumTexturesSRGB;        // 0x29
    unsigned char uiNumAddons;              // 0x2a
    unsigned char NumMaterials;             // 0x2b
    unsigned char cFlags;                   // 0x2c
};
class TESImageSpaceModifier;
class TESImageSpaceModifiableForm : public BaseFormComponent
{
public:
    TESImageSpaceModifier* pFormImageSpaceModifying;   // 0x8
};

class TESCameraState;
class TESCamera
{
public:
    virtual ~TESCamera();
    float RotationInputX, RotationInputY;   // 0x8
    float TranslationInputX, TranslationInputY, TranslationInputZ;   // 0x10
    float fZoomInput;                       // 0x1c
    NiNode* spCameraRoot;                   // 0x20
    TESCameraState* spCurrentState;         // 0x28
    bool bEnabled;                          // 0x30
};
class BSInputEventReceiver
{
public:
    virtual ~BSInputEventReceiver();
    unsigned int unk08;                     // 0x8 (no name in the PDB facts)
};
struct IdleInputEvent;
struct UserEventEnabledEvent;
struct OtherEventEnabledEvent;
class PlayerCamera : public TESCamera, public BSInputEventReceiver, public BSTEventSink<IdleInputEvent>,
    public BSTEventSink<UserEventEnabledEvent>, public BSTEventSink<OtherEventEnabledEvent>
{
public:
    void SetWorldFOV(float afFOV) { fWorldFOV = afFOV; }
    static PlayerCamera& QInstance();
    void FUN_14124abb0(const NiPoint3& arPosition);   // Takes the camera position here.

    unsigned int unk60;                     // 0x60 (the singleton base's byte)
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCameraTarget;          // 0x64
    // TempReturnStatesA is a small array with inline space for 13 camera state pointers.
    unsigned int uiTempReturnStatesCapacity;   // 0x68 (TempReturnStatesA)
    TESCameraState* TempReturnStatesA[13];  // 0x70
    unsigned int uiTempReturnStatesSize;    // 0xd8
    TESCameraState* CameraStatesA[13];      // 0xe0
    unsigned int CameraBodyId;              // 0x148
    void* spCameraShape;                    // 0x150
    void* spPhysicsWorld;                   // 0x158
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hSavedCollidedActor;    // 0x160
    ObjectRefHandle hCollisionIgnoredReference;   // 0x164
    float fWorldFOV;                        // 0x168
};

class BSSceneGraph;
class BSShaderUtil { public: static void SetCameraFOV(BSSceneGraph* apSceneGraph, float afFOV, bool ab, NiCamera* apCamera, bool abApply); };
class BSShaderManager { public: static void SetFOV(float afFOV); };
NiCamera* FUN_140d3c6b0();   // Main::MenuRootCamera

// src: PC_PDB_2019 TESCondition
class TESConditionItem;
class TESCondition { public: TESConditionItem* pHead; };

// src: PDB 1.10.155 (BGSCameraShot, its enumerations, CAMERA_SHOT_DATA)
class BGSCameraShot : public TESForm, public TESModel, public TESImageSpaceModifiableForm
{
public:
    enum CAM_ACTION { CA_SHOOT, CA_FLY, CA_HIT, CA_ZOOM, CA_COUNT };
    enum CAM_OBJECT { CO_ATTACKER, CO_PROJECTILE, CO_TARGET, CO_LEAD_ACTOR, CO_COUNT };
    enum CAM_USER { CAM_NONE, CAM_VATS, CAM_DIALOGUE };
    struct CAMERA_SHOT_DATA
    {
        CAM_ACTION eCameraAction;
        CAM_OBJECT eLocation;
        CAM_OBJECT eTarget;
        unsigned int iFlags;
        float fPlayerTimeMult;
        float fTargetTimeMult;
        float fGlobalTimeMult;
        float fMaxTime;
        float fMinTime;
        float fTargetPercentBetweenActors;
        float fNearTargetDistance;
        float fLocationSpring;
        float fTargetSpring;
        float fRotationOffsetX;
        float fRotationOffsetY;
        float fRotationOffsetZ;
    };

    void Update(float afTime, NiPoint3 amidGroundPoint);

    CAMERA_SHOT_DATA Data;              // 0x60
    TESCondition Conditions;            // 0xa0
};
static_assert(sizeof(BGSCameraShot) == 0xa8, "BGSCameraShot");

// src: PDB 1.10.155 (BGSCameraShotContext)
class BGSCameraShotContext
{
public:
    BSSpring::SpringState<NiPoint3> LocationSpring;         // 0x00
    BSSpring::SpringState<NiPoint3> LocationRadiusSpring;   // 0x1C
    BSSpring::SpringState<float> LocationPitchSpring;       // 0x38
    BSSpring::SpringState<NiPoint3> TargetSpring;           // 0x44
    BSSpring::SpringState<NiPoint3> TargetOffscreenSpring;  // 0x60
    BSSpring::SpringState<NiPoint3> TargetRefrPosSpring;    // 0x7C
    BSSpring::SpringState<NiPoint3> RotationOffsetSpring;   // 0x98
    AlignedPoint RefrRelativeLocationPos;                  // 0xC0
    NiPointer<NiAVObject> spLocationNode;                   // 0xD0
    NiAVObject* pPrevLocationNode;
    NiPointer<NiAVObject> spTargetNode;                     // 0xE0
    NiAVObject* pPrevTargetNode;
    ObjectRefHandle hAttackerRef;                          // 0xF0
    ObjectRefHandle hTargetRef;                            // 0xF4
    // Q14: Read the camera node as a raw pointer to preserve the initial null check.
    NiNode* spCameraNode;                                   // 0xF8
    NiPointer<NiAVObject> spImagespaceTarget;               // 0x100
    void* hCameraHandle;                                  // 0x108, resource handle
    BSFixedString PrevCameraModel;
    BGSCameraShot::CAM_USER eCamUser;                       // 0x118
    float fTargetOffscreenBorder;                           // 0x11C
    float fCameraPosPitch;                                  // 0x120
    float fCameraPosYaw;                                    // 0x124
    char cCameraHasRotation;
    bool bResetSprings;
    bool bReferenceRelative;                                // 0x12A
    bool bSynchronizedAnimActive;                           // 0x12B
    bool bEnableFOVChange;                                  // 0x12C
    NiPoint3 CurrentCameraPos;                              // 0x130
};
static_assert(sizeof(BGSCameraShotContext) == 0x140 && offsetof(BGSCameraShotContext, CurrentCameraPos) == 0x130, "BGSCameraShotContext");

extern BGSCameraShotContext& DAT_1436eb8d0;     // BGSCameraShot::rContext
extern PlayerCamera* DAT_1458ceb28;
inline PlayerCamera& PlayerCamera::QInstance() { return *DAT_1458ceb28; }
extern BSSceneGraph* DAT_145aa4358;
extern BGSSynchronizedAnimationManager* DAT_1459d7608;
inline BGSSynchronizedAnimationManager& BGSSynchronizedAnimationManager::QInstance() { return *DAT_1459d7608; }
extern float DAT_145b5b6d4;
extern const NiMatrix3 DAT_143848810;
extern const NiPoint3 DAT_1438487e0;            // no position
extern SettingT<GameSettingCollection> fCameraShotPitchAdjustDist;
extern SettingT<GameSettingCollection> fCameraShotPitchAdjustSpring;
extern SettingT<GameSettingCollection> fCameraShotBaseActorRadiusSpring;
extern SettingT<GameSettingCollection> fCameraShotActorRadiusStrength;
extern const float DAT_1436eb918;
extern SettingT<GameSettingCollection> fCameraShotTargetReferencePosSpring;
extern SettingT<GameSettingCollection> fCameraShotRotationOffsetSpring;
extern float DAT_14384e978;

// SqrLength is our name for the squared speed calculation.
inline float SqrLength(const NiPoint3& pt) { return pt.x * pt.x + pt.y * pt.y + pt.z * pt.z; }

// src: PDB 1.10.155 (BSMIN, BSMAX)
template <class T> inline T BSMIN(T a, T b) { return a < b ? a : b; }
template <class T> inline T BSMAX(T a, T b) { return a > b ? a : b; }

// src: PC_PDB_2019 0x1404a4050
void BGSCameraShot::Update(float afTime, NiPoint3 amidGroundPoint)
{
    if (DAT_1436eb8d0.spCameraNode)
    {
        NiUpdateData UpdateData(afTime, 1);
        DAT_1436eb8d0.spCameraNode->Update(UpdateData);
        // Q14: Test the unsigned child count with <= 0 before reading the first child.
        NiCamera* pcamera = static_cast<NiCamera*>(DAT_1436eb8d0.spCameraNode->m_kChildren.m_usSize <= 0
            ? 0 : DAT_1436eb8d0.spCameraNode->GetAt(0));
        if (pcamera)
            DAT_1436eb8d0.CurrentCameraPos = pcamera->GetWorldTranslate();
        else
            DAT_1436eb8d0.CurrentCameraPos = DAT_1436eb8d0.spCameraNode->GetTranslate();

        AlignedPoint cameraPos(DAT_1436eb8d0.CurrentCameraPos);
        float ftime = DAT_145b5b6d4;

        REFRHandleSmartPointer spattacker(DAT_1436eb8d0.hAttackerRef);
        REFRHandleSmartPointer sptarget(DAT_1436eb8d0.hTargetRef);
        NiMatrix3 rot;
        CopyRotation(rot, DAT_143848810);

        if (!DAT_1436eb8d0.bSynchronizedAnimActive && spattacker)
        {
            if (sptarget && spattacker != sptarget)
            {
                AlignedPoint targetDir(NiPoint3::ZERO);
                if (!(amidGroundPoint == DAT_1438487e0))
                    targetDir = AlignedPoint(amidGroundPoint.x - GetLocationOnReference(spattacker).x,
                        amidGroundPoint.y - GetLocationOnReference(spattacker).y,
                        amidGroundPoint.z - GetLocationOnReference(spattacker).z);
                else
                    targetDir = GetLocationOnReference(sptarget) - GetLocationOnReference(spattacker);
                if (Data.eLocation == CO_TARGET)
                    targetDir = -targetDir;
                float ftargetPitch = MovementUtils::ComputePitchFromVector(targetDir);

                AlignedPoint lookAtDir(Virtuals(sptarget)->GetLookingAtLocation() - Virtuals(spattacker)->GetLookingAtLocation());
                if (Data.eLocation == CO_TARGET)
                    lookAtDir = -lookAtDir;
                float frefrLookPitchDiff = MovementUtils::ComputePitchFromVector(lookAtDir) - ftargetPitch;

                // Q14: Write the pitch divisor as a subtraction from zero.
                float fscale = BSMIN(BSMAX((cameraPos.Length() - fCameraShotPitchAdjustDist.Float()) /
                    (0.0f - fCameraShotPitchAdjustDist.Float()), 0.0f), 1.0f);
                frefrLookPitchDiff *= fscale;
                if (DAT_1436eb8d0.LocationPitchSpring.Position == 0.0f)
                    DAT_1436eb8d0.LocationPitchSpring.Position = frefrLookPitchDiff;
                DAT_1436eb8d0.LocationPitchSpring.fSpringConstant = fCameraShotPitchAdjustSpring.Float();
                FUN_1404a68a0(&DAT_1436eb8d0.LocationPitchSpring, ftime, frefrLookPitchDiff);

                DAT_1436eb8d0.fCameraPosYaw = MovementUtils::ComputeHeadingFromVector(targetDir);
                DAT_1436eb8d0.fCameraPosPitch = -(ftargetPitch + DAT_1436eb8d0.LocationPitchSpring.Position);
            }
            else if (!Virtuals(spattacker)->IsDead(false))
            {
                DAT_1436eb8d0.fCameraPosYaw = GetAngleOnReference(spattacker).z;
                DAT_1436eb8d0.fCameraPosPitch = 0.0f;
            }
        }

        NiPointer<TESObjectREFR> splocationRef = FUN_140408580(DAT_1436eb8d0.spLocationNode);
        if (DAT_1436eb8d0.eCamUser != CAM_DIALOGUE)
            DAT_1436eb8d0.bSynchronizedAnimActive |= splocationRef &&
                BGSSynchronizedAnimationManager::QInstance().FUN_140811870(Virtuals(splocationRef)->FUN_140411410());

        rot.FromEulerAnglesZXY(DAT_1436eb8d0.fCameraPosYaw, DAT_1436eb8d0.fCameraPosPitch, 0.0f);
        AlignedPoint cameraLocalPos = cameraPos;
        FUN_141b92030(rot, NiPoint3::ZERO, 1, &cameraLocalPos, &cameraPos);

        DAT_1436eb8d0.LocationRadiusSpring.fSpringConstant = fCameraShotBaseActorRadiusSpring.Float();
        if (splocationRef && DAT_1436eb8d0.LocationRadiusSpring.fSpringConstant > 0.0f)
        {
            Actor* pactor = AsActor(splocationRef);
            AIProcess* pprocess = pactor ? GetCurrentProcess(pactor) : 0;
            bhkNPCollisionObject* pposeBound = 0;
            if (pprocess)
                pposeBound = FUN_140e78eb0(pprocess);
            hkAabb aabb;
            if (pposeBound && pposeBound->GetAabb(aabb))
            {
                AlignedPoint camXYAdjust(NiPoint3::ZERO);
                NiPointer<TESObjectREFR> sptargetRef = FUN_140408580(DAT_1436eb8d0.spTargetNode);
                if (sptargetRef && splocationRef != sptargetRef)
                {
                    if (!pposeBound->IsAddedToWorld())
                    {
                        RagdollSystemUtils::GetRagdollPoseAABBFunctor funct(aabb);
                        reinterpret_cast<ReferenceBases*>(pactor)->kAnimationHolder.ForEachAnimationGraph(funct);
                    }
                    hkVector4 halfExtents;
                    aabb.getHalfExtents(halfExtents);
                    AlignedPoint extents(DirectX::XMVectorMultiply(halfExtents.getQuad(), DAT_1459d99d0));

                    AlignedPoint camToTargetRef = GetLocationOnReference(sptargetRef) - (GetLocationOnReference(splocationRef) + cameraPos);
                    camToTargetRef.z = 0.0f;
                    camToTargetRef.Unitize();
                    AlignedPoint camToLocationRef(-cameraPos.x, -cameraPos.y, 0.0f);
                    camToLocationRef.Unitize();

                    AlignedPoint locationTargetCross = camToLocationRef.Cross(camToTargetRef);
                    // Q14: Normalize the second cross product directly here.
                    AlignedPoint camToTargetPerp(AlignedPoint::NormalizeXM(DirectX::XMVector3Cross(locationTargetCross, camToTargetRef)));

                    float fextent = AlignedPoint(DirectX::XMVectorMultiply(extents, camToTargetPerp)).Length();
                    float fadjust = BSMAX(0.0f, (fextent - (camToTargetPerp.x * cameraPos.x + camToTargetPerp.y * cameraPos.y)) *
                        fCameraShotActorRadiusStrength.Float());
                    camXYAdjust = camToTargetPerp * fadjust;
                }

                if (DAT_1436eb8d0.LocationRadiusSpring.Position == DAT_1438487e0)
                    DAT_1436eb8d0.LocationRadiusSpring.Position = camXYAdjust;
                FUN_1404a6960(&DAT_1436eb8d0.LocationRadiusSpring, ftime, camXYAdjust);
                cameraPos += DAT_1436eb8d0.LocationRadiusSpring.Position;
            }
        }

        TESObjectREFR* plocationRefr = DAT_1436eb8d0.bReferenceRelative ? FUN_140408580(DAT_1436eb8d0.spLocationNode) : 0;
        TESObjectREFR* ptargetRefr = DAT_1436eb8d0.bReferenceRelative ? FUN_140408580(DAT_1436eb8d0.spTargetNode) : 0;

        if (DAT_1436eb8d0.spLocationNode)
        {
            DAT_1436eb8d0.LocationSpring.fSpringConstant = Data.fLocationSpring;
            if (Data.fLocationSpring > 0.0f)
            {
                if (plocationRefr && DAT_1436eb8d0.RefrRelativeLocationPos != DAT_1438487e0)
                {
                    AlignedPoint locationRefrPos = GetLocationOnReference(plocationRefr);
                    DAT_1436eb8d0.LocationSpring.Position -= DAT_1436eb8d0.RefrRelativeLocationPos;
                    // Q14: Build both relative spring targets as aligned points, one coordinate at a time.
                    FUN_1404a6960(&DAT_1436eb8d0.LocationSpring, ftime,
                        AlignedPoint(DAT_1436eb8d0.spLocationNode->GetWorldTranslate().x - locationRefrPos.x,
                            DAT_1436eb8d0.spLocationNode->GetWorldTranslate().y - locationRefrPos.y,
                            DAT_1436eb8d0.spLocationNode->GetWorldTranslate().z - locationRefrPos.z));
                    DAT_1436eb8d0.LocationSpring.Position += locationRefrPos;
                }
                else
                {
                    FUN_1404a6960(&DAT_1436eb8d0.LocationSpring, ftime, DAT_1436eb8d0.spLocationNode->GetWorldTranslate());
                }
                cameraPos += DAT_1436eb8d0.LocationSpring.Position;
            }
            else
            {
                cameraPos += DAT_1436eb8d0.spLocationNode->GetWorldTranslate();
                DAT_1436eb8d0.LocationSpring.Position = cameraPos;
            }

            PlayerCamera::QInstance().FUN_14124abb0(cameraPos);
            float ffov = DAT_14384e978;
            if (pcamera && DAT_1436eb8d0.bEnableFOVChange)
            {
                const NiFrustum& rfrustum = pcamera->GetViewFrustum();
                float faspect = 16.0f / 9.0f / (rfrustum.m_fRight / rfrustum.m_fTop);
                ffov = atanf(faspect * rfrustum.m_fRight) * (DAT_1436eb918 * 2.0f);
            }
            PlayerCamera::QInstance().SetWorldFOV(ffov);
            BSShaderUtil::SetCameraFOV(DAT_145aa4358, ffov, false, 0, true);
            BSShaderManager::SetFOV(ffov);
        }

        if (DAT_1436eb8d0.spTargetNode)
        {
            DAT_1436eb8d0.TargetSpring.fSpringConstant = Data.fTargetSpring;
            Actor* ptargetActor = ptargetRefr ? AsActor(ptargetRefr) : 0;
            if (Data.fTargetSpring > 0.0f && !(ptargetActor && FUN_140d72ae0(ptargetActor, false)))
            {
                if (ptargetRefr)
                {
                    if (DAT_1436eb8d0.TargetRefrPosSpring.Position == DAT_1438487e0)
                        DAT_1436eb8d0.TargetRefrPosSpring.Position = GetLocationOnReference(ptargetRefr);
                    DAT_1436eb8d0.TargetSpring.Position -= DAT_1436eb8d0.TargetRefrPosSpring.Position;
                    const NiPoint3& rorigin = GetLocationOnReference(ptargetRefr);
                    const NiPoint3& rtarget = DAT_1436eb8d0.spTargetNode->GetWorldTranslate();
                    FUN_1404a6960(&DAT_1436eb8d0.TargetSpring, ftime,
                        AlignedPoint(rtarget.x - rorigin.x, rtarget.y - rorigin.y, rtarget.z - rorigin.z));
                    DAT_1436eb8d0.TargetRefrPosSpring.fSpringConstant = fCameraShotTargetReferencePosSpring.Float();
                    FUN_1404a6960(&DAT_1436eb8d0.TargetRefrPosSpring, ftime, GetLocationOnReference(ptargetRefr));
                    DAT_1436eb8d0.TargetSpring.Position += DAT_1436eb8d0.TargetRefrPosSpring.Position;

                    if (DAT_1436eb8d0.fTargetOffscreenBorder > 0.0f)
                    {
                        NiPoint3 targetScreenPos(NiPoint3::ZERO);
                        FUN_140d3c6b0()->WorldPtToScreenPt3(DAT_1436eb8d0.spTargetNode->GetWorldTranslate(),
                            targetScreenPos.x, targetScreenPos.y, targetScreenPos.z, 1e-5f);
                        if (targetScreenPos.z < 0.0f
                            || targetScreenPos.x < DAT_1436eb8d0.fTargetOffscreenBorder
                            || targetScreenPos.x > 1.0f - DAT_1436eb8d0.fTargetOffscreenBorder
                            || targetScreenPos.y < DAT_1436eb8d0.fTargetOffscreenBorder
                            || targetScreenPos.y > 1.0f - DAT_1436eb8d0.fTargetOffscreenBorder)
                        {
                            if (DAT_1436eb8d0.TargetOffscreenSpring.Velocity == NiPoint3::ZERO)
                                DAT_1436eb8d0.TargetOffscreenSpring.Position = DAT_1436eb8d0.TargetSpring.Position;
                            // Q14: Keep the spring step in each branch that advances it.
                            FUN_1404a6960(&DAT_1436eb8d0.TargetOffscreenSpring, ftime, DAT_1436eb8d0.spTargetNode->GetWorldTranslate());
                            DAT_1436eb8d0.TargetSpring.Position = DAT_1436eb8d0.TargetOffscreenSpring.Position;
                        }
                        else if (SqrLength(DAT_1436eb8d0.TargetOffscreenSpring.Velocity) > 1e-6f)
                        {
                            FUN_1404a6960(&DAT_1436eb8d0.TargetOffscreenSpring, ftime, DAT_1436eb8d0.spTargetNode->GetWorldTranslate());
                            DAT_1436eb8d0.TargetSpring.Position = DAT_1436eb8d0.TargetOffscreenSpring.Position;
                        }
                        else
                        {
                            DAT_1436eb8d0.TargetOffscreenSpring.Velocity = NiPoint3::ZERO;
                            DAT_1436eb8d0.TargetOffscreenSpring.Position = NiPoint3::ZERO;
                        }
                    }
                }
                else
                {
                    FUN_1404a6960(&DAT_1436eb8d0.TargetSpring, ftime, DAT_1436eb8d0.spTargetNode->GetWorldTranslate());
                }
            }
            else
            {
                DAT_1436eb8d0.TargetSpring.Position = DAT_1436eb8d0.spTargetNode->GetWorldTranslate();
            }
        }

        DAT_1436eb8d0.RotationOffsetSpring.fSpringConstant = fCameraShotRotationOffsetSpring.Float();
        FUN_1404a6960(&DAT_1436eb8d0.RotationOffsetSpring, ftime, NiPoint3(Data.fRotationOffsetX, Data.fRotationOffsetY, Data.fRotationOffsetZ));

        DAT_1436eb8d0.RefrRelativeLocationPos = plocationRefr ? static_cast<const NiPoint3&>(GetLocationOnReference(plocationRefr)) : DAT_1438487e0;
    }
}
}   // namespace f4m_1404a4050
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("DECLARE_SLOT")
#pragma pop_macro("DECLARE_TEN")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
