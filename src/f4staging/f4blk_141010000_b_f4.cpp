// src/f4staging/f4blk_141010000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x14101b030
namespace f4m_14101b030 {
// src: PC_PDB_2019 0x14101b030
// Game/AI/Combat/CombatCoverUtilities.cpp: CombatCoverLocation::`scalar deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

class CombatCoverLocation;

class CombatCoverMap
{
public:
    void UnreserveCover(CombatCoverLocation* pLocation);
};

// The combat cover map singleton.
extern CombatCoverMap* DAT_145ad73f0;

class CombatObjectBase
{
public:
    virtual ~CombatObjectBase();

    unsigned int uiRefCount;
};

class CombatObject : public CombatObjectBase
{
};

template <class T>
struct CombatFlagsT
{
    bool IsSet(unsigned int uiBit) const { return ((uiFlags >> uiBit) & 1) != 0; }
    void Clear(unsigned int uiBit) { uiFlags &= ~(T(1) << uiBit); }
    T uiFlags;
};

class CombatCoverLocation : public CombatObject
{
public:
    enum { RESERVED_BIT = 12 };

    virtual ~CombatCoverLocation()
    {
        if (Flags.IsSet(RESERVED_BIT))
        {
            DAT_145ad73f0->UnreserveCover(this);
            Flags.Clear(RESERVED_BIT);
        }
    }

    unsigned char CoverEdge[88];
    unsigned char CoverEdgeSegment[24];
    NiPoint3 CoverLocation;
    NiPoint3 AttackLocation;
    NiPoint3 ThreatLocation;
    unsigned int hActor;
    int eActorStance;
    CombatFlagsT<unsigned int> Flags;
    float fCoverOffset;
    float fAttackOffset;
    unsigned char ucMinHeight;
    unsigned char ucMaxHeight;
};

void* FUN_14101b030(CombatCoverLocation* pLocation, unsigned int uiFlags)
{
    pLocation->CombatCoverLocation::~CombatCoverLocation();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pLocation, false);
    return pLocation;
}
}   // namespace f4m_14101b030
