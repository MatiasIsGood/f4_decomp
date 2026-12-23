// src/f4staging/f4blk_140690000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1406956d0
namespace f4m_1406956d0 {
extern "C" {
extern unsigned DAT_1467347b4;

// Thread-local marker at .tls + 0x9c0.
extern __declspec(thread) int DAT_146a8c9c0;
}

enum ENUM_LOD_MULT {
    LOD_MULT_NONE = 0,
    LOD_MULT_OBJECTS = 1,
    LOD_MULT_ITEMS = 2,
    LOD_MULT_ACTORS = 3,
    LOD_MULT_TREES = 4,
    LOD_MULT_LANDSCAPE = 5,
    LOD_MULT_DISTANTLOD = 6,
    LOD_MULT_ACTOR_BODY_PART = 7,
    LOD_MULT_RENDEREDMENU = 8,
    LOD_MULT_INVISIBLE = 9,
    LOD_MULT_SKY_CELL = 10,
    LOD_MULT_TOTAL = 11
};

class BSFadeNode {
public:
    void SetLODMultType(ENUM_LOD_MULT eLODFadeMult);  // src: PC_PDB_2019

    char _pad0[0x110];
    unsigned __int64 uiUserData;  // src: PDB 1.10.155 (inherited from NiAVObject)
    char _pad118[0xA8];
};

class BSLeafAnimNode : public BSFadeNode {
public:
    float fSqrDistanceToCamera;  // src: PDB 1.10.155
    float fLeafAmplitudeRefr;    // src: PDB 1.10.155
    float fLeafFrequency;        // src: PDB 1.10.155
    float fRunningTime;          // src: PDB 1.10.155
    float fPreviousTimer;        // src: PDB 1.10.155
};

// The leaf-animation parameters reached through the user-data pointer.
struct LeafAnimParameters {
    char _pad0[0x100];
    float fLeafAmplitudeRefr;  // src: reasoned
    float fLeafFrequency;     // src: reasoned
};

// The per-tree block that NiAVObject::uiUserData points at.
struct TreeUserData {
    char _pad0[0xE0];
    LeafAnimParameters* pLeafAnimParameters;  // src: reasoned
};

extern void FUN_140697200(void* apTreeList, BSLeafAnimNode* apTreeNode);

class BSTreeManager {
public:
    char _pad0[1];
    bool bTreesEnabled;              // src: PDB 1.10.155
    bool bTreeAnimationsEnabled;     // src: PDB 1.10.155
    bool m_bForceFullDetail;         // src: PDB 1.10.155
    char _pad4[4];
    void* pICamera;                  // src: PDB 1.10.155
    BSSpinLock kSkinnedLock;         // src: PDB 1.10.155
    BSSpinLock kTreeLock;            // src: PDB 1.10.155
    char kSkinnedTreeList[24];       // src: PDB 1.10.155
    char kSortedVisibleTreeA[24];    // src: PDB 1.10.155
    char kTreeList[24];              // src: PDB 1.10.155
    unsigned int uiNumSkinnedTreesUpdated;  // src: PDB 1.10.155
    unsigned int uiNumTreesUpdated;         // src: PDB 1.10.155
    float kWindDir[2];               // src: PDB 1.10.155
    float fWindStrength;             // src: PDB 1.10.155
    float fLastUpdateTime;           // src: PDB 1.10.155
    float fLodDistSqr;               // src: PDB 1.10.155

    void AddTree(BSLeafAnimNode* apTreeNode);  // src: PC_PDB_2019 0x1406956d0
};

// Saves the thread-local marker on construction and restores it on destruction.
struct ScopedMarker {
    int saved;
    ScopedMarker() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x23; }
    ~ScopedMarker() { DAT_146a8c9c0 = saved; }
};

void BSTreeManager::AddTree(BSLeafAnimNode* apTreeNode)
{
    if (bTreesEnabled && apTreeNode != nullptr)
    {
        ScopedMarker marker;

        TreeUserData* userData = (TreeUserData*)apTreeNode->uiUserData;
        if (userData != nullptr)
        {
            LeafAnimParameters* parameters = userData->pLeafAnimParameters;
            apTreeNode->SetLODMultType(LOD_MULT_TREES);
            apTreeNode->fLeafAmplitudeRefr = parameters->fLeafAmplitudeRefr;
            apTreeNode->fLeafFrequency = parameters->fLeafFrequency;

            BSAutoLock<BSSpinLock> treeLock(kTreeLock);
            FUN_140697200(kTreeList, apTreeNode);
        }
    }
}
}   // namespace f4m_1406956d0

// @f4 0x1406957c0
namespace f4m_1406957c0 {
// The engine heap.  src: PC_PDB_2019 (class name)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: PC_PDB_2019 (class name)
class NiRTTI;

// src: PC_PDB_2019 (class name)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void Unk01();
    virtual const NiRTTI* GetRTTI() const;
};

// The run-time type of BSTreeNode.
extern NiRTTI DAT_146721a48;

// Shared tree geometry, reference counted by the tree models that use it.  src: PC_PDB_2019 (class name)
class BaseTreeData
{
public:
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }

    // src: PC_PDB_2019 0x140347bf0
    ~BaseTreeData();

    long refCount;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// Holds a tree's shared data.
struct Unknown1406957c0Model
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    BaseTreeData* treeData;  // src: reasoned name
};

struct Unknown1406957c0Instance
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    NiPointer<Unknown1406957c0Model> model;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class BSLeafAnimNode : public NiAVObject
{
};

// src: PC_PDB_2019 (class name)
class BSTreeNode : public BSLeafAnimNode
{
public:
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    Unknown1406957c0Instance* instance;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019 0x140698ab0 (BSTreeNode), 0x1406989d0 (BSLeafAnimNode)
    void Remove(uint32_t index, uint32_t count);
};

// src: PC_PDB_2019 (class name)
class BSTreeManager
{
public:
    void RemoveTree(NiAVObject* tree);

    uint64_t unk00;
    uint64_t unk08;
    BSSpinLock treeLock;    // src: reasoned name
    BSSpinLock leafLock;    // src: reasoned name
    BSTArray<NiPointer<BSTreeNode>, BSTArrayHeapAllocator> trees;      // src: reasoned name
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    BSTArray<NiPointer<BSLeafAnimNode>, BSTArrayHeapAllocator> leaves;  // src: reasoned name
};

// src: PC_PDB_2019 0x1406957c0
void BSTreeManager::RemoveTree(NiAVObject* tree)
{
    if (tree && tree->GetRTTI() == &DAT_146721a48)
    {
        BSAutoLock<BSSpinLock> locker(treeLock);
        for (uint32_t i = 0; i < trees.size; ++i)
        {
            if (static_cast<NiPointer<BSTreeNode>*>(trees.data)[i].m_pObject == tree)
            {
                trees.Remove(i, 1);
                BSTreeNode* node = static_cast<BSTreeNode*>(tree);
                Unknown1406957c0Model* model = node->instance ? static_cast<Unknown1406957c0Model*>(node->instance->model) : 0;
                if (model)
                {
                    BaseTreeData* data = model->treeData;
                    if (data && _InterlockedDecrement(&data->refCount) == 0)
                    {
                        model->treeData = 0;
                        delete data;
                    }
                }
                break;
            }
        }
    }
    else
    {
        BSAutoLock<BSSpinLock> locker(leafLock);
        if (tree)
        {
            for (uint32_t i = 0; i < leaves.size; ++i)
            {
                if (static_cast<NiPointer<BSLeafAnimNode>*>(leaves.data)[i].m_pObject == tree)
                {
                    leaves.Remove(i, 1);
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_1406957c0

// @f4 0x140695c80
namespace f4m_140695c80 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140695c80Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The thread's current memory context.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct Unknown140695c80ContextScope {
    explicit Unknown140695c80ContextScope(uint32_t auiContext) : uiSaved(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~Unknown140695c80ContextScope() { DAT_146a8c9c0 = uiSaved; }

    uint32_t uiSaved;
};

class NiVisibleArray;
class BSMultiBoundShape;

// A point.  src: PC_PDB_2019 NiPoint3
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    float x;
    float y;
    float z;
};

// A rotation.  src: PC_PDB_2019 NiMatrix3
struct NiMatrix3 {
    float entry[3][4];
};

// A transform.  src: PC_PDB_2019 NiTransform
struct NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// A scene graph object with a transform.  src: PC_PDB_2019 NiAVObject
class NiAVObject {
public:
    virtual ~NiAVObject();

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

// A camera.  src: PC_PDB_2019 NiCamera
class NiCamera : public NiAVObject {
};

// A view frustum.  src: PC_PDB_2019 NiFrustum
class NiFrustum {
public:
    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
    float m_fNear;
    float m_fFar;
    bool m_bOrtho;
};

// Culls a scene graph against a camera.  src: PC_PDB_2019 NiCullingProcess
class NiCullingProcess {
public:
    virtual ~NiCullingProcess();

    void SetFrustum(const NiFrustum& arFrustum);

    const bool m_bUseVirtualAppend;
    NiVisibleArray* m_pkVisibleSet;
    const NiCamera* m_pkCamera;
    NiFrustum m_kFrustum;
    uint32_t unk03c;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
};

// The engine's culling process.  src: PC_PDB_2019 BSCullingProcess
class BSCullingProcess : public NiCullingProcess {
public:
    explicit BSCullingProcess(NiVisibleArray* apVisibleSet);
    virtual ~BSCullingProcess();

    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    void* pPortalGraphEntry;
    uint32_t kCullMode;
    uint32_t unk15c;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    void* pCompoundFrustum;
    void* spAccumulator;
    bool bRecurseToGeometry;
};

// The bound shape of a multi-bound.  src: PC_PDB_2019 BSMultiBoundShape
class BSMultiBoundShape {
public:
    virtual ~BSMultiBoundShape();

    uint32_t m_uiRefCount;
    uint32_t unk0c;
    uint32_t kCullResult;
};

// A multi-bound.  src: PC_PDB_2019 BSMultiBound
class BSMultiBound {
public:
    virtual ~BSMultiBound();

    uint32_t m_uiRefCount;
    uint32_t unk0c;
    uint32_t uiBoundFrameCount;
    BSMultiBoundShape* spShape;
};

// A node with a multi-bound.  src: PC_PDB_2019 BSMultiBoundNode
class BSMultiBoundNode : public NiAVObject {
public:
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    BSMultiBound* spMultiBound;
};

// A tree.  src: PC_PDB_2019 BSTreeNode
class BSTreeNode : public NiAVObject {
public:
    BSMultiBoundNode* GetMultiBoundNode();

    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    float fSqrDistanceToCamera;
};

// The scene root of the shadows.  src: f4decomp_symbols.json
class ShadowSceneNode {
public:
    void UpdateMultiboundVisibility(BSMultiBoundNode* apNode, const NiPoint3& arViewPoint, BSCullingProcess& arProcess);
};

extern ShadowSceneNode* DAT_146721b70;

// A NiPointer<BSTreeNode>.
struct Unknown140695c80TreePtr {
    BSTreeNode* m_pObject;
};

// A BSTArray<NiPointer<BSTreeNode> > on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown140695c80TreePtrArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140695c80TreePtr& operator[](uint32_t auiIndex) { return static_cast<Unknown140695c80TreePtr*>(data)[auiIndex]; }
};

// A BSTArray<BSTreeNode*> on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown140695c80TreeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(BSTreeNode* const& arItem)
    {
        Unknown140695c80Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSTreeNode*));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            BSTreeNode** slot = static_cast<BSTreeNode**>(data) + index;
            if (slot) {
                *slot = arItem;
            }
        }
    }
};

// Sorts trees by distance.  src: PC_PDB_2019 DoSortTrees
class DoSortTrees {
};

// ArrayPartitionRecursive<BSTreeNode*, DoSortTrees> and ArrayQuickSortRecursive<BSTreeNode*, DoSortTrees>.
// src: f4decomp_symbols.json
uint32_t FUN_1406972e0(Unknown140695c80TreeArray& arArray, const DoSortTrees& arFunctor, uint32_t auiStart, uint32_t auiEnd);
void FUN_140697560(Unknown140695c80TreeArray& arArray, const DoSortTrees& arFunctor, uint32_t auiStart, uint32_t auiEnd);

// Sorts an array with the functor.
inline void ArrayQuickSort(Unknown140695c80TreeArray& arArray, const DoSortTrees& arFunctor)
{
    if (arArray.size > 1) {
        uint32_t uiEnd = arArray.size - 1;
        if (0 < uiEnd) {
            uint32_t uiPivot = FUN_1406972e0(arArray, arFunctor, 0, uiEnd);
            if (uiPivot > 0) {
                FUN_140697560(arArray, arFunctor, 0, uiPivot - 1);
            }
            if (uiPivot < arArray.size - 1) {
                FUN_140697560(arArray, arFunctor, uiPivot + 1, uiEnd);
            }
        }
    }
}

// The trees of the loaded area.  src: PC_PDB_2019 BSTreeManager
class BSTreeManager {
public:
    void UpdateTreeVisibility(BSCullingProcess* apCullingProcess);

    bool unk00;
    bool bTreesEnabled;
    bool bTreeAnimationsEnabled;
    bool m_bForceFullDetail;
    void* pICamera;
    BSSpinLock kSkinnedLock;
    BSSpinLock kTreeLock;
    Unknown140695c80TreePtrArray kSkinnedTreeList;
    Unknown140695c80TreeArray kSortedVisibleTreeA;
    Unknown140695c80TreePtrArray kTreeList;
    uint32_t uiNumSkinnedTreesUpdated;
    uint32_t uiNumTreesUpdated;
    float kWindDirX;
    float kWindDirY;
    float fWindStrength;
    float fLastUpdateTime;
    float fLodDistSqr;
};

// Finds the trees whose multi-bound is visible and close enough, and sorts them.  src: PC_PDB_2019 0x140695c80
void BSTreeManager::UpdateTreeVisibility(BSCullingProcess* apCullingProcess)
{
    Unknown140695c80ContextScope context(0x23);
    const NiCamera* pCamera = apCullingProcess->m_pkCamera;
    if (pCamera) {
        BSCullingProcess kprocess(nullptr);
        kprocess.m_pkCamera = apCullingProcess->m_pkCamera;
        kprocess.SetFrustum(apCullingProcess->m_kFrustum);
        NiPoint3 kviewPoint(pCamera->m_kWorld.m_Translate);
        __m128 vViewPoint = _mm_loadu_ps(&kviewPoint.x);
        for (uint32_t i = 0; i < kSkinnedTreeList.size; ++i) {
            BSTreeNode* pTree = kSkinnedTreeList[i].m_pObject;
            if (pTree) {
                BSMultiBoundNode* pMultiBoundNode = pTree->GetMultiBoundNode();
                if (pMultiBoundNode) {
                    pMultiBoundNode->spMultiBound->spShape->kCullResult = 0;
                    DAT_146721b70->UpdateMultiboundVisibility(pMultiBoundNode, kviewPoint, kprocess);
                    if (pMultiBoundNode->spMultiBound->spShape->kCullResult == 1 || apCullingProcess->kCullMode == 3) {
                        __m128 vDelta = _mm_sub_ps(_mm_loadu_ps(&pTree->m_kWorld.m_Translate.x), vViewPoint);
                        __m128 vSqr = _mm_mul_ps(vDelta, vDelta);
                        __m128 vTemp = _mm_shuffle_ps(vSqr, vSqr, _MM_SHUFFLE(2, 1, 2, 1));
                        vSqr = _mm_add_ss(vSqr, vTemp);
                        vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
                        vSqr = _mm_add_ss(vSqr, vTemp);
                        _mm_store_ss(&pTree->fSqrDistanceToCamera, vSqr);
                        if (fLodDistSqr > pTree->fSqrDistanceToCamera) {
                            kSortedVisibleTreeA.Add(pTree);
                        }
                    }
                }
            }
        }
        DoSortTrees processSortTreesFunctor;
        ArrayQuickSort(kSortedVisibleTreeA, processSortTreesFunctor);
    }
}
}   // namespace f4m_140695c80

// @f4 0x140695f00
namespace f4m_140695f00 {
class BSLeafAnimNode;
class BSTreeNode;
class BSTreeManager;
class NiVisibleArray;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

struct NiPoint2 {
    float x;
    float y;
};

class NiCamera {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    NiPoint3 m_kWorldTranslate;
    float m_fWorldScale;
};

class NiCullingProcess {
public:
    NiCullingProcess(NiVisibleArray* pkVisibleSet);
    virtual ~NiCullingProcess();

    uint64_t unk08;
    uint64_t unk10;
    NiCamera* m_pkCamera;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
};

class BSFadeNodeCuller : public NiCullingProcess {
public:
    BSFadeNodeCuller() : NiCullingProcess(0) {}
    virtual void Process();
};

class BSPrecisionTimer {
public:
    static int64_t GetTimer();
};

struct UpdateTreeAnimationsFunctor {
    __m128 kCameraPos;
    float afTime;
    uint32_t* pCount;
    BSTreeManager* pInstance;
};

struct UpdateSkinnedTreeAnimationsFunctor {
    float afTime;
    uint32_t* pCount;
    BSTreeManager* pInstance;
};

namespace BSTreeNodeUtils {
    template <class Array, class Functor>
    void Iterate(const Array& arr, Functor& functor);
}

class BSTreeManager {
public:
    class IQueryCullingCamera {
    public:
        virtual void* Unk00();
        virtual NiCamera* GetCamera();
    };

    void UpdateTreeAnimations(float afTime);

    bool unk00;
    bool bTreesEnabled;
    bool bTreeAnimationsEnabled;
    bool m_bForceFullDetail;
    IQueryCullingCamera* pICamera;
    BSSpinLock kSkinnedLock;
    BSSpinLock kTreeLock;
    BSTArray<NiPointer<BSTreeNode>, BSTArrayHeapAllocator> kSkinnedTreeList;
    BSTArray<BSTreeNode*, BSTArrayHeapAllocator> kSortedVisibleTreeA;
    BSTArray<NiPointer<BSLeafAnimNode>, BSTArrayHeapAllocator> kTreeList;
    uint32_t uiNumSkinnedTreesUpdated;
    uint32_t uiNumTreesUpdated;
    NiPoint2 kWindDir;
    float fWindStrength;
    float fLastUpdateTime;
    float fLodDistSqr;
};

extern int64_t DAT_145a012e8;
extern int64_t DAT_145a012f0;
extern float DAT_142c4b190;
extern float DAT_142c48d60;
extern NiPoint3 DAT_145a012f8;
extern BSTreeManager* DAT_1458d0890;

// src: PC_PDB_2019 0x140695f00
void BSTreeManager::UpdateTreeAnimations(float afTime)
{
    if (BSPrecisionTimer::GetTimer() - DAT_145a012e8 > DAT_145a012f0)
        return;

    uiNumTreesUpdated = 0;
    uiNumSkinnedTreesUpdated = 0;

    BSFadeNodeCuller kCuller;
    NiCamera* cam = pICamera ? pICamera->GetCamera() : 0;

    __m128 vx = _mm_load_ss(&kWindDir.x);
    __m128 vy = _mm_load_ss(&kWindDir.y);
    kCuller.m_pkCamera = cam;

    float len = _mm_cvtss_f32(_mm_sqrt_ps(_mm_add_ss(_mm_mul_ss(vy, vy), _mm_mul_ss(vx, vx))));
    if (len > DAT_142c4b190) {
        float inv = DAT_142c48d60 / len;
        DAT_145a012f8.x = _mm_cvtss_f32(vx) * inv;
        DAT_145a012f8.y = _mm_cvtss_f32(vy) * inv;
        DAT_145a012f8.z = inv * 0.0f;
    } else {
        DAT_145a012f8.x = 0.0f;
        DAT_145a012f8.y = 0.0f;
        DAT_145a012f8.z = 0.0f;
    }

    {
        BSAutoLock<BSSpinLock> lock(kTreeLock);
        UpdateTreeAnimationsFunctor treefunctor;
        treefunctor.afTime = afTime;
        treefunctor.pInstance = DAT_1458d0890;
        const NiCamera* __restrict pkCamera = kCuller.m_pkCamera;
        treefunctor.kCameraPos = _mm_loadu_ps(&pkCamera->m_kWorldTranslate.x);
        treefunctor.pCount = &uiNumTreesUpdated;
        BSTreeNodeUtils::Iterate(kTreeList, treefunctor);
    }

    if (BSPrecisionTimer::GetTimer() - DAT_145a012e8 > DAT_145a012f0)
        return;

    {
        BSAutoLock<BSSpinLock> lock(kSkinnedLock);
        UpdateSkinnedTreeAnimationsFunctor skinnedtreefunctor;
        skinnedtreefunctor.afTime = afTime;
        skinnedtreefunctor.pCount = &uiNumSkinnedTreesUpdated;
        skinnedtreefunctor.pInstance = DAT_1458d0890;
        BSTreeNodeUtils::Iterate(kSortedVisibleTreeA, skinnedtreefunctor);
    }
}
}   // namespace f4m_140695f00
