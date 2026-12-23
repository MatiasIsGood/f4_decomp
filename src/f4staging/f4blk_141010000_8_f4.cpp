// src/f4staging/f4blk_141010000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141018430
namespace f4m_141018430 {
struct BSTSmartPointerIntrusiveRefCount {
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;

    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
};

class CombatNavmeshSearch;
class CombatPathBuilder;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual bool Unk08(CombatNavmeshSearch* apSearch);
};

class CombatTunnelPathController {
public:
    static float CalculateTunnelCost(const CombatPathingRequest& arRequest);
};

class CombatNavmeshSearch {
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    virtual ~CombatNavmeshSearch();

    uint8_t unk008[0x168];
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;  // 170
    uint8_t unk178[0x50];
    uint32_t eState;  // 1C8
    uint32_t unk1CC;
};

struct CoverSearchData {
    uint8_t unk000[0x138];
    CombatPathingRequest* pRequest;  // 138
};

class CombatPathingGoalPolicyFindCover {
public:
    CombatNavmeshSearch* pSearch;
    CoverSearchData* pData;

    CombatPathingGoalPolicyFindCover() : pSearch(0), pData(0) {}

    void Setup(CombatNavmeshSearch* apSearch)
    {
        pSearch = apSearch;
        pData->pRequest = apSearch->spRequest.pPtr;
    }
};

class CombatPathingSearchPolicyStandard {
public:
    CombatNavmeshSearch* pSearch;
    void* unk08;
    uint16_t unk10;
    bool unk12;
    bool unk13;
    bool unk14;

    CombatPathingSearchPolicyStandard() : pSearch(0), unk08(0), unk10(0), unk12(true), unk13(false), unk14(false) {}

    void Setup(CombatNavmeshSearch* apSearch);
};

template <class T>
class CombatPathingSearchPolicyTunnel : public T {
public:
    float fTunnelCost;
    bool bTunnelCostValid;

    CombatPathingSearchPolicyTunnel() : fTunnelCost(0.0f), bTunnelCostValid(false) {}

    void Setup(CombatNavmeshSearch* apSearch)
    {
        T::Setup(apSearch);
        fTunnelCost = CombatTunnelPathController::CalculateTunnelCost(*this->pSearch->spRequest);
        bTunnelCostValid = false;
    }
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
};

// Builds the navmesh search, then lets the goal and search policies set themselves up.
// src: PC_PDB_2019 0x141018430
template <>
CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest)
    : CombatNavmeshSearch(apBuilder, arspRequest)
{
    if (!spRequest->Unk08(this))
        eState = 2;
    CombatPathingGoalPolicyFindCover::Setup(this);
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::Setup(this);
}
}   // namespace f4m_141018430

// @f4 0x1410184f0
namespace f4m_1410184f0 {
// src: PC_PDB_2019 0x1410184f0
class CombatPathBuilder;
class CombatNavmeshSearch;
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer { public: T* pPtr; };

class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();
    virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void V5(); virtual void V6(); virtual void V7();
    virtual bool InitSearch(CombatNavmeshSearch* apSearch); // slot 8 (+0x40)
};

struct CoverData_1410184f0
{
    char pad[0x138];
    CombatPathingRequest* pRequest;
};

class CombatNavmeshSearch
{
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest);
    virtual ~CombatNavmeshSearch();
    char pad08[0x168];
    CombatPathingRequest* pRequest;  // +0x170
    char pad178[0x50];
    unsigned int eState;             // +0x1c8
    unsigned int pad1cc;
};

class CombatPathingGoalPolicyFindCover
{
public:
    CombatPathingGoalPolicyFindCover() : pSearch(0), pData(0) {}
    void Setup(CombatNavmeshSearch* apSearch)
    {
        pSearch = apSearch;
        pData->pRequest = apSearch->pRequest;
    }
    CombatNavmeshSearch* pSearch;
    CoverData_1410184f0* pData;
};

class CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyStandard() : pField00(0), pField08(0), usField10(0), usField12(1), bField14(false) {}
    void Setup(CombatNavmeshSearch* apSearch);
    void* pField00;
    void* pField08;
    unsigned short usField10;
    unsigned short usField12;
    bool bField14;
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest)
        : CombatNavmeshSearch(apBuilder, arspRequest)
    {
        if (!pRequest->InitSearch(this))
            eState = 2;
        GoalPolicy::Setup(this);
        SearchPolicy::Setup(this);
    }
    virtual ~CombatNavmeshSearchT();
};

template CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchT(CombatPathBuilder*, const BSTSmartPointer<CombatPathingRequest>&);
}   // namespace f4m_1410184f0
