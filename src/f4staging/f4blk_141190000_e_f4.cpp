// src/f4staging/f4blk_141190000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14119e510
namespace f4m_14119e510 {
class Actor;
class CombatPath;
class BSPathingLOSGridMap;
class BSPathingLOSMap;

template <class T>
class CombatFlagsT
{
public:
    T Flags;
};

class CombatPathingGoalPolicy
{
public:
    void* pPolicyVftable;
};

class CombatPathingGoalPolicySearch : public CombatPathingGoalPolicy
{
public:
    CombatPathingGoalPolicySearch(const CombatPathingGoalPolicySearch& arOther);
    ~CombatPathingGoalPolicySearch();

    unsigned int hActor;
    BSPathingLOSGridMap* spLOSGridMap;
    BSTArrayHeapAllocator IgnoreLocationAllocator;
    BSTArrayBase IgnoreLocationArray;
    NiPoint3 SearchLocation;
    NiPoint3 GoalLocation;
    BSPathingLOSMap* spLOSMap;
};

class CombatPathingRequest
{
public:
    virtual void DeleteThis(unsigned int auiFlags);
    volatile long uiRefCount;
};

struct CombatPathRequestPtr
{
    CombatPathRequestPtr() : pObject(0) {}
    ~CombatPathRequestPtr()
    {
        CombatPathingRequest* pObj = pObject;
        if (pObj && _InterlockedDecrement(&pObj->uiRefCount) == 0)
        {
            pObj->DeleteThis(1);
        }
    }

    CombatPathingRequest* pObject;
};

struct CombatPathingSearchParams
{
    CombatPathingSearchParams(unsigned int auiFlags = 0x10000, bool abFlag = false)
        : uiFlags(auiFlags), bFlag(abFlag)
    {
    }

    unsigned int uiFlags;
    bool bFlag;
};

class CombatPathingSearchPolicy
{
public:
    CombatPathingSearchPolicy() {}
    CombatPathingSearchPolicy(const CombatPathingSearchPolicy&) : pBase00(0) {}
    void* pBase00;
};

class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy
{
public:
    CombatPathingSearchPolicyStandard()
        : Params(0x10000, false)
    {
    }
    CombatPathingSearchPolicyStandard(const CombatPathingSearchPolicyStandard& arOther)
        : CombatPathingSearchPolicy(arOther), pUnk08(0), Params(arOther.Params)
    {
    }

    void* pUnk08;
    CombatPathingSearchParams Params;
};

template <class G, class S>
class CombatPathRequestGeneric
{
public:
    CombatPathRequestGeneric(const G& arGoal, const S& arSearch)
        : spObject(), GoalPolicy(arGoal), SearchPolicy(arSearch)
    {
    }

    CombatPathRequestPtr spObject;
    G GoalPolicy;
    S SearchPolicy;
};

class CombatPathDestinationNone
{
};

class CombatPathUtilities
{
protected:
    template <class R, class D>
    static CombatPath* CreateCombatPath(
        Actor* apActor,
        const R& arRequest,
        const D& arDestination,
        CombatFlagsT<__int64> aParameters);

public:
    template <class G>
    static CombatPath* CreateGenericPath(
        Actor* apActor,
        const G& arGoalPolicy,
        CombatFlagsT<__int64> aParameters);
};

// src: PC_PDB_2019 0x14119e510
template <>
CombatPath* CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicySearch>(
    Actor* apActor,
    const CombatPathingGoalPolicySearch& arGoalPolicy,
    CombatFlagsT<__int64> aParameters)
{
    CombatPathingSearchPolicyStandard searchPolicy;
    CombatPathDestinationNone destination;
    return CreateCombatPath(
        apActor,
        CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>(
            arGoalPolicy, searchPolicy),
        destination,
        aParameters);
}
}   // namespace f4m_14119e510
