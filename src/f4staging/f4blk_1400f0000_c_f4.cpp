// src/f4staging/f4blk_1400f0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <limits.h>

// @f4 0x1400fccb0
namespace f4m_1400fccb0 {
// src: PC_PDB_2019 0x1400fccb0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts)

class BGSLoadGameBuffer;
class TESActorBase;

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GAME_MISC = 0x57
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code (brief
// 026's verified form, 0x141c95bc0)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: Clear and its parameter); an array of plain
// elements lets go of its block and empties itself, as the game's own copies of Clear do (0x141439fc0)
template <class T, class BlockAllocator>
class BSTArray : public BlockAllocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->data)
        {
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (members)
template <class FirstType, class SecondType>
struct BSTTuple
{
    FirstType First;
    SecondType Second;
};

// src: PDB 1.10.155 (members, Revert; the size, 0x138)
class TES
{
public:
    void Revert(BGSLoadGameBuffer*);

private:
    uint8_t unknown000[0x78];
    int iSaveGridX;
    int iSaveGridY;
    uint8_t unknown080[0x60];
    BSTArray<BSTTuple<TESActorBase*, unsigned short>, BSTArrayHeapAllocator> DeadCount;
    uint8_t unknown0f8[0x40];
};

// Forgets the dead actor counts (in the game's miscellaneous memory context) and the saved grid position. The load
// buffer is unnamed in the PDB and unused. The memory context's other arguments do not reach the code: written false,
// __FILE__ and __LINE__.
void TES::Revert(BGSLoadGameBuffer*)
{
    {
        AutoMemContext memContext(MC_GAME_MISC, false, __FILE__, __LINE__);
        DeadCount.Clear(true);
    }
    iSaveGridX = INT_MAX;
    iSaveGridY = INT_MAX;
}
}   // namespace f4m_1400fccb0
