#include "f4_common.h"
#include "Setting.h"

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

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
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};

inline void* operator new(size_t auiSize)
{
    return MemoryManager::Instance().Allocate(auiSize, 0, false);
}

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf(); // inferred name

    long uiRefCount;
};

class NiNode;
class NiRTTI;
class BSGeometry;
class NiSwitchNode;
class BSFadeNode;
class NiCloningProcess;

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual class BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    // Intervening virtual entries in the NiObject interface (not used here).
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    void CopyMembers(NiObject* pkDest, NiCloningProcess& kCloning);

protected:
    NiObject();
};

class NiBSplineData;
class NiBSplineBasisData;

class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& point) { x = point.x; y = point.y; z = point.z; return *this; }
    float x;
    float y;
    float z;
};

// 32-byte transform value; member names are not known here.
class NiQuatTransform
{
public:
    NiPoint3 kUnknown00; // meaning unknown
    float fUnknown0C; // meaning unknown
    float fUnknown10; // meaning unknown
    float fUnknown14; // meaning unknown
    float fUnknown18; // meaning unknown
    float fUnknown1C; // meaning unknown
};

class NiBSplineInterpolator : public NiObject
{
public:
    void CopyMembers(NiBSplineInterpolator* pkDest, NiCloningProcess& kCloning);

    unsigned long long uiUnknown10; // meaning unknown
    unsigned long long uiUnknown18; // meaning unknown
    unsigned long long uiUnknown20; // meaning unknown
    unsigned long long uiUnknown28; // meaning unknown
};

class NiBSplineTransformInterpolator : public NiBSplineInterpolator
{
public:
    NiBSplineTransformInterpolator(NiBSplineData* pkData, unsigned int kTransCPHandle, unsigned int kRotCPHandle,
                                   unsigned int kScaleCPHandle, NiBSplineBasisData* pkBasisData);
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    NiQuatTransform m_kTransformValue;
    unsigned int m_kTransCPHandle;
    unsigned int m_kRotCPHandle;
    unsigned int m_kScaleCPHandle;
};

// src: PC_PDB_2019 0x141c39280
NiObject* NiBSplineTransformInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x74), false, 0, 0);
    NiBSplineTransformInterpolator* pkClone = new NiBSplineTransformInterpolator(0, 0xffff, 0xffff, 0xffff, 0);
    CopyMembers(pkClone, kCloning);
    pkClone->m_kTransformValue = m_kTransformValue;
    pkClone->m_kTransCPHandle = m_kTransCPHandle;
    pkClone->m_kRotCPHandle = m_kRotCPHandle;
    pkClone->m_kScaleCPHandle = m_kScaleCPHandle;
    return pkClone;
}
