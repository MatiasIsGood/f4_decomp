// src/f4staging/f4blk_141c10000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <string.h>

// @f4 0x141c1c4a0
namespace f4m_141c1c4a0 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects: a vtable and a reference count.  src: RTTI
class NiObject {
public:
    virtual ~NiObject();
protected:
    uint32_t refCount;
};

// src: RTTI
class NiInterpController : public NiObject {
protected:
    // NiInterpController::NiInterpController  // src: PC_PDB_2019 0x141c1b820
    NiInterpController();
    uint8_t pad010[0x38];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class NiMultiTargetTransformController : public NiInterpController {
public:
    NiMultiTargetTransformController() : field048(0), field050(0), field058(0) {}
    static NiObject* CreateObject();

    void* field048;  // src: reasoned (+0x48)
    void* field050;  // src: reasoned (+0x50)
    uint16_t field058;  // src: reasoned (+0x58)
    uint8_t unk05a;  // src: reasoned (not set by the constructor)
    uint8_t unk05b;  // src: reasoned (not set by the constructor)
    uint32_t unk05c;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c1c4a0
NiObject* NiMultiTargetTransformController::CreateObject()
{
    MemoryContextScope context(0x74);
    void* memory = GetMemoryManager().FUN_141b0efd0(sizeof(NiMultiTargetTransformController), 0, false);
    if (memory) {
        return new (memory) NiMultiTargetTransformController;
    }
    return 0;
}
}   // namespace f4m_141c1c4a0

// @f4 0x141c1cfa0
namespace f4m_141c1cfa0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void*, uint32_t*);
void* FUN_141b0efd0(void*, size_t, uint32_t, uint32_t);
void FUN_141c248e0(void*);
void* FUN_141b3d6c0(size_t);

struct BlendTransform
{
    uint64_t mVtable;
    long mRefCount;
    uint8_t padC[0x3C];

    BlendTransform()
    {
        FUN_141c248e0(this);
    }
    ~BlendTransform() {}

    static void* operator new[](size_t aSize)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b0efd0(DAT_1438cc980, aSize, 0, 0);
    }
};

struct NiMultiTargetTransformController
{
    uint8_t pad0[0x48];
    BlendTransform* mTransforms;
    void** mTargets;
    uint16_t mCount;

    void AllocateStorage(uint16_t usCount);
};

// src: PC_PDB_2019 0x141c1cfa0
void NiMultiTargetTransformController::AllocateStorage(uint16_t usCount)
{
    mCount = usCount;
    if (usCount != 0)
    {
        mTransforms = new BlendTransform[usCount];
        for (uint16_t i = 0; i < usCount; ++i)
        {
            _InterlockedIncrement(&mTransforms[i].mRefCount);
        }
        size_t bytes = (size_t)usCount * 8;
        mTargets = (void**)FUN_141b3d6c0(bytes);
        memset(mTargets, 0, bytes);
    }
}
}   // namespace f4m_141c1cfa0
