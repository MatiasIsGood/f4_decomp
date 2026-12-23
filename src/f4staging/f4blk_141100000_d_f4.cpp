// src/f4staging/f4blk_141100000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14110d2c0
namespace f4m_14110d2c0 {
class CombatPathBuilder;
class CombatNavmeshSearch;

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}

    float x;
    float y;
    float z;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    T* pPtr;
};

class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();
    virtual void FUN_vf08();
    virtual void FUN_vf10();
    virtual void FUN_vf18();
    virtual void FUN_vf20();
    virtual void FUN_vf28();
    virtual void FUN_vf30();
    virtual void FUN_vf38();
    virtual bool FUN_vf40(CombatNavmeshSearch* apSearch);
};

class CombatNavmeshSearch
{
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest);
    virtual ~CombatNavmeshSearch();

    char pad008[0x168];
    BSTSmartPointer<CombatPathingRequest> spRequest;  // 170
    char pad178[0x50];
    unsigned int eState;  // 1c8
    char pad1cc[4];
};

extern NiPoint3 DAT_145c08da0;
extern char DAT_1437d2868;

struct BSTScatterTableBase
{
    BSTScatterTableBase()
    {
        pSentinel = &DAT_1437d2868;
        uiSize = 0;
        uiFree = 0;
        uiLastFree = 0;
        pTable = 0;
    }

    unsigned int uiPad00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pSentinel;
    void* pAllocator;
    void* pTable;
};

struct CombatPathingTargetData
{
    CombatPathingTargetData()
    {
        pUnk00 = 0;
        pUnk28 = 0;
    }

    void* pUnk00;
    char pad08[0x20];
    void* pUnk28;
    BSTSmartPointer<CombatPathingRequest> spUnk30;
    BSTSmartPointer<CombatPathingRequest> spUnk38;
};

class CombatPathingGoalPolicyFindAttackLocation
{
public:
    CombatPathingGoalPolicyFindAttackLocation()
        : pUnk40(0), pUnk48(0),
          kUnk50(DAT_145c08da0), kUnk5c(DAT_145c08da0)
    {
    }
    void Setup(CombatNavmeshSearch* apSearch);

    CombatPathingTargetData kTargetData;
    void* pUnk40;
    void* pUnk48;
    NiPoint3 kUnk50;
    NiPoint3 kUnk5c;
    unsigned int uiUnk68;
    BSTScatterTableBase kMap;
};

class CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyStandard() : pUnk00(0), pUnk08(0), usUnk10(0), usUnk12(1), bUnk14(false) {}
    void Setup(CombatNavmeshSearch* apSearch);

    void* pUnk00;
    void* pUnk08;
    unsigned short usUnk10;
    unsigned short usUnk12;
    bool bUnk14;
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest);
    virtual ~CombatNavmeshSearchT();
};

// src: PC_PDB_2019 0x14110d2c0
template <class GoalPolicy, class SearchPolicy>
CombatNavmeshSearchT<GoalPolicy, SearchPolicy>::CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest)
    : CombatNavmeshSearch(apBuilder, arspRequest)
{
    if (!spRequest.pPtr->FUN_vf40(this))
    {
        eState = 2;
    }
    GoalPolicy::Setup(this);
    SearchPolicy::Setup(this);
}

template CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest);
}   // namespace f4m_14110d2c0

// @f4 0x14110da50
namespace f4m_14110da50 {
extern "C" long DAT_145c08e70;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 DAT_145c08da0;
extern "C" float DAT_142d79a04;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

struct Range2_ { float lo; float hi; Range2_() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };

struct Range2_b { float lo; float hi; Range2_b() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };
struct Zero_ { int v; Zero_() : v(0) {} };
class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatCoveredPath : public CombatPath {
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();
    char padCovered[0x38];
};

class CombatPathRequestStandard {
public:
    CombatPathRequestStandard() : unk00(0) {}
    void* unk00;
};

class CombatPathingGoalPolicyFindAttackLocation;
class CombatPathingSearchPolicyStandard;
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathRequestGeneric();
    char data[0xb8];
};

class CombatPathRequestFlight {
public:
    CombatPathRequestFlight();
    char data[0x08];
};

struct NullPtr_ { void* p; NullPtr_() : p(0) {} };
struct Radius_ { float r; Radius_() : r(DAT_142d79a04) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(DAT_145c08da0), radius(DAT_142d79a04) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : unk68(0) {}
    virtual ~CombatPathDestinationRef();
    int unk68;
    Range2_b range6c;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor() : unk78(0) {}
    virtual ~CombatPathDestinationActor();
    int unk78;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14110da50
template <>
CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT()
{
}
}   // namespace f4m_14110da50
