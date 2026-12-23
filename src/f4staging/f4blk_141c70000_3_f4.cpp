// src/f4staging/f4blk_141c70000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x141c73640
namespace f4m_141c73640 {
struct Object {
    void* vtable;
};

extern __declspec(thread) int DAT_146a8c9c0;
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142e2ae38;
void FUN_141b0f450(char* manager, int* state);
void* FUN_141b0efd0(char* manager, size_t size, unsigned int alignment, bool aligned);
void FUN_141c80240(Object* object);

// Sets the thread allocation tag for the scope and restores it on exit.
struct AllocationTagScope {
    int previous;
    AllocationTagScope(int tag) { previous = DAT_146a8c9c0; DAT_146a8c9c0 = tag; }
    ~AllocationTagScope() { DAT_146a8c9c0 = previous; }
};

// Allocates and constructs an object under a temporary allocation tag.
Object* FUN_141c73640()
{
    AllocationTagScope scope(0x3e);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Object* object = static_cast<Object*>(FUN_141b0efd0(&DAT_1438cc980, 0x60, 0, false));    Object* result = 0;
    if (object) {
        FUN_141c80240(object);
        object->vtable = &DAT_142e2ae38;
        result = object;
    }
    return result;
}
}   // namespace f4m_141c73640

// @f4 0x141c738c0
namespace f4m_141c738c0 {
extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;void FUN_141b0f450(MemoryManager*,int*);
extern __declspec(thread) unsigned int DAT_146a8c9c0;
struct TagScope {unsigned old;TagScope(unsigned tag):old(DAT_146a8c9c0){DAT_146a8c9c0=tag;}~TagScope(){DAT_146a8c9c0=old;}};
struct Clone;
struct UnknownBase_FUN_141c65180 {virtual void slot0();
int field8;
int fieldc;
int field10;
int field14;
int field18;
int field1c;
int field20;
int field24;
int field28;
int field2c;
UnknownBase_FUN_141c65180() throw();void FUN_141c64e00(UnknownBase_FUN_141c65180*,Clone*);};
struct NiPSysGrowFadeModifier: UnknownBase_FUN_141c65180 {virtual void slot0();float a;short b;float c;short d;float e;
 NiPSysGrowFadeModifier() throw():a(0),b(0),c(0),d(0),e(0){}
 UnknownBase_FUN_141c65180* FUN_141c738c0(Clone*);
};
UnknownBase_FUN_141c65180* NiPSysGrowFadeModifier::FUN_141c738c0(Clone* clone){
 TagScope scope(0x3e);
 if(DAT_1438cce00!=2)FUN_141b0f450(&DAT_1438cc980,&DAT_1438cce00);
 void* memory=DAT_1438cc980.Allocate(sizeof(NiPSysGrowFadeModifier),0,false);
 NiPSysGrowFadeModifier* p=memory?new(memory)NiPSysGrowFadeModifier:0;
 FUN_141c64e00(p,clone);
 p->a=a;p->b=b;p->c=c;p->d=d;p->e=e;
 return p;
}
}   // namespace f4m_141c738c0

// @f4 0x141c73c40
namespace f4m_141c73c40 {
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
class NiPSysGrowFadeModifier : public NiPSysModifier {
public:
    NiPSysGrowFadeModifier() : field030(0), field034(0), field038(0), field03c(0), field040(0.0f) {}
    static NiObject* CreateObject();

    uint32_t field030;  // src: reasoned (+0x30)
    uint16_t field034;  // src: reasoned (+0x34)
    uint8_t unk036;  // src: reasoned (not set by the constructor)
    uint8_t unk037;  // src: reasoned (not set by the constructor)
    uint32_t field038;  // src: reasoned (+0x38)
    uint16_t field03c;  // src: reasoned (+0x3c)
    uint8_t unk03e;  // src: reasoned (not set by the constructor)
    uint8_t unk03f;  // src: reasoned (not set by the constructor)
    float field040;  // src: reasoned (+0x40)
    uint32_t unk044;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c73c40
NiObject* NiPSysGrowFadeModifier::CreateObject()
{
    MemoryContextScope context(0x3E);
    void* memory = GetMemoryManager().FUN_141b0efd0(sizeof(NiPSysGrowFadeModifier), 0, false);
    if (memory) {
        return new (memory) NiPSysGrowFadeModifier;
    }
    return 0;
}
}   // namespace f4m_141c73c40

// @f4 0x141c73d00
namespace f4m_141c73d00 {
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
	unsigned short u34;
	char pad36[0x2];
	float f38;
	unsigned short u3c;
	char pad3e[0x2];
	float f40;
};

extern void* DAT_142e2b078[];
void FUN_141c651d0(Object*, const BSFixedString&, unsigned int);

Object* FUN_141c73d00(Object* apThis, const char* apArg1, float afArg2, unsigned short auiArg3, float afArg4, unsigned short auiArg5, float afArg6)
{
	FUN_141c651d0(apThis, BSFixedString(apArg1), 0xbb8);
	apThis->u34 = (unsigned short)((unsigned short)auiArg3);
	apThis->f30 = afArg2;
	apThis->f38 = afArg4;
	apThis->pVtable = DAT_142e2b078;
	apThis->f40 = afArg6;
	apThis->u3c = (unsigned short)((unsigned short)auiArg5);
	return apThis;
}
}   // namespace f4m_141c73d00
