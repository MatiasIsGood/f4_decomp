// src/f4staging/f4blk_140850000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x140852fa0
namespace f4m_140852fa0 {
// src: PC_PDB_2019 0x140852fa0 (Game/AI/Combat/CombatBehaviorChargingMovement.cpp)
// CombatPathingSearchPolicyCharge::CalculateCost: the standard cost, scaled up by the searcher's charge level and by
// how often the destination cell was already used (NodeMap, keyed by level and the quantized position).

extern const float DAT_142c48d60;   // 1.0f
extern const float DAT_14371f9a0;   // cost scale per charge level
extern const float DAT_14371f9b8;   // cost scale per node use
extern const float DAT_14371f9d0;   // node cell size

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSFastNavmeshTriLocation)
class BSFastNavmeshTriLocation
{
public:
    void* pNavmesh;             // 00 (BSFastNavmeshTriHandle)
    unsigned int uiTriangle;    // 08
    unsigned int uiEdgeFlags;   // 0c (reasoned)
    NiPoint3 Location;          // 10
};

// src: PC_PDB_2019 (CombatNavmeshSearchNode)
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    float fDistance;             // 20
    unsigned short usUserData;   // 24
    unsigned char ucGoalIndex;   // 26
    char Flags;                  // 27
};

struct BSFastNavmeshEdgeHandle;

// src: PC_PDB_2019 (BSTTuple<T1, T2>)
template <class T1, class T2>
class BSTTuple
{
public:
    BSTTuple& operator=(const BSTTuple& arRHS)
    {
        if (&arRHS != this)
        {
            first = arRHS.first;
            second = arRHS.second;
        }
        return *this;
    }

    T1 first;
    T2 second;
};

// src: PC_PDB_2019 (BSTHashMap<K, V, BSTDefaultScatterTable>)
template <class K, class V>
class BSTHashMap
{
public:
    struct Entry
    {
        K key;          // 00
        V value;        // 04
        Entry* pNext;   // 08
    };

    bool GetAt(const K& akKey, V& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey, 0);
        Entry* pFound = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == akKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->value;
        return bFound;
    }

    unsigned int uiPad00;      // 00
    unsigned int uiSize;       // 04
    unsigned int uiFree;       // 08
    unsigned int uiCapacity;   // 0c
    Entry* pEndOfLoop;         // 10
    Entry* pSentinel;          // 18
    void* pAllocator;          // 20
    Entry* pEntries;           // 28
};

// src: PC_PDB_2019 (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    float CalculateCost(const CombatNavmeshSearchNode& arStartLocation, const CombatNavmeshSearchNode& arEndLocation,
        const BSFastNavmeshEdgeHandle& arConnection, float afDistance) const;

    // Reasoned: the searching actor's charge level, low 4 bits at +0x48 of the object at +0x118 of the search owner.
    unsigned int GetChargeLevel() const
    {
        return *(const unsigned int*)(*(const char* const*)(pOwner + 0x118) + 0x48) & 0xF;
    }

    const char* pOwner;   // 00
    void* pGoal;          // 08
    void* pPath;          // 10
};

class CombatTargetLocationSearch;
class CombatChargingSearchData;

// src: PC_PDB_2019 (CombatPathingSearchPolicyCharge)
class CombatPathingSearchPolicyCharge : public CombatPathingSearchPolicyStandard
{
public:
    float CalculateCost(const CombatNavmeshSearchNode& arStartLocation, const CombatNavmeshSearchNode& arEndLocation,
        const BSFastNavmeshEdgeHandle& arConnection, float afDistance);

    CombatTargetLocationSearch* spTargetLocationSearch;                 // 18
    CombatChargingSearchData* spSearchData;                             // 20
    BSTHashMap<unsigned int, BSTTuple<unsigned char, bool> > NodeMap;   // 28
};

// src: PC_PDB_2019 0x140852fa0
float CombatPathingSearchPolicyCharge::CalculateCost(const CombatNavmeshSearchNode& arStartLocation,
    const CombatNavmeshSearchNode& arEndLocation, const BSFastNavmeshEdgeHandle& arConnection, float afDistance)
{
    float fCost = CombatPathingSearchPolicyStandard::CalculateCost(arStartLocation, arEndLocation, arConnection,
        afDistance);

    unsigned int uiLevel = GetChargeLevel();
    if (uiLevel / 2)
        fCost *= (float)((uiLevel / 2 + 1) / 2) * DAT_14371f9a0;

    float fScale = DAT_142c48d60 / DAT_14371f9d0;
    int iX = (int)(fScale * arEndLocation.Location.x);
    int iY = (int)(fScale * arEndLocation.Location.y);
    unsigned int uiKey = ((iX & 0x3FFF) << 18) | ((iY & 0x3FFF) << 4) | (uiLevel & 0xF);

    BSTTuple<unsigned char, bool> kNode;
    if (NodeMap.GetAt(uiKey, kNode) && kNode.first)
        fCost *= (float)((kNode.first + 1) / 2) * DAT_14371f9b8;
    return fCost;
}
}   // namespace f4m_140852fa0
