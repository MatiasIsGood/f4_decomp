// src/f4staging/f4blk_141c70000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "NiRefObject.h"

// @f4 0x141c751a0
namespace f4m_141c751a0 {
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
    NiPoint3(const NiPoint3& kPoint) : x(kPoint.x), y(kPoint.y), z(kPoint.z) {}

    float x;
    float y;
    float z;
};

class NiPlane
{
public:
    NiPoint3 m_kNormal;
    float m_fConstant;
};

class __declspec(align(16)) NiPoint4
{
public:
    float x, y, z, w; // field names are guesses
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// The points (1, 0, 0) and (0, 1, 0) in .data; likely the unit X and Y axis constants (guess).
extern const NiPoint3 DAT_1438487a0;
extern const NiPoint3 DAT_1438487b0;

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
class NiAVObject;
class NiPSysSpawnModifier;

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

// Layout from the NiPSysCollider constructor (0x141c812b0) and CopyMembers (0x141c80c40); field names unknown.
class NiPSysCollider : public NiObject
{
public:
    void CopyMembers(NiPSysCollider* pkDest, NiCloningProcess& kCloning);

protected:
    float fUnknown10;                   // meaning unknown
    bool bUnknown14;                    // meaning unknown
    bool bUnknown15;                    // meaning unknown
    NiPSysSpawnModifier* pUnknown18;    // meaning unknown
    float fUnknown20;                   // meaning unknown
    float fUnknown24;                   // meaning unknown
    float fUnknown28;                   // meaning unknown
    unsigned int uiUnknown2C;           // meaning unknown
    void* pUnknown30;                   // meaning unknown
    NiPSysCollider* pUnknown38;         // meaning unknown (a reference-counted pointer)
};

class NiPSysPlanarCollider : public NiPSysCollider
{
public:
    NiPSysPlanarCollider(float fBounce, bool bSpawnOnCollide, bool bDieOnCollide,
        NiPSysSpawnModifier* pkSpawnModifier, NiAVObject* pkColliderObj, float fWidth, float fHeight,
        NiPoint3 kXAxis, NiPoint3 kYAxis);
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    // Holds 16-byte aligned transforms, so it is allocated aligned.
    static void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 16, true);
    }

    NiAVObject* m_pkColliderObj;
    float m_fWidth;
    float m_fHeight;
    NiPoint3 m_kXAxis;
    NiPoint3 m_kYAxis;
    float m_fHalfSqScaledWidth;
    float m_fHalfSqScaledHeight;
    NiPlane m_kPlane;
    NiPoint3 m_kPosition;
    NiMatrix3 m_kRotation;
    NiTransform m_kLastColliderTransform;
    NiTransform m_kLastPSysTransform;
};

// src: PC_PDB_2019 0x141c751a0
NiObject* NiPSysPlanarCollider::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x3e), false, 0, 0);
    NiPSysPlanarCollider* pkClone =
        new NiPSysPlanarCollider(1.0f, false, false, 0, 0, 1.0f, 1.0f, DAT_1438487a0, DAT_1438487b0);
    CopyMembers(pkClone, kCloning);
    pkClone->m_fWidth = m_fWidth;
    pkClone->m_fHeight = m_fHeight;
    pkClone->m_kXAxis = m_kXAxis;
    pkClone->m_kYAxis = m_kYAxis;
    return pkClone;
}
}   // namespace f4m_141c751a0

// @f4 0x141c755e0
namespace f4m_141c755e0 {
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* storage, unsigned int* state);

public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

enum MEM_CONTEXT { kParticleSystemContext = 0x3e };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

class NiPoint3 {
public:
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
    float x, y, z;
};

extern const NiPoint3 DAT_1438487a0; // NiPoint3::UNIT_X
extern const NiPoint3 DAT_1438487b0; // NiPoint3::UNIT_Y

class NiPSysSpawnModifier;
class NiAVObject;

class NiObject : public NiRefObject {};

class NiPSysCollider : public NiObject {
private:
    unsigned char colliderState[0x30];
};

class __declspec(align(16)) NiPSysPlanarCollider : public NiPSysCollider {
public:
    NiPSysPlanarCollider(float bounce, bool spawnOnCollide, bool dieOnCollide, NiPSysSpawnModifier* spawnModifier,
        NiAVObject* colliderObject, float width, float height, NiPoint3 xAxis, NiPoint3 yAxis);

    static void* operator new(size_t size) throw()
    {
        return MemoryManager::GetSingleton().Allocate(size, 16, true);
    }
    static void operator delete(void* storage);

    static NiObject* CreateObject();

private:
    NiAVObject* m_pkColliderObj;
    float m_fWidth;
    float m_fHeight;
    NiPoint3 m_kXAxis;
    NiPoint3 m_kYAxis;
    unsigned char resolveState[0xd8];
};

static_assert(sizeof(NiPSysPlanarCollider) == 0x140, "NiPSysPlanarCollider layout");

// src: PC_PDB_2019 0x141c755e0
NiObject* NiPSysPlanarCollider::CreateObject()
{
    AutoMemContext context(kParticleSystemContext, false, __FILE__, __LINE__);
    return new NiPSysPlanarCollider(1.0f, false, false, nullptr, nullptr, 1.0f, 1.0f,
        DAT_1438487a0, DAT_1438487b0);
}
}   // namespace f4m_141c755e0
