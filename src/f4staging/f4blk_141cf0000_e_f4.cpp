// src/f4staging/f4blk_141cf0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x141cfe190
namespace f4m_141cfe190 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

void FUN_141b0f450(void* manager, int* state) throw();

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct ScopedMemoryContext_141cfe190
{
    explicit ScopedMemoryContext_141cfe190(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141cfe190() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class NiCloningProcess;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;     // 0x08
};

class NiObject : public NiRefObject
{
public:
    virtual NiObject* v2();
};

class NiPSysModifier : public NiObject
{
public:
    virtual ~NiPSysModifier() throw();
    virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
    virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22();
    virtual void v23(); virtual void v24(); virtual void v25();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    void CopyMembers(NiPSysModifier* kDest, NiCloningProcess& kCloning) throw();

protected:
    NiPSysModifier() throw();

    char pad10[0x30 - 0x10];
};

// src: RTTI
class BSPSysScaleModifier : public NiPSysModifier
{
public:
    BSPSysScaleModifier() throw() {}
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }

    struct CurvePtr
    {
        CurvePtr() throw() : p(0) {}
        NiRefObject* p;
    };
    CurvePtr curve;             // 0x30
};

// src: PC_PDB_2019 0x141cfe190
NiObject* BSPSysScaleModifier::CreateClone(NiCloningProcess& kCloning)
{
    ScopedMemoryContext_141cfe190 context(0x3b);
    BSPSysScaleModifier* clone = new BSPSysScaleModifier;
    CopyMembers(clone, kCloning);
    NiRefObject* old = clone->curve.p;
    NiRefObject* incoming = curve.p;
    if (old != incoming)
    {
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        clone->curve.p = incoming;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
    return clone;
}
}   // namespace f4m_141cfe190

// @f4 0x141cfe850
namespace f4m_141cfe850 {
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
    kAnimationController = 0x74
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

class NiTimeController : public NiObject
{
private:
    char controllerState[56];
};

struct NiQuaternion
{
    float w, x, y, z;
};

class BSLagBoneController : public NiTimeController
{
public:
    __declspec(nothrow) BSLagBoneController();
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    void CopyMembers(BSLagBoneController* clone, NiCloningProcess& arCloneData);

private:
    NiQuaternion LocalRotation;
    NiPoint3 LocalPosition;
    float fLinVelocity;
    float fRotVelocity;
    float fMaxDistance;
};

// src: PC_PDB_2019 0x141cfe850
NiObject* BSLagBoneController::CreateClone(NiCloningProcess& arCloneData)
{
    AutoMemContext context(kAnimationController);
    BSLagBoneController* clone = new BSLagBoneController;
    CopyMembers(clone, arCloneData);
    return clone;
}
}   // namespace f4m_141cfe850

// @f4 0x141cfec00
namespace f4m_141cfec00 {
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
class BSLagBoneController : public NiObject {
public:
    // BSLagBoneController::BSLagBoneController  // src: modding community (Buffout 4 PDB)
    BSLagBoneController* FUN_141cfec90();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* BSLagBoneController::CreateObject()
{
    MemoryContextScope context(116);
    void* memory = GetMemoryManager().FUN_141b0efd0(0x70, 0, false);  // sizeof(BSLagBoneController)
    if (memory) {
        return static_cast<BSLagBoneController*>(memory)->FUN_141cfec90();
    }
    return 0;
}
}   // namespace f4m_141cfec00
