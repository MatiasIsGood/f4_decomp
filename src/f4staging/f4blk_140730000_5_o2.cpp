// src/f4staging/f4blk_140730000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <new>
#include <string.h>

// @f4 0x140735040
namespace f4m_140735040 {
// Reference-counted pointer.
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& arOther)
    {
        T* pOld = m_pObject;
        T* pNew = arOther.m_pObject;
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

    // Lets go of the object.
    void Clear()
    {
        T* pOld = m_pObject;
        if (pOld)
        {
            m_pObject = 0;
            pOld->DecRefCount();
        }
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;   // 0x0
};

class NiAVObject : public NiRefObject
{
};

class NiNode : public NiAVObject
{
};

namespace BSResource
{
    // What a resource handle points at. The top bits of the control word hold the load state.
    struct EntryBase
    {
        enum
        {
            STATE_MASK   = 0x70000000,
            STATE_LOADED = 0x30000000,
            STATE_READY  = 0x40000000
        };

        bool IsLoaded() const
        {
            unsigned int uiState = uiCtrl & STATE_MASK;
            return uiState == STATE_LOADED || uiState == STATE_READY;
        }

        unsigned char pad_00[0xc];
        // Q14: the control word is an atomic value in the engine, read through a volatile; with a plain
        // member the task pointer is not read again after the state test.
        volatile unsigned int uiCtrl;   // 0x0c
    };
}

// Handle to a model in the model database.
class ModelDBHandle
{
public:
    bool IsLoaded() const { return pEntry && pEntry->IsLoaded(); }

    BSResource::EntryBase* pEntry;   // 0x0
};

// A background task. Its holders count it, and the last one to let go deletes it.
class IOTask
{
public:
    virtual ~IOTask();

    void DecRefCount()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0)
            delete this;
    }

    unsigned char pad_08[0x28];
    unsigned int  uiRefCount;   // 0x30
    int           eState;       // 0x34
};

// Clones a particle object from its model on a background thread once the model is loaded.
class BGSParticleObjectCloneTask : public IOTask
{
public:
    enum
    {
        STATE_DONE = 5
    };

    unsigned char         pad_38[0x8];
    ModelDBHandle         hModel;     // 0x40
    unsigned char         pad_48[0x8];
    NiPointer<NiAVObject> spClone;    // 0x50
    int                   iQueued;    // 0x58
};

class BackgroundProcessThread
{
public:
    void AddTask(IOTask* apTask);
};

class ModelLoader
{
public:
    unsigned char            pad_0000[0x1300];
    BackgroundProcessThread* pBackgroundThread;   // 0x1300
};

// ModelLoader* pinstanceS
extern ModelLoader* DAT_1458cee90;

class BGSDecalEmitter;

class TaskQueueInterface
{
public:
    void QueueAddDecalEmitter(BGSDecalEmitter* apEmitter);
};

// The task queue interface singleton.
extern TaskQueueInterface* DAT_145ac64f0;

class BSTempEffectParticle
{
public:
    bool CheckAttachParticleObject();

protected:
    void Init();

public:
    unsigned char                         pad_00[0x30];       // BSTempEffect
    NiPointer<NiAVObject>                 spParticleObject;   // 0x30
    NiPointer<BGSParticleObjectCloneTask> spCloneTask;        // 0x38
    ModelDBHandle                         ModelHandle;        // 0x40
    NiPointer<NiNode>                     spParentNode;       // 0x48
    unsigned char                         pad_50[0x98];
    BGSDecalEmitter*                      pDecalEmitter;      // 0xe8
};

// src: PC_PDB_2019 0x140735040
// Answers whether the effect has its particle object. While a clone task is outstanding it first queues the
// task once the model has loaded, then waits for it to finish, takes the clone, initialises the effect and
// drops the task and the parent node.
bool BSTempEffectParticle::CheckAttachParticleObject()
{
    bool bResult = false;
    if (spCloneTask)
    {
        if (spCloneTask->iQueued == 0)
        {
            if (spCloneTask->hModel.IsLoaded())
            {
                spCloneTask->iQueued = 1;
                DAT_1458cee90->pBackgroundThread->AddTask(spCloneTask);
            }
        }
        else if (spCloneTask->eState == BGSParticleObjectCloneTask::STATE_DONE)
        {
            spParticleObject = spCloneTask->spClone;
            Init();
            if (pDecalEmitter)
                DAT_145ac64f0->QueueAddDecalEmitter(pDecalEmitter);
            spCloneTask.Clear();
            spParentNode.Clear();
            bResult = true;
        }
    }
    else
        bResult = true;
    return bResult;
}
}   // namespace f4m_140735040

// @f4 0x140735160
namespace f4m_140735160 {
struct BSTempEffectParticle;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct NiAVObject;

struct Object6
{
    float m0[4];
    float m10[4];
    float m20[4];
};

struct Object7
{
    float m0;
    float m4;
    float m8;
    Object7& operator=(const Object7& o)
    {
        m0 = o.m0;
        m4 = o.m4;
        m8 = o.m8;
        return *this;
    }
};

struct BSTempEffectParticle
{
    void* m0;
    uint8_t pad8[0x28];
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    float m50[4];
    float m60[4];
    float m70[4];
    Object7 Position;
    float fScale;
    unsigned int uiFlags;
    uint8_t pad94[0x4];
    void* m98;
    unsigned char ma0;
    uint8_t pada1[0x3b];
    int mdc;
    void* pDecalImpactData;
    void* pDecalEmitter;
    unsigned int mf0;
    unsigned short mf4;
    uint8_t padf6[0x2];
    unsigned int mf8;
    unsigned short mfc;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    uint8_t pad0[0x128];
    Object4* m128;
    uint8_t pad130[0x2];
    unsigned short m132;
};

struct Object4
{
    uint8_t pad0[0x20];
    void* m20;
};

struct Object5
{
    uint8_t pad0[0x8];
    int m8;
};

struct NiAVObject
{
    uint8_t pad0[0x8];
    int m8;
};

extern unsigned char DAT_142cfd8a8[];
Object3* FUN_1403b30f0(void*);
void* FUN_14072e570(void*, void*, float);
void* FUN_141b8fdd0(void*);

void* FUN_140735160(BSTempEffectParticle* apThis, void* apCell, float afLifetime, Object2* arModelHandle, NiAVObject* apFollowObject, const Object6& arRotation, const Object7& arPosition, float afScale, unsigned int auiFlags)
{
    FUN_14072e570(apThis, apCell, afLifetime);
    apThis->m0 = DAT_142cfd8a8;
    (&apThis->m30)[0] = 0;
    apThis->m38 = 0;
    void* value2 = arModelHandle->m0;
    arModelHandle->m0 = 0;
    apThis->m40 = value2;
    Object3* result2 = (Object3*)FUN_1403b30f0(apCell);
    Object5* value5;
    if (result2 != 0 && 4 < result2->m132)
    {
        value5 = (Object5*)result2->m128->m20;
    }
    else
    {
        value5 = 0;
    }
    apThis->m48 = value5;
    if (value5 != 0)
    {
        _InterlockedIncrement((long*)&value5->m8);
    }
    _mm_store_ps(apThis->m50, _mm_load_ps(arRotation.m0));
    _mm_store_ps(apThis->m60, _mm_load_ps(arRotation.m10));
    _mm_store_ps(apThis->m70, _mm_load_ps(arRotation.m20));
    apThis->Position = arPosition;
    apThis->fScale = afScale;
    apThis->uiFlags = auiFlags;
    apThis->m98 = apFollowObject;
    if (apFollowObject != 0)
    {
        _InterlockedIncrement((long*)&apFollowObject->m8);
    }
    apThis->mdc = 0x3f800000;
    apThis->pDecalImpactData = 0;
    apThis->pDecalEmitter = 0;
    apThis->mf0 = 0xffffffff;
    (&apThis->mf4)[0] = 0;
    apThis->mf8 = 0xffffffff;
    apThis->mfc = 0;
    FUN_141b8fdd0(&apThis->ma0);
    return apThis;
}
}   // namespace f4m_140735160

// @f4 0x1407354c0
namespace f4m_1407354c0 {
class NiAVObject;
extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern const __m128 DAT_142c6ae70, DAT_142c5aec0;
extern void FUN_14018a1b0(float *pSin, float *pCos, float Value) throw();

struct ScopedMemoryContext {
  explicit ScopedMemoryContext(unsigned int context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
  ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = saved; }
  unsigned int saved;
};

struct XMMATRIX {
  __m128 r[4];
};
static __forceinline XMMATRIX XMMatrixRotationY(float Angle) {
  float SinAngle, CosAngle;
  FUN_14018a1b0(&SinAngle, &CosAngle, Angle);
  __m128 vSin = _mm_set_ss(SinAngle);
  __m128 vCos = _mm_set_ss(CosAngle);
  vSin = _mm_shuffle_ps(vSin, vCos, _MM_SHUFFLE(3, 0, 3, 0));
  XMMATRIX M;
  M.r[2] = vSin;
  M.r[1] = DAT_142c5aec0;
  vSin = _mm_shuffle_ps(vSin, vSin, _MM_SHUFFLE(3, 0, 1, 2));
  vSin = _mm_mul_ps(vSin, DAT_142c6ae70);
  M.r[0] = vSin;
  M.r[3] = _mm_set_ps(1, 0, 0, 0);
  return M;
}

struct NiMatrix3 {
  __m128 entry[3];
  void MakeYRotation(float fAngle) throw() {
    XMMATRIX m = XMMatrixRotationY(-fAngle);
    entry[0] = m.r[0];
    entry[1] = m.r[1];
    entry[2] = m.r[2];
  }
};

class BSTObjectArenaScrapAllocBase {
public:
  BSTObjectArenaScrapAllocBase() throw();
  void *pArena;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
  void *Allocate(unsigned int auiSize) const throw();
};

template <class Key> class BSTScrapSet {
public:
  struct Entry {
    Key key;
  };
};

template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

template <>
class BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, false>
    : public BSTObjectArenaScrapAlloc {
public:
  typedef BSTScrapSet<NiAVObject *>::Entry Entry;
  enum { Capacity = 6 };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned int size;
  };

  BSTBTreePolicy() throw() : uiActiveEntry(0), uiAllocatedSize(Capacity), pRoot(0), pAvailNodes(0) {
    Node *root = static_cast<Node *>(Allocate(128));
    root->size = 0;
    root->children[0] = 0;
    pRoot = root;
  }
  ~BSTBTreePolicy() throw();

  unsigned int uiActiveEntry;
  unsigned int uiAllocatedSize;
  Node *pRoot;
  Node *pAvailNodes;
};

typedef BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, false>
    NiAVObjectScrapSet;

struct GravityFunctor {
  NiMatrix3 *pMat;
  NiMatrix3 *pMatPI;
  int FUN_140735970(NiAVObject *apObject) const throw();
};

struct GravityVisitor {
  GravityFunctor *pFunctor;
};

extern int FUN_1407363c0(NiAVObjectScrapSet::Node *apNode, GravityVisitor &arVisitor) throw();
extern void FUN_1407357e0(NiAVObject *apObject, NiAVObjectScrapSet &arSet) throw();

static __forceinline int VisitNode(NiAVObjectScrapSet::Node *apNode, GravityVisitor &arVisitor) {
  unsigned int n = apNode->size;
  if (!n)
    return 1;
  NiAVObjectScrapSet::Entry *pEntry = apNode->keys;
  NiAVObjectScrapSet::Node **ppChild = apNode->children;
  do {
    if (*ppChild && FUN_1407363c0(*ppChild, arVisitor) != 1)
      return 0;
    if (arVisitor.pFunctor->FUN_140735970(pEntry->key) != 1)
      return 0;
    ++pEntry;
    ++ppChild;
  } while (--n);
  if (*ppChild)
    return FUN_1407363c0(*ppChild, arVisitor);
  return 1;
}

static __forceinline void ForEach(NiAVObjectScrapSet &arSet, GravityFunctor &arFunctor) {
  GravityVisitor visitor = {&arFunctor};
  if (arSet.pRoot)
    VisitNode(arSet.pRoot, visitor);
}

class BSTempEffectParticle {
protected:
  static void ResetGravity(NiAVObject *apObject);
};

// src: PC_PDB_2019 0x1407354c0
void BSTempEffectParticle::ResetGravity(NiAVObject *apObject) {
  ScopedMemoryContext context(0x3e);
  NiAVObjectScrapSet set;
  FUN_1407357e0(apObject, set);
  NiMatrix3 matPI;
  matPI.MakeYRotation(3.1415927f);
  NiMatrix3 mat;
  GravityFunctor functor = {&mat, &matPI};
  ForEach(set, functor);
}
}   // namespace f4m_1407354c0

// @f4 0x140735650
namespace f4m_140735650 {
extern "C" unsigned char DAT_145aa4278[];
extern "C" unsigned char DAT_1436d8c98[];
extern "C" unsigned char DAT_1436d8c9c[];
extern "C" unsigned char DAT_145c08e90[];
extern "C" unsigned char DAT_1438488ec[];


struct SharedObject_140735650 : public NiRefObject
{
};

struct IntrusivePtr_140735650
{
    SharedObject_140735650* object;         
};

struct Holder_140735650
{
    uint8_t unk00[0x20];                    
    SharedObject_140735650* object;         
};

struct Source_140735650
{
    Holder_140735650* holder;               
};

uint32_t FUN_1400fdcc0(void* tes, SharedObject_140735650* object, IntrusivePtr_140735650* ptr);

struct MapTable_140735650
{
    uint8_t unk00[4];                       
    uint32_t unk04;                         
    uint32_t unk08;                         
    uint32_t unk0c;                         
    void* unk10;                            
    uint8_t unk18[8];                       
    void* unk20;                            
    uint8_t unk28[8];                       
};

struct SetTable_140735650
{
    uint8_t unk00[4];                       
    uint32_t unk04;                         
    uint32_t unk08;                         
    uint32_t unk0c;                         
    void* unk10;                            
    uint8_t unk18[8];                       
    void* unk20;                            
    uint32_t unk28;                         
    uint8_t unk2c;                          
    uint8_t unk2d[3];                       
};

struct CloningProcess_140735650
{
    uint8_t unk00[8];                       
    MapTable_140735650 mapTable;            
    SetTable_140735650 setTable;            
    float unk68;                            
    float unk6c;                            
    float unk70;                            
};

SharedObject_140735650* FUN_141b94be0(SharedObject_140735650* object, CloningProcess_140735650* process);
extern "C" IntrusivePtr_140735650* FUN_140042a70(IntrusivePtr_140735650* self, SharedObject_140735650* object);
void FUN_1401952f0(SetTable_140735650* table);
void FUN_140195230(MapTable_140735650* table);

// src: PC_PDB_2019 0x140735650
// `anonymous namespace'::CloneFromModelHandle (PDB name; defined at file scope so the checker can bind it)
void CloneFromModelHandle(IntrusivePtr_140735650* self, Source_140735650* source, uint32_t flags)
{
    SharedObject_140735650* object = source->holder->object;
    if (!object) return;

    object->IncRefCount();

    if ((flags & 1) == 0 || (*(void**)(DAT_145aa4278 + 0x10)) == 0 ||
        FUN_1400fdcc0((*(void**)(DAT_145aa4278 + 0x10)), object, self) == 0)
    {
        long previous = _InterlockedExchangeAdd((long*)&object->m_uiRefCount, 1);
        bool assignDirectly = static_cast<uint32_t>(previous + 1) <= 3;
        if (assignDirectly)
        {
            SharedObject_140735650* old = self->object;
            if (old != object)
            {
                object->IncRefCount();
                self->object = object;
                if (old)
                    old->DecRefCount();
            }
        }
        if (!assignDirectly && (flags & 2) != 0)
        {
            CloningProcess_140735650 process;
            process.mapTable.unk10 = (DAT_1436d8c98 + 0x10);
            process.mapTable.unk04 = 0;
            process.mapTable.unk08 = 0;
            process.setTable.unk10 = (DAT_1436d8c9c + 0x10);
            process.mapTable.unk0c = 0;
            process.setTable.unk28 = (*(uint32_t*)(DAT_145c08e90 + 0x10));
            process.mapTable.unk20 = 0;
            process.setTable.unk04 = 0;
            process.setTable.unk08 = 0;
            process.setTable.unk0c = 0;
            process.setTable.unk20 = 0;
            process.setTable.unk2c = (*(uint8_t*)(DAT_1438488ec + 0x10));
            process.unk70 = 1.0f;
            process.unk6c = 1.0f;
            process.unk68 = 1.0f;

            SharedObject_140735650* clone = FUN_141b94be0(object, &process);
            FUN_140042a70(self, clone);
            FUN_1401952f0(&process.setTable);
            FUN_140195230(&process.mapTable);
        }
        object->DecRefCount();
    }
    object->DecRefCount();
}
}   // namespace f4m_140735650

// @f4 0x1407357e0
namespace f4m_1407357e0 {
class NiNode;
struct NiRTTI
{
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};
extern const NiRTTI DAT_145c0bd50; // NiParticleSystem
extern const NiRTTI DAT_145c0bdd0; // NiPSysGravityModifier
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;


template <class T>
class NiPointer
{
public:
    T* m_pObject;
    operator T*() const { return m_pObject; }
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    bool IsKindOf(const NiRTTI* pkType) const
    {
        for (const NiRTTI* pkRTTI = GetRTTI(); pkRTTI; pkRTTI = pkRTTI->m_pkBaseRTTI)
            if (pkRTTI == pkType)
                return true;
        return false;
    }
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pkExtraData;
};

struct NiMatrix3 { float m_pEntry[3][4]; };  // three four-float rows
struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
struct NiBound { NiPoint3 m_kCenter; float m_fRadius; };

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

template<class T> class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
};


class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

class BSGeometry : public NiAVObject
{
public:
    NiBound modelBound;
    NiPointer<class NiProperty> properties[2]; // Shader and alpha properties.
    NiPointer<class NiSkinInstance> skinInstance;
    void* rendererData; // Inferred renderer data pointer.
    uint64_t vertexDesc;
    uint16_t uiUnknown158; // meaning unknown
};

class NiParticles : public BSGeometry
{
public:
    NiPointer<class NiParticlesData> m_spModelData;
    unsigned short sFarFadeBegin, sFarFadeEnd, sNearFadeBegin, sNearFadeEnd;
};

class NiParticleSystem;
class NiPSysModifier : public NiObject
{
public:
    BSFixedString m_kName;
    unsigned int m_uiOrder;
    NiParticleSystem* m_pkTarget;
    bool m_bActive;
};

class NiPSysGravityModifier : public NiPSysModifier
{
public:
    NiAVObject* m_pkGravityObj;
    NiAVObject* GetGravityObject() const { return m_pkGravityObj; }
};

template<class T> class NiTListItem
{
public:
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

template<class T> class NiTPointerList
{
public:
    typedef NiTListItem<T> Node;

    Node* m_pkHead;
    Node* m_pkTail;
    unsigned int m_uiCount;

    const T& GetNext(Node*& pos) const
    {
        const T& element = pos->m_element;
        pos = pos->m_pkNext;
        return element;
    }
};

class NiParticleSystem : public NiParticles
{
public:
    typedef NiTPointerList<NiPointer<NiPSysModifier> > ModifierList;
    ModifierList m_kModifierList;
    NiPSysModifier* GetModifierAt(unsigned int index) const
    {
        if (index < m_kModifierList.m_uiCount)
        {
            unsigned int i = 0;
            for (ModifierList::Node* pos = m_kModifierList.m_pkHead; pos;)
            {
                NiPSysModifier* modifier = m_kModifierList.GetNext(pos);
                if (i++ == index)
                    return modifier;
            }
        }
        return 0;
    }
};

struct BSTObjectArenaScrapAlloc;
template<class K, class V, class E, class A, int N, int M>
class BSTBTreePolicy
{
public:
    bool SetAtImpl(const K&, const V&);
};
template<class T> class BSTScrapSet
{
public:
    struct Entry;
    BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> kTree; // Inferred member name.
    void SetAt(const T& value) { kTree.SetAtImpl(value, value); }
};

namespace
{
// src: PC_PDB_2019 0x1407357e0
void ResetGravityRecursive(NiAVObject* apObject, BSTScrapSet<NiAVObject*>& arSet)
{
    if (!apObject)
        return;
    NiParticleSystem* particles = apObject->IsKindOf(&DAT_145c0bd50) ?
        static_cast<NiParticleSystem*>(apObject) : 0;
    if (particles)
    {
        for (unsigned int i = 0; i < particles->m_kModifierList.m_uiCount; ++i)
        {
            NiPSysModifier* modifier = particles->GetModifierAt(i);
            if (modifier)
            {
                NiPSysGravityModifier* gravity = modifier->IsKindOf(&DAT_145c0bdd0) ?
                    static_cast<NiPSysGravityModifier*>(modifier) : 0;
                if (gravity)
                    arSet.SetAt(gravity->GetGravityObject());
            }
        }
    }
    else if (NiNode* node = apObject->IsNode())
    {
        for (unsigned int i = 0; i < node->m_kChildren.m_usSize; ++i)
            ResetGravityRecursive(node->m_kChildren.m_pBase[i], arSet);
    }
}
}
}   // namespace f4m_1407357e0

// @f4 0x140735b00
namespace f4m_140735b00 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140735b00(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140735b00

// @f4 0x140735b80
namespace f4m_140735b80 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140735b80(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140735b80

// @f4 0x140735c10
namespace f4m_140735c10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140735c10(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140735c10

// @f4 0x140735c60
namespace f4m_140735c60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140735c60(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140735c60

// @f4 0x140735ce0
namespace f4m_140735ce0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140735ce0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140735ce0

// @f4 0x140735d00
namespace f4m_140735d00 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140735d00(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140735d00

// @f4 0x140735d70
namespace f4m_140735d70 {
// Stand-in for the linked-list node owned by the container.  src: reasoned name
struct ListNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    ListNode* next;  // +0x30
};

struct Owner {  // src: reasoned name
    uint64_t unk00;
    uint32_t count;  // +0x08
    uint32_t unk0c;
    void* slot;      // +0x10
    ListNode* head;  // +0x18
};

void FUN_140735dd0(Owner* owner, void** slot, void* data, bool releaseNodes);
void FUN_141b138c0(Owner* owner, ListNode* node);

// Clears the owner's storage, optionally releasing every node in its list.  src: reasoned name
void ClearOwnerContents(Owner* owner, void* data, bool releaseNodes) {
    FUN_140735dd0(owner, &owner->slot, data, releaseNodes);
    if (releaseNodes) {
        ListNode* node = owner->head;
        while (node) {
            ListNode* current = node;
            node = node->next;
            FUN_141b138c0(owner, current);
        }
    }
    owner->count = 0;
}
}   // namespace f4m_140735d70

// @f4 0x140735dd0
namespace f4m_140735dd0 {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void FUN_141b138c0(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void FUN_140735dd0(TreeOwner* owner, TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                FUN_140735dd0(owner, child, context, release);
                ++child;
                --count;
            } while (count != 0);
            FUN_140735dd0(owner, child, context, release);
        }
        if (release) {
            FUN_141b138c0(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *slot = 0;
}
}   // namespace f4m_140735dd0

// @f4 0x140735eb0
namespace f4m_140735eb0 {
// FUN_140735eb0: in-order walk of a B-tree root: visits each child subtree and key in turn,
// stopping as soon as a visit asks to stop (returns anything but 1), then the last child.

struct TreeVisitor;

struct TreeNode
{
    int FUN_1407363c0(TreeVisitor** a_visitor);

    void* keys[6];
    TreeNode* children[7];
    unsigned int count;
};

int FUN_140735970(TreeVisitor* a_visitor, void* a_key);

struct KeyTree
{
    void FUN_140735eb0(TreeVisitor* a_visitor);

    unsigned char pad00[0x10];
    TreeNode* root;
};

void KeyTree::FUN_140735eb0(TreeVisitor* a_visitor)
{
    TreeVisitor* visitor = a_visitor;
    TreeNode* node = root;
    if (node) {
        unsigned int count = node->count;
        if (count) {
            TreeNode** child = node->children;
            void** key = node->keys;
            do {
                if (*child && (*child)->FUN_1407363c0(&visitor) != 1) {
                    return;
                }
                if (FUN_140735970(visitor, *key) != 1) {
                    return;
                }
                ++child;
                ++key;
            } while (--count);
            TreeNode* last = *child;
            if (last) {
                last->FUN_1407363c0(&visitor);
            }
        }
    }
}
}   // namespace f4m_140735eb0

// @f4 0x140735f60
namespace f4m_140735f60 {
class NiAVObject;
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet {
  struct Entry {
    Key key;
    Entry() {}
    Entry(const Entry &other) : key(other.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<NiAVObject *, NiAVObject *,
                       BSTScrapSet<NiAVObject *>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    NiAVObjectScrapTree;

template <>
class BSTBTreePolicy<NiAVObject *, NiAVObject *,
                     BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc,
                     128, false> {
  typedef NiAVObject *Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void FUN_140737090(unsigned, unsigned);
    void FUN_140736d50(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void FUN_140736b90(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *FUN_140736dd0();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PDB, BSTBTreePolicy::InsertEntry for the NiAVObject * scrap set.
template <>
bool NiAVObjectScrapTree::InsertEntry(
    Node *node, unsigned &split, EntryAccum &result, const Key &key,
    const Key &value, PreviousValueInvokedDetect<NoOpFunctor> &existing,
    bool unique) {
  const unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    const unsigned mid = (lo + hi) >> 1;
    if (key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi].key == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  EntryAccum incoming;
  incoming.right = 0;
  Node *child = node->children[hi];
  if (child) {
    bool ok = InsertEntry(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.entry.key = key;
    split = 1;
  }
  if (size < Capacity) {
    node->FUN_140737090(hi, size);
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  Node *right = FUN_140736dd0();
  if (hi < Half) {
    result.FUN_140736b90(node, Half - 1);
    const unsigned moveCount = Half - 1 - hi;
    if (moveCount) {
      size_t bytes = moveCount * sizeof(Entry);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = moveCount * sizeof(Node *);
      memmove_s(node->children + 2 + hi, bytes, node->children + 1 + hi, bytes);
    }
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, Half * sizeof(Entry), node->keys + Half,
             Half * sizeof(Entry));
    memcpy_s(right->children + 1, Half * sizeof(Node *),
             node->children + Half + 1, Half * sizeof(Node *));
  } else {
    unsigned dest = 0;
    const unsigned shift = hi - Half;
    if (shift) {
      result.FUN_140736b90(node, Half);
      const unsigned prefix = shift - 1;
      right->FUN_140736d50(0, node, Half + 1, prefix);
      new (right->keys + prefix) Entry(incoming.entry);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.entry.key = incoming.entry.key;
      result.right = incoming.right;
    }
    if (dest < Half)
      right->FUN_140736d50(dest, node, Half + dest, Half - dest);
  }
  node->size = Half;
  right->size = Half;
  right->children[0] = result.right;
  result.right = right;
  return true;
}
}   // namespace f4m_140735f60
