// src/f4staging/f4blk_1428b0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x1428bd300
namespace f4m_1428bd300 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

class NiCullingProcess;

struct ShaderPropertyData_1428bd300
{
    char pad000[0x11d];
    uint8_t mode;       // 0x11d
    uint8_t lodFlags;   // 0x11e
};

struct ShaderProperty_1428bd300
{
    char pad000[0x48];
    ShaderPropertyData_1428bd300* data;     // 0x48
};

class BSGeometry
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void OnVisible(NiCullingProcess& kCuller);
    char pad008[0x138 - 8];
    ShaderProperty_1428bd300* shaderProperty;   // 0x138 placeholder
};

struct ScopedContext_1428bd300
{
    uint32_t saved;
    ScopedContext_1428bd300(uint32_t v) throw() { saved = DAT_146a8c9c0; DAT_146a8c9c0 = v; }
    ~ScopedContext_1428bd300() throw() { DAT_146a8c9c0 = saved; }
};

class BSMeshLODTriShape : public BSGeometry
{
public:
    virtual void OnVisible(NiCullingProcess& kCuller);
    unsigned int GetNumPrimitivesAtLodMode(unsigned int auiLodMode) const;
    char pad140[0x170 - 0x140];
    unsigned int uiNumPrimitivesA[3];
};

// src: PC_PDB_2019 0x1428bd300
void BSMeshLODTriShape::OnVisible(NiCullingProcess& kCuller)
{
    ScopedContext_1428bd300 scope(0x3f);
    ShaderPropertyData_1428bd300* data = shaderProperty->data;
    unsigned int lod = data->lodFlags;
    bool b = data->mode != 2;
    bool a = GetNumPrimitivesAtLodMode(lod) != 0;
    if (b)
        b = GetNumPrimitivesAtLodMode(lod | 0x80) != 0;
    if (a || b)
        BSGeometry::OnVisible(kCuller);
}
}   // namespace f4m_1428bd300

// @f4 0x1428bdd40
namespace f4m_1428bdd40 {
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
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiCloningProcess;

class BSMultiIndexTriShape : public NiObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 16, true);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, true);
    }

    __declspec(nothrow) BSMultiIndexTriShape();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(BSMultiIndexTriShape* clone, NiCloningProcess& kCloning);

private:
    char shapeData[480];
};

// src: PC_PDB_2019 0x1428bdd40
NiObject* BSMultiIndexTriShape::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kCamera);
    BSMultiIndexTriShape* clone = new BSMultiIndexTriShape;
    CopyMembers(clone, kCloning);
    return clone;
}
}   // namespace f4m_1428bdd40

// @f4 0x1428bdeb0
namespace f4m_1428bdeb0 {
// src: PC_PDB_2019 0x1428bdeb0

struct NiPoint3
{
    float fX;
    float fY;
    float fZ;

    NiPoint3() {}
    NiPoint3(float x, float y, float z) : fX(x), fY(y), fZ(z) {}
    NiPoint3& operator=(const NiPoint3& rhs) { fX = rhs.fX; fY = rhs.fY; fZ = rhs.fZ; return *this; }
};

struct NiColorA
{
    float r;
    float g;
    float b;
    float a;

    NiColorA(float fR, float fG, float fB, float fA) : r(fR), g(fG), b(fB), a(fA) {}
};

struct XMFLOAT4X4
{
    float m[4][4];
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    long DecRefCount()
    {
        long l = _InterlockedDecrement(&m_uiRefCount);
        if (l == 0)
            DeleteThis();
        return l;
    }
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
};

class BSShaderProperty : public NiRefObject
{
};

// Scatter table header (hash map storage); only the fields the constructor touches are named.
struct CloneScatterTable
{
    uint32_t uiUnknown00;
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t uiFreeIdx;
    const void* pEndOfList;
    uint64_t uiUnknown18;
    void* pStorage;
    // end of table
};

class NiCloningProcess
{
public:
    uint64_t uiUnknown00;
    CloneScatterTable kCloneMap;
    uint64_t uiUnknown30;   // meaning unknown
    CloneScatterTable kProcessedMap;
    uint32_t uiCopyType;
    uint8_t ucCloneBehavior;
    NiPoint3 kScale;
};

class BSGeometry
{
public:
    virtual ~BSGeometry();
    uint64_t uiUnknown008;   // meaning unknown
    uint64_t uiUnknown010;   // meaning unknown
    uint64_t uiUnknown018;   // meaning unknown
    uint64_t uiUnknown020;   // meaning unknown
    uint64_t uiUnknown028;   // meaning unknown
    uint64_t uiUnknown030;   // meaning unknown
    uint64_t uiUnknown038;   // meaning unknown
    uint64_t uiUnknown040;   // meaning unknown
    uint64_t uiUnknown048;   // meaning unknown
    uint64_t uiUnknown050;   // meaning unknown
    uint64_t uiUnknown058;   // meaning unknown
    uint64_t uiUnknown060;   // meaning unknown
    uint64_t uiUnknown068;   // meaning unknown
    uint64_t uiUnknown070;   // meaning unknown
    uint64_t uiUnknown078;   // meaning unknown
    uint64_t uiUnknown080;   // meaning unknown
    uint64_t uiUnknown088;   // meaning unknown
    uint64_t uiUnknown090;   // meaning unknown
    uint64_t uiUnknown098;   // meaning unknown
    uint64_t uiUnknown0A0;   // meaning unknown
    uint64_t uiUnknown0A8;   // meaning unknown
    uint64_t uiUnknown0B0;   // meaning unknown
    uint64_t uiUnknown0B8;   // meaning unknown
    uint64_t uiUnknown0C0;   // meaning unknown
    uint64_t uiUnknown0C8;   // meaning unknown
    uint64_t uiUnknown0D0;   // meaning unknown
    uint64_t uiUnknown0D8;   // meaning unknown
    uint64_t uiUnknown0E0;   // meaning unknown
    uint64_t uiUnknown0E8;   // meaning unknown
    uint64_t uiUnknown0F0;   // meaning unknown
    uint64_t uiUnknown0F8;   // meaning unknown
    uint64_t uiUnknown100;   // meaning unknown
    uint64_t uiUnknown108;   // meaning unknown
    uint64_t uiUnknown110;   // meaning unknown
    uint64_t uiUnknown118;   // meaning unknown
    uint64_t uiUnknown120;   // meaning unknown
    uint64_t uiUnknown128;   // meaning unknown
    uint64_t uiUnknown130;   // meaning unknown
    uint64_t uiUnknown138;   // meaning unknown
    uint64_t uiUnknown140;   // meaning unknown
    uint64_t uiUnknown148;   // meaning unknown
    uint64_t uiUnknown150;   // meaning unknown
    uint8_t ucType;   // geometry type tag (name is a guess; the constructor sets 7)
};

class BSTriShape : public BSGeometry
{
public:
    uint32_t TriangleCount;
    uint16_t VertexCount;
    uint16_t uiUnknown166;   // meaning unknown
    uint64_t uiUnknown168;   // meaning unknown

    BSTriShape();
    void CopyMembers(BSTriShape* apDest, NiCloningProcess& arCloning);
};

class BSMultiIndexTriShape : public BSTriShape
{
public:
    void* pAltIndexBuffer;   // BSGraphics::IndexBuffer*
    uint32_t uiAltPrimCount;
    XMFLOAT4X4 MaterialProjection;
    NiPointer<BSShaderProperty> spAdditionalShaderProperty;
    bool bUseAdditionalTriList;
    NiColorA fMaterialParams;
    float fMaterialScale;
    float fNormalDampener;

    BSMultiIndexTriShape(BSTriShape* apTriShape);
};

extern const uint8_t DAT_1436d8ca8;
extern const uint8_t DAT_1436d8cac;
extern const uint32_t DAT_145c08ea0;
extern const uint8_t DAT_1438488fc;
extern const float DAT_1438487d0;
extern const float DAT_1438487d4;
extern const float DAT_1438487d8;

void FUN_140195230(CloneScatterTable* apTable);

// The thread's memory-context guard (the name is a guess): files the allocations made in its scope under one context.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};
void FUN_1401952f0(CloneScatterTable* apTable);

BSMultiIndexTriShape::BSMultiIndexTriShape(BSTriShape* apTriShape)
    : pAltIndexBuffer(0), bUseAdditionalTriList(false), fMaterialParams(0.0f, 0.0f, 0.0f, 0.0f)
{
    MemoryContextScope kContext(0x24);

    NiCloningProcess kclone;
    kclone.kCloneMap.uiCapacity = 0;
    kclone.kCloneMap.uiFreeCount = 0;
    kclone.kCloneMap.uiFreeIdx = 0;
    kclone.kCloneMap.pEndOfList = &DAT_1436d8ca8;
    kclone.kCloneMap.pStorage = 0;
    kclone.kProcessedMap.uiCapacity = 0;
    kclone.kProcessedMap.uiFreeCount = 0;
    kclone.kProcessedMap.uiFreeIdx = 0;
    kclone.kProcessedMap.pEndOfList = &DAT_1436d8cac;
    kclone.kProcessedMap.pStorage = 0;
    kclone.uiCopyType = DAT_145c08ea0;
    kclone.ucCloneBehavior = DAT_1438488fc;
    kclone.kScale = NiPoint3(DAT_1438487d0, DAT_1438487d4, DAT_1438487d8);

    apTriShape->CopyMembers(this, kclone);
    spAdditionalShaderProperty = 0;
    ucType = 7;
    FUN_1401952f0(&kclone.kProcessedMap);
    FUN_140195230(&kclone.kCloneMap);
}
}   // namespace f4m_1428bdeb0
