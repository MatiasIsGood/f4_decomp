// src/f4staging/f4blk_1428b0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1428be5c0
namespace f4m_1428be5c0 {
extern __declspec(thread) unsigned DAT_146a8c9c0;struct Tag{unsigned old;Tag(unsigned v):old(DAT_146a8c9c0){DAT_146a8c9c0=v;}~Tag(){DAT_146a8c9c0=old;}};extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
// src: PC_PDB_2019 0x1428be5c0
class NiCloningProcess;class NiObject{public:virtual ~NiObject();long refs;unsigned fC;};class __declspec(align(16)) BSNiNode:public NiObject{public:void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70;void*f78;void*f80;void*f88;void*f90;void*f98;void*fa0;void*fa8;void*fb0;void*fb8;void*fc0;void*fc8;void*fd0;void*fd8;void*fe0;void*fe8;void*ff0;void*ff8;void*f100;void*f108;void*f110;void*f118;void*f120;void*f128;void*f130;void*f138;void CopyMembers(BSNiNode*,NiCloningProcess&);};class NiPoint3{public:float x,y,z;};class NiBound{public:NiPoint3 center;float radius;NiBound&operator=(const NiBound&o){float copyRadius=o.radius;center=o.center;radius=copyRadius;return*this;}};class BSOrderedNode:public BSNiNode{public:NiBound StaticBound;bool bHasStaticBound;BSOrderedNode();virtual NiObject*CreateClone(NiCloningProcess&);};
NiObject* BSOrderedNode::CreateClone(NiCloningProcess&kCloning){Tag tag(0x3b);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);void*memory=DAT_1438cc980.FUN_141b0efd0(sizeof(BSOrderedNode),0x10,true);BSOrderedNode*result=memory?new(memory)BSOrderedNode:0;CopyMembers(result,kCloning);result->StaticBound=StaticBound;result->bHasStaticBound=bHasStaticBound;return result;}
}   // namespace f4m_1428be5c0

// @f4 0x1428be910
namespace f4m_1428be910 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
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

// The base of Gamebryo's streamable objects.  src: RTTI
class NiObject {
};

// src: RTTI
class BSOrderedNode : public NiObject {
public:
    // BSOrderedNode::BSOrderedNode  // src: modding community (Buffout 4 PDB)
    BSOrderedNode* FUN_1428be9a0();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* BSOrderedNode::CreateObject()
{
    MemoryContextScope context(59);
    void* memory = GetMemoryManager().FUN_141b0efd0(0x160, 0x10, true);  // sizeof(BSOrderedNode)
    if (memory) {
        return static_cast<BSOrderedNode*>(memory)->FUN_1428be9a0();
    }
    return 0;
}
}   // namespace f4m_1428be910

// @f4 0x1428be9a0
namespace f4m_1428be9a0 {
struct NiPoint3 {
    __forceinline void Assign(const float& newX, const float& newY, const float& newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }

    float x;
    float y;
    float z;
};
extern const float DAT_145c08da0;
extern const float DAT_145c08da4;
extern const float DAT_145c08da8;

struct NiBound {
    __forceinline NiBound() {
        center.Assign(DAT_145c08da0, DAT_145c08da4, DAT_145c08da8);
        radius = 0.0f;
    }

    NiPoint3 center;
    float radius;
};

class NiNode;
void FUN_141cd4710(NiNode* node);

class __declspec(novtable) NiNode {
public:
    __forceinline NiNode() { FUN_141cd4710(this); }
    virtual ~NiNode();

    uint8_t unk08[0x138];
};

class BSOrderedNode : public NiNode {
public:
    __forceinline BSOrderedNode() {
        bound.center.Assign(DAT_145c08da0, DAT_145c08da4, DAT_145c08da8);
        bound.radius = 0.0f;
        staticBound = false;
    }
    virtual ~BSOrderedNode();

    NiBound bound;
    bool staticBound;
};

// src: RTTI (BSOrderedNode ctor)
BSOrderedNode FUN_1428be9a0() {
    return BSOrderedNode();
}
}   // namespace f4m_1428be9a0
