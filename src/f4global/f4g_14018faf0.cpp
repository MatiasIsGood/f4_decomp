#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSNonReentrantSpinLock.h"
#include "NiRefObject.h"
#include "Setting.h"

enum MEM_CONTEXT { MC_LOD_LAND = 0x20 };
class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine) { Enter(memContext, overridable, apFile, aiLine); }
    void Enter(MEM_CONTEXT memContext, bool, const char*, int) { iOldMemContext = (MEM_CONTEXT)DAT_146a8c9c0; DAT_146a8c9c0 = (uint32_t)memContext; }
    void Leave() { DAT_146a8c9c0 = (uint32_t)iOldMemContext; }
    ~AutoMemContext() { Leave(); }
    MEM_CONTEXT iOldMemContext;
};

// src: PC_PDB_2019 0x14018faf0


inline void* operator new[](size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }

class GrassType;
extern char DAT_1436d8ca4[];          // the scatter table's end-of-chain sentinel
class BSInstanceTriShape;

// Gamebryo scene graph node; only the members this constructor uses.  src: PC_PDB_2019 (NiNode::NiNode bound)
class NiNode : public NiRefObject
{
public:
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 16, true); }
    NiNode(unsigned int uiChildCount);
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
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
    virtual void UnknownVirtualD0();
    virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual void UnknownVirtualE8();
    virtual void UnknownVirtualF0();
    virtual void UnknownVirtualF8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8();
    virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8();
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    // slot 65 (+0x208)  src: PC_PDB_2019 (NiNode::SetAt slot; parameter type as written here is unproven)
    virtual void SetAt(unsigned int uiIndex, NiNode* pChild);

    char cUnknown10[0xBC - 0x10]; // not modelled
    float fUnknownBC;
    char cUnknownC0[0x108 - 0xC0]; // not modelled
    uint64_t uiUnknown108;
    char cUnknown110[0x140 - 0x110]; // not modelled
};

// Gamebryo intrusive smart pointer.  src: reasoned
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* pObject)
    {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace BSResource {
    struct FileID {
        FileID(const char* pPath);
        unsigned uiFile;
        unsigned uiExt;
    };
    struct ID : FileID {
        ID(const char* pPath);
        unsigned uiDir;
    };
    namespace SDirectory2 {
        void ReplicateDirTo(const ID& kSource, const ID& kDest, bool bRecurse, unsigned int uiExt);
    }
}

class BSGrassShaderProperty
{
public:
    static void SetFadeParameters(float fNearStart, float fNearEnd, float fFarStart, float fFarEnd);
};

// Grass type map: a scatter table of 64-bit keys.  src: PC_PDB_2019 layout (size 48, members at their offsets)
struct GrassTypeMapEntry
{
    uint64_t uiKey;
    GrassType* pValue;
    GrassTypeMapEntry* pNext;
};

class GrassTypeMapTable
{
public:
    char cUnknown00[0x0C]; // not modelled
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    GrassTypeMapEntry* pTerminator;
    void* pUnknown20;
    GrassTypeMapEntry* pTable;
};

extern unsigned char DAT_1436d8af0;   // bDrawShaderGrass
extern const float DAT_142c4b1a0;     // 0.5f
extern const float DAT_142c49180;     // 2.0f
extern float DAT_1436d8b08;           // fGrassStartFadeDistance
extern float DAT_1436d8b68;           // fGrassMinStartFadeDistance
extern int DAT_1436d8be0;             // iGrassCellRadius (ini)
extern int DAT_1458d4710;             // iGrassCellRadius
extern int DAT_1436e9720;             // iGrassEvalSize
extern NiNode* DAT_146721b70;         // shadow scene node
extern float DAT_1436d8b50;           // fGrassFadeRange
extern unsigned int DAT_1436d9b50;    // uGridsToLoad
extern int DAT_1436d8b98;             // iMinGrassSize
extern unsigned char DAT_1436d8c10;   // bAllowCreateGrass
extern unsigned int DAT_1436d8ad0;    // NUM_FLOATS_PER_INSTANCE
extern bool DAT_1436d8bf8;            // bGenerateGrassDataFiles
extern BSResource::ID DAT_1458d4720;  // CellGrassDir

class BGSGrassManager;
extern BGSGrassManager* DAT_1458d0a98; // the singleton instance

class BSTSingletonSDMOpStaticBuffer
{
};

template <class T>
class BSTSingletonSDMBase
{
};

// Registers the one instance of T.  src: PC_PDB_2019 (BGSGrassManager's base class)
template <class T, class Op>
class BSTSingletonSDM : public BSTSingletonSDMBase<T>, public Op
{
public:
    BSTSingletonSDM() { DAT_1458d0a98 = static_cast<T*>(this); }
};

struct AttachQueueData
{
    BSTArrayHeapAllocator Allocator;
    BSTArrayBase Base;
};

class BGSGrassManager : public BSTSingletonSDM<BGSGrassManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    BGSGrassManager();

    bool bSavingData;
    GrassTypeMapTable GrassTypeMap;
    BSNonReentrantSpinLock GrassTypeMapLock;
    BSNonReentrantSpinLock AttachQueueLock;
    AttachQueueData AttachQueue;
    float fGrassRadius;
    NiPointer<NiNode> spGrassNode;
    int iGrassEvalRadius;
    int iGrassEvalSquared;
    unsigned int uiEvalChunkRadius;
    unsigned short* pInstanceData;
    bool bEnabled;
};


void FUN_141b10fd0(BSTArrayHeapAllocator& kAllocator); // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void FUN_141b10d00(BSTArrayBase* pArray);              // BSTArrayBase::BSTArrayBase

// src: PC_PDB_2019 0x14018faf0
BGSGrassManager::BGSGrassManager()
{
    unsigned int uiCapacity = 1;
    for (unsigned int i = 31; uiCapacity < 64 && i--;)
        uiCapacity *= 2;
    GrassTypeMap.uiSize = uiCapacity;
    GrassTypeMap.uiFree = uiCapacity;
    GrassTypeMap.pTerminator = reinterpret_cast<GrassTypeMapEntry*>(DAT_1436d8ca4);
    GrassTypeMap.uiLastFree = uiCapacity;
    GrassTypeMapEntry* pEntry = static_cast<GrassTypeMapEntry*>(MemoryManager::Instance().Allocate(uiCapacity * sizeof(GrassTypeMapEntry), 0, false));
    GrassTypeMap.pTable = pEntry;
    if (pEntry) {
        for (unsigned int i = GrassTypeMap.uiSize; i != 0; --i, ++pEntry)
            pEntry->pNext = 0;
    }
    GrassTypeMapLock.uiLock = 0;
    AttachQueueLock.uiLock = 0;
    AttachQueueData* pQueue = &AttachQueue; // Q14: the attach queue, kept for the bytes (the PDB lists no such local); 853 B with it, 853 B without but the two queue base address computations differ
    FUN_141b10fd0(pQueue->Allocator);
    FUN_141b10d00(&pQueue->Base);
    pQueue->Base.InitialReserve(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&pQueue->Allocator), 64, sizeof(NiPointer<BSInstanceTriShape>));
    spGrassNode.m_pObject = 0;

    AutoMemContext memContext(MC_LOD_LAND, true, "", 0);
    bEnabled = DAT_1436d8af0 && DAT_1436d8b68 >= DAT_142c4b1a0 + DAT_1436d8b08;
    DAT_1458d4710 = DAT_1436d8be0;

    spGrassNode = new NiNode(64);
    NiNode* pGrassNode = spGrassNode;
    pGrassNode->uiUnknown108 |= 0x800;
    pGrassNode->fUnknownBC = 1.0f;
    DAT_146721b70->SetAt(6, spGrassNode);

    iGrassEvalRadius = DAT_1436e9720;
    int iEvalSize = DAT_1436e9720;  // Q14: the eval size, kept for the bytes (the PDB lists no such local); 853 B with it, 857 B without
    iGrassEvalSquared = iEvalSize * iEvalSize;
    uiEvalChunkRadius = iEvalSize * 128;

    fGrassRadius = DAT_1436d8b50 + DAT_1436d8b68;
    if (fGrassRadius > static_cast<float>(DAT_1436d9b50 << 12))
        fGrassRadius = static_cast<float>(DAT_1436d9b50 << 12);
    float fFarStart = DAT_1436d8b68;
    if (fFarStart > fGrassRadius)
        fFarStart = fGrassRadius;
    BSGrassShaderProperty::SetFadeParameters(0.0f, 0.0f, fFarStart, fGrassRadius);

    unsigned int uiGrassPerSide = static_cast<unsigned int>(static_cast<float>(uiEvalChunkRadius) * DAT_142c49180 / static_cast<float>(DAT_1436d8b98));
    if (DAT_1436d8c10)
        pInstanceData = new unsigned short[DAT_1436d8ad0 * uiGrassPerSide * uiGrassPerSide];
    else
        pInstanceData = 0;

    bSavingData = DAT_1436d8bf8;
    BSResource::ID kGrassDir("meshes\\landscape\\grass\\");
    BSResource::SDirectory2::ReplicateDirTo(kGrassDir, DAT_1458d4720, true, BSResource::FileID(".nif").uiExt);
}
