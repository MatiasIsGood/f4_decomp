// src/f4staging/f4blk_141130000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x14113e370
namespace f4m_14113e370 {
template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) throw() : iBits(other.iBits) {}
    uint32_t iBits;
};

template <class T, class U>
class BSPointerHandle : public U
{
public:
    BSPointerHandle(const BSPointerHandle& other) throw() : U(other) {}
};

class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct BSNavmeshTriangle
{
    char pad00[0x14];
    uint8_t ucFlags;            // 0x14
    char pad15[3];
};

class BSNavmesh
{
public:
    char pad00[0x28];
    BSNavmeshTriangle* pTriangles;  // 0x28
};

class BSFastNavmeshTriLocation
{
public:
    BSNavmesh* pNavmesh;        // 0x00
    uint16_t usTriangle;        // 0x08
    char pad0a[6];
    NiPoint3 kLocation;         // 0x10
    float fPad1c;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    float fDistance;            // 0x20
    unsigned short usUserData;  // 0x24
    unsigned char ucGoalIndex;  // 0x26
    char Flags;                 // 0x27
};

class CombatPathingRequest
{
public:
    float GetSpeed() const;

    char pad000[0xc0];
    float fThreatRadius;        // 0xc0
    char pad0c4[0xdc - 0xc4];
    uint8_t ucFlags;            // 0xdc
    char pad0dd[0x140 - 0xdd];
    ActorHandle hActor;         // 0x140
};

class CombatPathingSearch_14113e370
{
public:
    char pad000[0x170];
    CombatPathingRequest* pRequest; // 0x170
};

class CombatThreatMap
{
public:
    bool CheckLocationForThreats(ActorHandle ahActor, const NiPoint3& arLocation, float afRadius, float afTime) const;
};

extern CombatThreatMap* DAT_1458d3478;  // CombatThreatMap* pinstanceS

class CombatPathingGoalPolicyRetreat
{
public:
    bool IsGoal(const CombatNavmeshSearchNode& arNode);

    CombatPathingSearch_14113e370* pSearch;     // 0x00
    char pad08[0x10];
};

class CombatPathingGoalPolicyFlee : public CombatPathingGoalPolicyRetreat
{
public:
    bool IsGoal(const CombatNavmeshSearchNode& arNode);
};

// src: PC_PDB_2019 0x14113e370
bool CombatPathingGoalPolicyFlee::IsGoal(const CombatNavmeshSearchNode& arNode)
{
    bool bResult = false;
    if (CombatPathingGoalPolicyRetreat::IsGoal(arNode))
    {
        if (!(arNode.pNavmesh->pTriangles[arNode.usTriangle].ucFlags & 4) || !(pSearch->pRequest->ucFlags & 1))
        {
            CombatPathingRequest* pRequest = pSearch->pRequest;
            float fDistance = arNode.fDistance;
            CombatThreatMap* pThreatMap = DAT_1458d3478;
            float fRadius = pRequest->fThreatRadius;
            if (!pThreatMap->CheckLocationForThreats(pRequest->hActor, arNode.kLocation, fRadius, fDistance / pRequest->GetSpeed()))
                bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_14113e370

// @f4 0x14113edd0
namespace f4m_14113edd0 {
// Same code as 0x140043c10 (matched). Original name unknown.

extern void* DAT_145aa4388;

void* FUN_14113edd0()
{
    return DAT_145aa4388;
}
}   // namespace f4m_14113edd0

// @f4 0x14113edf0
namespace f4m_14113edf0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14113edf0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14113edf0

// @f4 0x14113ee70
namespace f4m_14113ee70 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14113ee70(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14113ee70

// @f4 0x14113ef00
namespace f4m_14113ef00 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14113ef00(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14113ef00

// @f4 0x14113ef20
namespace f4m_14113ef20 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_14113ef20(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14113ef20

// @f4 0x14113ef70
namespace f4m_14113ef70 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14113ef70 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14113ef70 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14113ef70* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry14113ef70* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_14113ef70(void* context, Entry14113ef70** item)
{
    EntryManager14113ef70* manager = DAT_1438ccfd0;
    Entry14113ef70* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14113ef70

// @f4 0x14113efc0
namespace f4m_14113efc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14113efc0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14113efc0
