// src/f4staging/f4blk_142970000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1429763f0
namespace f4m_1429763f0 {
void NiFree(void* apMemory);

// src: Gamebryo (NiString: a reference-counted string; its StringData header sits before the characters)
class NiString
{
public:
    typedef char* StringHandle;

    struct StringData
    {
        size_t m_cbBufferSize;   // 0x00
        size_t m_RefCount;       // 0x08
        size_t m_cbStringLength; // 0x10
    };

    NiString(const NiString& arString);
    ~NiString() { DecRefCount(m_kHandle); }

    __declspec(noalias) bool ToBool(bool& abValue);

protected:
    static StringData* GetRealBufferStart(const StringHandle& akHandle) { return reinterpret_cast<StringData*>(akHandle - sizeof(StringData)); }

    static void Deallocate(StringHandle& akHandle)
    {
        if (akHandle)
        {
            NiFree(GetRealBufferStart(akHandle));
            akHandle = 0;
        }
    }

    static void DecRefCount(StringHandle& akHandle)
    {
        if (!akHandle)
            return;
        StringData* pData = GetRealBufferStart(akHandle);
        _InterlockedDecrement64(reinterpret_cast<__int64*>(&pData->m_RefCount));
        if (pData->m_RefCount == 0)
            Deallocate(akHandle);
        akHandle = 0;
    }

    StringHandle m_kHandle;
};

// Whether the string reads as true.
// src: PC_PDB_2019 0x1429763f0
bool IsTrue(NiString strStr)
{
    bool bValue = false;
    if (strStr.ToBool(bValue))
        return bValue;
    return false;
}
}   // namespace f4m_1429763f0

// @f4 0x142976510
namespace f4m_142976510 {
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
    kCamera = 0x3b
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
        return MemoryManager::Instance().Allocate(size, 0x10, true);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, true);
    }
};

class NiCloningProcess;

class BSGeometry : public NiObject
{
public:
    __declspec(nothrow) BSGeometry();

protected:
    unsigned char m_padding[344 - 16];
    unsigned char ucType;

private:
    unsigned char m_tail[352 - 345];
};

class BSLines : public BSGeometry
{
public:
    BSLines() : usLineCount(0), usVertexCount(0)
    {
        ucType = 0xc;
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(BSLines* clone, NiCloningProcess& kCloning);

private:
    unsigned short usLineCount;
    unsigned short usVertexCount;
    unsigned char m_padding[12];
};

static_assert(sizeof(BSLines) == 368, "layout");

// src: PC_PDB_2019 0x142976510
NiObject* BSLines::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kCamera);
    BSLines* clone = new BSLines;
    CopyMembers(clone, kCloning);
    return clone;
}
}   // namespace f4m_142976510

// @f4 0x142976810
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142976810 {
#define BSTARRAY_SPECIAL_MEMBERS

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

class __declspec(align(16)) NiAVObject : public NiObject
{
public:
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0x10, true); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, true); }
};

// The game builds its lock members with BSSpinLock() : owningThread(0), lockCount(0) {}, a constructor the shared
// header does not declare yet; this member type does the same.
struct InitializedSpinLock : BSSpinLock
{
    InitializedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

class BSLines : public NiAVObject
{
public:
    BSLines();
    char cUnk10[0x148];
    unsigned char cGeometryType;   // +0x158
    char cUnk159[0x17];
};

class BSDynamicLines : public BSLines
{
public:
    BSDynamicLines() : uiUnk170(0), pUnk180(0) { cGeometryType = 0xD; }
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    void CopyMembers(BSDynamicLines* apDest, NiCloningProcess& arCloning);
    unsigned int uiUnk170;
    InitializedSpinLock kLock;      // +0x174
    void* pUnk180;
};

// src: PC_PDB_2019 0x142976810
NiObject* BSDynamicLines::CreateClone(NiCloningProcess& arCloning)
{
    MemoryContextScope kContext(0x3B);
    BSDynamicLines* pkClone = new BSDynamicLines;
    CopyMembers(pkClone, arCloning);
    return pkClone;
}
}   // namespace f4m_142976810
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142976b70
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142976b70 {
#define BSTARRAY_SPECIAL_MEMBERS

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

class __declspec(align(16)) NiAVObject : public NiObject
{
public:
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0x10, true); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, true); }
};

// The game builds its lock members with BSSpinLock() : owningThread(0), lockCount(0) {}, a constructor the shared
// header does not declare yet; this member type does the same.
struct InitializedSpinLock : BSSpinLock
{
    InitializedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

class BSLines : public NiAVObject
{
public:
    BSLines();
    char cUnk10[0x148];
    unsigned char cGeometryType;   // +0x158
    char cUnk159[0x17];
};

class BSDynamicLines : public BSLines
{
public:
    BSDynamicLines() : uiUnk170(0), pUnk180(0) { cGeometryType = 0xD; }
    static NiObject* CreateObject();
    unsigned int uiUnk170;
    InitializedSpinLock kLock;      // +0x174
    void* pUnk180;
};

// src: PC_PDB_2019 0x142976b70
NiObject* BSDynamicLines::CreateObject()
{
    MemoryContextScope kContext(0x3B);
    return new BSDynamicLines;
}
}   // namespace f4m_142976b70
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
