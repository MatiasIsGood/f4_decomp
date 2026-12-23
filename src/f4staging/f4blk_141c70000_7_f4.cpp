// src/f4staging/f4blk_141c70000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141c770c0
namespace f4m_141c770c0 {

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
class NiPSysFieldModifier : public NiObject {
protected:
    NiPSysFieldModifier();
public:
    void CopyMembers(NiPSysFieldModifier* clone, NiCloningProcess& process);
    unsigned char baseState[80-sizeof(NiObject)];
};
class NiPSysRadialFieldModifier : public NiPSysFieldModifier {
public:
    NiPSysRadialFieldModifier() { m_fRadialType = 0.0f; }
    virtual ~NiPSysRadialFieldModifier();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    static void* operator new(size_t n) { return MemoryManager::GetSingleton()->Allocate(n,0,false); }
    float m_fRadialType;
};
static_assert(sizeof(NiPSysRadialFieldModifier) == 88, "class layout");
// src: PC_PDB_2019 0x141c770c0
NiObject* NiPSysRadialFieldModifier::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContext context(62);
    NiPSysRadialFieldModifier* clone = new NiPSysRadialFieldModifier;
    CopyMembers(clone,kCloning);
    return clone;
}

}   // namespace f4m_141c770c0

// @f4 0x141c77280
namespace f4m_141c77280 {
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
class NiPSysFieldModifier : public NiObject {
protected:
    // NiPSysFieldModifier::NiPSysFieldModifier  // src: PC_PDB_2019 0x141c80760
    NiPSysFieldModifier();
    uint8_t pad010[0x40];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class NiPSysRadialFieldModifier : public NiPSysFieldModifier {
public:
    NiPSysRadialFieldModifier() : field050(0.0f) {}
    static NiObject* CreateObject();

    float field050;  // src: reasoned (+0x50)
    uint32_t unk054;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c77280
NiObject* NiPSysRadialFieldModifier::CreateObject()
{
    MemoryContextScope context(0x3E);
    void* memory = GetMemoryManager().FUN_141b0efd0(sizeof(NiPSysRadialFieldModifier), 0, false);
    if (memory) {
        return new (memory) NiPSysRadialFieldModifier;
    }
    return 0;
}
}   // namespace f4m_141c77280

// @f4 0x141c77c30
namespace f4m_141c77c30 {
// src: checked FO4 clone template; target RTTI identifies NiPSysResetOnLoopCtlr. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned DAT_146a8c9c0;struct Tag{unsigned old;Tag(unsigned v):old(DAT_146a8c9c0){DAT_146a8c9c0=v;}~Tag(){DAT_146a8c9c0=old;}};extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Clone;struct Ctor_FUN_141ba68d0{virtual ~Ctor_FUN_141ba68d0();void* f8;void* f10;void* f18;void* f20;void* f28;void* f30;void* f38;void* f40;Ctor_FUN_141ba68d0();void FUN_141ba6410(Ctor_FUN_141ba68d0*,Clone*);};struct NiPSysResetOnLoopCtlr:Ctor_FUN_141ba68d0{float radius;NiPSysResetOnLoopCtlr():radius(-3.402823466e+38F){}virtual ~NiPSysResetOnLoopCtlr();NiPSysResetOnLoopCtlr* FUN_141c77c30(Clone&);};NiPSysResetOnLoopCtlr* NiPSysResetOnLoopCtlr::FUN_141c77c30(Clone& clone){Tag tag(0x3e);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);void* memory=DAT_1438cc980.FUN_141b0efd0(sizeof(NiPSysResetOnLoopCtlr),0,false);NiPSysResetOnLoopCtlr* result=memory?new(memory)NiPSysResetOnLoopCtlr:0;FUN_141ba6410(result,&clone);return result;}
}   // namespace f4m_141c77c30
