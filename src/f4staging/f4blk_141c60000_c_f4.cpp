// src/f4staging/f4blk_141c60000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <new>

// @f4 0x141c6c990
namespace f4m_141c6c990 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);
protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int { kParticle = 0x3e };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previousContext; }
private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiCloningProcess;

class NiPSysVolumeEmitter : public NiObject
{
protected:
    __declspec(nothrow) NiPSysVolumeEmitter();

public:
    void CopyMembers(NiPSysVolumeEmitter* clone, NiCloningProcess& kCloning);

protected:
    char emitterData[104];
};

class NiPSysBoxEmitter : public NiPSysVolumeEmitter
{
public:
    NiPSysBoxEmitter() : m_fEmitterWidth(0.0f), m_fEmitterHeight(0.0f), m_fEmitterDepth(0.0f) {}
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    float m_fEmitterWidth;
    float m_fEmitterHeight;
    float m_fEmitterDepth;
};

// src: PC_PDB_2019 0x141c6c990
NiObject* NiPSysBoxEmitter::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kParticle);
    NiPSysBoxEmitter* clone = new NiPSysBoxEmitter;
    CopyMembers(clone, kCloning);
    clone->m_fEmitterWidth = m_fEmitterWidth;
    clone->m_fEmitterHeight = m_fEmitterHeight;
    clone->m_fEmitterDepth = m_fEmitterDepth;
    return clone;
}
}   // namespace f4m_141c6c990

// @f4 0x141c6cc60
namespace f4m_141c6cc60 {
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
class NiPSysVolumeEmitter : public NiObject {
protected:
    // NiPSysVolumeEmitter::NiPSysVolumeEmitter  // src: PC_PDB_2019 0x141c7f930
    NiPSysVolumeEmitter();
    uint8_t pad010[0x68];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class NiPSysBoxEmitter : public NiPSysVolumeEmitter {
public:
    NiPSysBoxEmitter() : field078(0), field07c(0), field080(0.0f) {}
    static NiObject* CreateObject();

    uint32_t field078;  // src: reasoned (+0x78)
    uint32_t field07c;  // src: reasoned (+0x7c)
    float field080;  // src: reasoned (+0x80)
    uint32_t unk084;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c6cc60
NiObject* NiPSysBoxEmitter::CreateObject()
{
    MemoryContextScope context(0x3E);
    void* memory = GetMemoryManager().FUN_141b0efd0(sizeof(NiPSysBoxEmitter), 0, false);
    if (memory) {
        return new (memory) NiPSysBoxEmitter;
    }
    return 0;
}
}   // namespace f4m_141c6cc60
