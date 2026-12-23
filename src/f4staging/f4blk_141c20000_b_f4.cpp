// src/f4staging/f4blk_141c20000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141c2b610
namespace f4m_141c2b610 {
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
class NiBlendInterpolator : public NiObject {
protected:
    // NiBlendInterpolator::NiBlendInterpolator  // src: PC_PDB_2019 0x141c2aaa0
    NiBlendInterpolator();
    uint8_t pad010[0x38];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class BSBlendTreadTransfInterpolator : public NiBlendInterpolator {
public:
    BSBlendTreadTransfInterpolator() : field048(0.0f) {}
    static NiObject* CreateObject();

    float field048;  // src: reasoned (+0x48)
    uint32_t unk04c;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c2b610
NiObject* BSBlendTreadTransfInterpolator::CreateObject()
{
    MemoryContextScope context(0x74);
    void* memory = GetMemoryManager().FUN_141b0efd0(sizeof(BSBlendTreadTransfInterpolator), 0, false);
    if (memory) {
        return new (memory) BSBlendTreadTransfInterpolator;
    }
    return 0;
}
}   // namespace f4m_141c2b610

// @f4 0x141c2b6c0
namespace f4m_141c2b6c0 {

extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool alignmentRequired);

    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};


extern __declspec(thread) unsigned int DAT_146a8c9c0;
class NiCloningProcess;
class MemoryContext {
public:
    explicit MemoryContext(unsigned int current) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = current; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
private:
    unsigned int previous;
};

class NiObject {
public:
    virtual ~NiObject();
    unsigned int refCount;
};
class NiBlendInterpolator : public NiObject {
protected:
    NiBlendInterpolator();
public:
    void CopyMembers(NiBlendInterpolator* clone, NiCloningProcess& process);
    unsigned char baseState[72-sizeof(NiObject)];
};
class BSBlendTreadTransfInterpolator : public NiBlendInterpolator {
public:
    BSBlendTreadTransfInterpolator() { fCurrLerp = 0.0f; }
    virtual ~BSBlendTreadTransfInterpolator();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    static void* operator new(size_t n) { return MemoryManager::GetSingleton()->Allocate(n,0,false); }
    float fCurrLerp;
};
static_assert(sizeof(BSBlendTreadTransfInterpolator) == 80, "class layout");
// src: PC_PDB_2019 0x141c2b6c0
NiObject* BSBlendTreadTransfInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContext context(116);
    BSBlendTreadTransfInterpolator* clone = new BSBlendTreadTransfInterpolator;
    CopyMembers(clone,kCloning);
    clone->fCurrLerp = fCurrLerp;
    return clone;
}

}   // namespace f4m_141c2b6c0
