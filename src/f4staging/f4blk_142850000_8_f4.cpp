// src/f4staging/f4blk_142850000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142858f20
namespace f4m_142858f20 {
// src: PC_PDB_2019 0x142858f20
// BSShader/DrawWorld.cpp: BSCullingGroup::`scalar deleting destructor'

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

class BSCuller;
class BSCompoundFrustum;
class NiCamera;

namespace CullingJob
{
struct SubGroup;
}

namespace DirectX
{
struct __declspec(align(16)) XMFLOAT4A
{
    float x, y, z, w;
};
}

template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    ~BSTObjectArena();

    void* pHead;
    void* pTail;
    void* pFree;
    unsigned int uiSize;
    unsigned int uiCapacity;
    void* pPages;
    void* pAllocator;
    unsigned int uiPageCount;
};

class BSCullingGroup
{
public:
    struct CullerArenaAlloc;

    ~BSCullingGroup() { Cleanup(true, true); }

    void Cleanup(bool bClearArenas, bool bReleaseCullers);

    DirectX::XMFLOAT4A pCullingPlanes[6];
    BSTObjectArena<CullingJob::SubGroup, CullerArenaAlloc, 16> kP1SubGroupA;
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kNodeCuller;
    BSCuller* pCurN;
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP1GeomCuller;
    BSCuller* pCurP1;
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP2GeomCuller;
    BSCuller* pCurP2;
    BSCompoundFrustum* pCompoundFrustum;
    const NiCamera* pCamera;
    bool bUseExistingVis;
    bool bCallFadeNodeOnVisible;
    bool bIgnorePrecull;
};

void* FUN_142858f20(BSCullingGroup* pGroup, unsigned int uiFlags)
{
    pGroup->~BSCullingGroup();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pGroup, true);
    return pGroup;
}
}   // namespace f4m_142858f20
