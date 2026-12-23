// src/f4staging/f4blk_1410e0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1410e6000
namespace f4m_1410e6000 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
struct NiRefObject { virtual ~NiRefObject(); volatile long rc; };
// src: RTTI
class Actor : public NiRefObject {};
template<class T> struct NiPointer {
    T* p;
    NiPointer(T* x) : p(x) { if (p) _InterlockedIncrement(&p->rc); }
    template<class U> NiPointer(NiPointer<U>&& o) : p(o.p) { o.p = 0; }
    ~NiPointer() { T* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; }
};
void FUN_1411e5170(void* self, const NiPointer<NiRefObject>& actor, void* data);
// src: RTTI
class __declspec(novtable) CombatPathBuilderStandard {
public:
    CombatPathBuilderStandard(const NiPointer<NiRefObject>& actor, void* data) { FUN_1411e5170(this, actor, data); }
    virtual ~CombatPathBuilderStandard();
    static void* operator new(unsigned __int64 s) { if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.Allocate(s, 0, false); }
    static void operator delete(void* p);
    char pad[0x1c8];
};
// src: RTTI
class CombatPathingGoalPolicyStandard {};
// src: RTTI
class CombatPathingSearchPolicyStandard {};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>* FUN_1410e6000(Actor* actor, void* data)
{
    return new CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(actor), data);
}
}   // namespace f4m_1410e6000

// @f4 0x1410e63f0
namespace f4m_1410e63f0 {
class Actor;
class CombatPath;
class CombatPathingRequest;
class CombatNavmeshSearch;

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { if (pPtr && _InterlockedDecrement(&pPtr->uiRefCount) == 0) pPtr->DeleteThis(1); }
    T* pPtr;
};

class CombatPathingRequest {
public:
    virtual void DeleteThis(unsigned int auiFlags);   // slot 0 (deleting-destructor style, flag 1); name is a guess
    volatile long uiRefCount;
};

template<class T>
class CombatFlagsT {
public:
    T Flags;
};

class CombatPathingGoalPolicy {
public:
    unsigned __int64 uiUnknown00;   // meaning unknown
};

class CombatPathingGoalPolicyAvoidThreat : public CombatPathingGoalPolicy {
public:
    float fCurrentThreatScore;   // +08
    float fActorHealth;          // +0C
};

class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard()
        : pSearch(0), pRequest(0), bUnknown10(false), bLargeCreature(false), bUnknown12(true), bUnknown13(false),
          bUnknown14(false) {}
    // Names from what Setup stores (guesses): +00 the search, +08 its request, +11 GetLargeCreature.
    CombatNavmeshSearch* pSearch;
    CombatPathingRequest* pRequest;
    bool bUnknown10;                // meaning unknown
    bool bLargeCreature;
    bool bUnknown12, bUnknown13, bUnknown14;   // request flag bits, meaning unknown
};

class CombatPathDestinationNone {
};

template<class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric {
public:
    CombatPathRequestGeneric(const GoalPolicy& arGoalPolicy, const SearchPolicy& arSearchPolicy)
        : GoalPolicyCopy(arGoalPolicy), SearchPolicyCopy(arSearchPolicy) {}

    BSTSmartPointer<CombatPathingRequest> spRequest;   // meaning unknown
    GoalPolicy GoalPolicyCopy;
    SearchPolicy SearchPolicyCopy;
};

class CombatPathUtilities {
public:
    template<class GoalPolicy>
    static CombatPath* CreateGenericPath(Actor* apActor, const GoalPolicy& arGoalPolicy, CombatFlagsT<__int64> aParameters);

protected:
    template<class Request, class Destination>
    static CombatPath* CreateCombatPath(Actor* apActor, const Request& arRequest, const Destination& arDestination, CombatFlagsT<__int64> aParameters);
};

// src: PC_PDB_2019 0x1410e63f0
template<class GoalPolicy>
CombatPath* CombatPathUtilities::CreateGenericPath(Actor* apActor, const GoalPolicy& arGoalPolicy, CombatFlagsT<__int64> aParameters)
{
    CombatPathRequestGeneric<GoalPolicy, CombatPathingSearchPolicyStandard> kRequest(arGoalPolicy, CombatPathingSearchPolicyStandard());
    CombatPathDestinationNone kDestination;
    return CreateCombatPath(apActor, kRequest, kDestination, aParameters);
}

template CombatPath* CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyAvoidThreat>(Actor*, const CombatPathingGoalPolicyAvoidThreat&, CombatFlagsT<__int64>);
}   // namespace f4m_1410e63f0
