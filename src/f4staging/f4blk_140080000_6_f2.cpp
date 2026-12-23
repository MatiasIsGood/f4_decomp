// src/f4staging/f4blk_140080000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140086ec0
namespace f4m_140086ec0 {
extern char DAT_1438cc980[];          // the memory manager's storage
extern unsigned int DAT_1438cce00;    // its initialisation fence

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

extern const float DAT_142c4b1f0;   // -1.0f
extern const float DAT_142c48d60;   // 1.0f

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019 (BSExtraData)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
};

// src: PC_PDB_2019 (ExtraHealth)
class ExtraHealth : public BSExtraData
{
public:
    ExtraHealth(float afHealth) throw();

    char unk08[0x10];   // 08 (BSExtraData fields)
    float fHealth;      // 18
};

// src: PC_PDB_2019 (EXTRA_DATA_TYPE)
enum EXTRA_DATA_TYPE
{
    kHealth = 0x25
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void SetHealthPerc(float afHealthPerc) throw();

    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(unsigned char aeType);
};

// src: PC_PDB_2019 (ExtraDataList::GetByType returns struct BSExtraData*; class-key mismatch, so called by address)
BSExtraData* FUN_1400436a0(ExtraDataList* apList, unsigned char aeType);

// src: PC_PDB_2019 0x140086ec0
// Full health (or the -1 "unset" value) needs no extra data; anything else is kept in an ExtraHealth.
void ExtraDataList::SetHealthPerc(float afHealthPerc) throw()
{
    MemoryContextScope scope(0x5e);
    if (afHealthPerc != DAT_142c4b1f0 && afHealthPerc != DAT_142c48d60) {
        ExtraHealth* pHealth = (ExtraHealth*)FUN_1400436a0(this, kHealth);
        if (pHealth)
            pHealth->fHealth = afHealthPerc;
        else
            AddExtra(new ExtraHealth(afHealthPerc));
    } else {
        RemoveExtra(kHealth);
    }
}
}   // namespace f4m_140086ec0
