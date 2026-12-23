// src/f4staging/f4blk_140140000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14014b8a0
namespace f4m_14014b8a0 {
// src: PC_PDB_2019 0x14014b8a0
// Shared/FormComponents/TESActorBaseData.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

// BSTArrayBase::~BSTArrayBase (protected in BSTArray.h; called through its placeholder)
void FUN_141b10fc0(BSTArrayBase* pBase);

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    void* pScrapHeap;
    void* pBuffer;
    unsigned int uiCapacity;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSScrapArray()
    {
        if (pBuffer)
        {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class TESBoundObject;
class TESForm;
class TESGlobal;
class BGSKeyword;

struct ContainerItemExtra
{
    ~ContainerItemExtra();

    // Reasoned from its constructor, Compare and Copy (0x14007e920, 0x14007ea90, 0x14007eac0); names after the Skyrim struct.
    TESForm* pOwner;
    union
    {
        TESGlobal* pGlobal;
        int iRank;
    } Conditional;
    float fHealthPercent;
};

struct INSTANCE_FILTER
{
    unsigned int uiLevelOverride;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<BSTTuple<BGSKeyword*, unsigned int> > KeywordChanceA;
};

struct CALCED_OBJECT
{
    TESBoundObject* pObject;
    const char* pOverrideName;
    int iCount;
    ContainerItemExtra ItemExtra;
    INSTANCE_FILTER InstanceFilter;
};

// CALCED_OBJECT::`scalar deleting destructor'
void* FUN_14014b8a0(CALCED_OBJECT* p, unsigned int uiFlags)
{
    p->CALCED_OBJECT::~CALCED_OBJECT();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace f4m_14014b8a0
