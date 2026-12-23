// src/f4staging/f4blk_140670000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "Setting.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x140678580
namespace f4m_140678580 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void *FUN_141b0efd0(MemoryManager *self, size_t aSize, unsigned auiAlignment, bool abAlignmentRequired);
extern unsigned FUN_140689ba0();
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
class PendingCustomizationPool {
    char recordsAndQueues[0x3000];
public:
    PendingCustomizationPool();
};
template<class T, unsigned Capacity> struct BSTCommonStaticMessageQueue {
    virtual ~BSTCommonStaticMessageQueue();
    __declspec(align(128)) char poolStorage[sizeof(PendingCustomizationPool)];
    PendingCustomizationPool *pool;
    BSTCommonStaticMessageQueue() {
        PendingCustomizationPool *storage = reinterpret_cast<PendingCustomizationPool*>(poolStorage);
        pool = storage ? (new (storage) PendingCustomizationPool, storage) : 0;
    }
};
struct PendingArena {
    void *head;
    void **tail;
    void *currentPage, *end, *nextFree, *current;
    unsigned count;
    PendingArena() : head(0), tail(&head), currentPage(0), end(0), nextFree(0), current(0), count(0) {}
};
namespace BSFaceGenUtils {
class FaceGenData {
public:
    long refCount;
    char faceState[564];
    FaceGenData();
};
}
class BSFaceGenModelMap {
    char modelCache[64];
public:
    BSFaceGenModelMap();
};
extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern void FUN_141b10d00(BSTArrayBase*);
struct NPCArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
    NPCArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&elements);
    }
};
extern bool DAT_143733cf8;
extern unsigned DAT_143733dd0;
class BSFaceGenManager;
extern BSFaceGenManager *DAT_1458d0880;
class FaceGenSingleton {
    char singletonState;
protected:
    FaceGenSingleton(BSFaceGenManager *manager) { DAT_1458d0880 = manager; }
};
struct BSNonReentrantSpinLock {
    unsigned lock;
    BSNonReentrantSpinLock() : lock(0) {}
};
struct TextureUpdateLock : BSSpinLock {
    TextureUpdateLock() { owningThread = 0; lockCount = 0; }
};
class BSFaceGenManager : FaceGenSingleton {
public:
    struct PendingCustomizationData {
        void *pNPC, *spGeom, *spPendingHeadData, *pOnFinish, *pOnFinishData;
        bool bUpdateBodyTint, bInitialize, bBlocking;
        BSFaceGenUtils::FaceGenData *spFaceGenData;
        PendingCustomizationData() : pNPC(0), spGeom(0), spPendingHeadData(0),
            pOnFinish(0), pOnFinishData(0), bUpdateBodyTint(false), bInitialize(false),
            bBlocking(false), spFaceGenData(0) {}
    };
private:
    bool bCustomFaceGenerationDisabled;
    unsigned uiNumActorsToMorph;
    BSNonReentrantSpinLock PendingCustomizationOverflowLock;
    BSTCommonStaticMessageQueue<PendingCustomizationData, 128> PendingCustomizationQueue;
    PendingArena PendingCustomizationOverflowA;
    PendingCustomizationData CurrentPendingCustomization, NextPendingCustomization;
    TextureUpdateLock PendingCustomizationTextureUpdateLock;
    void *pCustomizationBuffer;
    BSFaceGenUtils::FaceGenData OwnCustomizationData;
    void *pCachedNPC;
    BSFaceGenUtils::FaceGenData *spCachedFaceGenData;
    NPCArray CachedNPCsA;
    unsigned uiCurrentPresetPreloading, uiPresetPreloadingPivot, ePendingState;
    bool bEmotions;
    void *pWorldCamera;
    BSFaceGenModelMap ModelMap;
    bool bUseProceduralEyeBlinking;
    unsigned iCycleCtrlID;
    bool bCyclePositive, bPlayerIsGeneratingTextures;
public:
    BSFaceGenManager();
};

// src: PC_PDB_2019 0x140678580
BSFaceGenManager::BSFaceGenManager()
    : FaceGenSingleton(this), bCustomFaceGenerationDisabled(DAT_143733cf8),
      uiNumActorsToMorph(DAT_143733dd0), PendingCustomizationTextureUpdateLock(),
      spCachedFaceGenData(0), uiCurrentPresetPreloading(-1), uiPresetPreloadingPivot(0),
      ePendingState(0), bEmotions(true), pWorldCamera(0), bUseProceduralEyeBlinking(true),
      iCycleCtrlID(0), bCyclePositive(false), bPlayerIsGeneratingTextures(false)
{
    _InterlockedIncrement(&OwnCustomizationData.refCount);
    MemoryContext context(77);
    size_t size = FUN_140689ba0();
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    pCustomizationBuffer = FUN_141b0efd0(reinterpret_cast<MemoryManager*>(DAT_1438cc980), size, 16, true);
}
}   // namespace f4m_140678580

// @f4 0x1406788d0
namespace f4m_1406788d0 {
enum MEM_CONTEXT
{
};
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

template<class T>
class NiPointer
{
public:
    NiPointer& operator=(T* object)
    {

        if (m_pObject != object) {
            T* old = m_pObject;
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (old)
                old->DecRefCount();
        }

        return *this;
    }

    T* m_pObject;
};

class BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class BSNonReentrantSpinLock
{
    long uiUnknown00; // meaning unknown
};

class BSFaceGenModelMeshData;
class BSFaceGenModel;
void FUN_14067d390(NiPointer<BSFaceGenModel>*, BSFaceGenModel*);
void* AllocateDefaultAlignedBytes(size_t size);

class BSFaceGenModel : public NiRefObject
{
public:
    BSFaceGenModel();
    BSFaceGenModel(const BSFaceGenModel&);
    virtual ~BSFaceGenModel();
    static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
    bool LoadModel(const char*, const char*, bool, bool, const char*);

    BSTSmartPointer<BSFaceGenModelMeshData> spMeshData;
    BSNonReentrantSpinLock MeshProtect;
};

class BSFaceGenModelMap
{
public:
    char pad[0x40];
    bool GetAt(const char*, NiPointer<BSFaceGenModel>&);
    void SetAt(const char*, BSFaceGenModel*);
};

class BSFaceGenManager
{
public:
    void GetFaceGenModel(const char*, const char*, NiPointer<BSFaceGenModel>&,
                         bool, bool, bool, const char*);
    char pad0[0x34b0];
    BSFaceGenModelMap ModelMap;
};

// src: PC_PDB_2019 0x1406788d0
void BSFaceGenManager::GetFaceGenModel(const char* apNIFFilename, const char* apTRIFilename,
    NiPointer<BSFaceGenModel>& aspModel, bool abAllowCreate, bool abHair,
    bool abHasWrinkleData, const char* apWrinkleMapPath)
{
    AutoMemContext context(static_cast<MEM_CONTEXT>(77), false, 0, 0);
    if (!apNIFFilename)
        return;

    if (ModelMap.GetAt(apNIFFilename, aspModel)) {
        if (aspModel.m_pObject && !aspModel.m_pObject->spMeshData.pPtr && abAllowCreate)
            aspModel.m_pObject->LoadModel(apNIFFilename, apTRIFilename, abHair,
                                         abHasWrinkleData, apWrinkleMapPath);
    } else if (abAllowCreate) {
        BSFaceGenModel model;
        if (model.LoadModel(apNIFFilename, apTRIFilename, abHair, abHasWrinkleData, apWrinkleMapPath)) {
            FUN_14067d390(&aspModel, new BSFaceGenModel(model));
            if (apTRIFilename && *apTRIFilename)
                ModelMap.SetAt(apNIFFilename, aspModel.m_pObject);
        } else {
            aspModel = 0;
        }
    }
}
}   // namespace f4m_1406788d0

// @f4 0x140678e40
namespace f4m_140678e40 {
class BSFixedString;
class NiExtraData;
class NiPoint3;
class BSDynamicTriShape;
class ScrapHeap
{
public:
    void* Allocate(size_t bytes, size_t alignment);
    void Deallocate(void* block);
};

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
    static MemoryManager& GetSingleton();

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

extern "C" MemoryManager DAT_1438cc980;
extern "C" unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

class CompactingStore
{
public:
    class Accessor
    {
    public:
        Accessor();
        ~Accessor();

    private:
        CompactingStore* store;
        void* block;
    };
};

class NiObjectNET
{
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;
    virtual ~NiObjectNET();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;
    virtual void* IsNode();
    virtual const void* IsNode() const;
    virtual void* IsSwitchNode();
    virtual void* IsMultiBoundNode();
    virtual void* IsGeometry();
    virtual void* IsTriShape();
    virtual void* IsSegmentedTriShape();
    virtual void* IsBSTriShape();
    virtual BSDynamicTriShape* IsBSDynamicTriShape();
};

class BSGeometry : public NiObjectNET
{
public:
    uint64_t GetVertexDesc() const;
};

class BSTriShape : public BSGeometry
{
private:
    unsigned char geometryState[0x15c];

public:
    unsigned short vertexCount;
};

class BSDynamicTriShape : public BSTriShape
{
public:
    void UpdateDynamicPositions(NiPoint3* positions, bool updateBounds);
    void UpdateDynamicPositionsEyeData(NiPoint3* positions, float* eyeData, bool updateBounds);
};

class NiExtraData {};
class BSFaceGenBaseMorphExtraData : public NiExtraData
{
public:
    NiPoint3* AccessBaseVerts(CompactingStore::Accessor& access) const;
};

extern "C" BSFixedString DAT_145a00ef0;  // src: face morph extra-data key

class BSFaceGenManager
{
public:
    void RefreshMeshFromBaseMorphExtraData(BSTriShape* shape);
};

// src: PC_PDB_2019 0x140678e40
void BSFaceGenManager::RefreshMeshFromBaseMorphExtraData(BSTriShape* shape)
{
    BSDynamicTriShape* dynamicShape = shape->IsBSDynamicTriShape();
    const BSFaceGenBaseMorphExtraData* morph =
        static_cast<const BSFaceGenBaseMorphExtraData*>(shape->GetExtraData(DAT_145a00ef0));
    if (dynamicShape && morph) {
        CompactingStore::Accessor access;
        NiPoint3* positions = morph->AccessBaseVerts(access);
        const uint64_t eyeDataFlags = 0x4010000000000000ULL;
        if (dynamicShape->GetVertexDesc() & eyeDataFlags) {
            const unsigned int vertexCount = shape->vertexCount;
            float* eyeData = static_cast<float*>(
                MemoryManager::GetSingleton().GetThreadScrapHeap()->Allocate(vertexCount * sizeof(float), 8));
            memset(eyeData, 0, shape->vertexCount * sizeof(float));
            dynamicShape->UpdateDynamicPositionsEyeData(positions, eyeData, false);
            MemoryManager::GetSingleton().GetThreadScrapHeap()->Deallocate(eyeData);
        } else {
            dynamicShape->UpdateDynamicPositions(positions, false);
        }
    }
}
}   // namespace f4m_140678e40
