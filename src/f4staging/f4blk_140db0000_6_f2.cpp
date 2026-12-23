// src/f4staging/f4blk_140db0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>

// @f4 0x140db62f0
namespace f4m_140db62f0 {
inline bool HasBit(unsigned int flags, unsigned int bit)
{
    return ((flags >> bit) & 1) != 0;
}
class Actor;
class TESObjectREFR;
class AIProcess;
class RefrInteraction;
class bhkCharacterController;
class NiPoint3;
extern bhkCharacterController* FUN_140e72d50(AIProcess*) throw();
extern bool FUN_140023f90(const TESObjectREFR*) throw();
extern bool FUN_1403f74a0(const TESObjectREFR*, void*) throw();
extern bool FUN_140f1c740(const RefrInteraction*, const TESObjectREFR*) throw();
extern float FUN_14040f6f0(const TESObjectREFR*, const TESObjectREFR*, bool, bool, bool) throw();
extern bool FUN_14000ac90(const void*, void*) throw();
extern float FUN_140dc2420(const Actor*) throw();
extern bool FUN_140db86e0(const Actor*) throw();
extern float FUN_141b8f780(const NiPoint3*) throw();
extern bool FUN_140daa460(Actor*, Actor*, int) throw();
extern bool FUN_140daa4c0(Actor*, Actor*, int) throw();
extern int FUN_140daa580(Actor*, Actor*, int) throw();
extern Actor *DAT_145aa4388, *DAT_1459d6fd0;
extern float DAT_14371b0d8, DAT_14371b078, DAT_14371b138, DAT_145ac66e0, DAT_1437925d0;

class bhkCharacterController {
public:
    char motion[0x37c];
    float fallTime;
};
class TESRace {
public:
    char form[0x1ac];
    int size;
};
class RefrInteraction {
public:
    virtual ~RefrInteraction() throw();
    long refCount;
};
struct InteractionPtr {
    RefrInteraction* ptr;
    InteractionPtr() : ptr(0) {}
    ~InteractionPtr() throw() {
        RefrInteraction* interaction = ptr;
        if (interaction && !_InterlockedDecrement(&interaction->refCount))
            delete interaction;
    }
};
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();
    long refCount;
    void DecRefCount() throw() {
        long count = _InterlockedDecrement(&refCount);
        if (!(count & 0x3ff)) DeleteThis();
    }
};
class NiPoint3 {
public:
    float x, y, z;
    explicit NiPoint3(__m128 v) : x(v.m128_f32[0]), y(v.m128_f32[1]), z(v.m128_f32[2]) {}
};
struct RefrVTable {
    void* formMethods[140];
    void* (*Get3D)(const TESObjectREFR*) throw();
};
class TESObjectREFR {
public:
    RefrVTable* methods;
    void* Get3D() const throw() { return methods->Get3D(this); }
    char formHeader[8];
    unsigned int formFlags;
    char formInfo[6];
    unsigned char formType;
    char formTail[5];
    BSHandleRefObject handleRef;
    char referenceData[0xc8-0x30];
    float angleZ;
    __m128 position;
};
struct NiPointer {
    TESObjectREFR* ptr;
    template<class H> explicit NiPointer(const H& handle) : ptr(0) { FUN_14000ac90(&handle, &ptr); }
    ~NiPointer() throw() { if (ptr) ptr->handleRef.DecRefCount(); }
};
template<int Index, int Age> class BSUntypedPointerHandle {
public:
    unsigned int bits;
};
template<class T, class H = BSUntypedPointerHandle<21,5> > class BSPointerHandle : public H {
public:
    BSPointerHandle(const BSPointerHandle& other) : H(other) {}

};
class AIProcess {
public:
    BSPointerHandle<TESObjectREFR> GetCurrentHeadTrackTarget() const throw();
    BSPointerHandle<TESObjectREFR> GetLastHeadTrackTarget() const throw();
};
struct ActorState;
struct ActorStateVTable { void* methods[36]; int (*GetState)(ActorState*); };
struct ActorState { ActorStateVTable* methods; };
class Actor : public TESObjectREFR {
public:
    char referenceComponents[0x128-0xe0];
    ActorState state;
    char actorData[0x300-0x130];
    AIProcess* pCurrentProcess;
    char processData[0x418-0x308];
    TESRace* pRace;
    char raceData[0x440-0x420];
    unsigned int uiMoreFlags;
    bool CanHeadTrack(const TESObjectREFR& arRef, bool abCheckLineOfSight) throw();
};

// src: PC_PDB_2019 0x140db62f0
bool Actor::CanHeadTrack(const TESObjectREFR& arRef, bool abCheckLineOfSight) throw()
{
    bhkCharacterController* controller = pCurrentProcess ? FUN_140e72d50(pCurrentProcess) : 0;
    Actor* target = arRef.formType == 65 ? static_cast<Actor*>(const_cast<TESObjectREFR*>(&arRef)) : 0;
    if (this != DAT_1459d6fd0 && controller &&
        (controller->fallTime < 0.0f || controller->fallTime > (pRace->size == 3 ? DAT_14371b0d8 : DAT_14371b078)))
        return false;
    {
        InteractionPtr spinteraction;
        if (this == &arRef || HasBit(arRef.formFlags, 11) || !arRef.Get3D() ||
            (FUN_140023f90(this) && FUN_1403f74a0(this, &spinteraction) && FUN_140f1c740(spinteraction.ptr, &arRef)))
            return false;
    }
    NiPoint3 delta(_mm_sub_ps(arRef.position, position));
    float distance = FUN_14040f6f0(&arRef, this, false, true, true);
    bool tracking = false;
    if (HasBit(uiMoreFlags, 3) || &arRef == NiPointer(pCurrentProcess->GetCurrentHeadTrackTarget()).ptr)
        tracking = true;
    float maxDistance = FUN_140dc2420(this);
    float angle;
    if (FUN_140db86e0(this)) {
        angle = DAT_145ac66e0 * 90.0f;
        maxDistance = DAT_14371b138;
    } else {
        angle = tracking ? DAT_145ac66e0 * 180.0f : DAT_145ac66e0 * 120.0f;
    }
    if (distance > maxDistance * maxDistance) return false;
    if (distance < 10000.0f && &arRef != DAT_145aa4388 && &arRef != NiPointer(pCurrentProcess->GetLastHeadTrackTarget()).ptr)
        return false;
    if (delta.x == 0 && delta.y == 0)
        return false;
    float heading = FUN_141b8f780(&delta) - angleZ;
    if (heading > 3.14159274f) heading -= DAT_1437925d0;
    if (heading < -3.14159274f) heading += DAT_1437925d0;
    if (fabsf(heading) > angle) return false;
    if (target) {
        if (this != DAT_1459d6fd0 && target != DAT_1459d6fd0 &&
            state.methods->GetState(&state) && target->state.methods->GetState(&target->state))
            return false;
        if (abCheckLineOfSight) {
            bool los = FUN_140daa460(this, target, 3);
            bool los360 = FUN_140daa4c0(this, target, 3);
            int level = FUN_140daa580(this, target, 3);
            if ((this != DAT_1459d6fd0 && level <= 0) || (target == DAT_145aa4388 && tracking && !los360) ||
                (FUN_140db86e0(this) && !los))
                return false;
        }
    }
    return true;
}
}   // namespace f4m_140db62f0

// @f4 0x140db6ec0
namespace f4m_140db6ec0 {
class NiPoint3 {
public:
    float GetZAngleFromVector() const;

    float x;
    float y;
    float z;
};

class CombatUtilities {
public:
    static NiPoint3& CalculateHeadingVector(float heading, float pitch, const NiPoint3& rotation,
                                            NiPoint3& headingVector);
};

// Unmodeled virtual methods before the slots used here.
template <unsigned Index>
class AnimationSlot;

template <unsigned Count>
class AnimationSlots : public AnimationSlots<Count - 1> {
    virtual void Unmodeled(AnimationSlot<Count>*);
};

template <>
class AnimationSlots<0> {
    virtual void Unmodeled(AnimationSlot<0>*);
};

class IAnimationGraphManagerHolder : public AnimationSlots<15> {
public:
    virtual bool GetGraphVariable(unsigned id, float& value) const;
};

class TESObjectREFR : public AnimationSlots<141> {
public:
    virtual bool IsThirdPerson() const;

private:
    unsigned char unmodeledReferenceState[0x40];
};

class Actor : public TESObjectREFR, public IAnimationGraphManagerHolder {
public:
    NiPoint3& GetActorRotation(NiPoint3& rotation) const;
    float GetLooking() const;
    float GetAimHeading() const;
};

extern Actor* DAT_1459d6fd0;
extern Actor* DAT_145aa4388;

enum AimGraphVariable {
    kAimHeading = 0x16,
    kAimPitch = 0x17
};

// src: PC_PDB_2019 0x140db6ec0
float Actor::GetAimHeading() const {
    float headingOffset = 0.0f;
    NiPoint3 rotation;
    GetActorRotation(rotation);
    if (rotation.x == 0.0f && rotation.y == 0.0f) {
        GetGraphVariable(kAimHeading, headingOffset);
        return rotation.z - headingOffset;
    }

    float heading = 0.0f;
    float pitch = 0.0f;
    if (this == DAT_1459d6fd0 && !DAT_145aa4388->IsThirdPerson()) {
        heading = 0.0f;
        pitch = GetLooking();
    } else if (GetGraphVariable(kAimHeading, heading) && GetGraphVariable(kAimPitch, pitch)) {
        heading = -heading;
        pitch = -pitch;
    } else {
        return rotation.z;
    }

    NiPoint3 headingVector;
    CombatUtilities::CalculateHeadingVector(heading, pitch, rotation, headingVector);
    return headingVector.GetZAngleFromVector();
}
}   // namespace f4m_140db6ec0
