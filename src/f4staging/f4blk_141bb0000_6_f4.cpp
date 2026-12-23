// src/f4staging/f4blk_141bb0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <new>
#include "Setting.h"
#include <intrin.h>

// @f4 0x141bb6120
namespace f4m_141bb6120 {
// src: PC_PDB_2019 0x141bb6120

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

static inline void* HeapAllocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

class AutoMemContext {
public:
    AutoMemContext(uint32_t aeContext)
    {
        ePrevious = DAT_146a8c9c0;
        DAT_146a8c9c0 = aeContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = ePrevious; }
    uint32_t ePrevious;
};

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual uint64_t DoRead(void* apBuffer, uint64_t auiBytes);

    uint64_t Read(void* apBuffer, uint64_t auiBytes)
    {
        uint64_t uiRead = DoRead(apBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiRead;
        return uiRead;
    }

    uint64_t m_uiAbsoluteCurrentPos;
};

struct BSStreamHeader {
    uint32_t uiVersion;
};

class NiStream {
public:
    void* pVTable;
    BSStreamHeader m_BSStreamHeader;
    char pad0c[0x398 - 0x0c];
    NiBinaryStream* m_pkIstr;
};

template <class T>
inline void NiStreamLoadBinary(NiStream& kStream, T& aValue)
{
    kStream.m_pkIstr->Read(&aValue, sizeof(T));
}

class NiObject {
public:
    virtual ~NiObject();
    volatile long m_uiRefCount;
};

class NiExtraData : public NiObject {
public:
    NiExtraData(const BSFixedString& arName);

    BSFixedString m_kName;
};

class BSDynPosData : public NiExtraData {
public:
    static BSFixedString DAT_145c0a390;

    BSDynPosData(void* apData) : NiExtraData(DAT_145c0a390), pData(apData) {}

    void* pData;
};

class NiStreamRenderer;
class BSGeometry;

class NiObjectNET : public NiObject {
public:
    bool AddExtraData(NiExtraData* apExtraData);
};

class BSPositionData {
public:
    static BSPositionData* CreateFromEarlyVersion(BSGeometry& arGeometry, NiStream& kStream);
};

class BSGeometry : public NiObjectNET {
public:
    virtual void LoadBinary(NiStream& kStream);
    uint64_t GetVertexDesc() const;
    void FUN_141bb15e0(void* apRendererData);

    char pad10[0x158 - 0x10];
    uint8_t ucType;
};

class BSTriShape : public BSGeometry {
public:
    virtual void LoadBinary(NiStream& kStream);

    uint32_t TriangleCount;
    uint16_t VertexCount;
};

class RendererFactory {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void* CreateTriShapeRendererData(NiStream& kStream, uint64_t auiVertexDesc, uint32_t auiVertexCount, uint32_t auiIndexCount, void** appDynData);
};

extern RendererFactory* DAT_145c08f08;

void BSTriShape::LoadBinary(NiStream& kStream)
{
    AutoMemContext context(0x2b);
    BSGeometry::LoadBinary(kStream);
    if (kStream.m_BSStreamHeader.uiVersion < 0x81) {
        uint16_t loadedTriangles = 0;
        NiStreamLoadBinary(kStream, loadedTriangles);
        TriangleCount = loadedTriangles;
    } else {
        NiStreamLoadBinary(kStream, TriangleCount);
    }
    NiStreamLoadBinary(kStream, VertexCount);
    uint32_t uidatasize;
    NiStreamLoadBinary(kStream, uidatasize);
    if (uidatasize) {
        void* pdyndata = 0;
        FUN_141bb15e0(DAT_145c08f08->CreateTriShapeRendererData(kStream, GetVertexDesc(), VertexCount, (ucType == 0xf ? 2 : 1) * TriangleCount * 3, &pdyndata));
        if (pdyndata)
            AddExtraData(new (HeapAllocate(sizeof(BSDynPosData))) BSDynPosData(pdyndata));
    } else {
        FUN_141bb15e0(0);
    }
    if (kStream.m_BSStreamHeader.uiVersion < 0x70)
        BSPositionData::CreateFromEarlyVersion(*this, kStream);
}
}   // namespace f4m_141bb6120

// @f4 0x141bb6520
namespace f4m_141bb6520 {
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
class BSGeometry : public NiObject {
public:
    // BSGeometry::BSGeometry  // src: PC_PDB_2019 0x141bb0bc0
    BSGeometry();
    uint8_t pad010[0x148];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class BSTriShape : public BSGeometry {
public:
    BSTriShape() : field158(3), field160(0), field164(0) {}
    static NiObject* CreateObject();

    uint8_t field158;  // src: reasoned (+0x158)
    uint8_t unk159;  // src: reasoned (not set by the constructor)
    uint8_t unk15a;  // src: reasoned (not set by the constructor)
    uint8_t unk15b;  // src: reasoned (not set by the constructor)
    uint32_t unk15c;  // src: reasoned (not set by the constructor)
    uint32_t field160;  // src: reasoned (+0x160)
    uint16_t field164;  // src: reasoned (+0x164)
    uint8_t unk166;  // src: reasoned (not set by the constructor)
    uint8_t unk167;  // src: reasoned (not set by the constructor)
    uint64_t unk168;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141bb6520
NiObject* BSTriShape::CreateObject()
{
    MemoryContextScope context(0x3B);
    void* memory = GetMemoryManager().FUN_141b0efd0(sizeof(BSTriShape), 0x10, true);
    if (memory) {
        return new (memory) BSTriShape;
    }
    return 0;
}
}   // namespace f4m_141bb6520

// @f4 0x141bb6900
namespace f4m_141bb6900 {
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

class NiObjectNET : public NiObject
{
public:
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
};

class NiPoint3
{
public:
    float x, y, z;
};

class NiPoint4
{
public:
    float x, y, z, w;   // field names are guesses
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

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

class NiCollisionObject;
class NiProperty;
class NiParticlesData;

namespace BSSkin
{
class Instance;
}

class NiAVObject : public NiObjectNET
{
public:
    // Holds 16-byte aligned transforms, so it is allocated aligned.
    static void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 16, true);
    }

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class BSGeometry : public NiAVObject
{
public:
    BSGeometry();

    NiBound kModelBound;
    NiPointer<NiProperty> spProperties[2];
    NiPointer<BSSkin::Instance> spSkinInstance;
    void* pRendererData;
    uint64_t uiVertexDesc;
    unsigned char ucType;
    bool Registered;
};

// BSGeometry::SetVertexDesc; not yet bound to its real symbol.
void FUN_141bb1600(BSGeometry* apGeometry, uint64_t auiVertexDesc);

class NiParticles : public BSGeometry
{
public:
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(NiParticles* pkDest, NiCloningProcess& kCloning);

protected:
    NiParticles()
        : sFarFadeBegin(0), sFarFadeEnd(0), sNearFadeBegin(0), sNearFadeEnd(0)
    {
        m_uFlags |= 0x400000000ULL;   // flag meaning unknown
        ucType = 1;                   // type value meaning unknown
        FUN_141bb1600(this, 0x840200002000031ULL);
    }

    NiPointer<NiParticlesData> m_spModelData;
    unsigned short sFarFadeBegin;
    unsigned short sFarFadeEnd;
    unsigned short sNearFadeBegin;
    unsigned short sNearFadeEnd;
};

// src: PC_PDB_2019 0x141bb6900
NiObject* NiParticles::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x3b), false, 0, 0);
    NiParticles* pkClone = new NiParticles;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}
}   // namespace f4m_141bb6900

// @f4 0x141bb6f50
namespace f4m_141bb6f50 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount()
    {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        CheckDelete(lCount);
    }

    void CheckDelete(const long& lCount)
    {
        if (lCount == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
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
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class NiParticlesData : public NiRefObject
{
};

class BSGeometry
{
public:
    BSGeometry();
    virtual ~BSGeometry();

    char objectState[0x100];
    unsigned __int64 uiFlags;
    char geometryState[0x48];
    unsigned char ucType;
};

void FUN_141bb1600(BSGeometry* geometry, unsigned __int64 auiVertexDesc);

class NiParticles : public BSGeometry
{
public:
    NiParticles(NiParticlesData* pModelData);
    virtual ~NiParticles();

    NiPointer<NiParticlesData> m_spModelData;
    unsigned short sFarFadeBegin;
    unsigned short sFarFadeEnd;
    unsigned short sNearFadeBegin;
    unsigned short sNearFadeEnd;
};

// src: PC_PDB_2019 0x141bb6f50
NiParticles::NiParticles(NiParticlesData* pModelData)
    : sFarFadeBegin(0), sFarFadeEnd(0), sNearFadeBegin(0), sNearFadeEnd(0)
{
    m_spModelData = pModelData;
    uiFlags |= 0x400000000;
    ucType = 1;
    FUN_141bb1600(this, 0x840200002000031);
}
}   // namespace f4m_141bb6f50
