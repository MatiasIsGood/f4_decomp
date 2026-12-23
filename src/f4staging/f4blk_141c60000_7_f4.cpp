// src/f4staging/f4blk_141c60000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x141c672f0
namespace f4m_141c672f0 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long DecRefCount() { long c = _InterlockedDecrement(&m_uiRefCount); if (c == 0) DeleteThis(); return c; }
    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject) { if (m_pObject) _InterlockedIncrement(&m_pObject->m_uiRefCount); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    T* m_pObject;
};

template <class T>
class NiTNewInterface
{
};

template <class T, class Allocator>
class NiTArray
{
public:
    virtual ~NiTArray();
    unsigned int Add(const T& element) throw();

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiAVObjectArray : public NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > >
{
};

template <class T>
class NiTPrimitiveArray
{
public:
    virtual ~NiTPrimitiveArray();
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiMeshPSysData
{
public:
    void AddToPool(unsigned int uiGeneration, NiPointer<NiAVObject> spObject);

    virtual void vf000();
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    unsigned long long unk78;
    unsigned long long unk80;
    unsigned long long unk88;
    unsigned long long unk90;
    unsigned long long unk98;
    unsigned long long unka0;
    unsigned long long unka8;
    unsigned long long unkb0;
    unsigned long long unkb8;
    NiTPrimitiveArray<NiAVObjectArray*> m_kPools;
};

// src: PC_PDB_2019 0x141c672f0
void NiMeshPSysData::AddToPool(unsigned int uiGeneration, NiPointer<NiAVObject> spObject)
{
    NiTPrimitiveArray<NiAVObjectArray*>& pools = m_kPools;
    if (uiGeneration >= pools.m_usSize)
        return;
    NiAVObjectArray* pool = pools.m_pBase[uiGeneration];
    if (pool && pool->m_usSize < pool->m_usMaxSize)
        pool->Add(spObject);
}
}   // namespace f4m_141c672f0

// @f4 0x141c67540
namespace f4m_141c67540 {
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
class NiTimeController : public NiObject {
public:
    NiTimeController();
public:
    void CopyMembers(NiTimeController* clone, NiCloningProcess& process);
    unsigned char beforeTime[12];
    float lowKeyTime, highKeyTime;
    unsigned char rest[36];
};
class NiPSysUpdateCtlr : public NiTimeController {
public:
    NiPSysUpdateCtlr() { lowKeyTime = 0.0f; highKeyTime = 0.0f; }
    virtual ~NiPSysUpdateCtlr();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    static void* operator new(size_t n) { return MemoryManager::GetSingleton()->Allocate(n,0,false); }
    
};
static_assert(sizeof(NiPSysUpdateCtlr) == 72, "class layout");
// src: PC_PDB_2019 0x141c67540
NiObject* NiPSysUpdateCtlr::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContext context(62);
    NiPSysUpdateCtlr* clone = new NiPSysUpdateCtlr;
    CopyMembers(clone,kCloning);
    return clone;
}
}   // namespace f4m_141c67540

// @f4 0x141c67670
namespace f4m_141c67670 {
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
class NiTimeController : public NiObject {
public:
    // NiTimeController::NiTimeController  // src: PC_PDB_2019 0x141ba68d0
    NiTimeController();
    uint8_t pad010[0x8];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class NiPSysUpdateCtlr : public NiTimeController {
public:
    NiPSysUpdateCtlr() : field01c(0), field020(0.0f) {}
    static NiObject* CreateObject();

    uint32_t unk018;  // src: reasoned (not set by the constructor)
    uint32_t field01c;  // src: reasoned (+0x1c)
    float field020;  // src: reasoned (+0x20)
    uint32_t unk024;  // src: reasoned (not set by the constructor)
    uint64_t unk028;  // src: reasoned (not set by the constructor)
    uint64_t unk030;  // src: reasoned (not set by the constructor)
    uint64_t unk038;  // src: reasoned (not set by the constructor)
    uint64_t unk040;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c67670
NiObject* NiPSysUpdateCtlr::CreateObject()
{
    MemoryContextScope context(0x3E);
    void* memory = GetMemoryManager().FUN_141b0efd0(sizeof(NiPSysUpdateCtlr), 0, false);
    if (memory) {
        return new (memory) NiPSysUpdateCtlr;
    }
    return 0;
}
}   // namespace f4m_141c67670

// @f4 0x141c67f70
namespace f4m_141c67f70 {
struct Object {
    void* vtable;
};

extern __declspec(thread) int DAT_146a8c9c0;
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142e28208;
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
Object* FUN_141c67f70()
{
    AllocationTagScope scope(0x3e);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Object* object = static_cast<Object*>(FUN_141b0efd0(&DAT_1438cc980, 0x60, 0, false));    Object* result = 0;
    if (object) {
        FUN_141c80240(object);
        object->vtable = &DAT_142e28208;
        result = object;
    }
    return result;
}
}   // namespace f4m_141c67f70
