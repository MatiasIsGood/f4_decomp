#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "Actor.h"
#include <math.h>
#include <xmmintrin.h>

#include "hkPlanarPrelude.h"
class hknpBSWorld;
class hknpCharacterContext;
class BSFadeNode;
class NiCamera;
class ActiveEffect;
class VATSCommand;
class BGSFootIkRaycastInterfaceDB;

class CFilter {
public:
    unsigned int filter;
    bool NeedsUpdate() const {
        if ((filter & 0x7f) == 0x1e)
            return GetBit15();
        return false;
    }
    bool GetBit15() const { return (filter >> 15) & 1; }
};

// The controller stores the entire delta in one aligned move.
__declspec(align(16)) struct MoveData {
    NiPoint3A angle;      // 0x00
    NiPoint3A delta;      // 0x10
    float fTime;          // 0x20
    float fSpeed;         // 0x24
    bool bUpdate;         // 0x28
    bool bDefer;          // 0x29
    MoveData(const NiPoint3& arAngle, const NiPoint3& arDelta, float afTime, bool abDefer) {
        angle.x = arAngle.x;
        angle.y = arAngle.y;
        angle.z = arAngle.z;
        delta.x = arDelta.x;
        delta.y = arDelta.y;
        delta.z = arDelta.z;
        fTime = afTime;
        fSpeed = 0.0f;
        bUpdate = true;
        bDefer = abDefer;
    }
};

class bhkNPCollisionObject {
public:
    CFilter GetCollisionFilterInfo() const;
};

class bhkCharacterController : public bhkNPCollisionObject {
public:
    void** vtbl;                 // 0x000
    char pad008[0x28];
    char moveFinishSource[0x270]; // 0x030 BSTEventSource<bhkCharacterMoveFinishEvent>
    char context[0x60];          // 0x2a0 hknpCharacterContext
    unsigned int flags;          // 0x300
    bool GetBit5() const { return (flags >> 5) & 1; }
    bool GetBit8() const { return (flags >> 8) & 1; }
    bool GetBit11() const { return (flags >> 11) & 1; }
    char pad304[0x38];
    float fUnk33c;               // 0x33c
    char pad340[4];
    float fUnk344;               // 0x344
};

class TESObjectCELL {
public:
    char pad[0x10];
    unsigned int flags;
    bool GetBit13() const { return (flags >> 13) & 1; }
};

class TESRace {
public:
    char pad[0x1a0];
    unsigned int flags;
    bool GetImmobile() const { return (flags >> 9) & 1; }
};

class NiAVObject {
public:
    void** vtbl;
    char pad[0x100];
    unsigned long long flags; // 0x108
    bool GetBit14() const { return (flags >> 14) & 1; }
};

class VATS {
public:
    char pad[0x40];
    int eMode;        // 0x40
    char pad44[0x4c];
    Actor* pTarget;   // 0x90
};

class TES {
public:
    char pad[0x58];
    void* pUnk58;
};

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();
    volatile long uiRefCount;
};

struct GraphManagerPtr {
    BSAnimationGraphManager* p;
    GraphManagerPtr() : p(0) {}
    ~GraphManagerPtr() {
        BSAnimationGraphManager* pOld = p;
        if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
            delete pOld;
    }
};

struct VATSCommandPtr {
    VATSCommand* p;
};

class bhkCharacterMoveFinishEvent {
public:
    NiPoint3 pos;
    bhkCharacterMoveFinishEvent(const NiPoint3& arPos) : pos(arPos) {}
};

extern bhkCharacterController* FUN_140e72d50(AIProcess* self);
extern void FUN_141d98640(bhkCharacterController* self, const NiPoint3A& arPos);
extern void FUN_14040bd70(TESObjectREFR* self, const NiPoint3& arPoint);
extern void FUN_140da6090(Actor* self);
extern bool FUN_140e23070(const ActorState* self, unsigned short asBits);
// The action query fills one command pointer through the second argument.
extern bool FUN_140fe2290(const VATS* self, void* aspCommand);
extern void FUN_1402bfcd0(VATSCommand* apPtr);
// The movement calls take the sitting state and return their result as 32-bit enum values.
extern int FUN_140dc85a0(Actor& arActor, const NiPoint3& arPos, const NiPoint3& arDeltaMove, int aeSitState);
extern hknpBSWorld* FUN_141d7f860(const bhkNPCollisionObject* self);
extern void FUN_141d6d890(const hknpBSWorld* self);
extern void FUN_141d6d8f0(const hknpBSWorld* self);
extern void FUN_141d6d8b0(const hknpBSWorld* self);
extern bool FUN_140d8a160(const Actor* self);
// The state comparison uses the integer value returned by the context.
extern int FUN_1416a60d0(const hknpCharacterContext* self);
// The effect lookup passes the archetype in a 32-bit argument.
extern ActiveEffect* FUN_140c6d1f0(MagicTarget* self, int aeID, bool abIncludeInactiveSpells);
extern NiCamera* FUN_140d3c6b0();
extern bool FUN_1427d1c20(BSFadeNode* self, NiCamera* apCamera, float afDistMult);
extern void FUN_14018a1b0(float* pSin, float* pCos, float Value);
extern float FUN_140db8820(const Actor* self);
// The caller compares the 32-bit movement result to 2 before subscribing.
extern int FUN_141d9a530(bhkCharacterController* self, MoveData& arData, bool abAllowFalling);
extern void FUN_140dc8410(bhkCharacterController& arCon);
// The common exit tests the 32-bit movement result for zero.
extern int FUN_141d99830(bhkCharacterController* self, MoveData& arData);
extern float FUN_140410b80(const TESObjectREFR* self);
extern void FUN_14081a1c0(const bhkCharacterController* self, NiPoint3& arPos);
extern float FUN_141d99010(const bhkCharacterController* self);
extern void FUN_140d720c0(Actor* self, float afAngle);
extern bool FUN_140807bf0(const BGSFootIkRaycastInterfaceDB* self, TESObjectREFR& arRefr, bool& arbHit);
// The hide state is compared to 2 as a signed 32-bit value.
extern int FUN_1403b58e0(const TESObjectCELL* self, const NiPoint3A& arPos);
extern bool FUN_1400f9fe0(TES* self, const NiPoint3& acoord, float& afHeight);
extern float FUN_140d98240(const Actor* self);
extern void FUN_140dc82d0(NiPoint3* __restrict apPosition, float afHeading, NiPoint3* __restrict apDelta, float aPitch);
extern bool FUN_141d993a0(const bhkCharacterController* self);
extern void FUN_140df36e0(bhkCharacterController* self, const NiPoint3& arLinVel);

extern void FUN_141d9a9d0(bhkCharacterController* self, const hkQuaternionf& arRotZ, bool abForceWarp);
extern void FUN_141d985d0(bhkCharacterController* self, const hkVector4f& arPosC, bool abApplyCenterOffset, bool abForceWarp);
extern void FUN_140dc84f0(bhkCharacterController& arCon);
// The graph visitor receives the address of the captured physics flag pointer.
extern void FUN_140dd4d70(BSAnimationGraphManager* apManager, void* apFunctor);

extern Actor* DAT_1459d6fd0;                   // PlayerCharacter singleton
extern VATS* DAT_1458e2a30;
extern TES* DAT_145aa4288;
extern BGSFootIkRaycastInterfaceDB* DAT_1459d7600;
extern __m128 DAT_145ac67c0;                   // Havok to world scale
extern __m128 DAT_145ac67d0;                   // world to Havok scale
extern __m128 DAT_145ac6710;                   // zero vector
extern const __m128 DAT_142c5aed0;             // (0,0,1,0)
extern const __m128 DAT_142c5af30;             // (-1,1,1,1)
extern const __m128 DAT_142c48f50;             // g_XMIdentityR3
extern const __m128 DAT_142c49380;             // g_XMMask3
extern float DAT_143792700;
extern float DAT_143792610;
extern float DAT_145b5b6d0;
extern __declspec(thread) bool DAT_146a8d539;

#define P1(n) virtual void pad_##n();
#define P10(n) P1(n##0) P1(n##1) P1(n##2) P1(n##3) P1(n##4) P1(n##5) P1(n##6) P1(n##7) P1(n##8) P1(n##9)
struct ActorVirt {
    P10(ActorVirt_0) P10(ActorVirt_1) P10(ActorVirt_2) P10(ActorVirt_3) P10(ActorVirt_4) P10(ActorVirt_5) P10(ActorVirt_6) P10(ActorVirt_7) P10(ActorVirt_8)
    virtual bool IsInFaction90();   // +0x2d0
    P1(ActorVirt_s91) P1(ActorVirt_s92) P1(ActorVirt_s93) P1(ActorVirt_s94) P1(ActorVirt_s95) P1(ActorVirt_s96) P1(ActorVirt_s97) P1(ActorVirt_s98) P1(ActorVirt_s99) P10(ActorVirt_10) P10(ActorVirt_11) P10(ActorVirt_12) P10(ActorVirt_13)
    virtual NiAVObject* Get3D();   // +0x460
    P1(ActorVirt_s141) P1(ActorVirt_s142) P1(ActorVirt_s143) P1(ActorVirt_s144) P1(ActorVirt_s145) P1(ActorVirt_s146) P1(ActorVirt_s147) P1(ActorVirt_s148) P1(ActorVirt_s149) P10(ActorVirt_15) P10(ActorVirt_16) P10(ActorVirt_17) P10(ActorVirt_18) P1(ActorVirt_s190) P1(ActorVirt_s191)
    virtual bool Unk192(int);   // +0x600
    P1(ActorVirt_s193) P1(ActorVirt_s194) P1(ActorVirt_s195) P1(ActorVirt_s196) P1(ActorVirt_s197) P1(ActorVirt_s198)
    virtual float GetHeading();   // +0x638
    P1(ActorVirt_s200) P1(ActorVirt_s201)
    virtual void SetPosition(const NiPoint3& arPos, bool abUpdate);   // +0x650
};
struct ControllerVirt {
    P10(ControllerVirt_0) P10(ControllerVirt_1) P10(ControllerVirt_2) P10(ControllerVirt_3) P1(ControllerVirt_s40) P1(ControllerVirt_s41) P1(ControllerVirt_s42) P1(ControllerVirt_s43) P1(ControllerVirt_s44) P1(ControllerVirt_s45) P1(ControllerVirt_s46) P1(ControllerVirt_s47)
    virtual void SetCollisionFilter(unsigned int);   // +0x180
    P1(ControllerVirt_s49) P1(ControllerVirt_s50)
    virtual void GetPositionHk(__m128& arOut, bool abCenter);   // +0x198
    P1(ControllerVirt_s52) P1(ControllerVirt_s53) P1(ControllerVirt_s54) P1(ControllerVirt_s55) P1(ControllerVirt_s56) P1(ControllerVirt_s57)
    virtual void SetVelocityHk(const __m128& arVel);   // +0x1d0
    P1(ControllerVirt_s59) P1(ControllerVirt_s60) P1(ControllerVirt_s61) P1(ControllerVirt_s62) P1(ControllerVirt_s63)
    virtual void* GetBody();   // +0x200
};
struct AVObjectVirt {
    P1(AVObjectVirt_s0) P1(AVObjectVirt_s1) P1(AVObjectVirt_s2) P1(AVObjectVirt_s3) P1(AVObjectVirt_s4) P1(AVObjectVirt_s5)
    virtual BSFadeNode* IsFadeNode();   // +0x30
};
struct ActorStateVirt {
    P10(ActorStateVirt_0) P10(ActorStateVirt_1) P10(ActorStateVirt_2) P1(ActorStateVirt_s30) P1(ActorStateVirt_s31) P1(ActorStateVirt_s32) P1(ActorStateVirt_s33) P1(ActorStateVirt_s34) P1(ActorStateVirt_s35)
    virtual int GetSitSleepState();   // +0x120
};
// The holder calls use slots 4 and 14. The latter returns a byte for the movement test.
struct HolderVirt {
    P1(HolderVirt_s0) P1(HolderVirt_s1) P1(HolderVirt_s2) P1(HolderVirt_s3)
    virtual bool GetAnimationGraphManagerImpl(GraphManagerPtr& arOut) const;   // +0x20
    P1(HolderVirt_s5) P1(HolderVirt_s6) P1(HolderVirt_s7) P1(HolderVirt_s8) P1(HolderVirt_s9) P1(HolderVirt_s10) P1(HolderVirt_s11) P1(HolderVirt_s12) P1(HolderVirt_s13)
    virtual bool Unk14();   // +0x70
};
struct SinkVirt {
    P1(SinkVirt_s0)
    virtual void ProcessEvent(const bhkCharacterMoveFinishEvent& arEvent, BSTEventSource<bhkCharacterMoveFinishEvent>* apSource);   // +0x8
};
#define AV(p) reinterpret_cast<ActorVirt*>(p)
#define CV(p) reinterpret_cast<ControllerVirt*>(p)

// Skip the world mark when the thread already holds access.
struct bhkWorldLock {
    hknpBSWorld* pWorld;
    int eType;
    bhkWorldLock(hknpBSWorld* apWorld) : pWorld(apWorld), eType(1) {
        if (!DAT_146a8d539) {
            if (pWorld)
                FUN_141d6d890(pWorld);
        } else {
            pWorld = 0;
            eType = 2;
        }
    }
    ~bhkWorldLock() {
        if (pWorld) {
            if (eType == 0)
                FUN_141d6d8f0(pWorld);
            else
                FUN_141d6d8b0(pWorld);
        }
    }
};

// These calls compute the sine and cosine separately and keep both results until the quaternion is built.
extern float FUN_142936c80(float);
extern float FUN_142936c7a(float);
static __forceinline NiPoint3A WorldPosition(const hkVector4f& value) { return _mm_mul_ps(value.m_quad, DAT_145ac67c0); }
static inline void GetHkPosition(bhkCharacterController* apController, __m128& arOut) {
    CV(apController)->GetPositionHk(arOut, true);
}

static __forceinline float LengthSquared(__m128 d) {
    __m128 sq = _mm_mul_ps(d, d);
    __m128 sh = _mm_shuffle_ps(sq, sq, 0x99);
    sq = _mm_add_ss(sq, sh);
    sh = _mm_shuffle_ps(sh, sh, 0x55);
    return _mm_cvtss_f32(_mm_add_ss(sq, sh));
}

struct Rotation {
    __m128 r0, r1, r2;
    __forceinline __m128 Transform(__m128 d) const {
        __m128 axis0 = _mm_shuffle_ps(d, d, 0x00);
        __m128 axis1 = _mm_shuffle_ps(d, d, 0x55);
        __m128 axis2 = _mm_shuffle_ps(d, d, 0xaa);
        __m128 part0 = _mm_mul_ps(axis0, r0);
        __m128 part1 = _mm_mul_ps(axis1, r1);
        __m128 part2 = _mm_mul_ps(axis2, r2);
        return _mm_add_ps(_mm_add_ps(part0, part1), part2);
    }
    static __forceinline Rotation AboutZ(float angle) {
        float fCos, fSin;
        FUN_14018a1b0(&fSin, &fCos, angle);
        Rotation rot;
        const __m128 axis = _mm_unpacklo_ps(_mm_set_ss(fCos), _mm_set_ss(fSin));
        rot.r0 = axis;
        rot.r2 = DAT_142c5aed0;
        rot.r1 = _mm_mul_ps(_mm_shuffle_ps(axis, axis, 0xe1), DAT_142c5af30);
        return rot;
    }
    __forceinline Rotation Transpose() const {
        __m128 t0 = _mm_shuffle_ps(r0, r1, 0x44);
        __m128 t2 = _mm_shuffle_ps(r0, r1, 0xee);
        __m128 t1 = _mm_shuffle_ps(r2, DAT_142c48f50, 0x44);
        __m128 t3 = _mm_shuffle_ps(r2, DAT_142c48f50, 0xee);
        Rotation result;
        result.r0 = _mm_shuffle_ps(t0, t1, 0x88);
        result.r1 = _mm_shuffle_ps(t0, t1, 0xdd);
        result.r2 = _mm_shuffle_ps(t2, t3, 0x88);
        return result;
    }
};

// Actor::Move takes the actor in the first argument. The shared Actor declaration lacks this member.
// src: PC_PDB_2019 0x140d8cd80
bhkCharacterController* Move(Actor* self, float afDeltaTime, const NiPoint3& arDeltaMove, bool abDefer) {
    __declspec(align(16)) NiPoint3A pos;
    pos = self->data.Location;
    bhkCharacterController* pController = self->pCurrentProcess ? FUN_140e72d50(self->pCurrentProcess) : 0;
    if (!self->pLoadedData) {
        if (pController)
            FUN_141d98640(pController, pos);
        return 0;
    }
    __declspec(align(16)) NiPoint3A deltaMove;
    deltaMove = arDeltaMove;
    if (!deltaMove.IsOk())
        deltaMove = NiPoint3::ZERO;
    ActorState& state = *self;
    IAnimationGraphManagerHolder& holder = *self;
    if (!self->data.Angle.IsOk())
        FUN_14040bd70(self, NiPoint3::ZERO);
    bool bImmobile = self->pRace ? reinterpret_cast<TESRace*>(self->pRace)->GetImmobile() : false;
    bool bPlayer = self == DAT_1459d6fd0;
    int eSitState = reinterpret_cast<ActorStateVirt*>(&state)->GetSitSleepState();
    FUN_140da6090(self);
    int eResult = 1;
    BSTEventSource<bhkCharacterMoveFinishEvent>* pSource = 0;
    if (!bImmobile && reinterpret_cast<HolderVirt*>(&holder)->Unk14() &&
        self != DAT_1459d6fd0 && !FUN_140e23070(&state, 0x400) &&
        !(self->pParentCell && reinterpret_cast<TESObjectCELL*>(self->pParentCell)->GetBit13()) && eSitState == 0) {
        Actor* pTarget = 0;
        if (DAT_1458e2a30->eMode == 1) {
            VATSCommandPtr spcommand;
            spcommand.p = 0;
            if (FUN_140fe2290(DAT_1458e2a30, &spcommand))
                pTarget = DAT_1458e2a30->pTarget;
            FUN_1402bfcd0(spcommand.p);
        }
        if (pTarget != self) {
            eResult = FUN_140dc85a0(*self, pos, deltaMove, 0);
            if (eResult == 0) {
                if (!pController)
                    goto sendEvent; // The event still runs without a controller.
                hkVector4f hkpos;
                GetHkPosition(pController, hkpos.m_quad);
                pos = WorldPosition(hkpos);
                goto unsubscribe; // The successful move goes directly to cleanup.
            }
            if (eResult != 1)
                goto done; // shared tail at +0xb9d
        }
    }
    if (pController)
        pController->flags &= ~0x400000;
    if (eSitState == 0) {
        if (pController) {
            if (!(pController->flags & 0x20000)) {
                CFilter filter = pController->GetCollisionFilterInfo();
                if (filter.NeedsUpdate()) {
                    filter.filter &= ~0x8000;
                    bhkWorldLock lock(FUN_141d7f860(pController));
                    CV(pController)->SetCollisionFilter(filter.filter);
                }
            }
            if (bPlayer) {
                if (bImmobile)
                    pController->flags |= 0x8000000;
                else
                    pController->flags &= ~0x8000000;
            }
        }
        bool bisGraphPhysicsDriven = false;
        {
            bool* pFunctor = &bisGraphPhysicsDriven;
            GraphManagerPtr spManager;
            IAnimationGraphManagerHolder* pHolder = &holder;
            if (reinterpret_cast<HolderVirt*>(pHolder)->GetAnimationGraphManagerImpl(spManager))
                FUN_140dd4d70(spManager.p, &pFunctor);
        }
        if (pController && !bisGraphPhysicsDriven &&
            (!FUN_140d8a160(self) || CV(pController)->GetBody())) {
            __declspec(align(16)) NiPoint3A refAngle;
            _mm_store_ps(&refAngle.x, _mm_load_ps(&self->data.Angle.x));
            if (FUN_1416a60d0(reinterpret_cast<hknpCharacterContext*>(pController->context)) == 6 && FUN_140c6d1f0(static_cast<MagicTarget*>(self), 0x30, true))
                refAngle.x = 0.0f;
            MoveData md(refAngle, deltaMove, afDeltaTime, abDefer);
            if (!bPlayer) {
                NiAVObject* p3D = AV(self)->Get3D();
                BSFadeNode* pFade;
                if (p3D && p3D->GetBit14() &&
                    (pFade = reinterpret_cast<AVObjectVirt*>(p3D)->IsFadeNode()) != 0)
                    md.bUpdate = FUN_1427d1c20(pFade, FUN_140d3c6b0(), 0.8f);
                else
                    md.bUpdate = true;
            }
            if (pController->GetBit11()) {
                Rotation rot = Rotation::AboutZ(-AV(self)->GetHeading());
                deltaMove = rot.Transform(deltaMove);
                pos = _mm_add_ps(_mm_load_ps(&deltaMove.x), _mm_load_ps(&pos.x));
                hkVector4f hkpos;
                GetHkPosition(pController, hkpos.m_quad);
                deltaMove = pos - NiPoint3A(_mm_mul_ps(hkpos.m_quad, DAT_145ac67c0));
                md.delta = rot.Transpose().Transform(deltaMove);
            }
            if (pController->flags & 0x6000000)
                pController->flags &= ~0x20;
            pController->fUnk33c = DAT_145b5b6d0 * DAT_143792700;
            if (LengthSquared(deltaMove) > 0.0f)
                md.fSpeed = FUN_140db8820(self);
            else
                md.fSpeed = 0.0f;
            if (bImmobile) {
                eResult = FUN_141d9a530(pController, md, bPlayer);
                if (eResult == 2)
                    FUN_140dc8410(*pController);
            } else {
                FUN_140dc8410(*pController);
                eResult = FUN_141d99830(pController, md);
                if (self == DAT_1459d6fd0 && FUN_1416a60d0(reinterpret_cast<hknpCharacterContext*>(pController->context)) == 5 && pController->fUnk344 < 0.5f) {
                    NiPoint3 pos2 = self->data.Location;
                    float fWater = FUN_140410b80(self) - 10.0f;
                    if (pos2.z < fWater) {
                        pos2.z = fWater;
                        AV(self)->SetPosition(pos2, true);
                    }
                }
            }
            if (pController->GetBit5()) {
                NiPoint3 temppos;
                FUN_14081a1c0(pController, temppos);
                temppos.z += FUN_141d99010(pController) * DAT_143792610 * 2.0f;
                AV(self)->SetPosition(temppos, true);
            }
            if (!(pController->GetBit11())) {
                hkVector4f hkpos;
                GetHkPosition(pController, hkpos.m_quad);
                _mm_store_ps(&pos.x, _mm_mul_ps(hkpos.m_quad, DAT_145ac67c0));
                if ((state.nFlyState == 0 || state.nFlyState == 5) && !AV(self)->IsInFaction90()) {
                    if ((pController->flags & 1) && !bImmobile)
                        FUN_140d720c0(self, md.angle.z);
                    bool bhit = false;
                    FUN_140807bf0(DAT_1459d7600, *self, bhit);
                    if (!DAT_145aa4288->pUnk58 && !pController->GetBit8() && !bhit && self->pParentCell &&
                        FUN_1403b58e0(reinterpret_cast<TESObjectCELL*>(self->pParentCell), pos) < 2) {
                        float fheight = 0.0f;
                        FUN_1400f9fe0(DAT_145aa4288, pos, fheight);
                        if (fheight - pos.z > 4096.0f) {
                            pos.z = fheight;
                            AV(self)->SetPosition(pos, true);
                        }
                    }
                }
            }
        } else {
            if (state.nFlyState != 0 && state.nFlyState != 5)
                FUN_140dc82d0(&pos, AV(self)->GetHeading(), &deltaMove, FUN_140d98240(self));
            else
                FUN_140dc82d0(&pos, AV(self)->GetHeading(), &deltaMove, 0.0f);
            if (!pController)
                goto sendEvent; // null source, no unsubscribe (+0x93f -> +0xbb3)
            if (self->nKnockState == 6 && !(pController->flags & 0x100)) {
                if (!FUN_141d993a0(pController)) {
                    __declspec(align(16)) NiPoint3A rot;
                    _mm_store_ps(&rot.x, _mm_load_ps(&self->data.Angle.x));
                    if (FUN_1416a60d0(reinterpret_cast<hknpCharacterContext*>(pController->context)) == 6 && FUN_140c6d1f0(static_cast<MagicTarget*>(self), 0x30, true))
                        rot.x = 0.0f;
                    _mm_store_ps(&deltaMove.x, _mm_mul_ps(DAT_145ac6710, DAT_145ac67c0));
                    FUN_140dc8410(*pController);
                    MoveData md(rot, deltaMove, afDeltaTime, false);
                    FUN_141d99830(pController, md);
                } else {
                    CV(pController)->SetVelocityHk(DAT_145ac6710);
                }
            } else {
                FUN_140df36e0(pController, NiPoint3::ZERO);
            }
            goto unsubscribe; // these paths always send the event (+0xa22/+0xa3a/+0xa4e -> +0xba2)
        }
    } else {
        if (AV(self)->Unk192(0) && !bImmobile) {
            FUN_140dc82d0(&pos, AV(self)->GetHeading(), &deltaMove, 0.0f);
            eResult = 0;
        }
        MoveData md(self->data.Angle, deltaMove, afDeltaTime, abDefer);
        FUN_140dc82d0(&pos, AV(self)->GetHeading(), &deltaMove, 0.0f);
        if (pController) {
            eResult = FUN_141d9a530(pController, md, false);
            float fAngle = -self->data.Angle.z;
            float fHalf = fAngle * 0.5f;
            float fSin = FUN_142936c80(fHalf);
            float fCos = FUN_142936c7a(fHalf);
            hkQuaternionf rot;
            rot.m_vec.m_quad.m128_f32[0] = 0.0f;
            rot.m_vec.m_quad.m128_f32[1] = 0.0f;
            rot.m_vec.m_quad.m128_f32[2] = fSin;
            rot.m_vec.m_quad.m128_f32[3] = fCos;
            FUN_141d9a9d0(pController, rot, true);
            hkVector4f hkp;
            hkp.m_quad = _mm_and_ps(_mm_mul_ps(_mm_load_ps(&pos.x), DAT_145ac67d0), DAT_142c49380);
            FUN_141d985d0(pController, hkp, true, true);
        }
    }
done:
    if (eResult == 0) {
unsubscribe:
        if (pController) {
            FUN_140dc84f0(*pController);
            pSource = reinterpret_cast<BSTEventSource<bhkCharacterMoveFinishEvent>*>(pController->moveFinishSource);
        }
sendEvent:
        bhkCharacterMoveFinishEvent evt(pos);
        BSTEventSink<bhkCharacterMoveFinishEvent>* pSink = static_cast<BSTEventSink<bhkCharacterMoveFinishEvent>*>(self);
        reinterpret_cast<SinkVirt*>(pSink)->ProcessEvent(evt, pSource);
    }
    return pController;
}
