// src/f4staging/f4blk_141190000_9_f4_mbsuntypedpointerhandle-nipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "AITimeStamp.h"
#include "AITimer.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x1411994d0
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1411994d0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

// Movement state slot 16 returns the vertical aiming offset as a float.
class EyeSource {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual float GetHeight() const;
};
// The movement interface follows both base objects. Its height query returns a float.
struct ActorMovementView {
    TESObjectREFR reference;
    MagicTarget magic;
    EyeSource movement;
};
template <class T> class NiPointer {
public:
    T *ptr;
    NiPointer() : ptr(0) {}
    NiPointer(T *p) : ptr(p) {
        if (ptr)
            ptr->IncRefCount();
    }
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }
    void reset() {
        if (ptr) {
            NiPointer previous;
            previous.ptr = ptr;
            ptr = 0;
        }
    }
    NiPointer &operator=(T *p) {
        if (ptr != p) {
            T *old = ptr;
            if (p)
                p->IncRefCount();
            ptr = p;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
    unsigned state;
    BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle &handle, NiPointer<Actor> &out) {
    if (handle.iBits) {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned age = handle.iBits & 0x3e00000;
        HandleEntry &entry = DAT_1438cd030[index];
        out = static_cast<Actor *>(entry.object);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (out.ptr->m_uiRefCount >> 11) != index) {
            out = 0;
        }
    } else
        out.reset();
    return out.ptr != 0;
}
extern const ActorHandle DAT_1438cce04;

struct ActorSource {
    Actor *direct;
    ActorHandle handle;
    ActorSource(Actor *ptr, ActorHandle h) : direct(ptr) { handle.iBits = (ptr ? DAT_1438cce04 : h).iBits; }
};
struct ActorRef {
    NiPointer<Actor> held;
    Actor *actor;
    explicit ActorRef(const ActorSource &source) {
        if (source.handle.iBits) {
            FUN_140023870(source.handle, held);
            actor = held.ptr;
        } else {
            actor = source.direct;
        }
    }
};

class CombatGroup;
class CombatController {
public:
    CombatGroup *GetGroup() const { return pCombatGroup; }
    char state[0x40];
    CombatGroup *pCombatGroup;
    char state2[0x68 - 0x48];
    ActorHandle hAttacker, hTarget;
    char updateState[0x178 - 0x70];
    Actor *spCachedAttacker, *spCachedTarget;
};
class CombatBehaviorController {
public:
    CombatController *GetCombatController() const { return pCombatController; }
    char state[0x68];
    CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
    char stackAndExecutionState[0x158];
    CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;

extern const NiPoint3 DAT_145c08da0;
extern const float DAT_142c4b1f4;
template <class T> class CombatFlagsT {
public:
    T Flags;
    CombatFlagsT(T f = 0) : Flags(f) {}
    bool IsClear(unsigned bit) const { return (unsigned char)~((unsigned)Flags >> bit) & 1; }
};
class BGSWorldLocation {
public:
    NiPoint3 Point;
    TESForm *pSpace;
    BGSWorldLocation() : Point(DAT_145c08da0), pSpace(0) {}
};
class CombatSearchLocation {
public:
    BGSWorldLocation WorldLoc;
    ActorHandle hActor;
    int eType;
    AITimeStamp fTimeStamp;
    float fRadius;
    CombatFlagsT<int> Flags;
    CombatSearchLocation() { fTimeStamp.fTimeStamp = DAT_142c4b1f4; }
};
class CombatRange {
public:
    float fMinRange, fMaxRange;
};
class CombatCoverSearchData {
public:
    char data[0x78];
    CombatCoverSearchData(CombatController *, CombatFlagsT<int>, const CombatRange &, const CombatRange &);
    ~CombatCoverSearchData();
};
class CombatCoverSearch : public NiRefObject {
public:
    using NiRefObject::DeleteThis;
    char data0[0x4];
    unsigned uiFlags;
    char data1[0x4c - 0x18];
    NiPoint3 location;
    NiPoint3 offset;
    char data2[0x178 - 0x64];
    CombatCoverSearch(const CombatCoverSearchData &);
};
template <> inline NiPointer<CombatCoverSearch>::~NiPointer() {
    if (ptr && !_InterlockedDecrement(reinterpret_cast<long *>(&ptr->m_uiRefCount)))
        ptr->DeleteThis();
}
class CombatCoverSearchResult : public NiRefObject {
public:
    char data[0x20 - 0x10];
    CombatCoverSearchResult(CombatCoverSearch *);
};
// The constructor takes this three-float record by address.
struct Point3_140fef1b0 : NiPoint3 {
    Point3_140fef1b0(float px, float py, float pz) {
        z = pz;
        x = px;
        y = py;
    }
};
class CombatAimController : public NiRefObject {
public:
    char data0[0x34 - 0x10];
    CombatFlagsT<int> Flags;
    AITimer UpdateTimer;
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    CombatAimController(void *, unsigned, const Point3_140fef1b0 *);
};

class CombatPath : public NiRefObject {
public:
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
};
class CombatPathingGoalPolicyFindCover {
public:
    void *pReserved;
    NiPointer<CombatCoverSearch> spCoverSearch;
    CombatPathingGoalPolicyFindCover(CombatCoverSearch *s) : pReserved(0), spCoverSearch(s) {}
};
extern CombatPath *FUN_141140c60(Actor *, const CombatPathingGoalPolicyFindCover &, CombatFlagsT<__int64>);
extern void FUN_1411dad30(CombatPath *, float);
extern bool FUN_140e040c0(const Actor *);
extern bool FUN_14102d2e0(const CombatGroup *, Actor *, unsigned, CombatSearchLocation &, float, float);
extern void FUN_1410c7fd0(CombatBehaviorThread *, bool);
extern void FUN_1410c7be0(CombatBehaviorThread *);
extern float DAT_145ac7a08;
extern const float DAT_143723f30, DAT_142c48d68, DAT_143723f48;
extern CombatRange DAT_143755b90;

template <class T> inline void *AllocateObject() {
    return MemoryManager::Instance().Allocate(sizeof(T), 0, false);
}

class CombatCoverLocation;
class CombatBehaviorSearchTakeCover {
public:
    NiPointer<CombatPath> spPath;
    NiPointer<CombatCoverSearch> spCoverSearch;
    NiPointer<CombatCoverSearchResult> spCoverSearchResult;
    NiPointer<CombatCoverLocation> spCoverLocation;
    NiPointer<CombatAimController> spAimController;
    AITimer WaitTimer;
    void Enter();
};

// src: PC_PDB_2019 0x1411994d0
void CombatBehaviorSearchTakeCover::Enter() {
    CombatController *controller = DAT_146a8c8f0->pController->pCombatController;
    ActorRef spattacker(ActorSource(controller->spCachedAttacker, ActorHandle(controller->hAttacker)));
    Actor *attacker = spattacker.actor;
    CombatSearchLocation searchLocation;
    if (FUN_140e040c0(attacker) &&
        FUN_14102d2e0(DAT_146a8c8f0->pController->pCombatController->GetGroup(), attacker, 3, searchLocation,
                      DAT_145ac7a08 - DAT_143723f30, DAT_142c48d68) &&
        searchLocation.eType == 3) {
        CombatController *targetController = DAT_146a8c8f0->pController->pCombatController;
        ActorRef sptarget(ActorSource(targetController->spCachedTarget, ActorHandle(targetController->hTarget)));
        spCoverSearch = new (AllocateObject<CombatCoverSearch>()) CombatCoverSearch(
            CombatCoverSearchData(DAT_146a8c8f0->pController->pCombatController, 6, DAT_143755b90, DAT_143755b90));
        CombatCoverSearch *cs = spCoverSearch.ptr;
        cs->offset += searchLocation.WorldLoc.Point - cs->location;
        cs->location = searchLocation.WorldLoc.Point;
        cs->uiFlags |= 0x40000;
        spCoverSearchResult =
            new (AllocateObject<CombatCoverSearchResult>()) CombatCoverSearchResult(spCoverSearch.ptr);
        {
            CombatPathingGoalPolicyFindCover goal(spCoverSearch.ptr);
            spPath = FUN_141140c60(attacker, goal, CombatFlagsT<__int64>(0x407));
        }
        FUN_1411dad30(spPath.ptr, DAT_143723f48);
        spPath.ptr->vf6();
        CombatAimController *aim = 0;
        void *mem = AllocateObject<CombatAimController>();
        if (mem) {
            float height = reinterpret_cast<const ActorMovementView *>(attacker)->movement.GetHeight();

            CombatCoverSearch *cover = spCoverSearch.ptr;
            Point3_140fef1b0 point(cover->location.x, cover->location.y, height + cover->location.z);
            aim = new (mem) CombatAimController(DAT_146a8c8f0->pController->GetCombatController(), 3, &point);
        }
        spAimController = aim;
        CombatAimController *a = spAimController.ptr;
        if (DAT_145ac7a08 - a->UpdateTimer.fStartTime >= a->UpdateTimer.fTargetTime && a->Flags.IsClear(1))
            a->vf13();
    } else {
        CombatBehaviorThread *thread = DAT_146a8c8f0;
        FUN_1410c7fd0(thread, true);
        FUN_1410c7be0(thread);
    }
}
}   // namespace f4m_1411994d0
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
