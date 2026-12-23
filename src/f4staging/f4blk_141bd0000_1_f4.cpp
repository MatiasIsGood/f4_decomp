// src/f4staging/f4blk_141bd0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <new>
#include <stddef.h>

// @f4 0x141bd1270
namespace f4m_141bd1270 {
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

enum MEM_CONTEXT : int
{
    kExtraData = 0x3c
};

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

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

class NiExtraData : public NiObject
{
public:
    __declspec(nothrow) NiExtraData();
    void CopyMembers(NiExtraData* clone, NiCloningProcess& kCloning);

private:
    char extraData[8];
};

class NiFloatExtraData : public NiExtraData
{
public:
    NiFloatExtraData() : m_fValue(0.0f) {}
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    float m_fValue;
};

// src: PC_PDB_2019 0x141bd1270
NiObject* NiFloatExtraData::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kExtraData);
    NiFloatExtraData* clone = new NiFloatExtraData;
    CopyMembers(clone, kCloning);
    clone->m_fValue = m_fValue;
    return clone;
}
}   // namespace f4m_141bd1270

// @f4 0x141bd1460
namespace f4m_141bd1460 {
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
class NiFloatExtraData : public NiExtraData {
public:
    NiFloatExtraData() : field018(0.0f) {}
    static NiObject* CreateObject();

    float field018;  // src: reasoned (+0x18)
    uint32_t unk01c;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141bd1460
NiObject* NiFloatExtraData::CreateObject()
{
    MemoryContextScope context(0x3C);
    void* memory = GetMemoryManager().FUN_141b0efd0(sizeof(NiFloatExtraData), 0, false);
    if (memory) {
        return new (memory) NiFloatExtraData;
    }
    return 0;
}
}   // namespace f4m_141bd1460

// @f4 0x141bd15d0
namespace f4m_141bd15d0 {
extern __declspec(thread) int DAT_146a8c9c0;
struct Context { int previous;Context(int value):previous(DAT_146a8c9c0){DAT_146a8c9c0=value;}~Context(){DAT_146a8c9c0=previous;} };

extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
extern void* DAT_142e1a008[];
struct Base_FUN_141b965e0 {void** vtable;char fields[0x10];Base_FUN_141b965e0();};
struct Object:Base_FUN_141b965e0 {unsigned count;void* data;Object(){data=0;vtable=DAT_142e1a008;count=0;}static void* operator new(size_t n){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);return DAT_1438cc980.FUN_141b0efd0(n,0,false);}void FUN_141bd16b0(Object*,void*);Object* FUN_141bd15d0(void*);};
Object* Object::FUN_141bd15d0(void* args){Context context(0x3c);Object* result=new Object;FUN_141bd16b0(result,args);return result;}
}   // namespace f4m_141bd15d0

// @f4 0x141bd1fa0
namespace f4m_141bd1fa0 {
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
class NiFogProperty : public NiObject {
public:
    // NiFogProperty::NiFogProperty  // src: modding community (Buffout 4 PDB)
    NiFogProperty* FUN_141bd21b0();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* NiFogProperty::CreateObject()
{
    MemoryContextScope context(59);
    void* memory = GetMemoryManager().FUN_141b0efd0(0x48, 0, false);  // sizeof(NiFogProperty)
    if (memory) {
        return static_cast<NiFogProperty*>(memory)->FUN_141bd21b0();
    }
    return 0;
}
}   // namespace f4m_141bd1fa0
