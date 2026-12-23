#include "f4_common.h"
#include "BSSpinLock.h"
#include <emmintrin.h>

extern __declspec(thread) uint32_t DAT_146a8c9c0;

namespace BSResource {
    namespace Private { void RegisterDefaultLocations(bool abClearCacheDrives); }
    namespace ReadBuffer { void InitSDM(); }
    namespace Archive2 { void InitSDM(); }
    namespace SDirectory2 { void InitSDM(); }
    void InitSDM(bool abClearCacheDrives);
}

extern "C" const void* const DAT_142e13858[];
void FUN_141b82500();
void* FUN_141b80520(void* apBuffer);
void* FUN_141b803d0(void* apBuffer);
void* FUN_141b80270(void* apBuffer);

namespace BSResource {
namespace {
    struct DevNull {
        DevNull();
    };
}
}

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

struct GlobalLocations;
extern GlobalLocations* DAT_145c07eb8;

struct GlobalLocationsSDM {
    GlobalLocationsSDM();
    const void* const* pVtable;
    bool bInitialized;
};

inline void Keep(BSSpinLock) {}
union LocationRange { __m128i v; uint64_t q[2]; };
struct GlobalLocations : GlobalLocationsSDM {
    GlobalLocations() { pVtable = DAT_142e13858; lock.owningThread = 0; lock.lockCount = 0; Keep(lock); pair.v = _mm_setzero_si128(); uiLast = 0; }
    uint32_t uiUnk10;
    BSSpinLock lock;
    LocationRange pair;
    uint64_t uiLast;
};

inline GlobalLocationsSDM::GlobalLocationsSDM() : bInitialized(false) { DAT_145c07eb8 = static_cast<GlobalLocations*>(this); }

extern GlobalLocations DAT_145c07ee0;
struct GlobalPaths { uint8_t pad00[0x30]; GlobalLocations* pLocations; };
extern GlobalPaths* DAT_145c07ec0;
extern BSResource::DevNull* DAT_145c07ec8;
extern void* DAT_145c07ed8;
extern uint8_t DAT_145c07f20[0x40];
extern BSResource::DevNull DAT_145c07f60;
extern uint8_t DAT_145c08bd0[0x10];

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

// src: PC_PDB_2019 0x141b7cf20
void BSResource::InitSDM(bool abClearCacheDrives)
{
    MemoryContextScope context(9);
    if (!DAT_145c07eb8) {
        GlobalLocations* p = new (&DAT_145c07ee0) GlobalLocations;
        p->bInitialized = true;
        DAT_145c07eb8 = p;
    }
    FUN_141b82500();
    Private::RegisterDefaultLocations(abClearCacheDrives);
    ReadBuffer::InitSDM();
    if (!DAT_145c07ec0)
        DAT_145c07ec0 = (GlobalPaths*)FUN_141b80520(DAT_145c07f20);
    DAT_145c07ec0->pLocations = DAT_145c07eb8;
    if (!DAT_145c07ec8)
        DAT_145c07ec8 = (BSResource::DevNull*)FUN_141b80270(&DAT_145c07f60);
    if (!DAT_145c07ed8)
        DAT_145c07ed8 = FUN_141b803d0(DAT_145c08bd0);
    Archive2::InitSDM();
    SDirectory2::InitSDM();
}
