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

class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& kPoint)
    {
        x = kPoint.x;
        y = kPoint.y;
        z = kPoint.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// The point (1, 0, 0) in .data; likely the unit X axis constant (guess).
extern const NiPoint3 DAT_1438487a0;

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
};

class BSStringPool
{
public:
    struct Entry;
};

class BSFixedString
{
    BSStringPool::Entry* pData;
};
class NiParticleSystem;

class NiPSysModifier : public NiObject
{
public:
    void CopyMembers(NiPSysModifier* pkDest, NiCloningProcess& kCloning);

protected:
    NiPSysModifier();

    BSFixedString m_kName;
    unsigned int m_uiOrder;
    NiParticleSystem* m_pkTarget;
    bool m_bActive;
};

class NiPSysRotationModifier : public NiPSysModifier
{
public:
    NiPSysRotationModifier()
        : m_fInitialRotSpeed(0.0f), m_fInitialRotSpeedVar(0.0f), m_fInitialRotAngle(0.0f),
          m_fInitialRotAngleVar(0.0f)
    {
        m_kInitialAxis = DAT_1438487a0;
        m_bRandomInitialAxis = true;
        m_bRandomRotSpeedSign = false;
    }
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    float m_fInitialRotSpeed;
    float m_fInitialRotSpeedVar;
    float m_fInitialRotAngle;
    float m_fInitialRotAngleVar;
    NiPoint3 m_kInitialAxis;
    bool m_bRandomInitialAxis;
    bool m_bRandomRotSpeedSign;
};

// src: PC_PDB_2019 0x141c77f90
NiObject* NiPSysRotationModifier::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x3e), false, 0, 0);
    NiPSysRotationModifier* pkClone = new NiPSysRotationModifier;
    CopyMembers(pkClone, kCloning);
    pkClone->m_fInitialRotSpeed = m_fInitialRotSpeed;
    pkClone->m_fInitialRotSpeedVar = m_fInitialRotSpeedVar;
    pkClone->m_bRandomRotSpeedSign = m_bRandomRotSpeedSign;
    pkClone->m_fInitialRotAngle = m_fInitialRotAngle;
    pkClone->m_fInitialRotAngleVar = m_fInitialRotAngleVar;
    pkClone->m_bRandomInitialAxis = m_bRandomInitialAxis;
    pkClone->m_kInitialAxis = m_kInitialAxis;
    return pkClone;
}
