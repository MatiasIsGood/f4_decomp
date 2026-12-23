// src/f4staging/f4blk_141d00000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// @f4 0x141d02700
namespace f4m_141d02700 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

extern volatile long DAT_145c08e70;

// A reference-counted object.  src: modding community (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject() { _InterlockedDecrement(&DAT_145c08e70); }

    volatile long refCount;
};

// src: RTTI
class BSDistantObjectInstanceDataBlock : public NiRefObject {
public:
    virtual ~BSDistantObjectInstanceDataBlock();

    void* instances;
    void* transforms;
};

BSDistantObjectInstanceDataBlock::~BSDistantObjectInstanceDataBlock() {
    void* oldInstances = instances;
    GetMemoryManager().Deallocate(oldInstances, false);
    void* oldTransforms = transforms;
    GetMemoryManager().Deallocate(oldTransforms, false);
}
}   // namespace f4m_141d02700

// @f4 0x141d02c40
namespace f4m_141d02c40 {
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
    // NiObject::NiObject  // src: PC_PDB_2019 0x141b94ee0
    NiObject();
    uint32_t refCount;
};

// src: RTTI
class BSDistantObjectInstanceDataBlock : public NiObject {
public:
    BSDistantObjectInstanceDataBlock() : field010(0), field018(0), field020(0) {}
    static NiObject* CreateObject();

    void* field010;  // src: reasoned (+0x10)
    void* field018;  // src: reasoned (+0x18)
    void* field020;  // src: reasoned (+0x20)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141d02c40
NiObject* BSDistantObjectInstanceDataBlock::CreateObject()
{
    MemoryContextScope context(0x3B);
    void* memory = GetMemoryManager().FUN_141b0efd0(sizeof(BSDistantObjectInstanceDataBlock), 0, false);
    if (memory) {
        return new (memory) BSDistantObjectInstanceDataBlock;
    }
    return 0;
}
}   // namespace f4m_141d02c40

// @f4 0x141d02f40
namespace f4m_141d02f40 {
extern char DAT_1438cc980[];          // MemoryManager singleton storage (cbuffer)
extern unsigned int DAT_1438cce00;    // its init state (uiinitFence)

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* apMemory, bool abAligned);

    static void Free(void* apMemory)
    {
        GetSingleton().Deallocate(apMemory, false);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// src: Gamebryo NiRefObject
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        if (lCount == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

class NiNode : public NiRefObject {
};

// src: Gamebryo NiPointer
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

struct NiPoint3;
struct NiColorA;

// src: PC_PDB_2019
class BSNiTriShapeConstructor {
public:
    ~BSNiTriShapeConstructor();

    NiPointer<NiNode> spParentNode;
    NiPoint3* pVertexArray;
    NiColorA* pColorArray;
    unsigned short* pIndicesArray;
    unsigned int uiVertexCount;
    unsigned int uiIndicesCount;
};

// src: PC_PDB_2019 0x141d02f40
BSNiTriShapeConstructor::~BSNiTriShapeConstructor()
{
    MemoryManager::Free(pVertexArray);
    MemoryManager::Free(pColorArray);
    MemoryManager::Free(pIndicesArray);
}
}   // namespace f4m_141d02f40
