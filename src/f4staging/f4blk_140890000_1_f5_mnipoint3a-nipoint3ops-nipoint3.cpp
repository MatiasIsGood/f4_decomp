// src/f4staging/f4blk_140890000_1_f5_mnipoint3a-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "BSScrapArray.h"
#include "NiPoint3A.h"
#include "NiPointer.h"
#include <xmmintrin.h>

// @f4 0x140891990
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140891990 {
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
struct PackedFloat4 {
    __m128 value;
    PackedFloat4(__m128 v) { _mm_store_ps(value.m128_f32, v); }
    operator __m128() const { return value; }
};
static inline NiPoint3 Unpack(PackedFloat4 v) {
    NiPoint3 result;
    _mm_store_ss(&result.x, v);
    _mm_store_ss(&result.y, _mm_shuffle_ps(v, v, 0x55));
    _mm_store_ss(&result.z, _mm_shuffle_ps(v, v, 0xaa));
    return result;
}
static inline NiPoint3 Translate(const NiPoint3A &origin, const NiPoint3 &offset) {
    __declspec(align(16)) NiPoint3A delta(offset);
    return Unpack(_mm_add_ps(_mm_load_ps(&origin.x), _mm_load_ps(&delta.x)));
}
// The result buffer for the cross product follows the receiver and precedes the other vector.
extern NiPoint3 &FUN_1400ddc30(const NiPoint3 *, NiPoint3 *, const NiPoint3 &);
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

// The static lookup takes the handle and the output pointer by reference.
// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
    const unsigned iBits = aHandle.iBits;
    if (iBits) {
        const unsigned iIndex = iBits & 0x1fffff;
        const unsigned iAge = iBits & 0x3e00000;
        HandleEntry &entry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<Actor *>(entry.pObject);
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

extern const ActorHandle DAT_1438cce04;
// Each lookup reads a separate copy of the controller handle.
struct ActorHandleCopy : ActorHandle {
    ActorHandleCopy(const ActorHandle &h) { iBits = h.iBits; }
    ActorHandleCopy(const ActorHandleCopy &h) { iBits = h.iBits; }
};
struct ActorSource {
    Actor *direct;
    ActorHandleCopy handle;
    ActorSource(Actor *a, const ActorHandle &h) : direct(a), handle(a ? DAT_1438cce04 : h) {}
};
struct ActorRef {
    NiPointer<Actor> held;
    Actor *actor;
    ActorRef(const ActorSource &source) {
        if (source.handle.iBits) {
            FUN_140023870(source.handle, held);
            actor = held;
        } else
            actor = source.direct;
    }
};

struct CombatState {
    char perception[0x27];
    bool bTarget360LOS;
};
class CombatController {
  public:
    char state[0x48];
    CombatState *pCombatState;
    char handles[0x18];
    ActorHandle hAttacker, hTarget;
    char other[0x178 - 0x70];
    Actor *spCachedAttacker;
    Actor *spCachedTarget;
};
struct CombatBehaviorThread;
struct ResourceUser {
    unsigned priority;
    CombatBehaviorThread *thread;
};
class CombatBehaviorResource : public NiRefObject {
  public:
    char state[0x30];
    struct UserArray : BSTArrayHeapAllocator, BSTArrayBase {
        bool empty() const { return size == 0; }
        const ResourceUser &operator[](unsigned i) const { return static_cast<const ResourceUser *>(data)[i]; }
        const ResourceUser &back() const { return (*this)[size - 1]; }
    } users;
    bool empty() const { return users.empty(); }
    unsigned priority() const { return empty() ? 0 : users.back().priority; }
};
struct CombatBehaviorController {
    char state[0x68];
    CombatController *pCombatController;
};
struct CombatBehaviorThread {
    char state[0x158];
    CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
static inline CombatBehaviorThread *Thread() { return DAT_146a8c8f0; }
static inline CombatBehaviorController *Controller() { return Thread()->pController; }
extern const float DAT_142d79a04;
extern float DAT_145a5caa8, DAT_145a5caac, DAT_14371e170, DAT_14371e158, DAT_14371e188;
extern const NiPoint3 DAT_1438487c0;
extern const BSFixedString DAT_145ad9ca8;
template <class T> struct CombatFlagsT {
    T value;
    CombatFlagsT(T v) : value(v) {}
};
struct ActionInput {
    struct Data {
        unsigned value;
        Data(unsigned v) : value(v) {}
    };
};
struct ActorStance {
    unsigned short state;
    unsigned char weapon;
    ActorStance() : state(0), weapon(0) {}
};
class CombatPath : public NiRefObject {
  public:
    virtual unsigned GetObjectType() const;
    virtual void SaveGame(class BGSSaveGameBuffer *) const;
    virtual void LoadGame(class BGSLoadGameBuffer *);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
};
struct CombatBehaviorGunReloadBehindCover {
    void *base;
    NiPointer<CombatPath> spPath;
    NiPoint3 StartLocation;
    void Enter();
};
extern void FUN_141b114b0(BSScrapArrayAllocator *);
extern void FUN_141b10fc0(BSTArrayBase *);
extern void FUN_141b41e60(void *);
extern void FUN_14016a880(void *);
extern void *DAT_142c4a270[];
namespace AnimationSystemUtils {
struct UtilsClipData {
    void *clip;
    void *bound;
    float timing[4];
    ~UtilsClipData();
};
} // namespace AnimationSystemUtils
struct BGSActionData {
    void **vt;
    char action[0x20];
    BSFixedString event;
    BSFixedString targetEvent;
    char flags[0x28];
    __forceinline ~BGSActionData() {
        vt = DAT_142c4a270;
        FUN_141b41e60(&targetEvent);
        FUN_141b41e60(&event);
        FUN_14016a880(this);
    }
};
struct ClipArray : BSScrapArrayAllocator, BSTArrayBase {
    __forceinline ~ClipArray() {
        if (data) {
            AnimationSystemUtils::UtilsClipData *p = (AnimationSystemUtils::UtilsClipData *)data;
            if (size) {
                size_t n = size;
                do {
                    p->~UtilsClipData();
                    ++p;
                } while (--n);
            }
            FUN_141b114b0(this);
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};
struct CombatMovementAnimation {
    __forceinline ~CombatMovementAnimation() {}
    BGSActionData ActionData;
    ClipArray ClipData;
    unsigned eState;
    unsigned stateAlign;
    NiPoint3 MovementVector, EndLocation;
    float fMovementDirection, fMovementDistance;
};
extern bool FUN_1424cba60(const IMovementState *);
// Q14: CanStrafe takes the movement receiver unconditionally. A nullable base
// conversion would also admit a null receiver here.
struct ActorMovementInterfaces {
    TESObjectREFR reference;
    MagicTarget magicTarget;
    ActorState movement;
};
static inline bool CanStrafe(const Actor &actor) {
    const ActorMovementInterfaces &interfaces = reinterpret_cast<const ActorMovementInterfaces &>(actor);
    return FUN_1424cba60(&interfaces.movement);
}
extern bool FUN_140dab700(const Actor *, const NiPoint3 &, float);
extern unsigned char FUN_140df76c0(const Actor *);
extern bool FUN_1410c00d0(CombatBehaviorController *, const BSFixedString &,
                          NiPointer<CombatBehaviorResource> &);
extern bool FUN_1408a2120(const CombatController *, const NiPoint3 &, const NiPoint3 &, float);
extern float FUN_140d86590(const Actor *);
extern float FUN_1411dac30(Actor *, int, int);
extern bool FUN_1408a1450(const CombatController *, NiPoint3 &, float, float, CombatFlagsT<int>);
extern bool FUN_1408a06f0(const CombatController *, const ActorStance &, const NiPoint3 &);
extern bool FUN_1410c5ba0(CombatBehaviorResource *, CombatBehaviorThread *);
extern float FUN_141b12ec0();
// The displacement occupies an aligned point temporary at the constructor call.
extern void FUN_140ffa890(CombatMovementAnimation *, Actor *, unsigned, const NiPoint3A &);
extern bool FUN_140ffa940(CombatMovementAnimation *, float, float, float, float);
// Length is read from the animation base at the same address as the movement object.
extern float FUN_140ff9f20(CombatMovementAnimation *);
extern bool FUN_1408a1210(const CombatController *, const NiPoint3 &, float, CombatFlagsT<int>);
extern bool FUN_140ffaa50(CombatMovementAnimation *);
extern CombatPath *FUN_1411f85f0(Actor *, const NiPoint3 &, CombatFlagsT<__int64>);
extern CombatPath *FUN_1411f84a0(Actor *, const NiPoint3 &, float, CombatFlagsT<__int64>);
// Both path factories pass their result to the folded path pointer assignment.
extern NiPointer<CombatPath> &FUN_140863fb0(NiPointer<CombatPath> *, CombatPath *);
extern bool FUN_140ffa0d0(Actor *, int, ActionInput::Data);
extern void FUN_1410c7fd0(CombatBehaviorThread *, bool);
extern void FUN_1410c7be0(CombatBehaviorThread *);
static inline bool roll(float probability) { return FUN_141b12ec0() <= probability; }
// src: PC_PDB_2019 0x140891990
void CombatBehaviorGunReloadBehindCover::Enter() {
    CombatController *active = DAT_146a8c8f0->pController->pCombatController;
    ActorRef spattacker(ActorSource(active->spCachedAttacker, ActorHandleCopy(active->hAttacker)));
    active = DAT_146a8c8f0->pController->pCombatController;
    ActorRef sptarget(ActorSource(active->spCachedTarget, ActorHandleCopy(active->hTarget)));
    Actor *actor = spattacker.actor;
    Actor *target = sptarget.actor;
    CombatController *controller = DAT_146a8c8f0->pController->pCombatController;
    if (controller->pCombatState->bTarget360LOS && CanStrafe(*actor) &&
        FUN_140dab700(actor, target->data.Location, DAT_145a5caa8) && !FUN_140df76c0(actor)) {
        NiPointer<CombatBehaviorResource> spresource;
        if (FUN_1410c00d0(Controller(), DAT_145ad9ca8, spresource) && spresource->priority() <= 1) {
            NiPoint3 targetVec =
                Unpack(_mm_sub_ps(_mm_load_ps(&actor->data.Location.x), _mm_load_ps(&target->data.Location.x)));
            NiPoint3 leftVector;
            FUN_1400ddc30(&targetVec, &leftVector, DAT_1438487c0);
            bool direction = FUN_1408a2120(controller, leftVector, -leftVector, 0.5f);
            float width = FUN_140d86590(actor);
            for (unsigned n = 0; n < 2; direction = !direction, ++n) {
                NiPoint3 location = Translate(actor->data.Location,
                                              leftVector * width * DAT_14371e170 * (direction ? 1.0f : -1.0f));
                float speed = FUN_1411dac30(actor, 3, direction ? 2 : 3);
                float minDistance = DAT_14371e158 * width;
                if (FUN_1408a1450(controller, location, speed, minDistance, 5) &&
                    !FUN_1408a06f0(controller, ActorStance(), location)) {
                    if (FUN_1410c5ba0(spresource, DAT_146a8c8f0)) {

                        // Q14: Form the components from highest to lowest before the aligned conversion.
                        NiPoint3 movement;
                        movement.z = location.z - actor->data.Location.z;
                        movement.y = location.y - actor->data.Location.y;
                        movement.x = location.x - actor->data.Location.x;
                        CombatMovementAnimation shuffleAnim;
                        FUN_140ffa890(&shuffleAnim, actor, 29, movement);
                        if (roll(DAT_14371e188) &&
                            FUN_140ffa940(&shuffleAnim, minDistance, shuffleAnim.fMovementDistance, 0,
                                          DAT_145a5caac) &&
                            FUN_1408a1210(controller, shuffleAnim.EndLocation, FUN_140ff9f20(&shuffleAnim),
                                          5) &&
                            !FUN_1408a06f0(controller, ActorStance(), shuffleAnim.EndLocation))
                            FUN_140863fb0(&spPath, FUN_140ffaa50(&shuffleAnim)
                                                       ? FUN_1411f85f0(actor, shuffleAnim.EndLocation, 0)
                                                       : 0);
                        if (!spPath && FUN_140ffa0d0(actor, 26, 0)) {
                            FUN_140863fb0(&spPath, FUN_1411f84a0(actor, location, DAT_142d79a04, 3));
                            spPath->Start();
                        }
                        StartLocation = actor->data.Location;
                    }
                    break;
                }
            }
        }
    }
    if (!spPath) {
        CombatBehaviorThread *thread = DAT_146a8c8f0;
        FUN_1410c7fd0(thread, true);
        FUN_1410c7be0(thread);
    }
}
}   // namespace f4m_140891990
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
