// src/f4staging/f4blk_140ef0000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>
#include "NiPoint3.h"

// @f4 0x140eff740
namespace f4m_140eff740 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

private:
    volatile long refCount;
};

class ImageSpaceModifierInstance : public NiRefObject {
public:
    void SetPermanent() { flags |= 1; }

private:
    unsigned char modifierState[0x24 - sizeof(NiRefObject)];
    unsigned int flags;
};

class ImageSpaceModifierInstanceDOF : public ImageSpaceModifierInstance {
public:
    enum DepthOfFieldMode : int {};
    static ImageSpaceModifierInstanceDOF* Trigger(float, float, float, float, DepthOfFieldMode, float, float);

    unsigned char depthOfFieldState[0x68 - sizeof(ImageSpaceModifierInstance)];
    float strength;
};

template <class T> class NiPointer {
public:
    T* operator->() const { return object; }
    operator bool() const { return object != 0; }
    NiPointer& operator=(T* replacement)
    {
        T* previous = object;
        if (previous != replacement) {
            if (replacement)
                replacement->IncRefCount();
            object = replacement;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

private:
    T* object;
};

class Actor {
protected:
    enum GunState { kGunRaised = 6, kGunRaisedAlternate = 8 };
    unsigned char actorData[0x134];
    unsigned int actorState;
};

class PlayerCharacter : public Actor {
public:
    void UpdateImageSpaceIronsights(float targetStrength);

private:
    unsigned char playerData[0xa20 - sizeof(Actor)];
    NiPointer<ImageSpaceModifierInstanceDOF> ironsightsModifier;
};

extern float DAT_143726888;
extern float DAT_1437268a0;
extern ImageSpaceModifierInstanceDOF::DepthOfFieldMode DAT_1437268d0;
extern float DAT_145b5b6d0; // Frame time.
extern float DAT_143726870; // Maximum strength.
extern float DAT_1437268b8; // Strength change rate.
extern float DAT_1437268e8; // Minimum transition factor.

// src: PC_PDB_2019 0x140eff740
void PlayerCharacter::UpdateImageSpaceIronsights(float targetStrength)
{
    const unsigned int gunState = (actorState >> 14) & 0xf;
    const unsigned int raisedState = gunState - kGunRaised;
    if ((raisedState & ~(kGunRaisedAlternate - kGunRaised)) == 0) {
        if (!ironsightsModifier) {
            ironsightsModifier = ImageSpaceModifierInstanceDOF::Trigger(0.0f, DAT_1437268a0, 0.0f, 0.0f,
                                                                        DAT_1437268d0, DAT_143726888, 0.0f);
            if (ironsightsModifier)
                ironsightsModifier->SetPermanent();
        }
        if (ironsightsModifier) {
            const float current = ironsightsModifier->strength;
            float elapsed = DAT_145b5b6d0;
            if (!(targetStrength > current))
                elapsed = -elapsed;
            const float maximum = DAT_143726870;
            elapsed *= DAT_1437268b8;
            const float scale = maximum > 0.0f ? maximum : 1.0f;
            const float minimum = DAT_1437268e8;
            float fraction = current / scale;
            if (minimum > fraction)
                fraction = minimum;
            fraction *= fraction;
            float remaining = fabsf(targetStrength - current);
            const float lower = -remaining;
            const float step = (fraction + minimum) * elapsed;
            if (!(step > remaining)) {
                if (step < lower)
                    remaining = lower;
                else
                    remaining = step;
            }
            float strength = remaining + current;
            if (strength > maximum)
                strength = maximum;
            else if (strength < 0.0f)
                strength = 0.0f;
            ironsightsModifier->strength = strength;
        }
    }
}
}   // namespace f4m_140eff740

// @f4 0x140effb60
namespace f4m_140effb60 {
// src: PC_PDB_2019 0x140effb60

struct HandleRefCount
{
    virtual ~HandleRefCount();
    virtual void DeleteThis();
    long count;

    void Release()
    {
        if (((_InterlockedExchangeAdd(&count, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Actor
{
    template <class T> T& Field(size_t offset) { return *reinterpret_cast<T*>(reinterpret_cast<char*>(this) + offset); }

    void* GetCurrentProcess()
    {
        typedef void* (*Query)(Actor*);
        return Field<Query*>(0)[0x460 / sizeof(Query)](this);
    }
    bool IsDead(bool notEssential)
    {
        typedef bool (*Query)(Actor*, bool);
        return Field<Query*>(0)[0x600 / sizeof(Query)](this, notEssential);
    }
    uint32_t GetLifeState() { return (Field<uint32_t>(0x130) >> 17) & 15; }
    HandleRefCount& HandleCount() { return Field<HandleRefCount>(0x20); }
};

struct ActorHandle
{
    ActorHandle(const ActorHandle& other) : bits(other.bits) {}
    uint32_t bits;
};

struct ActorPointer
{
    ActorPointer() : pActor(0) {}
    Actor* pActor;
};

extern Actor* DAT_145aa4388;

bool FUN_140023740(ActorHandle& handle, ActorPointer& actor);
bool FUN_140ca5660(const Actor& actor);
const NiPoint3& FUN_140d704e0(Actor* actor);
bool FUN_140dff960(Actor* actor, Actor* target);

bool FUN_140effb60(ActorHandle ahActor, const NiPoint3& arPlayerPos, float aCompassDistSquare)
{
    bool display = false;
    ActorPointer spActor;
    FUN_140023740(ahActor, spActor);
    Actor* actor = spActor.pActor;
    if (actor)
    {
        if (actor->GetCurrentProcess() && !actor->IsDead(false))
        {
            if (FUN_140ca5660(*actor))
            {
                display = true;
            }
            else if (actor->GetLifeState() != 3)
            {
                const NiPoint3& location = FUN_140d704e0(actor);
                const float dx = location.x - arPlayerPos.x;
                const float dy = location.y - arPlayerPos.y;
                const float dz = location.z - arPlayerPos.z;
                if (dx * dx + dy * dy + dz * dz < aCompassDistSquare && FUN_140dff960(actor, DAT_145aa4388))
                    display = true;
            }
        }
        actor->HandleCount().Release();
    }
    return display;
}
}   // namespace f4m_140effb60
