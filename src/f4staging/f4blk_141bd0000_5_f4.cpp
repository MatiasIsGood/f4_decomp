// src/f4staging/f4blk_141bd0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141bd53a0
namespace f4m_141bd53a0 {
// src: checked FO4 clone template; target RTTI identifies NiSwitchStringExtraData. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned DAT_146a8c9c0;struct Tag{unsigned old;Tag(unsigned v):old(DAT_146a8c9c0){DAT_146a8c9c0=v;}~Tag(){DAT_146a8c9c0=old;}};extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Clone;struct Ctor_FUN_141b965e0{virtual ~Ctor_FUN_141b965e0();void* field8;void* field10;Ctor_FUN_141b965e0();void FUN_141b963c0(Ctor_FUN_141b965e0*,Clone*);};struct NiSwitchStringExtraData:Ctor_FUN_141b965e0{unsigned count;const char** data;int selected;NiSwitchStringExtraData(){data=0;count=0;selected=-1;}virtual ~NiSwitchStringExtraData();void FUN_141bd5480(NiSwitchStringExtraData*,Clone*);NiSwitchStringExtraData* FUN_141bd53a0(Clone&);};
NiSwitchStringExtraData* NiSwitchStringExtraData::FUN_141bd53a0(Clone& clone){Tag tag(0x3c);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);void* memory=DAT_1438cc980.FUN_141b0efd0(sizeof(NiSwitchStringExtraData),0,false);NiSwitchStringExtraData* result=memory?new(memory)NiSwitchStringExtraData:0;FUN_141bd5480(result,&clone);return result;}
}   // namespace f4m_141bd53a0

// @f4 0x141bd5e70
namespace f4m_141bd5e70 {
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
class NiTriBasedGeomData : public NiObject {
protected:
    // NiTriBasedGeomData::NiTriBasedGeomData  // src: PC_PDB_2019 0x141bdb180
    NiTriBasedGeomData();
    uint8_t pad010[0x70];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class NiTriShapeData : public NiTriBasedGeomData {
public:
    NiTriShapeData() : field080(0), field088(0) {}
    static NiObject* CreateObject();

    uint32_t field080;  // src: reasoned (+0x80)
    uint32_t unk084;  // src: reasoned (not set by the constructor)
    void* field088;  // src: reasoned (+0x88)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141bd5e70
NiObject* NiTriShapeData::CreateObject()
{
    MemoryContextScope context(0x3B);
    void* memory = GetMemoryManager().FUN_141b0efd0(sizeof(NiTriShapeData), 0, false);
    if (memory) {
        return new (memory) NiTriShapeData;
    }
    return 0;
}
}   // namespace f4m_141bd5e70
