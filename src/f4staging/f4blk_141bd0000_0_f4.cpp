// src/f4staging/f4blk_141bd0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141bd0080
namespace f4m_141bd0080 {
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
class NiExtraData : public NiObject {
public:
    // NiExtraData::NiExtraData  // src: PC_PDB_2019 0x141b965e0
    NiExtraData();
    uint8_t pad010[0x8];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class NiBinaryExtraData : public NiExtraData {
public:
    NiBinaryExtraData() : field020(0) { field018 = 0; }
    static NiObject* CreateObject();

    void* field018;  // src: reasoned (+0x18)
    uint32_t field020;  // src: reasoned (+0x20)
    uint32_t unk024;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141bd0080
NiObject* NiBinaryExtraData::CreateObject()
{
    MemoryContextScope context(0x3C);
    void* memory = GetMemoryManager().FUN_141b0efd0(sizeof(NiBinaryExtraData), 0, false);
    if (memory) {
        return new (memory) NiBinaryExtraData;
    }
    return 0;
}
}   // namespace f4m_141bd0080

// @f4 0x141bd0250
namespace f4m_141bd0250 {
// src: checked FO4 clone template; target RTTI identifies NiBooleanExtraData. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned DAT_146a8c9c0;struct Tag{unsigned old;Tag(unsigned v):old(DAT_146a8c9c0){DAT_146a8c9c0=v;}~Tag(){DAT_146a8c9c0=old;}};extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
extern unsigned char DAT_142e1f308;
struct Clone;struct Ctor_FUN_141b965e0{virtual ~Ctor_FUN_141b965e0();void* f8;void* f10;Ctor_FUN_141b965e0();void FUN_141b963c0(Ctor_FUN_141b965e0*,Clone*);};struct NiBooleanExtraData:Ctor_FUN_141b965e0{unsigned char value;NiBooleanExtraData():value(0){}virtual ~NiBooleanExtraData();NiBooleanExtraData* FUN_141bd0250(Clone&);};
NiBooleanExtraData* NiBooleanExtraData::FUN_141bd0250(Clone& clone){Tag tag(0x3c);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);void* memory=DAT_1438cc980.FUN_141b0efd0(sizeof(NiBooleanExtraData),0,false);NiBooleanExtraData* result=memory?new(memory)NiBooleanExtraData:0;FUN_141b963c0(result,&clone);result->value=value;return result;}
}   // namespace f4m_141bd0250

// @f4 0x141bd0440
namespace f4m_141bd0440 {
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
class NiExtraData : public NiObject {
public:
    // NiExtraData::NiExtraData  // src: PC_PDB_2019 0x141b965e0
    NiExtraData();
    uint8_t pad010[0x8];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class NiBooleanExtraData : public NiExtraData {
public:
    NiBooleanExtraData() : field018(0) {}
    static NiObject* CreateObject();

    uint8_t field018;  // src: reasoned (+0x18)
    uint8_t unk019;  // src: reasoned (not set by the constructor)
    uint8_t unk01a;  // src: reasoned (not set by the constructor)
    uint8_t unk01b;  // src: reasoned (not set by the constructor)
    uint32_t unk01c;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141bd0440
NiObject* NiBooleanExtraData::CreateObject()
{
    MemoryContextScope context(0x3C);
    void* memory = GetMemoryManager().FUN_141b0efd0(sizeof(NiBooleanExtraData), 0, false);
    if (memory) {
        return new (memory) NiBooleanExtraData;
    }
    return 0;
}
}   // namespace f4m_141bd0440

// @f4 0x141bd0870
namespace f4m_141bd0870 {
extern __declspec(thread) unsigned DAT_146a8c9c0;struct Tag{unsigned old;Tag(unsigned v):old(DAT_146a8c9c0){DAT_146a8c9c0=v;}~Tag(){DAT_146a8c9c0=old;}};extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
// src: PC_PDB_2019 0x141bd0870
class NiObject{public:virtual ~NiObject();long refs;unsigned fC;};class ChildrenArray{public:virtual ~ChildrenArray();void*data;unsigned short capacity,count,occupied,growth;void FUN_1403de4c0(unsigned);};class __declspec(align(16)) NiNode:public NiObject{public:void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70;void*f78;void*f80;void*f88;void*f90;void*f98;void*fa0;void*fa8;void*fb0;void*fb8;void*fc0;void*fc8;void*fd0;void*fd8;void*fe0;void*fe8;void*ff0;void*ff8;void*f100;void*f108;void*f110;void*f118;ChildrenArray children;void*field138;NiNode(unsigned);};class NiPlane{public:float x,y,z,d;NiPlane();};class NiBSPNode:public NiNode{public:NiPlane m_kModelPlane,m_kWorldPlane;NiBSPNode():NiNode(0){}virtual ~NiBSPNode();static NiObject*CreateObject();};
NiObject* NiBSPNode::CreateObject(){Tag tag(0x3b);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);void*memory=DAT_1438cc980.FUN_141b0efd0(sizeof(NiBSPNode),0x10,true);NiBSPNode*result;if(memory){result=new(memory)NiBSPNode;result->children.FUN_1403de4c0(2);result->children.growth=0;}else result=0;return result;}
}   // namespace f4m_141bd0870

// @f4 0x141bd0fa0
namespace f4m_141bd0fa0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern __declspec(thread) unsigned int DAT_146a8c9c0;

class MemoryManager
{
public:
    // The engine heap lives in a static buffer that is constructed on first use.
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// Sets the thread's memory context for the lifetime of the object.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    unsigned int uiPrevious;
};

class NiMemObject
{
public:
    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }
};

class NiColorA
{
public:
    NiColorA(float afR = 0.0f, float afG = 0.0f, float afB = 0.0f, float afA = 0.0f) : r(afR), g(afG), b(afB), a(afA) {}

    float r;
    float g;
    float b;
    float a;
};

extern NiColorA DAT_143848cb0;

class NiRefObject : public NiMemObject
{
public:
    virtual ~NiRefObject();

    uint32_t m_uiRefCount;
};

class NiObject : public NiRefObject
{
};

class NiExtraData : public NiObject
{
public:
    NiExtraData();

    void* m_kName;
};

class NiColorExtraData : public NiExtraData
{
public:
    NiColorExtraData() { m_kColorA = DAT_143848cb0; }

    static NiObject* CreateObject();

    NiColorA m_kColorA;
};

// src: PC_PDB_2019 0x141bd0fa0
NiObject* NiColorExtraData::CreateObject()
{
    ScopedMemoryContext kContext(0x3c);
    return new NiColorExtraData;
}
}   // namespace f4m_141bd0fa0
