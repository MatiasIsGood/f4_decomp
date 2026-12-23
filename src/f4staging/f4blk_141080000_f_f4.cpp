// src/f4staging/f4blk_141080000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14108f640
namespace f4m_14108f640 {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void Release()
    {
        long count = _InterlockedExchangeAdd(&refCount, -1) - 1;
        if ((count & 0x3ff) == 0) DeleteThis();
    }
private:
    long refCount;
};
class Actor;
class TESObjectREFR
{
public:
    unsigned char formData[0x1a];
    unsigned char formType;
    unsigned char alignment[5];
    BSHandleRefObject handleRef;
    Actor* AsActor();
};
class Actor : public TESObjectREFR {};
inline Actor* TESObjectREFR::AsActor() { return formType == 0x41 ? static_cast<Actor*>(this) : 0; }

struct SmartPtr_14000ac90 { TESObjectREFR* p; };
extern bool ResolveHandle_14000ac90(const unsigned int*, SmartPtr_14000ac90&);
struct ReferenceOwner
{
    TESObjectREFR* p;
    explicit ReferenceOwner(unsigned int handle)
    {
        SmartPtr_14000ac90 out = { 0 };
        ResolveHandle_14000ac90(&handle, out);
        p = out.p;
    }
    ~ReferenceOwner() { if (p) p->handleRef.Release(); }
};

struct Threat
{
    unsigned char data[0x54];
    unsigned int owner;
};
class CombatController
{
public:
    bool IsActoraCombatTarget(Actor*) const;
    void AttackedBy(Actor*);
};
struct CombatState
{
    unsigned char state[24];
    CombatController* controller;
};

struct ThreatVisitor
{
    CombatState* state;
    int operator()(Threat* const& arspThreat) const;
};

// src: PC_PDB_2019 0x14108f640
int ThreatVisitor::operator()(Threat* const& arspThreat) const
{
    ReferenceOwner spthreatOwner(arspThreat->owner);
    Actor* actor = spthreatOwner.p ? spthreatOwner.p->AsActor() : 0;
    if (actor && state->controller->IsActoraCombatTarget(actor)) state->controller->AttackedBy(actor);
    return 1;
}
}   // namespace f4m_14108f640
