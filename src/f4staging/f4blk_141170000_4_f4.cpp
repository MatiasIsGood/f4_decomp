// src/f4staging/f4blk_141170000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141174450
namespace f4m_141174450 {
// src: PC_PDB_2019 0x141174450
class CombatNavmeshSearch;
class CombatPathBuilder;

class CombatPathingRequest
{
public:
    virtual void Fn00();
    virtual void Fn01();
    virtual void Fn02();
    virtual void Fn03();
    virtual void Fn04();
    virtual void Fn05();
    virtual void Fn06();
    virtual void Fn07();
    virtual bool Fn08(CombatNavmeshSearch* apSearch) throw(); // slot 8
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

struct SearchFlags_141174450 { char pad[0xad]; bool bFlag; };
struct SearchData_141174450 { char pad[0x10]; SearchFlags_141174450* pFlags; };

class CombatNavmeshSearch
{
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest);
    virtual ~CombatNavmeshSearch();
    char pad08[0x160];
    SearchData_141174450* pSearchData;               // +0x168
    BSTSmartPointer<CombatPathingRequest> spRequest; // +0x170
    char pad178[0x50];
    unsigned int eState;                             // +0x1c8
    unsigned int pad1cc;
};

class CombatPathingGoalPolicyLocation
{
public:
    CombatPathingGoalPolicyLocation() : pSearch(0), pField28(0) {}
    void SetupGoal(CombatPathingRequest* apRequest) throw();
    CombatNavmeshSearch* pSearch;   // +0x00
    char pad08[0x20];
    void* pField28;                 // +0x28
    char pad30[0x10];
};

class CombatPathingGoalPolicyReturnToCombatArea : public CombatPathingGoalPolicyLocation
{
public:
    void Initialize(CombatNavmeshSearch* apSearch)
    {
        pSearch = apSearch;
        SetupGoal(apSearch->spRequest.pPtr);
        pSearch->pSearchData->pFlags->bFlag = true;
    }
};

class CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyStandard() : pField00(0), pField08(0), usField10(0), bField12(true), bField13(false), bField14(false) {}
    void Setup(CombatNavmeshSearch* apSearch) throw();
    void* pField00;
    void* pField08;
    unsigned short usField10;
    bool bField12;
    bool bField13;
    bool bField14;
};

template <class Goal, class Search> class CombatNavmeshSearchT : public CombatNavmeshSearch, public Goal, public Search
{
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest)
        : CombatNavmeshSearch(apBuilder, arspRequest)
    {
        if (!spRequest->Fn08(this))
            eState = 2;
        Goal::Initialize(this);
        Search::Setup(this);
    }
};

template class CombatNavmeshSearchT<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>;
}   // namespace f4m_141174450
