// src/f4staging/f4blk_141110000_c_f5_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include "Actor.h"
#include "BSPathingLocation.h"

// @f4 0x14111c2e0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14111c2e0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
template <class T> class NiPointer {
public:
    T *ptr;
    NiPointer() : ptr(0) {}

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
// @f4-second-body 0x140023740
bool FUN_140023740(ActorHandle &handle, NiPointer<Actor> &out) {
    if (handle.iBits) {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned age = handle.iBits & 0x3e00000;
        HandleEntry &entry = DAT_1438cd030[index];
        out = static_cast<Actor *>(entry.object);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (out.ptr->m_uiRefCount >> 11) != index) {
            handle.iBits = 0;
            out = 0;
        }
    } else
        out.reset();
    return out.ptr != 0;
}

extern const float DAT_145c08da0, DAT_145c08da4, DAT_145c08da8;
struct BSFastNavmeshTriHandle {
    void *pNavMesh;
    unsigned short usTriangle;
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};
// The location header omits the method. Its object precedes the output reference.
extern bool FUN_142489990(BSPathingLocation const *self, BSFastNavmeshTriLocation &arRetLocation);
struct CombatPathBuilder {
    char state[0x18];
    BSPathingLocation StartLocation;
};
struct CombatPathingRequest {
    char configuration[0x3b];
    unsigned char locationType;
    float height;
    float Tangent;
    char motion[0x58 - 0x44];
    NiPoint3 GoalLocation;
    char requestState[0x140 - 0x64];
    ActorHandle hActor;
    unsigned Flags;
    bool Updating() const { return (static_cast<unsigned char>(Flags >> 1) & 1) != 0; }
};
class CombatNavmeshSearch {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void AddStartNode(const BSFastNavmeshTriLocation &, float);
    char search[0x160];
    CombatPathBuilder *pBuilder;
    CombatPathingRequest *spRequest;
};
class CombatFlankingSearchData {
public:
    char baseData[16];
    NiPoint3 StartLocation, GoalLocation, StartDirection, ChosenLocation;
    float fStartAngle, fGoalAngle, fCurrentAngle, fStartDistance, fFlankDistance, fRange;
    unsigned uiDirection;
    void Setup(const NiPoint3 &, const NiPoint3 &);
};
class CombatPathingSearchPolicyStandard {
public:
    CombatNavmeshSearch *pSearch;
    CombatPathingRequest *pRequest;
    bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
    void Setup(CombatNavmeshSearch *);
};
class CombatPathingSearchPolicyFlank : public CombatPathingSearchPolicyStandard {
    CombatFlankingSearchData *spSearchData;
    class CombatTargetLocationSearch *spTargetLocationSearch;

public:
    void Setup(CombatNavmeshSearch *);
};
// Heading is returned as a float from virtual slot 199.
struct ActorMethods {
    void *inheritedMethods[199];
    float (*GetHeading)(Actor *);
};
class CombatActorPtr {
public:
    NiPointer<Actor> spHeld;
    Actor *pActor;
    explicit CombatActorPtr(ActorHandle handle) {
        FUN_140023740(handle, spHeld);
        pActor = spHeld.ptr;
    }
    Actor *Get() const { return pActor; }
};
extern float GetAngleDelta(float, float);
extern float DAT_145ad9270, DAT_145ad9298, DAT_1437d4ca8, DAT_14371f610, DAT_14371f5f8, DAT_14371f628,
    DAT_145ad9258, DAT_145ad92a0, DAT_145ad9264;
extern unsigned DAT_14371f568;
extern float DAT_142c48d68;
// The remainder call preserves the original period for the negative result.
extern float FUN_142936d50(float, float);
static inline float WrapAngle(float angle) {
    float full = DAT_145ad9270;
    float wrapped = FUN_142936d50(angle, full);
    if (wrapped < 0)
        wrapped += full;
    return wrapped;
}
// src: PC_PDB_2019 0x14111c2e0
void CombatPathingSearchPolicyFlank::Setup(CombatNavmeshSearch *apSearch) {
    CombatPathingSearchPolicyStandard::Setup(apSearch);
    BSFastNavmeshTriLocation startNode;
    FUN_142489990(&pSearch->pBuilder->StartLocation, startNode);
    if ((pSearch->spRequest->locationType & 3) != 1) {
        spSearchData->Setup(pSearch->pBuilder->StartLocation.Location, pSearch->spRequest->GoalLocation);
        CombatActorPtr spactor(pSearch->spRequest->hActor);
        Actor *actor = spactor.Get();
        float fdirectionCostArray[2] = {0, 0};
        float direction = 0;
        float angle;
        if (actor) {
            float start = WrapAngle(spSearchData->fStartAngle - DAT_145ad9298);
            angle = start - (*reinterpret_cast<ActorMethods **>(actor))->GetHeading(actor);
            direction = 0;
            if (angle != 0) {
                direction = 1;
                if (angle < 0) {
                    if (angle > -3.14159265f) {
                        angle = -angle;
                        direction = -1;
                    } else
                        angle += DAT_1437d4ca8;
                } else if (angle > 3.14159265f) {
                    angle = DAT_1437d4ca8 - angle;
                    direction = -1;
                }
            }
            angle = fabsf(angle);
        } else {
            angle = 0;
        }
        fdirectionCostArray[direction > 0] = angle > DAT_145ad9258 * DAT_14371f610   ? DAT_142c48d68
                                             : angle > DAT_14371f5f8 * DAT_145ad9258 ? DAT_14371f628
                                                                                     : 0.0f;
        if (DAT_14371f568 + 1) {
            unsigned i = 0, odd = 1;
            do {
                if (fdirectionCostArray[1] < DAT_142c48d68) {
                    spSearchData->uiDirection = i * 2;
                    pSearch->AddStartNode(startNode, fdirectionCostArray[1]);
                }
                if (fdirectionCostArray[0] < DAT_142c48d68) {
                    spSearchData->uiDirection = odd;
                    pSearch->AddStartNode(startNode, fdirectionCostArray[0]);
                }
                ++i;
                odd += 2;
            } while (i < DAT_14371f568 + 1);
        }

    } else {
        unsigned side = spSearchData->uiDirection & 1;
        if (!pSearch->spRequest->Updating()) {
            spSearchData->Setup(pSearch->pBuilder->StartLocation.Location, pSearch->spRequest->GoalLocation);
            float halfTurn = DAT_145ad92a0;
            side =
                halfTurn > fabsf(GetAngleDelta(halfTurn + spSearchData->fStartAngle, pSearch->spRequest->Tangent));
        }
        for (unsigned i = 0; i < DAT_14371f568 + 1; ++i) {
            spSearchData->uiDirection = side + i * 2;
            pSearch->AddStartNode(startNode, 0.0f);
        }
        if (pSearch->spRequest->Updating()) {
            NiPoint3 vec = pSearch->pBuilder->StartLocation.Location - pSearch->spRequest->GoalLocation;
            float angle;
            if (vec.x == 0 && vec.y == 0)
                angle = 0;
            else {

                if (side) {
                    float start = spSearchData->fStartAngle;
                    angle = start - vec.GetZAngleFromVector();
                } else {
                    float start = spSearchData->fStartAngle;
                    angle = vec.GetZAngleFromVector() - start;
                }
            }
            angle = (angle >= -DAT_145ad9264 && angle <= 0) ? 0.0f : WrapAngle(angle);
            spSearchData->fCurrentAngle = angle > spSearchData->fCurrentAngle ? angle : spSearchData->fCurrentAngle;
        }
    }
    NiPoint3 &chosen = spSearchData->ChosenLocation;
    chosen.x = DAT_145c08da0;
    chosen.y = DAT_145c08da4;
    chosen.z = DAT_145c08da8;
}
}   // namespace f4m_14111c2e0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
