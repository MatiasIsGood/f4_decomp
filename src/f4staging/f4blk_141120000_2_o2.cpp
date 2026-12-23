// src/f4staging/f4blk_141120000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x141122000
namespace f4m_141122000 {
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T& operator*() const { return *pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};
class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    // Slot 8 is SetupSearch: the CombatPathingRequestGeneric vtables hold their SetupSearch overrides there.
    // Slots 0-7 are placeholders.
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual bool SetupSearch(CombatNavmeshSearch* apSearch);
};

class CombatPathBuilder;

class CombatTunnelPathController {
public:
    static float CalculateTunnelCost(const CombatPathingRequest& arRequest);
};

// Size 0x1D0 is from the PDB (offset of the CombatPathingGoalPolicyFlank base); most members are unknown.
class CombatNavmeshSearch {
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder,
                        const BSTSmartPointer<CombatPathingRequest>& arspRequest);
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();

    unsigned __int64 uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30;
    unsigned __int64 uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58, uiUnknown60;
    unsigned __int64 uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88, uiUnknown90;
    unsigned __int64 uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8, uiUnknownC0;
    unsigned __int64 uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8, uiUnknownF0;
    unsigned __int64 uiUnknownF8, uiUnknown100, uiUnknown108, uiUnknown110, uiUnknown118, uiUnknown120;
    unsigned __int64 uiUnknown128, uiUnknown130, uiUnknown138, uiUnknown140, uiUnknown148, uiUnknown150;
    unsigned __int64 uiUnknown158, uiUnknown160, uiUnknown168;
    BSTSmartPointer<CombatPathingRequest> spRequest;   // +170 (inferred from use)
    unsigned __int64 uiUnknown178, uiUnknown180, uiUnknown188, uiUnknown190, uiUnknown198, uiUnknown1A0;
    unsigned __int64 uiUnknown1A8, uiUnknown1B0, uiUnknown1B8, uiUnknown1C0;
    unsigned int uiUnknown1C8;                         // +1C8 meaning unknown (set to 2)
    unsigned int uiUnknown1CC;
};

// Size 0x38 is from the PDB.
class CombatPathingGoalPolicyFindTargetLocation {
public:
    CombatPathingGoalPolicyFindTargetLocation() : pUnknown00(0), uiUnknown28(0), uiUnknown30(0) {}
    void Setup(CombatNavmeshSearch* apSearch);
    void* pUnknown00;
    unsigned __int64 uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20;
    unsigned __int64 uiUnknown28, uiUnknown30;   // meaning unknown
};
class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation {
};

extern char DAT_14374dd40;

struct Point3 {
    float x, y, z;
};

// +0x28 sub-object of the Flank search policy, size 0x30. Real name and meanings unknown; the store order
// of the game's constructor shows it is built by its own constructor.
struct SearchPolicyFlankData28 {
    SearchPolicyFlankData28() : pUnknown18(&DAT_14374dd40)
    {
        vUnknown0C.x = 0.0f;
        vUnknown0C.y = 0.0f;
        vUnknown0C.z = 0.0f;
        uiUnknown28 = 0;
    }
    unsigned __int64 uiUnknown00;
    unsigned int uiUnknown08;
    Point3 vUnknown0C;              // meaning unknown
    void* pUnknown18;
    unsigned __int64 uiUnknown20;
    unsigned __int64 uiUnknown28;
};

class CombatPathingSearchPolicyFlank {
public:
    CombatPathingSearchPolicyFlank()
        : pSearch(0), uiUnknown08(0), uiUnknown10(0x10000), ucUnknown14(0), uiUnknown18(0), uiUnknown20(0) {}
    void Setup(CombatNavmeshSearch* apSearch);
    CombatNavmeshSearch* pSearch;   // +00
    unsigned __int64 uiUnknown08;   // meaning unknown
    unsigned int uiUnknown10;
    unsigned char ucUnknown14;
    unsigned __int64 uiUnknown18, uiUnknown20;
    SearchPolicyFlankData28 Data28; // +28, a sub-object (its own constructor sets it)
};

template<class T>
class CombatPathingSearchPolicyTunnel : public T {
public:
    CombatPathingSearchPolicyTunnel() : fTunnelCost(0.0f), ucUnknown5C(0) {}
    void Setup(CombatNavmeshSearch* apSearch)
    {
        T::Setup(apSearch);
        fTunnelCost = CombatTunnelPathController::CalculateTunnelCost(*this->pSearch->spRequest);
        ucUnknown5C = 0;
    }
    float fTunnelCost;              // +58
    unsigned char ucUnknown5C;
};

template<class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest);
};

// src: PC_PDB_2019 0x141122000
template<>
CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyFlank> >::
CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest)
    : CombatNavmeshSearch(apBuilder, arspRequest)
{
    if (!spRequest->SetupSearch(this))
        uiUnknown1C8 = 2;
    CombatPathingGoalPolicyFindTargetLocation::Setup(this);
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyFlank>::Setup(this);
}
}   // namespace f4m_141122000

// @f4 0x1411220e0
namespace f4m_1411220e0 {
struct Policy_1411220e0
{
    virtual void unk00() = 0;              
    virtual void unk08() = 0;              
    virtual void unk10() = 0;              
    virtual void unk18() = 0;              
    virtual void unk20() = 0;              
    virtual void unk28() = 0;              
    virtual void unk30() = 0;              
    virtual void unk38() = 0;              
    virtual bool unk40(void* object) = 0;  
};

struct Part_1411220e0
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint32_t unk10;      
    uint8_t unk14;       
    uint64_t unk18;      
    uint64_t unk20;      
    uint8_t unk28[0xc];  
    uint32_t unk34;      
    uint32_t unk38;      
    uint32_t unk3c;      
    void* unk40;         
    uint8_t unk48[8];    
    uint64_t unk50;      
};

struct Object_1411220e0
{
    void* vtable;                   
    uint8_t unk08[0x168];           
    Policy_1411220e0* policy;       
    uint8_t unk178[0x50];           
    uint32_t status;                
    uint64_t unk1d0;                
    uint8_t unk1d8[0x20];           
    uint64_t unk1f8;                
    uint64_t unk200;                
    Part_1411220e0 part208;         
};

extern uint8_t DAT_14374dd40;
extern uint8_t DAT_142d6db08;

void FUN_1411e6950(Object_1411220e0* object);
void FUN_141095ff0(uint64_t* field, Object_1411220e0* object);
void FUN_14111c2e0(Part_1411220e0* part, Object_1411220e0* object);

Object_1411220e0* FUN_1411220e0(Object_1411220e0* object)
{
    FUN_1411e6950(object);

    uint64_t zero = 0;
    object->unk1d0 = zero;
    object->unk1f8 = zero;
    object->unk200 = zero;

    Part_1411220e0* part = &object->part208;
    part->unk00 = zero;
    part->unk08 = zero;
    part->unk10 = 0x10000;
    part->unk14 = (uint8_t)zero;
    part->unk18 = zero;
    (&part->unk20)[0] = zero;
    part->unk40 = &DAT_14374dd40;
    part->unk34 = (uint32_t)zero;
    part->unk38 = (uint32_t)zero;
    part->unk3c = (uint32_t)zero;
    part->unk50 = zero;

    Policy_1411220e0* policy = object->policy;
    object->vtable = &DAT_142d6db08;

    if (!policy->unk40(object))
        object->status = 2;

    FUN_141095ff0(&object->unk1d0, object);
    FUN_14111c2e0(part, object);
    return object;
}
}   // namespace f4m_1411220e0

// @f4 0x1411221a0
namespace f4m_1411221a0 {
struct BSTSmartPointerIntrusiveRefCount {};

template <typename T, typename Policy>
class BSTSmartPointer {
public:
    T* pPtr;
};

struct BSPathingSolution {
    uint8_t pad0[0xad];
    bool fieldAD;
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual void Unused00();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void Unused28();
    virtual void Unused30();
    virtual void Unused38();
    virtual bool Validate(CombatNavmeshSearch* search);

    uint8_t pad8[0x08];
    NiPoint3 pos1;
    uint8_t pad1C[0x3c];
    NiPoint3 pos2;
};

class CombatPathBuilder {
public:
    uint8_t pad0[0x10];
    BSPathingSolution* spSolution;
};

class CombatTunnelPathController {
public:
    static float CalculateTunnelCost(const CombatPathingRequest& request);
};

class CombatNavmeshSearch {
public:
    uint8_t pad8[0x160];
    CombatPathBuilder* pBuilder;
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    const CombatPathingRequest& GetRequest() const { return *spRequest.pPtr; }
    uint8_t pad178[0x50];
    uint32_t eStatus;
    uint32_t pad1CC;

    CombatNavmeshSearch(
        CombatPathBuilder* apBuilder,
        const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    virtual void Unused();
};

class CombatPathingGoalPolicyFlankDistant {
public:
    CombatNavmeshSearch* pSearch;
    NiPoint3 pos1;
    NiPoint3 pos2;
    uint64_t pad20;

    CombatPathingGoalPolicyFlankDistant() : pSearch(0) {}

    void Setup(CombatNavmeshSearch* search) {
        pSearch = search;
        CombatPathingRequest* req = search->spRequest.pPtr;
        pos1 = req->pos1;
        pos2 = req->pos2;
        search->pBuilder->spSolution->fieldAD = true;
    }
};

class CombatPathingSearchPolicyStandard {
public:
    CombatNavmeshSearch* pSearch;
    void* field8;
    uint32_t field10;
    bool field14;
    uint8_t pad15[3];

    CombatPathingSearchPolicyStandard()
        : pSearch(0), field8(0), field10(0x10000), field14(false) {}

    void Setup(CombatNavmeshSearch* search);
};

template <typename BasePolicy>
class CombatPathingSearchPolicyTunnel : public BasePolicy {
public:
    float tunnelCost;
    bool flag1C;
    uint8_t pad1D[3];

    CombatPathingSearchPolicyTunnel() : tunnelCost(0.0f), flag1C(false) {}

    void Setup(CombatNavmeshSearch* search) {
        BasePolicy::Setup(search);
        const CombatPathingRequest& req = this->pSearch->GetRequest();
        tunnelCost = CombatTunnelPathController::CalculateTunnelCost(req);
        flag1C = false;
    }
};

template <typename GoalPolicy, typename SearchPolicy>
class CombatNavmeshSearchT
    : public CombatNavmeshSearch,
      public GoalPolicy,
      public SearchPolicy {
public:
    // src: PC_PDB_2019 0x1411221a0
    CombatNavmeshSearchT(
        CombatPathBuilder* apBuilder,
        const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    virtual void Unused();
};

template <>
CombatNavmeshSearchT<
    CombatPathingGoalPolicyFlankDistant,
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::
    CombatNavmeshSearchT(
        CombatPathBuilder* apBuilder,
        const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest)
    : CombatNavmeshSearch(apBuilder, arspRequest) {
    if (!spRequest.pPtr->Validate(this)) {
        eStatus = 2;
    }
    CombatPathingGoalPolicyFlankDistant::Setup(this);
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::Setup(this);
}
}   // namespace f4m_1411221a0

// @f4 0x141122290
namespace f4m_141122290 {
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T& operator*() const { return *pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};
class CombatNavmeshSearch;
class BSPathingRequest;
struct Point3 {
    float x, y, z;
};

class CombatPathingRequest {
public:
    // Slot names from the vtable symbols (CopyTo, UpdateRequest, and the CombatPathingRequestGeneric
    // SetupSearch overrides in slot 8). Slots 1, 3-6 are placeholders.
    virtual ~CombatPathingRequest();
    virtual void Slot1();
    virtual void CopyTo(BSPathingRequest* apRequest) const;
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual bool UpdateRequest();
    virtual bool SetupSearch(CombatNavmeshSearch* apSearch);

    unsigned __int64 uiUnknown08;   // meaning unknown
    Point3 vUnknown10;              // meaning unknown
    unsigned int uiUnknown1C;       // meaning unknown
    unsigned __int64 uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38;   // meaning unknown
    unsigned __int64 uiUnknown40, uiUnknown48, uiUnknown50;                // meaning unknown
    Point3 vUnknown58;              // meaning unknown
};

// Layout unknown; only the flag at +AD is written here.
class BSPathingSolution {
public:
    unsigned __int64 uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;
    unsigned __int64 uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58;
    unsigned __int64 uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88;
    unsigned __int64 uiUnknown90, uiUnknown98, uiUnknownA0;
    unsigned int uiUnknownA8;
    unsigned char ucUnknownAC;
    unsigned char ucUnknownAD;      // meaning unknown (set to 1)
};

class IPathBuilder {
public:
    virtual ~IPathBuilder();
};

// Field names and offsets are from the PDB.
class CombatPathBuilder : public IPathBuilder {
public:
    BSTSmartPointer<CombatPathingRequest> spRequest;   // +08
    BSTSmartPointer<BSPathingSolution> spSolution;     // +10
};

// Size 0x1D0 is from the PDB (offset of the goal policy base); most members are unknown.
class CombatNavmeshSearch {
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder,
                        const BSTSmartPointer<CombatPathingRequest>& arspRequest);
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();

    unsigned __int64 uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30;
    unsigned __int64 uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58, uiUnknown60;
    unsigned __int64 uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88, uiUnknown90;
    unsigned __int64 uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8, uiUnknownC0;
    unsigned __int64 uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8, uiUnknownF0;
    unsigned __int64 uiUnknownF8, uiUnknown100, uiUnknown108, uiUnknown110, uiUnknown118, uiUnknown120;
    unsigned __int64 uiUnknown128, uiUnknown130, uiUnknown138, uiUnknown140, uiUnknown148, uiUnknown150;
    unsigned __int64 uiUnknown158, uiUnknown160;
    CombatPathBuilder* pBuilder;                       // +168 (the constructor stores apBuilder here)
    BSTSmartPointer<CombatPathingRequest> spRequest;   // +170 (inferred from use)
    unsigned __int64 uiUnknown178, uiUnknown180, uiUnknown188, uiUnknown190, uiUnknown198, uiUnknown1A0;
    unsigned __int64 uiUnknown1A8, uiUnknown1B0, uiUnknown1B8, uiUnknown1C0;
    unsigned int uiUnknown1C8;                         // +1C8 meaning unknown (set to 2)
    unsigned int uiUnknown1CC;
};

// Size 0x28 from the PDB base offsets (0x1D0 to 0x1F8).
class CombatPathingGoalPolicyFlankDistant {
public:
    CombatPathingGoalPolicyFlankDistant() : pSearch(0) {}
    void Setup(CombatNavmeshSearch* apSearch)
    {
        pSearch = apSearch;
        const CombatPathingRequest& rRequest = *apSearch->spRequest;
        vUnknown08 = rRequest.vUnknown10;
        vUnknown14 = rRequest.vUnknown58;
        apSearch->pBuilder->spSolution->ucUnknownAD = 1;
    }
    CombatNavmeshSearch* pSearch;
    Point3 vUnknown08;              // meaning unknown
    Point3 vUnknown14;              // meaning unknown
    unsigned __int64 uiUnknown20;   // meaning unknown
};

class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard()
        : pSearch(0), pRequest(0), bUnknown10(false), bLargeCreature(false), bUnknown12(true), bUnknown13(false),
          bUnknown14(false) {}
    void Setup(CombatNavmeshSearch* apSearch);
    // Names from what Setup stores (guesses): +00 the search, +08 its request, +11 GetLargeCreature.
    CombatNavmeshSearch* pSearch;
    CombatPathingRequest* pRequest;
    bool bUnknown10;                // meaning unknown
    bool bLargeCreature;
    bool bUnknown12, bUnknown13, bUnknown14;   // request flag bits, meaning unknown
};

template<class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest);
};

// src: PC_PDB_2019 0x141122290
template<>
CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>::
CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest)
    : CombatNavmeshSearch(apBuilder, arspRequest)
{
    if (!spRequest->SetupSearch(this))
        uiUnknown1C8 = 2;
    CombatPathingGoalPolicyFlankDistant::Setup(this);
    CombatPathingSearchPolicyStandard::Setup(this);
}
}   // namespace f4m_141122290

// @f4 0x141122360
namespace f4m_141122360 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6de08[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141122360();
};
// Base class constructor.
void FUN_141121e30(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141122360()
{
    FUN_141121e30(this);
    vftable = DAT_142d6de08;
    return this;
}
}   // namespace f4m_141122360

// @f4 0x141122390
namespace f4m_141122390 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6dbc8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141122390();
};
// Base class constructor.
void FUN_141122000(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141122390()
{
    FUN_141122000(this);
    vftable = DAT_142d6dbc8;
    return this;
}
}   // namespace f4m_141122390

// @f4 0x1411223c0
namespace f4m_1411223c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6dce8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411223c0();
};
// Base class constructor.
void FUN_1411221a0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411223c0()
{
    FUN_1411221a0(this);
    vftable = DAT_142d6dce8;
    return this;
}
}   // namespace f4m_1411223c0

// @f4 0x1411223f0
namespace f4m_1411223f0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6dac8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411223f0();
};
// Base class constructor.
void FUN_1411e6330(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411223f0()
{
    FUN_1411e6330(this);
    vftable = DAT_142d6dac8;
    return this;
}
}   // namespace f4m_1411223f0

// @f4 0x141122420
namespace f4m_141122420 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6da88[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141122420();
};
// Base class constructor.
void FUN_1411e6330(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141122420()
{
    FUN_1411e6330(this);
    vftable = DAT_142d6da88;
    return this;
}
}   // namespace f4m_141122420

// @f4 0x141122450
namespace f4m_141122450 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6da48[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141122450();
};
// Base class constructor.
void FUN_1411e5170(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141122450()
{
    FUN_1411e5170(this);
    vftable = DAT_142d6da48;
    return this;
}
}   // namespace f4m_141122450

// @f4 0x141122510
namespace f4m_141122510 {
uint64_t FUN_141124610(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint64_t FUN_141122510(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value61;
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value151 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value151)->value);
    }
    const uint64_t value271 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value271;
    const uint64_t value351 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value351;
    const uint16_t value431 = *reinterpret_cast<const uint16_t*>(arg2 + 0x18);
    *reinterpret_cast<uint16_t*>(arg1 + 0x18) = static_cast<uint16_t>(static_cast<uint32_t>(value431));
    const uint32_t value511 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value511;
    const uint32_t value571 = *reinterpret_cast<const uint32_t*>(arg2 + 0x24);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value571;
    const uint32_t value631 = *reinterpret_cast<const uint32_t*>(arg2 + 0x28);
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = value631;
    const uint64_t value691 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = value691;
    const uint64_t value771 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
    if (!(value771 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value771)->value);
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = value771;
    FUN_141124610((arg1 + 0x38), (arg2 + 0x38));
    return arg1;
}
}   // namespace f4m_141122510

// @f4 0x141122590
namespace f4m_141122590 {
void FUN_141124610(uint64_t, uint64_t);

uint64_t * FUN_141122590(uint64_t *argument1,uint64_t *argument2,uint64_t argument3)

{
  int64_t value1;
  
  *argument1 = 0;
  argument1[1] = *argument2;
  argument1[2] = argument2[1];
  *(uint16_t *)(argument1 + 3) = *(uint16_t *)(argument2 + 2);
  *(uint32_t *)(argument1 + 4) = *(uint32_t *)(argument2 + 3);
  *(uint32_t *)((int64_t)argument1 + 0x24) = *(uint32_t *)((int64_t)argument2 + 0x1c);
  *(uint32_t *)(argument1 + 5) = *(uint32_t *)(argument2 + 4);
  argument1[6] = argument2[5];
  value1 = argument2[5];
  if (value1 != 0) {
        _InterlockedIncrement((long *)((int *)(value1 + 8)));
  }
  argument1[6] = value1;
  FUN_141124610((uint64_t)(argument1 + 7),(uint64_t)(argument3));
  return argument1;
}
}   // namespace f4m_141122590

// @f4 0x141122650
namespace f4m_141122650 {
uint64_t FUN_141124610(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint64_t FUN_141122650(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value61;
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value151 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value151)->value);
    }
    const uint64_t value271 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value271;
    const uint64_t value351 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value351;
    const uint16_t value431 = *reinterpret_cast<const uint16_t*>(arg2 + 0x18);
    *reinterpret_cast<uint16_t*>(arg1 + 0x18) = static_cast<uint16_t>(static_cast<uint32_t>(value431));
    const uint32_t value511 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value511;
    const uint32_t value571 = *reinterpret_cast<const uint32_t*>(arg2 + 0x24);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value571;
    const uint32_t value631 = *reinterpret_cast<const uint32_t*>(arg2 + 0x28);
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = value631;
    const uint64_t value691 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = value691;
    const uint64_t value771 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
    if (!(value771 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value771)->value);
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = value771;
    const uint64_t value941 = *reinterpret_cast<const uint64_t*>(arg2 + 0x38);
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = value941;
    const uint64_t value1021 = *reinterpret_cast<const uint64_t*>(arg2 + 0x38);
    if (!(value1021 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value1021)->value);
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = value1021;
    FUN_141124610((arg1 + 0x40), (arg2 + 0x40));
    return arg1;
}
}   // namespace f4m_141122650

// @f4 0x1411226e0
namespace f4m_1411226e0 {
uint64_t FUN_141124610(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint64_t FUN_1411226e0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value131;
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value231;
    const uint16_t value311 = *reinterpret_cast<const uint16_t*>(arg2 + 0x10);
    *reinterpret_cast<uint16_t*>(arg1 + 0x18) = static_cast<uint16_t>(static_cast<uint32_t>(value311));
    const uint32_t value391 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value391;
    const uint32_t value451 = *reinterpret_cast<const uint32_t*>(arg2 + 0x1c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value451;
    const uint32_t value511 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = value511;
    const uint64_t value571 = *reinterpret_cast<const uint64_t*>(arg2 + 0x28);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = value571;
    const uint64_t value651 = *reinterpret_cast<const uint64_t*>(arg2 + 0x28);
    if (!(value651 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value651)->value);
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = value651;
    const uint64_t value821 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = value821;
    const uint64_t value901 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
    if (!(value901 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value901)->value);
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = value901;
    FUN_141124610((arg1 + 0x40), arg3);
    return arg1;
}
}   // namespace f4m_1411226e0

// @f4 0x141122890
namespace f4m_141122890 {
extern "C" {
    extern void* DAT_142d08f80[];
    extern void* DAT_142d08f98[];
    extern void* DAT_142d6d3f8[];
    extern void* DAT_142d6d4f0[];
    void __fastcall FUN_140860220(void* p, void* a1, void* a4);
    void __fastcall FUN_141122510(void* p, void* a2);
}

struct _141122890_Pair {
    uint32_t x;
    uint32_t y;
};

struct _141122890_SrcSub {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t pad0c;
    uint64_t d;
    uint32_t e;
};

struct _141122890_SrcBase {
    void* vtbl;
    _141122890_SrcSub inner;
    uint32_t f;
    _141122890_Pair g;
    uint32_t pad34;
    uint32_t h;
};

struct _141122890_Ifc {
    void* vtbl;
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t pad14;
    uint64_t d;
    uint32_t e;
    uint32_t pad24;
    uint32_t f;
    _141122890_Pair g;
    uint32_t pad34;
    uint32_t h;
};

struct _141122890_Tail {
    uint8_t data[0x10];
    _141122890_Tail(void* a2) { FUN_141122510(this, a2); }
};

struct _141122890_Base {
    void* vtbl;
    uint8_t baseData[0xc8];
    _141122890_Ifc ifc;
    _141122890_Base(void* a1, void* a4) { FUN_140860220(this, a1, a4); }
};

struct _141122890_Obj : public _141122890_Base {
    _141122890_Tail tail;

    // Initializes base state, member tail, interface fields, and derived vtables.
    // src: reasoned name
    _141122890_Obj(void* a1, void* a2, const _141122890_SrcBase* a3, void* a4);
};

_141122890_Obj::_141122890_Obj(void* a1, void* a2, const _141122890_SrcBase* a3, void* a4)
    : _141122890_Base(a1, a4)
    , tail(a2)
{
    const _141122890_SrcSub* src = a3 ? &a3->inner : 0;
    ifc.a = src->a;
    ifc.b = src->b;
    ifc.c = src->c;
    ifc.d = src->d;
    ifc.e = src->e;
    ifc.vtbl = DAT_142d08f80;
    ifc.f = a3->f;
    ifc.g = a3->g;
    ifc.vtbl = DAT_142d08f98;
    ifc.h = a3->h;
    vtbl = DAT_142d6d3f8;
    ifc.vtbl = DAT_142d6d4f0;
}
}   // namespace f4m_141122890

// @f4 0x141122960
namespace f4m_141122960 {
struct Object
{
    void* m0;
    uint8_t pad8[0xc8];
    void* md0;
    float md8;
    float mdc;
    float me0;
    uint8_t pade4[0x4];
    void* me8;
    float mf0;
    uint8_t padf4[0x4];
    int32_t mf8;
    uint32_t mfc;
    unsigned int m100;
    char pad104[0x4];
    unsigned int m108;
    uint8_t pad10c[0x4];
    void* m110;
    void* m118;
    uint8_t pad120[0x20];
    void* m140;
    void* __restrict m148;
    void* __restrict m150;
    unsigned int m158;
    unsigned char m15c;
    bool pad15d[0x3];
    void* m160;
    void* m168;
    uint8_t pad170[0xc];
    uint32_t m17c;
    uint32_t m180;
    int32_t m184;
    void* m188;
    int8_t pad190[0x8];
    void* m198;
};

extern "C" float DAT_145c08da0;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;
extern "C" float DAT_142d79a04;
extern "C" bool DAT_142d6d3f8[];
extern "C" unsigned char DAT_142d6d4f0[];
extern "C" uint32_t DAT_14374dd40[];
extern "C" void FUN_1408602c0(void*) throw();
void* FUN_141122960(Object* apArg1)
{
    FUN_1408602c0(apArg1);
    apArg1->m110 = 0;
    (&apArg1->m118)[0] = 0;
    apArg1->m140 = 0;
    apArg1->m148 = 0;
    (&apArg1->m150)[0] = 0;
    (&apArg1->m158)[0] = 0x10000;
    (&apArg1->m15c)[0] = 0;
    (&apArg1->m160)[0] = 0;
    (&apArg1->m168)[0] = 0;
    (&apArg1->m17c)[0] = 0;
    (&apArg1->m180)[0] = 0;
    (&apArg1->m184)[0] = 0;
    (&apArg1->m198)[0] = 0;
    apArg1->m188 = DAT_14374dd40;
    apArg1->md8 = DAT_145c08da0;
    apArg1->mdc = DAT_145c08da4;
    (&apArg1->me0)[0] = DAT_145c08da8;
    (&apArg1->me8)[0] = 0;
    apArg1->mf0 = DAT_142d79a04;
    (&apArg1->mf8)[0] = 0;
    apArg1->mfc = 0xff7fffff;
    apArg1->m100 = 0xff7fffff;
    apArg1->m108 = 0;
    ((void**)apArg1)[0] = DAT_142d6d3f8;
    ((void**)((uint8_t*)apArg1 + 0xd0))[0] = DAT_142d6d4f0;
    return apArg1;
}
}   // namespace f4m_141122960

// @f4 0x141122a60
namespace f4m_141122a60 {
struct CombatController;
struct PathRequest;

struct DestinationPosition
{
    uint32_t x;
    uint32_t y;
    uint32_t z;
    uint64_t world;
    uint32_t cell;

    DestinationPosition(const DestinationPosition& position)
        : x(position.x), y(position.y), z(position.z), world(position.world), cell(position.cell) {}
};

class CombatPathDestinationRef : public DestinationPosition
{
public:
    virtual void Resolve();

    CombatPathDestinationRef(const CombatPathDestinationRef& source)
        : DestinationPosition(source), handle(source.handle)
    {
        memcpy(offset, source.offset, sizeof(offset));
    }

private:
    uint32_t handle;
    uint32_t offset[2];
};

class CombatPathDestinationActor : public CombatPathDestinationRef
{
public:
    virtual void Resolve();

    CombatPathDestinationActor(const CombatPathDestinationActor& source)
        : CombatPathDestinationRef(source), actorFlags(source.actorFlags) {}

private:
    uint32_t actorFlags;
};

struct CombatPathStorage
{
    const void* pathVtable;
    uint8_t basePathState[0xc8];
    CombatPathDestinationActor destination;
    uint64_t requestStorage;
};
extern const char DAT_142d6ca78;
extern const char DAT_142d6cb70;

void FUN_140860220(CombatPathStorage* path, CombatController* controller, void* context);
void FUN_141122650(void* requestStorage, const PathRequest* request);

CombatPathStorage* FUN_141122a60(CombatPathStorage* path, CombatController* controller,
    const PathRequest* request, const CombatPathDestinationActor* destination, void* context)
{
    FUN_140860220(path, controller, context);
    FUN_141122650(&path->requestStorage, request);
    path->destination.CombatPathDestinationActor::CombatPathDestinationActor(*destination);

    path->pathVtable = &DAT_142d6ca78;
    const void* destinationVtable = &DAT_142d6cb70;
    memcpy(&path->destination, &destinationVtable, sizeof(destinationVtable));
    return path;
}
}   // namespace f4m_141122a60

// @f4 0x141122b30
namespace f4m_141122b30 {
extern void FUN_1408602c0(void* path);

extern char  DAT_14374dd40;
extern char  DAT_142d6ca78;
extern char  DAT_142d6cb70;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_142d79a04;

#pragma pack(push, 1)
struct FlankCombatPath {
    void* volatile mainVtable;    // 0x000
    char       baseRest[0xc8];
    void* volatile pathVtable;    // 0x0d0
    float      coverDistance;     // 0x0d8
    float      coverHeight;       // 0x0dc
    float      flankWeight;       // 0x0e0
    char       pad0e4[4];
    uint64_t   request;           // 0x0e8
    float volatile searchRadius;  // 0x0f0
    uint32_t   pad0f4;
    uint32_t   volatile goalFlags;         // 0x0f8
    uint32_t   volatile minDistance;       // 0x0fc
    uint32_t   volatile maxDistance;       // 0x100
    uint32_t   pad104;
    uint32_t   volatile state;             // 0x108
    uint32_t   pad10c;
    uint64_t volatile actor;      // 0x110
    uint64_t volatile cachedActor;// 0x118
    char       pad120[0x20];
    uint64_t volatile pathRecord0;// 0x140
    uint64_t volatile pathRecord1;// 0x148
    uint64_t volatile pathRecord2;// 0x150
    uint64_t volatile pathRecord3;// 0x158
    uint32_t volatile maxRecords; // 0x160
    uint8_t    recordFlags;       // 0x164
    char       pad165[3];
    uint64_t   records;           // 0x168
    uint64_t   recordsEnd;        // 0x170
    char       pad178[0xc];
    uint64_t   destination;       // 0x184
    uint32_t   recordCount;       // 0x18c
    void*      typeInfo;          // 0x190
    char       pad198[8];
    uint64_t   userData;          // 0x1a0
};
#pragma pack(pop)

FlankCombatPath* FUN_141122b30(FlankCombatPath* self)
{
    FUN_1408602c0(self);
    self->actor = 0;
    self->cachedActor = 0;
    self->pathRecord0 = 0;
    self->pathRecord1 = 0;
    self->pathRecord2 = 0;
    self->pathRecord3 = 0;
    self->maxRecords = 0x10000;
    self->recordFlags = 0;
    self->records = 0;
    self->recordsEnd = 0;
    self->destination = 0;
    self->recordCount = 0;
    self->userData = 0;
    self->typeInfo = &DAT_14374dd40;
    self->coverDistance = DAT_145c08da0;
    self->coverHeight = DAT_145c08da4;
    self->flankWeight = DAT_145c08da8;
    self->request = 0;
    self->searchRadius = DAT_142d79a04;
    self->goalFlags = 0;
    self->minDistance = 0xff7fffffu;
    self->maxDistance = 0xff7fffffu;
    self->state = 0;
    self->mainVtable = &DAT_142d6ca78;
    self->pathVtable = &DAT_142d6cb70;
    return self;
}
}   // namespace f4m_141122b30

// @f4 0x141122c40
namespace f4m_141122c40 {
void FUN_1411d8e50(void* path, void* a, void* b) throw();
void FUN_1408ab4a0(void* path, void* a, void* b) throw();
void FUN_140860220(void* path, void* a, void* b) throw();
void FUN_140860350(void* path, void* a, void* b) throw();
void FUN_1411dcb80(void* request) throw();
void FUN_1411a3c10(void* data, const void* other) throw();
void FUN_14110de20(void* data, const void* other) throw();
void FUN_141174720(void* request, const void* other) throw();
void FUN_1411a2370(void* request, const void* other) throw();
void FUN_14085ef10(void* request, const void* other) throw();
void FUN_141122510(void* request, const void* other) throw();
void FUN_1410fec10(void* request, const void* other) throw();
void FUN_141122650(void* request, const void* other) throw();
void FUN_14120e110(void* data, const void* other) throw();
void FUN_141208600(void* data, const void* other) throw();
void FUN_141208910(void* destination, const void* other) throw();
void FUN_14120de50(void* destination, const void* other) throw();
void FUN_14120dd20(void* destination, const void* other) throw();

// Position part of a combat path destination, copied member by member.  src: reasoned (layout from the copy)
struct CombatPathDestinationPoint {
    CombatPathDestinationPoint(const CombatPathDestinationPoint& other)
        : x(other.x), y(other.y), z(other.z), data(other.data), flags(other.flags) {}
    float x;
    float y;
    float z;
    void* data;
    uint32_t flags;
};

// src: RTTI (CombatPathDestination)
class CombatPathDestination : public CombatPathDestinationPoint {
public:
    virtual ~CombatPathDestination();
};

// Offset of a reference destination.  src: reasoned
struct CombatPathRefOffset {
    float x;
    float y;
};

// src: RTTI (CombatPathDestinationRef)
class CombatPathDestinationRef : public CombatPathDestination {
public:
    virtual ~CombatPathDestinationRef();
    uint32_t refHandle;
    CombatPathRefOffset offset;
};

// src: RTTI (CombatPathDestinationActor)
class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    virtual ~CombatPathDestinationActor();
    uint32_t actorHandle;
};

// src: RTTI (CombatPathDestinationLocation): the point only, no vtable
class CombatPathDestinationLocation : public CombatPathDestinationPoint {
};

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { FUN_1411d8e50(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { FUN_1408ab4a0(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { FUN_140860350(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { FUN_140860220(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestStandard)
class CombatPathRequestStandard {
public:
    void* request;
    CombatPathRequestStandard() : request(0) {}
};

// src: RTTI (CombatPathRequestRotatePath)
class CombatPathRequestRotatePath {
public:
    void* request;
    CombatPathRequestRotatePath() : request(0) {}
};

// src: RTTI (CombatPathRequestStraightPath)
class CombatPathRequestStraightPath {
public:
    void* request;
    CombatPathRequestStraightPath() : request(0) {}
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathRequestFlight {
public:
    void* request;
    CombatPathRequestFlight() { FUN_1411dcb80(this); }
};

// A reference-counted object held by a combat path request.  src: reasoned
class CombatPathRefCounted {
public:
    virtual ~CombatPathRefCounted();
    volatile long refCount;
};

// Smart pointer of a request: the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathSmartPointer {
    CombatPathSmartPointer(const CombatPathSmartPointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathRefCounted* object;
};

// Smart pointer of a goal policy: the copy stores the pointer again after taking the reference.  src: reasoned
struct CombatPathPolicyPointer {
    CombatPathPolicyPointer(const CombatPathPolicyPointer& other) : object(other.object)
    {
        CombatPathRefCounted* target = other.object;
        if (target) _InterlockedIncrement(&target->refCount);
        object = target;
    }
    CombatPathRefCounted* object;
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { FUN_1411a3c10(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat {
public:
    void* owner;
    void* threat;
};

// src: RTTI (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
};

// src: RTTI (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
    uint32_t flags;
};

// src: RTTI (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation {
public:
    void* owner;
    float x;
    float y;
    float z;
    bool found;
    CombatPathingGoalPolicyFindValidLocation(const CombatPathingGoalPolicyFindValidLocation& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), found(other.found) {}
};

// src: RTTI (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyFlee(const CombatPathingGoalPolicyFlee& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyRetreat(const CombatPathingGoalPolicyRetreat& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { FUN_14110de20(this, &other); }
    void* data[19];
};

// src: RTTI (CombatPathingGoalPolicyFindAttackLocation)
class CombatPathingGoalPolicyFindAttackLocation {
public:
    CombatPathAttackGoalData attack;
};

// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { FUN_14120e110(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;
class CombatPathingGoalPolicyDistract;
class CombatPathingSearchPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;
class CombatPathingSearchPolicyFlank;

// src: RTTI (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard {
public:
    void* a;
    void* b;
    void* c;
};

// src: RTTI (CombatPathingGoalPolicyFlankDistant)
class CombatPathingGoalPolicyFlankDistant {
public:
    void* owner;
    float x;
    float y;
    float z;
    float minDistance;
    float maxDistance;
    float angle;
    float weight;
    CombatPathingGoalPolicyFlankDistant(const CombatPathingGoalPolicyFlankDistant& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), minDistance(other.minDistance),
          maxDistance(other.maxDistance), angle(other.angle), weight(other.weight) {}
};

// src: RTTI (CombatPathingGoalPolicyWithdraw)
class CombatPathingGoalPolicyWithdraw {
public:
    void* owner;
    float x;
    float y;
    float z;
    float minDistance;
    float maxDistance;
    float angle;
    float weight;
    CombatPathingGoalPolicyWithdraw(const CombatPathingGoalPolicyWithdraw& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), minDistance(other.minDistance),
          maxDistance(other.maxDistance), angle(other.angle), weight(other.weight) {}
};

// src: RTTI (CombatPathingSearchPolicyWithdraw)
class CombatPathingSearchPolicyWithdraw {
public:
    void* a;
    void* b;
    void* c;
    void* d;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_141174720(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_1411a2370(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_14085ef10(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_141122510(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_1410fec10(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_141122650(this, &other); }
};

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone {
};

// Reference-counted object with the count first (no vtable).  src: reasoned
struct CombatPathIntrusiveObject {
    volatile long refCount;
};

// Pointer to it; the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathIntrusivePointer {
    CombatPathIntrusivePointer(const CombatPathIntrusivePointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathIntrusiveObject* object;
};

// src: RTTI (CombatPathRequestLanding)
class CombatPathRequestLanding {
public:
    CombatPathSmartPointer request;
    float x;
    float y;
    float z;
    float heading;
};

// src: RTTI (CombatPathRequestOrbit)
class CombatPathRequestOrbit {
public:
    CombatPathSmartPointer request;
    float radius;
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { FUN_141208600(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathRequestCovered)
class CombatPathRequestCovered {
public:
    CombatPathSmartPointer request;
    CombatPathPolicyPointer cover;
    CombatPathIntrusivePointer data;
    float x;
    float y;
    float z;
    float radius;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { FUN_141208910(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual ~CombatPathDestinationRefs();
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { FUN_14120de50(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual ~CombatPathDestinationFollowActor();
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { FUN_14120dd20(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationLocation*, void*);
}   // namespace f4m_141122c40

// @f4 0x141122d30
namespace f4m_141122d30 {
// src: PC_PDB_2019 0x141122d30
extern "C" void FUN_1408602c0(void* self);
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_142d79a04;
extern uint8_t DAT_142d6cf28[];

struct Path {
    void* vtable;       // +0
    uint8_t pad[0xd0-8];
    void* fD0;          // +0xd0
    void* fD8;          // +0xd8
    uint8_t pad2[0x1c];
    void* f100;         // +0x100
    void* f108;         // +0x108
    uint32_t f110;      // +0x110
    uint8_t f114;       // +0x114
    float f118;         // +0x118
    float f11c;         // +0x11c
    float f120;         // +0x120
    void* f128;         // +0x128
    float f130;         // +0x130
};

void* FUN_141122d30(Path* self)
{
    FUN_1408602c0(self);
    self->fD0 = nullptr;
    self->fD8 = nullptr;
    self->f100 = nullptr;
    self->f108 = nullptr;
    self->f114 = 0;
    self->f110 = 0x10000;
    self->f118 = DAT_145c08da0;
    self->f11c = DAT_145c08da4;
    self->f120 = DAT_145c08da8;
    self->f128 = nullptr;
    self->f130 = DAT_142d79a04;
    { void** p = &self->vtable; *p = DAT_142d6cf28; }
    return self;
}
}   // namespace f4m_141122d30

// @f4 0x141122dd0
namespace f4m_141122dd0 {
extern "C" {
    extern void* DAT_142d08f80[];
    extern void* DAT_142d08f98[];
    extern void* DAT_142d6d2e8[];
    extern void* DAT_142d6d3e0[];
    void __fastcall FUN_140860350(void* p, void* a1, void* a4);
    void __fastcall FUN_141122510(void* p, void* a2);
}

struct _141122dd0_Pair {
    uint32_t x;
    uint32_t y;
};

struct _141122dd0_SrcSub {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t pad0c;
    uint64_t d;
    uint32_t e;
};

struct _141122dd0_SrcBase {
    void* vtbl;
    _141122dd0_SrcSub inner;
    uint32_t f;
    _141122dd0_Pair g;
    uint32_t pad34;
    uint32_t h;
};

struct _141122dd0_Ifc {
    void* vtbl;
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t pad14;
    uint64_t d;
    uint32_t e;
    uint32_t pad24;
    uint32_t f;
    _141122dd0_Pair g;
    uint32_t pad34;
    uint32_t h;
};

struct _141122dd0_Tail {
    uint8_t data[0x10];
    _141122dd0_Tail(void* a2) { FUN_141122510(this, a2); }
};

struct _141122dd0_Base {
    void* vtbl;
    uint8_t baseData[0x90];
    _141122dd0_Ifc ifc;
    _141122dd0_Base(void* a1, void* a4) { FUN_140860350(this, a1, a4); }
};

struct _141122dd0_Obj : public _141122dd0_Base {
    _141122dd0_Tail tail;

    // Initializes base state, member tail, interface fields, and derived vtables.
    // src: reasoned name
    _141122dd0_Obj(void* a1, void* a2, const _141122dd0_SrcBase* a3, void* a4);
};

_141122dd0_Obj::_141122dd0_Obj(void* a1, void* a2, const _141122dd0_SrcBase* a3, void* a4)
    : _141122dd0_Base(a1, a4)
    , tail(a2)
{
    const _141122dd0_SrcSub* src = a3 ? &a3->inner : 0;
    ifc.a = src->a;
    ifc.b = src->b;
    ifc.c = src->c;
    ifc.d = src->d;
    ifc.e = src->e;
    ifc.vtbl = DAT_142d08f80;
    ifc.f = a3->f;
    ifc.g = a3->g;
    ifc.vtbl = DAT_142d08f98;
    ifc.h = a3->h;
    vtbl = DAT_142d6d2e8;
    ifc.vtbl = DAT_142d6d3e0;
}
}   // namespace f4m_141122dd0

// @f4 0x141122ea0
namespace f4m_141122ea0 {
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

template <class T>
class CombatSharedPathT : public T {
public:
    CombatSharedPathT();
    virtual ~CombatSharedPathT();
    char padShared[0x58];
};

class CombatPathRequestStandard {
public:
    CombatPathRequestStandard() : unk00(0) {}
    void* unk00;
};

extern "C" char DAT_14374dd40[];
class CombatPathingGoalPolicyDistract {
public:
    CombatPathingGoalPolicyDistract() : m0(0), m8(0), m1c(0), m20(0), m24(0), m28(DAT_14374dd40), m38(0) {}
    void* m0;
    void* m8;
    char pad10[0xc];
    uint32_t m1c;
    uint32_t m20;
    uint32_t m24;
    const char* m28;
    char pad30[8];
    void* m38;
};
class CombatPathingSearchPolicyDistract {};
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathRequestGeneric() : unk00(0), unk08(0), unk30(0), unk38(0), unk40(0) {}
    void* unk00;
    void* unk08;
    char pad10[0x20];
    void* unk30;
    void* unk38;
    void* unk40;
    struct Flags_ { uint32_t v; bool b; Flags_() : v(0x10000), b(false) {} } flags;
    Goal goal;
    Search search;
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

// src: PC_PDB_2019 0x141122ea0
template <>
CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>::CombatPathT()
{
}
}   // namespace f4m_141122ea0

// @f4 0x141122fa0
namespace f4m_141122fa0 {
extern "C" {
    extern void* DAT_142d08f80[];
    extern void* DAT_142d08f98[];
    extern void* DAT_142d6c968[];
    extern void* DAT_142d6ca60[];
    void __fastcall FUN_140860350(void* p, void* a1, void* a4);
    void __fastcall FUN_141122650(void* p, void* a2);
}

struct _141122fa0_Pair {
    uint32_t x;
    uint32_t y;
};

struct _141122fa0_SrcSub {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t pad0c;
    uint64_t d;
    uint32_t e;
};

struct _141122fa0_SrcBase {
    void* vtbl;
    _141122fa0_SrcSub inner;
    uint32_t f;
    _141122fa0_Pair g;
    uint32_t pad34;
    uint32_t h;
};

struct _141122fa0_Ifc {
    void* vtbl;
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t pad14;
    uint64_t d;
    uint32_t e;
    uint32_t pad24;
    uint32_t f;
    _141122fa0_Pair g;
    uint32_t pad34;
    uint32_t h;
};

struct _141122fa0_Tail {
    uint8_t data[0x10];
    _141122fa0_Tail(void* a2) { FUN_141122650(this, a2); }
};

struct _141122fa0_Base {
    void* vtbl;
    uint8_t baseData[0x90];
    _141122fa0_Ifc ifc;
    _141122fa0_Base(void* a1, void* a4) { FUN_140860350(this, a1, a4); }
};

struct _141122fa0_Obj : public _141122fa0_Base {
    _141122fa0_Tail tail;

    // Initializes base state, member tail, interface fields, and derived vtables.
    // src: reasoned name
    _141122fa0_Obj(void* a1, void* a2, const _141122fa0_SrcBase* a3, void* a4);
};

_141122fa0_Obj::_141122fa0_Obj(void* a1, void* a2, const _141122fa0_SrcBase* a3, void* a4)
    : _141122fa0_Base(a1, a4)
    , tail(a2)
{
    const _141122fa0_SrcSub* src = a3 ? &a3->inner : 0;
    ifc.a = src->a;
    ifc.b = src->b;
    ifc.c = src->c;
    ifc.d = src->d;
    ifc.e = src->e;
    ifc.vtbl = DAT_142d08f80;
    ifc.f = a3->f;
    ifc.g = a3->g;
    ifc.vtbl = DAT_142d08f98;
    ifc.h = a3->h;
    vtbl = DAT_142d6c968;
    ifc.vtbl = DAT_142d6ca60;
}
}   // namespace f4m_141122fa0
