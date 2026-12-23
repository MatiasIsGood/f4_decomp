// src/f4staging/f4blk_141c30000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x141c3d1d0
namespace f4m_141c3d1d0 {
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
// MemoryManager::UpdateInitState (protected static in the game)
void FUN_141b0f450(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// Sets the thread's memory context for the allocations made while it is in scope.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

class NiCloningProcess;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    NiPointer& operator=(const NiPointer& arPointer)
    {
        T* pOld = m_pObject;
        T* pNew = arPointer.m_pObject;
        if (pOld != pNew)
        {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

class NiObject : public NiRefObject
{
public:
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
};

class NiAVObject;

// A pointer member whose default constructor clears it.
struct ObjectPointer
{
    ObjectPointer() : pObject(0) {}
    NiAVObject* pObject;
};

class NiTimeController : public NiObject
{
public:
    NiTimeController();
    void CopyMembers(NiTimeController* apDest, NiCloningProcess& arCloning);
    void SetComputeScaledTime(bool abCompute)
    {
        if (abCompute)
            m_uFlags |= 0x40;
        else
            m_uFlags &= ~0x40;
    }
    unsigned short m_uFlags;
    char cUnk12[0x36];
};

class NiLookAtController : public NiTimeController
{
public:
    NiLookAtController() : m_uLookAtFlags(0)
    {
        SetFlip(false);
        SetAxis(0);
        SetComputeScaledTime(false);
    }
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    bool GetFlip() const { return (m_uLookAtFlags & 1) != 0; }
    void SetFlip(bool abFlip)
    {
        if (abFlip)
            m_uLookAtFlags |= 1;
        else
            m_uLookAtFlags &= ~1;
    }
    unsigned short GetAxis() const { return (m_uLookAtFlags & 6) >> 1; }
    void SetAxis(unsigned short ausAxis) { m_uLookAtFlags = (m_uLookAtFlags & ~6) | (ausAxis << 1); }
    void CopyMembers(NiLookAtController* apDest, NiCloningProcess& arCloning)
    {
        NiTimeController::CopyMembers(apDest, arCloning);
        apDest->m_uLookAtFlags = m_uLookAtFlags;
        apDest->SetFlip(GetFlip());
        apDest->SetAxis(GetAxis());
        apDest->m_pkLookAt = m_pkLookAt;
    }
    unsigned short m_uLookAtFlags;
    ObjectPointer m_pkLookAt;
};

// src: PC_PDB_2019 0x141c3d1d0
NiObject* NiLookAtController::CreateClone(NiCloningProcess& arCloning)
{
    MemoryContextScope kContext(0x74);
    NiLookAtController* pkClone = new NiLookAtController;
    CopyMembers(pkClone, arCloning);
    return pkClone;
}
}   // namespace f4m_141c3d1d0

// @f4 0x141c3dfe0
namespace f4m_141c3dfe0 {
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
class NiAVObject;

class NiLookAtInterpolator : public NiObject
{
public:
    enum Axis
    {
        AXIS_X = 0,
        AXIS_Y,
        AXIS_Z
    };

    __declspec(nothrow) NiLookAtInterpolator(NiAVObject* target = 0, Axis axis = AXIS_X, bool look = false);
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(NiLookAtInterpolator* clone, NiCloningProcess& kCloning);

private:
    char interpolatorData[0x58];
};

// src: PC_PDB_2019 0x141c3dfe0
NiObject* NiLookAtInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kAnimationController);
    NiLookAtInterpolator* clone = new NiLookAtInterpolator;
    CopyMembers(clone, kCloning);
    return clone;
}
}   // namespace f4m_141c3dfe0
