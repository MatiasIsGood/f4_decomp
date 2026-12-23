#include <intrin.h>
#include <string.h>

class MemoryManager {
public:
    void* Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
};
extern void FUN_141b0f450(char* apInstanceBuffer, unsigned int* apuiInitFence);  // MemoryManager::UpdateInitState
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void* FUN_141b3d6c0(unsigned __int64 stSizeInBytes);  // NiMalloc

static __forceinline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class NiMemObject {
public:
    static void* operator new(unsigned __int64 stSize) { return GetMemoryManager().Allocate(stSize, 0, false); }
};
inline void* operator new[](unsigned __int64 stSize) { return GetMemoryManager().Allocate(stSize, 0, false); }

class NiRefObject : public NiMemObject {
public:
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
};

class BSBlendTreadTransfInterpolator : public NiRefObject {
public:
    BSBlendTreadTransfInterpolator();
    char pad10[0x50 - 0x10];
};

class NiAVObject;
struct NiQuatTransform;

class NiInterpController {
public:
    virtual ~NiInterpController();
    char pad08[0x48 - 8];
};

class BSMultiTargetTreadTransfController : public NiInterpController {
public:
    struct LinkAVObj : public NiMemObject {
        unsigned short usInterpIndex;
        NiAVObject* pTarget;
        NiQuatTransform* pTransforms;
        LinkAVObj() : usInterpIndex(0), pTarget(0), pTransforms(0) {}
    };

    BSBlendTreadTransfInterpolator* BlendInterpsA;
    unsigned short usNumInterps;
    LinkAVObj** pLinksA;
    unsigned short usNumLinks;

protected:
    void AllocateStorage(unsigned short usCount, unsigned short ausLinkCount);
};

// src: PC_PDB_2019 0x141c1b240
void BSMultiTargetTreadTransfController::AllocateStorage(unsigned short usCount, unsigned short ausLinkCount)
{
    usNumInterps = usCount;
    usNumLinks = ausLinkCount;
    if (usCount) {
        BlendInterpsA = new BSBlendTreadTransfInterpolator[usCount];
        for (unsigned short i = 0; i < usCount; ++i)
            BlendInterpsA[i].IncRefCount();
        pLinksA = static_cast<LinkAVObj**>(FUN_141b3d6c0(sizeof(LinkAVObj*) * ausLinkCount));
        memset(pLinksA, 0, sizeof(LinkAVObj*) * ausLinkCount);
        for (unsigned short i = 0; i < ausLinkCount; ++i)
            pLinksA[i] = new LinkAVObj;
    }
}
