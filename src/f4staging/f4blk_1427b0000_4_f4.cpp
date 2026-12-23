// src/f4staging/f4blk_1427b0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1427b4660
namespace f4m_1427b4660 {
extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    void FUN_1428a8a70(void* apObject);
}

class MemoryManager {
public:
    static MemoryManager* GetSingleton() throw() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* apMemory, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence) throw();
};

namespace Umbra {

class ShadowCullerExt;

class QueryExt {
public:
    ~QueryExt() throw() {
        FUN_1428a8a70(this);
    }

    uint8_t pad00[102400];
};

class IndexList {
public:
    uint8_t pad00[32];
};

} // namespace Umbra

namespace BSPrecomputedVisibility {

// src: PC_PDB_2019 0x1427b4660
struct BackgroundShadowQuery {
    ~BackgroundShadowQuery() throw() {
        if (pStaticCasterBuffer) {
            MemoryManager::GetSingleton()->Deallocate(pStaticCasterBuffer, true);
        }
    }

    static void operator delete(void* apPtr) throw() {
        MemoryManager::GetSingleton()->Deallocate(apPtr, false);
    }

    static void operator delete[](void* apPtr) throw() {
        MemoryManager::GetSingleton()->Deallocate(apPtr, false);
    }

    Umbra::QueryExt QueryObject;               // 0x00000
    Umbra::ShadowCullerExt* pShadowCuller;     // 0x19000
    Umbra::IndexList StaticCasters;            // 0x19008
    int* pStaticCasterBuffer;                  // 0x19028
    int ObjectCount;                           // 0x19030
    int JobIndex;                              // 0x19034
};

} // namespace BSPrecomputedVisibility

template <int Dummy>
void DestroyBackgroundShadowQuery(BSPrecomputedVisibility::BackgroundShadowQuery* apArray) {
    delete[] apArray;
}

template void DestroyBackgroundShadowQuery<0>(BSPrecomputedVisibility::BackgroundShadowQuery*);
}   // namespace f4m_1427b4660
