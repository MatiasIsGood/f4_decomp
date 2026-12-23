// src/f4staging/f4blk_1401b0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <new>
#include "Setting.h"
#include <intrin.h>

// @f4 0x1401bc060
namespace f4m_1401bc060 {
// src: PC_PDB_2019 0x1401bc060

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern float DAT_1436d96b8;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

template <class T> class NiPointer
{
public:
    NiPointer(T* p = 0) : m_pObject(p) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    T* m_pObject;
};

class BSFadeNode : public NiRefObject {};
class NiColorA
{
public:
    float r, g, b, a;
};

class BGSPrimitive
{
public:
    enum PRIMITIVE_TYPE { NONE = 0, PLANE = 1, BOX = 2, SPHERE = 3, LINE = 4 };

    BGSPrimitive(PRIMITIVE_TYPE aeType) : eType(aeType), spNode(0) {}

    virtual ~BGSPrimitive();
    virtual void SetColor(const NiColorA& aColor);
    virtual void SetRadii(const NiPoint3& aRadii);

    static class BGSPrimitiveLine* CreateLine(float fLength, const NiColorA& aColor);

    PRIMITIVE_TYPE eType;
    NiPoint3 Radii;
    NiPointer<BSFadeNode> spNode;
};

class BGSPrimitiveBox : public BGSPrimitive
{
public:
    BGSPrimitiveBox(PRIMITIVE_TYPE aeType) : BGSPrimitive(aeType) {}
};

class BGSPrimitiveLine : public BGSPrimitiveBox
{
public:
    BGSPrimitiveLine() : BGSPrimitiveBox(BOX) { eType = LINE; }

    void* operator new(size_t uiSize)
    {
        MemoryManager& rMgr = MemoryManager::Instance();
        return rMgr.Allocate(uiSize, 0, false);
    }
};

// src: PC_PDB_2019 0x1401bc060
BGSPrimitiveLine* BGSPrimitive::CreateLine(float fLength, const NiColorA& aColor)
{
    MemoryContextScope kScope(0x1d);
    BGSPrimitiveLine* pLine = new BGSPrimitiveLine();
    NiPoint3 Radii;
    Radii.x = fLength;
    Radii.y = DAT_1436d96b8;
    Radii.z = DAT_1436d96b8;
    pLine->eType = LINE;
    pLine->SetRadii(Radii);
    pLine->SetColor(aColor);
    return pLine;
}
}   // namespace f4m_1401bc060

// @f4 0x1401bc170
namespace f4m_1401bc170 {
extern __declspec(thread) int DAT_146a8c9c0;
extern char DAT_142c5d398[];

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = DAT_146a8c9c0; DAT_146a8c9c0 = value; }
    ~ContextGuard() { DAT_146a8c9c0 = saved; }
};

struct NiColorA {
    float r;
    float g;
    float b;
    float a;
};

struct BGSPrimitive {
    void** vtable;
    uint32_t eType;
    NiPoint3 Radii;
    void* spNode;

    BGSPrimitive() : spNode(0) {}
};

struct BGSPrimitiveEllipsoid : public BGSPrimitive {
    BGSPrimitiveEllipsoid() {
        vtable = (void**)DAT_142c5d398;
        eType = 5;
    }
};

BGSPrimitiveEllipsoid* FUN_1401bc170(NiPoint3 const& aSize, NiColorA const& aColor)
{
    ContextGuard guard(0x1d);
    void* mem = MemoryManager::Instance().Allocate(0x20, 0, false);
    BGSPrimitiveEllipsoid* result = mem ? new (mem) BGSPrimitiveEllipsoid() : 0;

    NiPoint3 size;
    float scale = 0.5f;
    size.x = aSize.x;
    size.z = aSize.z;
    size.x = size.x * scale;
    size.z = size.z * scale;
    size.y = aSize.y * scale;

    result->eType = 5;
    void** vtable = result->vtable;
    ((void (*)(BGSPrimitiveEllipsoid*, NiPoint3 const&))vtable[2])(result, size);
    vtable = result->vtable;
    ((void (*)(BGSPrimitiveEllipsoid*, NiColorA const&))vtable[1])(result, aColor);

    return result;
}
}   // namespace f4m_1401bc170

// @f4 0x1401bc4f0
namespace f4m_1401bc4f0 {
extern char DAT_1438cc980[];       // cbuffer
extern unsigned int DAT_1438cce00; // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t uiSize, unsigned int uiAlignment, bool bAligned);
protected:
    static void UpdateInitState(char*, unsigned int*);
};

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

class NiPoint2
{
public:
    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    float x, y;
};

class __declspec(align(16)) NiPoint4
{
public:
    float x, y, z, w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiPlane
{
public:
    NiPoint3 m_kNormal;
    float m_fConstant;
};

class NiFrustumPlanes
{
public:
    NiPlane aPlanes[6];   // one plane per frustum face
    unsigned int uiUnknown60;        // meaning unknown
    unsigned int uiUnknown64;        // meaning unknown
    unsigned __int64 uiUnknown68;    // meaning unknown
};

extern const NiPoint3 DAT_145c08da0;  // all-zero point (zero-filled data)
extern const NiMatrix3 DAT_143848810; // identity rotation (data holds the identity rows)

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name is a guess

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount()
    {
        long lCount = _InterlockedDecrement(&uiRefCount);
        if (lCount == 0)
            DeleteSelf();
        return lCount;
    }

    long uiRefCount;
};

template<class T>
class NiPointer
{
public:
    NiPointer(T* p = 0) : m_pObject(p) {}
    NiPointer& operator=(T* p)
    {
        if (m_pObject != p)
        {
            T* pOld = m_pObject;
            if (p)
                p->IncRefCount();
            m_pObject = p;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class NiObject : public NiRefObject
{
};

class BSOcclusionShape : public NiObject
{
public:
    NiPoint3 kCenter;            // name inferred from the constructor parameter
    NiMatrix3 kRotation;         // name inferred from the constructor parameter
    unsigned int uiUnknown50;    // meaning unknown
    bool bUnknown54;             // meaning unknown
};

class BSOcclusionPlane : public BSOcclusionShape
{
public:
    BSOcclusionPlane(const NiPoint3& arCenter, const NiPoint2& arHalfExtents, const NiMatrix3& arRotation);

    NiPoint2 kHalfExtents;
    NiFrustumPlanes kCachedPlanes;
    NiPoint3 kCachedVertices[4];
    bool bDisabledPlanes[4];
    bool bTwoSided;
    BSOcclusionPlane* pLinkedPlanes[4];
};

class BSMultiBoundRoom;

class BSPortalSharedNode : public NiObject
{
};

class BSPortal : public BSOcclusionPlane
{
public:
    BSPortal(const NiPoint3& arCenter, const NiPoint2& arHalfExtents, const NiMatrix3& arRotation)
        : BSOcclusionPlane(arCenter, arHalfExtents, arRotation)
    {
        bUnknown54 = true;
        uiUnknown50 = 0;
        pMultiBoundRoom[1] = 0;
        pMultiBoundRoom[0] = 0;
        spSharedGeometry = 0;
    }

    static void* operator new(size_t uiSize)
    {
        return MemoryManager::GetSingleton().Allocate(uiSize, 16, true);
    }

    BSMultiBoundRoom* pMultiBoundRoom[2];
    NiPointer<BSPortalSharedNode> spSharedGeometry;
};

class BGSPrimitive
{
public:
    virtual ~BGSPrimitive();
    virtual BSPortal* MakePortal() const;

    int iType;            // reasoned name
    NiPoint3 kHalfExtent; // reasoned name
};

class BGSPrimitivePlane : public BGSPrimitive
{
public:
    virtual BSPortal* MakePortal() const;
};

// src: PC_PDB_2019 0x1401bc4f0
BSPortal* BGSPrimitivePlane::MakePortal() const
{
    AutoMemContext kContext(static_cast<MEM_CONTEXT>(0x1d), false, 0, 0);
    return new BSPortal(DAT_145c08da0, NiPoint2(kHalfExtent.x, kHalfExtent.z), DAT_143848810);
}
}   // namespace f4m_1401bc4f0
