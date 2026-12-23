// src/f4staging/f4blk_1407a0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "Setting.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x1407a7010
namespace f4m_1407a7010 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned uiPrevious;
  explicit MemoryContext(unsigned auiContext) : uiPrevious(DAT_146a8c9c0) {
    DAT_146a8c9c0 = auiContext;
  }
  ~MemoryContext() { DAT_146a8c9c0 = uiPrevious; }
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
void FUN_141b0f450(MemoryManager *, unsigned *);
void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
void FUN_141b0f2e0(MemoryManager *, void *, bool);

struct HeapObject {
  static void *operator new(size_t auiSize) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, auiSize, 0, false);
  }
  static void operator delete(void *apMem) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, apMem, false);
  }
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RM = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pObject;
};
namespace BSResource {
class Stream;
}

class NiBinaryStream {
public:
  virtual ~NiBinaryStream();
};
class BSResourceNiBinaryStream : public NiBinaryStream {
public:
  BSResourceNiBinaryStream(const BSTSmartPointer<BSResource::Stream> &arpStream,
                           bool abWritable, bool abBuffered);
  virtual ~BSResourceNiBinaryStream();
  char pad08[0x30 - 0x08];
};

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long m_uiRefCount;
  long DecRefCount() {
    long lCount = _InterlockedDecrement(&m_uiRefCount);
    if (!lCount)
      DeleteThis();
    return lCount;
  }
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};

void FUN_14054a150(void *apTable);
struct BSStreamObjectRefMap : public HeapObject {
  void *pTraits;
  char kTable[0x30];
  ~BSStreamObjectRefMap() { FUN_14054a150(kTable); }
};

class NiStream {
public:
  NiStream();
  virtual ~NiStream();
  char pad08[0x6f8 - 0x08];
};
class BSStream : public NiStream {
public:
  BSStream() { pRefMap = 0; }
  virtual ~BSStream() {
    if (pRefMap)
      delete pRefMap;
    pRefMap = 0;
  }
  bool Load(const char *apFileName, NiBinaryStream *apStream);
  BSStreamObjectRefMap *pRefMap;
  NiPointer<NiRefObject> spPending;
};

class NiTexture;
class BGSTerrainNode;
class BSDistantObjectInstanceRenderer {
public:
  static BSDistantObjectInstanceRenderer &QInstance();
  void SetTextures(NiTexture *apDiffuse, NiTexture *apNormal,
                   NiTexture *apSpecular);
};
int FUN_141c97460(const void *arHandle, bool abFlush);

class BGSDistantObjectBlock : public HeapObject {
public:
  BGSDistantObjectBlock(BGSTerrainNode *apNode, BSStream &arStream);
  void *pad00[5];
  bool bLoaded;
};

namespace BGSBtoDB {
struct DBTraits {
  class ArgsType {
  public:
    BGSTerrainNode *pNode;
    void *pad08;
    void *spDiffuse;
    void *spNormal;
    void *spSpecular;
    NiTexture *QDiffuse() const;
    NiTexture *QNormal() const;
    NiTexture *QSpecular() const;
  };
  static void Create(BSTSmartPointer<BSResource::Stream> &arpStream,
                     const char *apNameText, const ArgsType &arArgs,
                     BGSDistantObjectBlock *&arResult);
};

// src: PC_PDB_2019 0x1407a7010
void DBTraits::Create(BSTSmartPointer<BSResource::Stream> &arpStream,
                      const char *apNameText, const ArgsType &arArgs,
                      BGSDistantObjectBlock *&arResult) {
  MemoryContext kContext(84);
  BSResourceNiBinaryStream nibinaryStream(arpStream, true, false);
  BSStream kstream;
  FUN_141c97460(&arArgs.spDiffuse, true);
  FUN_141c97460(&arArgs.spNormal, true);
  FUN_141c97460(&arArgs.spSpecular, true);
  BSDistantObjectInstanceRenderer::QInstance().SetTextures(
      arArgs.QDiffuse(), arArgs.QNormal(), arArgs.QSpecular());
  if (kstream.Load(apNameText, &nibinaryStream)) {
    arResult = new BGSDistantObjectBlock(arArgs.pNode, kstream);
    arResult->bLoaded = true;
  }
}
}
}   // namespace f4m_1407a7010

// @f4 0x1407a72a0
namespace f4m_1407a72a0 {
// The memory context of the current thread.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Files the allocations of a scope under a memory context.
struct Unknown1407a72a0ContextScope {
    Unknown1407a72a0ContextScope(uint32_t context) : previousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~Unknown1407a72a0ContextScope() { DAT_146a8c9c0 = previousContext; }

    uint32_t previousContext;
};

// A spin lock that one thread may hold only once.  src: PC_PDB_2019 BSNonReentrantSpinLock
struct BSNonReentrantSpinLock {
    uint32_t lockCount;
};

namespace BSResource {
    class Location;

    // The database of one kind of resource entry.  src: PC_PDB_2019 BSResource::IEntryDB
    class IEntryDB {
    public:
        struct PostFlushNotify;

        // src: PC_PDB_2019 BSResource::EntryQueue<BSResource::IEntryDB::PostFlushNotify>
        struct NotifyQueue {
            BSNonReentrantSpinLock Lock;
            PostFlushNotify* pHead;
            PostFlushNotify** ppTail;
        };

        // src: PC_PDB_2019 BSResource::EntryBucketQueue<BSResource::IEntryDB::PostFlushNotify,8>
        struct NotifyBucketQueue {
            NotifyQueue Buckets[8];
            uint32_t uiStep;
        };

        virtual ~IEntryDB();

        NotifyBucketQueue PostFlushNotifyQueue;
    };

    // The part of an entry database shared by all its types.  src: PC_PDB_2019 BSResource::EntryDBBaseUtil
    struct __declspec(align(128)) EntryDBBaseUtil {
        Location* pRootLocation;
        uint32_t ResourcePriorityBase;
        bool bAllowDeadLoadSkipping;
    };

    // src: f4decomp_symbols.json
    void GetLocationRoot(Location*& arpLocation, bool abAllowDefault);
    void RegisterDBForExtension(uint32_t auiExtension, IEntryDB* apDB);
}

// BSResource::EntryDB<BGSBtoDB::DBTraits>, the database of distant object blocks.
// src: PC_PDB_2019 0x1407aa5e0 (its constructor)
class _1407aa5e0_Derived : public BSResource::IEntryDB, public BSResource::EntryDBBaseUtil {
public:
    _1407aa5e0_Derived();
};

namespace BGSBtoDB {
    void InitSDM();
}

// The database singleton, its storage and its file extension.
extern _1407aa5e0_Derived* DAT_145a077c8;
extern _1407aa5e0_Derived DAT_145a077d0;
extern uint32_t DAT_145a077bc;

// Creates the database of distant object blocks under the root location and registers it for its extension.
// src: PC_PDB_2019 0x1407a72a0
void BGSBtoDB::InitSDM()
{
    Unknown1407a72a0ContextScope context(0x54);
    BSResource::Location* proot;
    BSResource::GetLocationRoot(proot, false);
    if (!DAT_145a077c8) {
        DAT_145a077c8 = new (&DAT_145a077d0) _1407aa5e0_Derived;
    }
    DAT_145a077c8->pRootLocation = proot;
    BSResource::RegisterDBForExtension(DAT_145a077bc, DAT_145a077c8);
}
}   // namespace f4m_1407a72a0

// @f4 0x1407a7330
namespace f4m_1407a7330 {
namespace BSResource
{
    class IEntryDB
    {
    public:
        virtual ~IEntryDB();
    };

    bool UnregisterDBExtension(uint32_t uiExtension, IEntryDB*& rpDB);
}

// The thread's memory-context guard (the name is a guess): files the allocations made in its scope under one context.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

// One bucket of BSResource::EntryBucketQueue: a spin flag and a singly linked list of entries.
struct BGSBtoDBEntryBucket
{
    uint32_t uiLock;
    void* pHead;
    void** ppTail;
};

// BSResource::EntryBucketQueue<Entry<BGSDistantObjectBlock*, ...>, 128>: Process takes the next bucket in turn.
struct BGSBtoDBEntryBucketQueue
{
    BGSBtoDBEntryBucket kBuckets[128];
    uint32_t uiNextBucket;
};

// The BSResource::EntryDBBase<...> part of the singleton (the queue's lambda calls its ReleaseEntry).
// Only the queue's offset is known.
struct BGSBtoDBEntryDBBase
{
    uint8_t ucUnknown0[0x14600]; // not used here
    BGSBtoDBEntryBucketQueue kReleaseQueue;
};

// The pdb names the singleton BSResource::EntryDB<BGSBtoDB::DBTraits>::pInstance.
struct BGSBtoDBEntryDB : public BSResource::IEntryDB
{
    uint8_t ucUnknown08[0xf8];   // not used here
    BGSBtoDBEntryDBBase kBase;
};

// The lambda passed to EntryBucketQueue::Process captures the EntryDBBase pointer only.
struct BGSBtoDBReleaseLambda
{
    BGSBtoDBEntryDBBase* pBase;
};

extern uint32_t DAT_145a077bc;
extern BGSBtoDBEntryDB* DAT_145a077c8;

// EntryBucketQueue<..., 128>::Process<lambda>
void FUN_1407a9d90(BGSBtoDBEntryBucketQueue* pQueue, const BGSBtoDBReleaseLambda& rLambda);

namespace BGSBtoDB
{
    void KillSDM();
}

// src: PC_PDB_2019 0x1407a7330
void BGSBtoDB::KillSDM()
{
    MemoryContextScope kContext(84);

    BSResource::IEntryDB* pDB;
    BSResource::UnregisterDBExtension(DAT_145a077bc, pDB);

    BGSBtoDBEntryDBBase* pBase = &DAT_145a077c8->kBase;
    BGSBtoDBReleaseLambda kLambda = { pBase };
    for (int i = 0; i < 128; i++)
        FUN_1407a9d90(&pBase->kReleaseQueue, kLambda);

    // The singleton is destroyed in place, not deleted.
    if (DAT_145a077c8)
    {
        DAT_145a077c8->~BGSBtoDBEntryDB();
        DAT_145a077c8 = 0;
    }
}
}   // namespace f4m_1407a7330

// @f4 0x1407a79a0
namespace f4m_1407a79a0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern uint32_t DAT_145a077a0;                      // uiTotalBlocksAttached

struct ScopedMemoryContext_1407a79a0
{
    uint32_t saved;
    ScopedMemoryContext_1407a79a0(uint32_t v) throw() { saved = DAT_146a8c9c0; DAT_146a8c9c0 = v; }
    ~ScopedMemoryContext_1407a79a0() throw() { DAT_146a8c9c0 = saved; }
};

class NiAVObject;
class NiNode;

struct BGSTerrainNode
{
    char pad00[0x40];
    uint32_t uiFlags;       // 0x40
};

class LODObjectRoot_1407c1fa0
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void AddRemove(NiNode* apNode);     // 0x1e8
};

LODObjectRoot_1407c1fa0* FUN_1407c1fa0(uint32_t auiLevel);
void RemoveVisibilityCallBackForObj_FUN_142809820(NiAVObject* apObj);

class BGSDistantObjectBlock
{
public:
    void Detach();

private:
    void RemoveInstanceGroups();

public:

    BGSTerrainNode* pNode;      // 0x00
    NiNode* spNode;             // 0x08
    char pad10[0x18];
    bool bDoneLoading;          // 0x28
    bool bAttached;             // 0x29
    bool bPrepared;             // 0x2a
};

// src: PC_PDB_2019 0x1407a79a0
void BGSDistantObjectBlock::Detach()
{
    if (bAttached)
    {
        --DAT_145a077a0;
        if (spNode)
            RemoveVisibilityCallBackForObj_FUN_142809820((NiAVObject*)spNode);
    }
    ScopedMemoryContext_1407a79a0 scope(0x54);
    if (spNode)
    {
        if (FUN_1407c1fa0((pNode->uiFlags >> 21) & 0x3fc))
            FUN_1407c1fa0((pNode->uiFlags >> 21) & 0x3fc)->AddRemove(spNode);
    }
    RemoveInstanceGroups();
    bAttached = false;
}
}   // namespace f4m_1407a79a0

// @f4 0x1407a7ae0
namespace f4m_1407a7ae0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_1407a7ae0
{
    explicit ScopedMemoryContext_1407a7ae0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1407a7ae0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(const T1& a, const T2& b) throw() : first(a), second(b) {}
    T1 first;
    T2 second;
};

class NiUpdateData
{
public:
    NiUpdateData() throw() : fTime(0.0f), pCamera(0), pVisibility(0), uiFlags(0) {}
    float fTime;
    void* pCamera;
    void* pVisibility;
    uint32_t uiFlags;
};

class NiAVObject
{
public:
    void Update(NiUpdateData& arData);

    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);   // slot 58 (0x1d0)
};

class NiNode : public NiAVObject
{
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return pObject; }
    T* pObject;
};

namespace BSPreCulledObjects
{
    void AddVisibilityCallBackForObj(NiAVObject* apObj, const BSTTuple<void (*)(void*, bool), void*>& arCallback);
}

class BGSTerrainManager
{
public:
    char pad00[0x28];
    uint32_t uiCurrentLevel;    // 0x28
};

class BGSTerrainNode
{
public:
    void UpdateBlockVisibility();
    uint32_t GetLODLevel() const { return (uiFlags >> 21) & 0x3fc; }

    BGSTerrainManager* pManager;    // 0x00
    char pad08[0x40 - 0x08];
    uint32_t uiFlags;               // 0x40
};

NiNode* FUN_1407c1fa0(uint32_t auiLevel);    // BGSTerrainManager::GetLODObjectRootForLevel

extern NiAVObject* DAT_145a544d8;
extern uint32_t DAT_145a077a0;      // uiTotalBlocksAttached

class BGSDistantObjectBlock
{
public:
    void Attach();

private:
    void Prepare();
    static void UpdateInstanceBlockVisibility(void* apThis, bool abVisible);

    BGSTerrainNode* pNode;                  // 0x00
    NiPointer<NiNode> spNode;               // 0x08
    char pInstanceGroups[0x18];             // 0x10 BSTArray<unsigned int>
    bool bDoneLoading;                      // 0x28
    bool bAttached;                         // 0x29
    bool bPrepared;                         // 0x2a
};

// src: PC_PDB_2019 0x1407a7ae0
void BGSDistantObjectBlock::Attach()
{
    ScopedMemoryContext_1407a7ae0 kContext(0x54);
    if (!bAttached)
    {
        FUN_1407c1fa0(pNode->GetLODLevel())->AttachChild(spNode, true);
        Prepare();
        BGSTerrainNode* pTerrainNode = pNode;
        if (pTerrainNode->GetLODLevel() == pTerrainNode->pManager->uiCurrentLevel)
            pTerrainNode->UpdateBlockVisibility();
        NiUpdateData updateData;
        DAT_145a544d8->Update(updateData);
        bAttached = true;
        ++DAT_145a077a0;
        if (spNode)
        {
            BSTTuple<void (*)(void*, bool), void*> callback(&UpdateInstanceBlockVisibility, this);
            BSPreCulledObjects::AddVisibilityCallBackForObj(spNode, callback);
        }
    }
}
}   // namespace f4m_1407a7ae0

// @f4 0x1407a7e20
namespace f4m_1407a7e20 {
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class BSTriShape;
class BSDynamicTriShape;
class BSMeshLODTriShape;
class BSSubIndexTriShape;
class NiStream;
class NiCloningProcess;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class NiExtraData;
struct NiUpdateData;

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();

private:
    const char* data;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual const NiNode* AsNode() const;
    virtual NiNode* AsNode();
    virtual NiSwitchNode* AsSwitchNode();
    virtual BSFadeNode* AsFadeNode();
    virtual BSMultiBoundNode* AsMultiBoundNode();
    virtual BSGeometry* AsGeometry();
    virtual BSTriShape* AsTriShape();
    virtual BSDynamicTriShape* AsDynamicTriShape();
    virtual BSMeshLODTriShape* AsMeshLODTriShape();
    virtual NiObject* QueryType12();
    virtual BSSubIndexTriShape* AsSubIndexTriShape();
    virtual NiObject* QueryType14();
    virtual NiObject* QueryType15();
    virtual NiObject* QueryType16();
    virtual NiObject* QueryType17();
    virtual NiObject* QueryType18();
    virtual NiObject* QueryType19();
    virtual NiObject* QueryType20();
    virtual NiObject* QueryType21();
    virtual NiObject* QueryType22();
    virtual NiObject* QueryType23();
    virtual NiObject* QueryType24();
    virtual NiObject* QueryType25();
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* other);
    virtual void ProcessClone(NiCloningProcess& cloning);
    virtual void PostLinkObject(NiStream& stream);
    virtual bool StreamCanSkip() const;
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual void* GetControllerManager();
    virtual void* GetStreamableBlock();
    virtual void LinkStreamableBlock(NiStream& stream);
    virtual void* GetGroup() const;
};

template <class T>
class NiPointer
{
public:
    T* get() const { return m_pObject; }

private:
    T* m_pObject;
};

class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;

private:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};

class NiExtraData : public NiObject
{
    BSFixedString m_kName;
};

class NiIntegerExtraData : public NiExtraData
{
public:
    int GetValue() const { return m_iValue; }

private:
    int m_iValue;
};

class NiMatrix3
{
    __m128 m_pEntry[3];
};

class NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiBound
{
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAVObject : public NiObjectNET
{
public:
    virtual void UpdateControllers(NiUpdateData& data);
    virtual void ApplyTransform(const void* rotation, const void* translation, bool onLeft);
    virtual void VisitObjects(void* visitor);
    virtual void SetMaterialNeedsUpdate(bool value);
    virtual void SetDefaultMaterialNeedsUpdate(bool value);
    virtual void SetAppCulled(bool culled);

private:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    uint8_t eMultType;
    uint8_t cMeshLODFadingLevel;
    uint8_t ucCurrentMeshLODLevel;
    uint8_t ucPreviousMeshLODLevel;
};

class BSSubIndexTriShape : public NiAVObject {};

template <class T> class NiTNewInterface;

template <class T, class Allocator>
class NiTArray
{
public:
    virtual ~NiTArray();
    unsigned int GetEffectiveSize() const { return m_usESize; }
    const T& operator[](unsigned int index) const { return m_pBase[index]; }

private:
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {};

class NiNode : public NiAVObject
{
public:
    unsigned int GetChildCount() const { return m_kChildren.GetEffectiveSize(); }
    NiAVObject* GetAt(unsigned int index) const { return m_kChildren[index].get(); }

private:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent
{
public:
    enum { kReference = 0x40, kInitiallyDisabled = 1 << 11 };
    static TESForm* GetFormByNumericID(unsigned int formID);
    unsigned char GetFormType() const { return formType; }
    bool IsDisabled() const { return (formFlags & kInitiallyDisabled) != 0; }

private:
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

namespace BSCoreMessage
{
void Assert(const char* format, ...);
}

class BGSTerrainNode;

class BGSDistantObjectBlock
{
public:
    void UpdateToggles();

private:
    BGSTerrainNode* m_pTerrainNode;
    NiPointer<NiNode> m_spNode;
};

extern const char DAT_142d018b8[];  // ToggleRefID extra-data name.
extern const char DAT_142d018c8[];  // Invalid toggle parent diagnostic.
extern const char DAT_142d01900[];  // Missing toggle parent diagnostic.

// src: PC_PDB_2019 0x1407a7e20
void BGSDistantObjectBlock::UpdateToggles()
{
    unsigned int index = 0;
    const NiNode* root = m_spNode.get();
    unsigned int count = root->GetChildCount();
    if (count) {
        do {
            BSSubIndexTriShape* mesh;
            if (index < count) {
                const NiAVObject* object = root->GetAt(index);
                mesh = object->AsNode()->GetAt(0)->AsSubIndexTriShape();
            } else {
                mesh = 0;
            }
            NiExtraData* extra = mesh->GetExtraData(BSFixedString(DAT_142d018b8));
            if (extra) {
                const unsigned int formID = static_cast<NiIntegerExtraData*>(extra)->GetValue();
                TESForm* form = TESForm::GetFormByNumericID(formID);
                if (form) {
                    if (form->GetFormType() == TESForm::kReference) {
                        const bool disabled = form->IsDisabled();
                        mesh->SetAppCulled(disabled);
                    } else {
                        BSCoreMessage::Assert(DAT_142d018c8, formID);
                    }
                } else {
                    BSCoreMessage::Assert(DAT_142d01900, formID);
                }
            }
            root = m_spNode.get();
            ++index;
            count = root->GetChildCount();
        } while (index < count);
    }
}
}   // namespace f4m_1407a7e20
