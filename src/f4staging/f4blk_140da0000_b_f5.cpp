// src/f4staging/f4blk_140da0000_b_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include <intrin.h>
#include <math.h>

// @f4 0x140dabb50
namespace f4m_140dabb50 {


enum ACTOR_LOS_LOCATION { LOS_LOC_DUMMY };
enum FIGHT_REACTION { FIGHT_REACTION_DUMMY };
struct DetectionLevels {
    void Set(int16_t v, int16_t s) { visual = v; sound = s; }
    int16_t visual; int16_t sound;
};

struct DetectionFormulaData {
    ACTOR_LOS_LOCATION eLOSLocation;
    int fTimeStamp;
    int iAmbush;
    int iTargetRaceSize;
    int iTargetActionSound;
    float fLightLevel;
    float fModifiedLightLevel;
    float fVisualDetectionDistance;
    float fSoundDetectionDistance;
    float fPerception;
    float fBasePerception;
    float fBlindness;
    float fDeafness;
    float fTargetDistance;
    float fTargetAngle;
    float fTargetVerticalAngle;
    float fTargetAgility;
    float fTargetSneakSkill;
    float fTargetBaseStealth;
    float fTargetEquippedWeight;
    float fTargetMovementNoiseMult;
    float fTargetStealth;
    float fTargetVisibility;
    float fVisualDetectionLevel;
    float fSoundDetectionLevel;
    bool bLOS;
    bool b360LOS;
    bool bExterior;
    bool bAlert;
    bool bSleeping;
    bool bNightEye;
    bool bTargetMoving;
    bool bTargetRunning;
    bool bTargetSneaking;
    bool bTargetInvisible;
    bool bTargetInCover;
    bool bTargetObserved;
    bool bCombatTarget;
    bool bFlying;
};

struct DetectionData : DetectionFormulaData {
    DetectionData(const DetectionData& other);
    NiPoint3 DetectedLocation;
    DetectionLevels DetectionLevel;
    int eDetectionType;
};

struct DetectionEvent {
    int iActionValue;
    NiPoint3 Location;
    int fTimeStamp;
    uint32_t hRef;
};


class AIProcess { public: DetectionEvent* GetActorsDetectionEvent(); };

class TESFormBase {
public:
    virtual ~TESFormBase();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class TESObjectREFR : public TESFormBase, public BSHandleRefObject {
public:
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    NiPoint3 angle;
    uint32_t unkCC;
    NiPoint3 location;
    uint32_t unkDC;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class Actor : public TESObjectREFR {
public:
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    AIProcess* pCurrentProcess;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    void* pCombatController;

    void CalculateDetectionFormula(Actor& arTarget, DetectionData& arDetectionData);
    FIGHT_REACTION GetFactionFightReaction(Actor* a);
    bool GetHostileToActor(Actor* a);
    bool CalculateLOS(TESObjectREFR* ref, const NiPoint3& loc, float fov);
    bool CalculateLOS(const NiPoint3& loc, float fov);
    float CalculateViewDelta(const NiPoint3& loc) const;
};

struct AiFormulas {
    static void CalculateDetectionFormula(Actor& a, Actor& b, DetectionFormulaData& d);
    static void CalculateDetectionEventFormula(DetectionFormulaData& d);
};

struct ActorHandle {
    ActorHandle(const ActorHandle& o) : v(o.v) {}
    uint32_t v;
};
extern const ActorHandle DAT_1438cce04;

struct ProjPtr { void* p; };

struct ProjIter {
    ProjPtr* p;
    ProjIter(ProjPtr* ptr) : p(ptr) {}
    ProjIter& operator++() { ++p; return *this; }
    bool operator!=(const ProjIter& o) const { return p != o.p; }
    ProjPtr& operator*() const { return *p; }
};

struct ProjArray {
    ProjIter begin() { ProjPtr* p = 0; if (base.size) p = (ProjPtr*)alloc.data; return ProjIter(p); }
    ProjIter end() { return ProjIter(!base.size ? 0 : (ProjPtr*)alloc.data + base.size); }
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

struct ProjectileManager {
    uint64_t unk00;
    ProjArray unlimited;
    ProjArray limited;
    ProjArray pending;
    BSSpinLock lock;
};

struct FindProjectileFunctor {
    ActorHandle* htarget;
    NiPoint3* headLocation;
    DetectionData* projectileData;
    Actor* self;
    Actor* target;
    DetectionData* detectionData;
    int FUN_140dcc830(ProjPtr* proj);
};

typedef void (*GetLosLocFn)(Actor*, NiPoint3*, int);

bool FUN_140dcb920(Actor* a, Actor* b, DetectionData* d, int flag);
class HandleEntry {
public:
    bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
    unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
    unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// Q14: the handle manager's GetSmartPointer (non-const handle form), defined in this unit as in the game's header
bool FUN_14000ab60(uint32_t& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
    if (aHandle) {
        const unsigned int uiEntryIndex = aHandle & 0x1fffff;
        const unsigned int uiEntryAge = aHandle & 0x3e00000;
        const HandleEntry& rEntry = DAT_1438cd030[uiEntryIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex) {
            aHandle = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

ActorHandle FUN_1400229c0(Actor* a);
inline ActorHandle GetActorHandle(Actor* a)
{
    if ((a->m_uiRefCount & 0x3ff) == 0)
        return DAT_1438cce04;
    return FUN_1400229c0(a);
}
bool FUN_140fc91c0(ProjPtr* p);

extern Actor* DAT_1459d6fd0;
extern ProjectileManager* DAT_1458d32f0;
extern const int DAT_143719a88;
extern const int DAT_143719b48;
extern const int DAT_143719b30;
extern const float DAT_145ac66e0;
extern const float DAT_143719968;
extern const float DAT_143719b60;
extern const float DAT_143719b78;
extern const float DAT_143719ad0;
extern const float DAT_143719ae8;
extern const float DAT_143719b00;
extern const float DAT_145ac6788;

static int CeilInt(float f)
{
    float t = (float)(int)f;
    if (t - f < 0.0f) t += 1.0f;
    return (int)t;
}

// src: PC_PDB_2019 0x140dabb50
void Actor::CalculateDetectionFormula(Actor& arTarget, DetectionData& arDetectionData)
{
    if (pCurrentProcess && arTarget.pCurrentProcess) {
        if (FUN_140dcb920(this, &arTarget, &arDetectionData, 0)) {
            AiFormulas::CalculateDetectionFormula(*this, arTarget, arDetectionData);
            int vis = CeilInt(arDetectionData.fVisualDetectionLevel);
            int snd = CeilInt(arDetectionData.fSoundDetectionLevel);
            int16_t v16 = (int16_t)(vis == 0 ? -1 : vis);
            arDetectionData.DetectionLevel.visual = v16;
            int16_t s16 = (int16_t)(snd == 0 ? -1 : snd);
            arDetectionData.DetectionLevel.sound = s16;
            arDetectionData.DetectedLocation = arTarget.location;
        }
        int16_t best = arDetectionData.DetectionLevel.sound;
        if (arDetectionData.DetectionLevel.visual > best) best = arDetectionData.DetectionLevel.visual;
        if (best < 0) {
            int reaction = GetFactionFightReaction(&arTarget);
            if (reaction != 2 && reaction != 3) {
                bool go = true;
                if (!pCombatController && !arTarget.pCombatController) {
                    if (&arTarget != DAT_1459d6fd0) go = false;
                    else if (!GetHostileToActor(&arTarget)) go = false;
                }
                if (go && (&arTarget == DAT_1459d6fd0 || arTarget.pCombatController)) {
                    DetectionData projectileDetectionData(arDetectionData);
                    float dist = (&arTarget == DAT_1459d6fd0) ? DAT_143719b60 : DAT_143719b78;
                    projectileDetectionData.fSoundDetectionDistance = dist;
                    projectileDetectionData.fVisualDetectionDistance = dist;
                    NiPoint3 actorHeadLocation;
                    // Q14: the actor's head location comes from its virtual at vtable offset 0x898 (not declared here)
                    ((GetLosLocFn)(*(void***)this)[0x898 / 8])(this, &actorHeadLocation, 1);
                    ActorHandle htarget(GetActorHandle(&arTarget));
                    FindProjectileFunctor findProjectileFunctor;
                    findProjectileFunctor.htarget = &htarget;
                    findProjectileFunctor.headLocation = &actorHeadLocation;
                    findProjectileFunctor.projectileData = &projectileDetectionData;
                    findProjectileFunctor.self = this;
                    findProjectileFunctor.target = &arTarget;
                    findProjectileFunctor.detectionData = &arDetectionData;
                    {
                        ProjectileManager* mgr = DAT_1458d32f0;
                        BSAutoLock<BSSpinLock> guard(mgr->lock);
                        for (ProjIter it = mgr->unlimited.begin(), end = mgr->unlimited.end(); it != end; ++it) {
                            // Q14: the iterator is reached through its address, which keeps it in its stack slot
                            ProjIter* pit = &it;
                            if (FUN_140fc91c0(&**pit)) {
                                if (findProjectileFunctor.FUN_140dcc830(&**pit) != 1) break;
                            }
                        }
                    }
                    DetectionEvent* ev = arTarget.pCurrentProcess->GetActorsDetectionEvent();
                    int16_t best2 = arDetectionData.DetectionLevel.sound;
                    if (arDetectionData.DetectionLevel.visual > best2) best2 = arDetectionData.DetectionLevel.visual;
                    if (best2 < 0 && ev) {
                        // Q14: one named reference to the event location gives the event pointer its register
                        const NiPoint3& rEventLocation = ev->Location;
                        DetectionData eventDetectionData(arDetectionData);
                        float base = (&arTarget == DAT_1459d6fd0) ? DAT_143719ad0 : DAT_143719ae8;
                        float mult = 1.0f;
                        if (ev->iActionValue >= DAT_143719a88) mult = DAT_143719b00;
                        float range = mult * base;
                        NiPoint3 diff;
                        diff.x = rEventLocation.x - location.x;
                        diff.y = rEventLocation.y - location.y;
                        diff.z = rEventLocation.z - location.z;
                        float d2 = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
                        eventDetectionData.fSoundDetectionDistance = range;
                        eventDetectionData.fVisualDetectionDistance = range;
                        if (d2 < range * range) {
                            NiPointer<TESObjectREFR> spevent;
                            FUN_14000ab60(ev->hRef, spevent);
                            if (spevent.m_pObject)
                                eventDetectionData.b360LOS = CalculateLOS(spevent.m_pObject, rEventLocation, DAT_145ac6788);
                            else
                                eventDetectionData.b360LOS = CalculateLOS(rEventLocation, DAT_145ac6788);
                            if (eventDetectionData.b360LOS) {
                                // Q14: operand order sets which constant is loaded first
                                float fov = DAT_145ac66e0 * DAT_143719968;
                                float delta = CalculateViewDelta(rEventLocation);
                                eventDetectionData.bLOS = true;
                                if (delta >= fov * 0.5f) eventDetectionData.bLOS = false;
                            } else {
                                eventDetectionData.bLOS = false;
                            }
                            int lvl = eventDetectionData.bExterior ? DAT_143719b30 : DAT_143719b48;
                            eventDetectionData.fTargetDistance = sqrtf(d2);
                            eventDetectionData.fModifiedLightLevel = (float)lvl;
                            eventDetectionData.iTargetActionSound = ev->iActionValue;
                            AiFormulas::CalculateDetectionEventFormula(eventDetectionData);
                            float v = eventDetectionData.fVisualDetectionLevel;
                            float s = eventDetectionData.fSoundDetectionLevel;
                            if (v > 0.0f || s > 0.0f) {
                                // Q14: both levels go through one setter so the type store follows them
                                arDetectionData.DetectionLevel.Set((v > 0.0f) ? 0 : -1000, (s > 0.0f) ? 0 : -1000);
                                arDetectionData.eDetectionType = 2;
                                arDetectionData.DetectedLocation = rEventLocation;
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_140dabb50
