// src/f4staging/f4blk_141cf0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x141cfa180
namespace f4m_141cfa180 {
class NiCamera;
class NiAVObject;
class NiParticles;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
};

class NiUpdateData {
public:
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiNode {
public:
    virtual ~NiNode();
    virtual void UpdateDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags);

    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
};

// The memory context of the current thread; scopes set it while they run.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// The condition the emitter list is pruned with.
struct EmitterObjectExpired {
};

void FUN_141cfacc0(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>* apArray, const EmitterObjectExpired& arCondition,
                   bool abPreserveOrder);

template <class T>
inline T NiMin(T a, T b) {
    return a < b ? a : b;
}

class BSMasterParticleSystem : public NiNode {
public:
    virtual void UpdateDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags);

protected:
    bool ChildHasActiveParticles() const;

    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> lEmitterObjList;
    BSTArray<NiParticles*, BSTArrayHeapAllocator> ChildParticles;
    unsigned int uiIndex;
    float fMasterPSysTime;
    unsigned short usActiveEmitterObjCount;
    unsigned short usMaxEmitterObj;
    unsigned short usMaxParticlesPerFrame;
    bool bDestroyWhenNotInUse;
};

// src: PC_PDB_2019 0x141cfa180
void BSMasterParticleSystem::UpdateDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags) {
    MemoryContextScope kContext(62);
    EmitterObjectExpired kCondition;
    FUN_141cfacc0(&lEmitterObjList, kCondition, true);

    usActiveEmitterObjCount = NiMin<unsigned short>(static_cast<unsigned short>(lEmitterObjList.GetSize()), usMaxEmitterObj);

    if (usActiveEmitterObjCount || ChildHasActiveParticles()) {
        fMasterPSysTime += UpdateData.fTime;
        float fSavedTime = UpdateData.fTime;
        UpdateData.fTime = fMasterPSysTime;
        NiNode::UpdateDownwardPass(UpdateData, uFlags);
        UpdateData.fTime = fSavedTime;
    }
}
}   // namespace f4m_141cfa180
