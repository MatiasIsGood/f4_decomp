// src/f4staging/f4blk_141c60000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// @f4 0x141c6d0d0
namespace f4m_141c6d0d0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

void FUN_141b0f450(void* manager, int* state) throw();

struct ScopedMemoryContext_141c6d0d0
{
    explicit ScopedMemoryContext_141c6d0d0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141c6d0d0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiCloningProcess;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

class NiObject : public NiRefObject
{
public:
    virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
};

class NiPSysCollider : public NiObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(T* pObject)
    {
        T* pOld = m_pObject;
        if (pOld != pObject)
        {
            if (pObject)
                _InterlockedIncrement(&pObject->m_uiRefCount);
            m_pObject = pObject;
            if (pOld)
            {
                if (AtomicDecrement(&pOld->m_uiRefCount) == 0)
                    pOld->DeleteThis();
            }
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiPSysModifier_FUN_141c65180 : public NiObject
{
public:
    NiPSysModifier_FUN_141c65180() throw();
    void FUN_141c64e00(NiPSysModifier_FUN_141c65180* clone, NiCloningProcess& cloning) throw();   // CopyMembers

    char data[0x30 - 0x10];
};

class NiPSysColliderManager : public NiPSysModifier_FUN_141c65180
{
public:
    NiPSysColliderManager() throw() { m_spColliders.m_pObject = 0; }

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    NiPointer<NiPSysCollider> m_spColliders;     // 0x30
};

// src: PC_PDB_2019 0x141c6d0d0
NiObject* NiPSysColliderManager::CreateClone(NiCloningProcess& kCloning)
{
    ScopedMemoryContext_141c6d0d0 context(0x3e);
    NiPSysColliderManager* pClone = new NiPSysColliderManager;
    FUN_141c64e00(pClone, kCloning);
    if (m_spColliders)
        pClone->m_spColliders = (NiPSysCollider*)m_spColliders->CreateClone(kCloning);
    return pClone;
}
}   // namespace f4m_141c6d0d0

// @f4 0x141c6dc20
namespace f4m_141c6dc20 {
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
class NiPSysColorModifier : public NiPSysModifier {
public:
    NiPSysColorModifier() : field030(0), field038(0), field03c(0.0f) {}
    static NiObject* CreateObject();

    void* field030;  // src: reasoned (+0x30)
    uint32_t field038;  // src: reasoned (+0x38)
    float field03c;  // src: reasoned (+0x3c)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c6dc20
NiObject* NiPSysColorModifier::CreateObject()
{
    MemoryContextScope context(0x3E);
    void* memory = GetMemoryManager().FUN_141b0efd0(sizeof(NiPSysColorModifier), 0, false);
    if (memory) {
        return new (memory) NiPSysColorModifier;
    }
    return 0;
}
}   // namespace f4m_141c6dc20
