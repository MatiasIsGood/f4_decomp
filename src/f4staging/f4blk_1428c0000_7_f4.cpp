// src/f4staging/f4blk_1428c0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1428c7b10
namespace f4m_1428c7b10 {
// src: checked FO4 clone template; target RTTI identifies BSPSysLODModifier. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned DAT_146a8c9c0;struct Tag{unsigned old;Tag(unsigned v):old(DAT_146a8c9c0){DAT_146a8c9c0=v;}~Tag(){DAT_146a8c9c0=old;}};extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Clone;struct Ctor_FUN_141c65180{virtual ~Ctor_FUN_141c65180();void* field8;void* field10;void* field18;void* field20;void* field28;Ctor_FUN_141c65180();void FUN_141c64e00(Ctor_FUN_141c65180*,Clone*);};
struct BSPSysLODModifier:Ctor_FUN_141c65180{float field30,field34,field38,field3c;BSPSysLODModifier():field30(1.f),field34(1.f),field38(1.f),field3c(1.f){}virtual ~BSPSysLODModifier();BSPSysLODModifier* FUN_1428c7b10(Clone&);};
BSPSysLODModifier* BSPSysLODModifier::FUN_1428c7b10(Clone& clone){Tag tag(0x3b);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);void* memory=DAT_1438cc980.FUN_141b0efd0(sizeof(BSPSysLODModifier),0,false);BSPSysLODModifier* result=memory?new(memory)BSPSysLODModifier:0;FUN_141c64e00(result,&clone);result->field30=field30;result->field34=field34;result->field38=field38;result->field3c=field3c;return result;}
}   // namespace f4m_1428c7b10

// @f4 0x1428c7e40
namespace f4m_1428c7e40 {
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
class NiPSysModifier : public NiObject {
protected:
    // NiPSysModifier::NiPSysModifier  // src: PC_PDB_2019 0x141c65180
    NiPSysModifier();
    uint8_t pad010[0x20];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class BSPSysLODModifier : public NiPSysModifier {
public:
    BSPSysLODModifier() : field030(1.0f), field034(1.0f), field038(1.0f), field03c(1.0f) {}
    static NiObject* CreateObject();

    float field030;  // src: reasoned (+0x30)
    float field034;  // src: reasoned (+0x34)
    float field038;  // src: reasoned (+0x38)
    float field03c;  // src: reasoned (+0x3c)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x1428c7e40
NiObject* BSPSysLODModifier::CreateObject()
{
    MemoryContextScope context(0x3B);
    void* memory = GetMemoryManager().FUN_141b0efd0(sizeof(BSPSysLODModifier), 0, false);
    if (memory) {
        return new (memory) BSPSysLODModifier;
    }
    return 0;
}
}   // namespace f4m_1428c7e40

// @f4 0x1428c7f00
namespace f4m_1428c7f00 {
struct Object;

class BSFixedString
{
public:
	BSFixedString(const char*);
	~BSFixedString();

	void* data;
};

struct Object
{
	void** pVtable;
	char pad08[0x28];
	float f30;
	float f34;
	float f38;
	float f3c;
};

extern void* DAT_14309d838[];
void FUN_141c651d0(Object*, const BSFixedString&, unsigned int);

Object* FUN_1428c7f00(Object* apThis, const char* apArg1, float afArg2, float afArg3, float afArg4, float afArg5)
{
	FUN_141c651d0(apThis, BSFixedString(apArg1), 1);
	apThis->f30 = afArg2;
	apThis->pVtable = DAT_14309d838;
	apThis->f34 = afArg3;
	apThis->f38 = afArg4;
	apThis->f3c = afArg5;
	return apThis;
}
}   // namespace f4m_1428c7f00
