// src/f4staging/f4blk_1408b0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1408b2870
namespace f4m_1408b2870 {
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class CombatNavmeshSearch;
class CombatPathBuilder;

class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();
    virtual void RequestVirtual01();
    virtual void RequestVirtual02();
    virtual void RequestVirtual03();
    virtual void RequestVirtual04();
    virtual void RequestVirtual05();
    virtual void RequestVirtual06();
    virtual void RequestVirtual07();
    virtual bool InitializeSearch(CombatNavmeshSearch* apSearch);
};

class CombatNavmeshSearch
{
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest);
    virtual ~CombatNavmeshSearch();

    char searchState[0x168];
    BSTSmartPointer<CombatPathingRequest> spRequest;
    char searchNodes[0x50];
    int eSearchState;
};

class CombatCoverSearch
{
public:
    void SetRequest(const CombatPathingRequest* apRequest);
};

class CombatPathingGoalPolicyCovered
{
public:
    CombatPathingGoalPolicyCovered() : pSearch(0), pCoverSearch(0) {}

    void Setup(CombatNavmeshSearch* apSearch);

    CombatNavmeshSearch* pSearch;
    CombatCoverSearch* pCoverSearch;
};

class CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyStandard() : pTarget(0), pRequestOwner(0), usRequestFlags(0), bAllowPartial(true), bIgnoreTarget(false), bRequested(false) {}

    void Setup(CombatNavmeshSearch* apSearch);

    void* pTarget;
    void* pRequestOwner;
    unsigned short usRequestFlags;
    bool bAllowPartial;
    bool bIgnoreTarget;
    bool bRequested;
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest)
        : CombatNavmeshSearch(apBuilder, arspRequest)
    {
        if (!spRequest->InitializeSearch(this))
            eSearchState = 2;
        GoalPolicy::Setup(this);
        SearchPolicy::Setup(this);
    }
    virtual ~CombatNavmeshSearchT();
};

inline void CombatPathingGoalPolicyCovered::Setup(CombatNavmeshSearch* apSearch)
{
    pSearch = apSearch;
    pCoverSearch->SetRequest(apSearch->spRequest.pPtr);
}

typedef CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard> CombatNavmeshSearchCovered;

// src: PC_PDB_2019 0x1408b2870
template CombatNavmeshSearchCovered::CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest);
}   // namespace f4m_1408b2870

// @f4 0x1408b29c0
namespace f4m_1408b29c0 {
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class CombatNavmeshSearch;
class CombatPathBuilder;

class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();
    virtual void RequestVirtual01();
    virtual void RequestVirtual02();
    virtual void RequestVirtual03();
    virtual void RequestVirtual04();
    virtual void RequestVirtual05();
    virtual void RequestVirtual06();
    virtual void RequestVirtual07();
    virtual bool InitializeSearch(CombatNavmeshSearch* apSearch);
};

class CombatNavmeshSearch
{
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest);
    virtual ~CombatNavmeshSearch();

    char searchState[0x168];
    BSTSmartPointer<CombatPathingRequest> spRequest;
    char searchNodes[0x50];
    int eSearchState;
};

class CombatPathingGoalPolicyStandard
{
public:
    CombatPathingGoalPolicyStandard() : pGoal(0) {}

    void Setup(CombatNavmeshSearch* apSearch);

    void* pGoal;
    float kGoalData[8];
};

class CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyStandard() : pTarget(0), pRequestOwner(0), usRequestFlags(0), bAllowPartial(true), bIgnoreTarget(false), bRequested(false) {}

    void Setup(CombatNavmeshSearch* apSearch);

    void* pTarget;
    void* pRequestOwner;
    unsigned short usRequestFlags;
    bool bAllowPartial;
    bool bIgnoreTarget;
    bool bRequested;
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest)
        : CombatNavmeshSearch(apBuilder, arspRequest)
    {
        if (!spRequest->InitializeSearch(this))
            eSearchState = 2;
        GoalPolicy::Setup(this);
        SearchPolicy::Setup(this);
    }
    virtual ~CombatNavmeshSearchT();
};

typedef CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard> CombatNavmeshSearchStandard;

// src: PC_PDB_2019 0x1408b29c0
template CombatNavmeshSearchStandard::CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest);
}   // namespace f4m_1408b29c0
