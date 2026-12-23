#include "f4_common.h"
#include <map>

extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// The engine routes global new/delete to its MemoryManager in this unit.
inline void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
inline void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }

namespace BSPlatform {
    class BSAsyncRequestBase;
}

typedef std::map<unsigned __int64, BSPlatform::BSAsyncRequestBase*> Map;
typedef Map::_Mybase Tree;

// src: PC_PDB_2019 0x142577df0
template Tree::_Pairib Tree::_Insert_nohint<Map::value_type&, Tree::_Nodeptr>(bool, Map::value_type&, Tree::_Nodeptr);
