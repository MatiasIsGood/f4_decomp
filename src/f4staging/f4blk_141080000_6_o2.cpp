// src/f4staging/f4blk_141080000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141086d90
namespace f4m_141086d90 {
extern void* DAT_145ad73f0;
void FUN_141005690(void*);

void FUN_141086d90()
{
    FUN_141005690(DAT_145ad73f0);
}
}   // namespace f4m_141086d90

// @f4 0x141086f10
namespace f4m_141086f10 {
// src: PC_PDB_2019 0x141086f10
// CombatGroup* CombatManager::CreateCombatGroup() (Game/AI/Combat/CombatManager.cpp): in the combat memory context and
// under the manager's write lock, builds a new combat group with the next group id and stores it in the first free
// slot of the group array.

extern char DAT_1438cc980[];          // the memory manager's storage
extern unsigned int DAT_1438cce00;    // its initialisation fence

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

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

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence) throw();
};

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019 (BSReadWriteLock, reduced to what this function uses)
class BSReadWriteLock
{
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();

    uint32_t uiWriterThread;   // 00
    uint32_t uiLockCount;      // 04
};

// src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (CombatGroup, reduced)
class CombatGroup
{
public:
    CombatGroup(uint32_t auiGroupID) throw();

    void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }

    uint32_t uiGroupID;      // 00
    uint32_t uiGroupIndex;   // 04
    char unk08[0x128 - 0x08];
};

// NiTArray<CombatGroup*>::AddFirstEmpty (shared symbol map name)
struct SlotTable;
int SlotTable_Insert(SlotTable* apTable, void* const& arItem) throw();

// src: PC_PDB_2019 (CombatManager, reduced)
class CombatManager
{
public:
    CombatGroup* CreateCombatGroup();

    void* vtable;                    // 00
    char CombatGroupArray[0x28];     // 08 NiTArray<CombatGroup*>
    BSReadWriteLock GroupLock;       // 30
    char unk38[0x58 - 0x38];
    uint32_t uiNextGroupID;          // 58
};

CombatGroup* CombatManager::CreateCombatGroup()
{
    MemoryContextScope context(0x71);
    BSAutoWriteLock lock(&GroupLock);
    void* pItem = new CombatGroup(uiNextGroupID++);
    CombatGroup* pGroup = (CombatGroup*)pItem;
    pGroup->uiGroupIndex = SlotTable_Insert((SlotTable*)CombatGroupArray, pItem);
    return pGroup;
}
}   // namespace f4m_141086f10
