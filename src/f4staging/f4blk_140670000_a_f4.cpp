// src/f4staging/f4blk_140670000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <new>

// @f4 0x14067adc0
namespace f4m_14067adc0 {
class TESObjectREFR; class TESNPC; class TESRace; class TESBoundObject; class Actor;
class NiNode; class BSFaceGenNiNode; class NiCamera; class NiTimeController;
class NiExtraDataContainer; class AIProcess; class QueuedFile; class BSFaceGenPendingHeadData;
namespace BSStringPool { class Entry; }
struct BSTSmartPointerIntrusiveRefCount {};
template<class T,class Policy> class BSTSmartPointer { public: T *pObject; };
template<class T> class BSTAtomicValue { public: T value; };

// src: PC_PDB_2019 NiRefObject, BSHandleRefObject. Used reference operations inferred from native call sites.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) == 0) DeleteThis();
    }
    unsigned int m_uiRefCount;
};
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        unsigned int count = static_cast<unsigned int>(_InterlockedExchangeAdd(
            reinterpret_cast<long *>(&m_uiRefCount),-1)) - 1;
        if (!(count & 0x3ff)) DeleteThis();
    }
};
// src: PC_PDB_2019 NiPointer<T>, 8B; this function only default constructs borrowed output wrappers.
template<class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer &operator=(T *next)
    {
        T *old=m_pObject;
        if (old != next)
        {
            if (next) next->IncRefCount();
            m_pObject=next;
            if (old) old->DecRefCount();
        }
        return *this;
    }
    T *operator->() const { return m_pObject; }
    operator T *() const { return m_pObject; }
    T *m_pObject;
};
// src: PC_PDB_2019 BSUntypedPointerHandle<21,5>, BSPointerHandle<TESObjectREFR,...>.
template<unsigned int IndexBits,unsigned int AgeBits> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    unsigned int iBits;
};
template<class T,class Base=BSUntypedPointerHandle<21,5> > class BSPointerHandle : public Base
{
public:
    BSPointerHandle() : Base() {}
    BSPointerHandle(const BSPointerHandle &rhs) : Base(rhs) {}
};
// src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry.
template<class Handle> class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21,5> > {};
extern HandleManager::Entry DAT_1438cd030[];
template<class T,class Manager> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T,BSUntypedPointerHandle<21,5> > &,NiPointer<T> &);
    static void Destroy(const BSPointerHandle<T,BSUntypedPointerHandle<21,5> > &);
};

// src: PC_PDB_2019 IOTask/QueuedFile. Attach only uses the derived fields beyond this prefix.
enum BS_TASK_STATE : int {};
enum MEM_CONTEXT : int {};
class IOTask
{
public:
    virtual ~IOTask();
    void DecRefCount();
    unsigned __int64 iKey;
    IOTask *pLeft,*pRight,**ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};
class QueuedChildren;
class QueuedFile : public IOTask
{
public:
    MEM_CONTEXT eContext;
    NiPointer<QueuedFile> spParent;
    QueuedChildren *pChildren;
    volatile unsigned int uiState;
};

// src: PC_PDB_2019 scene graph prefixes. Unused transform ranges retain their observed extent.
class NiObject : public NiRefObject {};
class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer *pExtra;
};
class NiBound
{
public:
    NiPoint3 m_kCenter;
    union { float m_fRadius; int m_iRadiusAsInt; };
};
class NiUpdateData
{
public:
    NiUpdateData(float time=0.0f) : fTime(time),pCamera(0),Flags(0),RenderObjects(0),FadeNodeDepth(0) {}
    float fTime;
    NiCamera *pCamera;
    unsigned int Flags,RenderObjects,FadeNodeDepth;
};
template<class T,class Owner> class NiTFlags
{
public:
    T value;
};
class NiAVObject : public NiObjectNET
{
public:
    void Update(NiUpdateData &);
    NiNode *m_pkParent;
    unsigned char unusedLocalAndWorldTransforms[128];
    NiBound m_kWorldBound;
    unsigned char unusedPreviousWorldAndCollision[72];
    NiTFlags<unsigned __int64,NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType,cMeshLODFadingLevel,ucCurrentMeshLODLevel,ucPreviousMeshLODLevel;
};
template<class T> class NiTNewInterface;
template<class T,class Allocator> class NiTArray
{
public:
    virtual ~NiTArray();
    T &operator[](unsigned int i) { return m_pBase[i]; }
    T *m_pBase;
    unsigned short m_usMaxSize,m_usSize,m_usESize,m_usGrowBy;
};
template<class T> class NiTObjectArray : public NiTArray<T,NiTNewInterface<T> > {};
class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    BSTAtomicValue<unsigned int> DirtyState;
    float fMeshLODFadeAmount;
};
// Only the used NiNode prefix is declared; no BSFaceGenNiNode allocation occurs here.
class BSFaceGenNiNode : public NiNode {};

class TESFileArray;
class TESFileContainer { public: const TESFileArray *pArray; };
class BaseFormComponent { public: virtual ~BaseFormComponent(); };
class TESForm : public BaseFormComponent
{
public:
    void SetTemporary();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags,iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
// src: PC_PDB_2019 TESObjectREFR. Used primary vslots confirmed against the owned Actor vtable.
class TESObjectREFR : public TESForm,public BSHandleRefObject
{
public:
    static void *operator new(size_t);
    BSPointerHandle<TESObjectREFR> GetHandle();
    virtual void UnusedPrimarySlot001();
    virtual void UnusedPrimarySlot002();
    virtual void UnusedPrimarySlot003();
    virtual void UnusedPrimarySlot004();
    virtual void UnusedPrimarySlot005();
    virtual void UnusedPrimarySlot006();
    virtual void UnusedPrimarySlot007();
    virtual void UnusedPrimarySlot008();
    virtual void UnusedPrimarySlot009();
    virtual void UnusedPrimarySlot010();
    virtual void UnusedPrimarySlot011();
    virtual void UnusedPrimarySlot012();
    virtual void UnusedPrimarySlot013();
    virtual void UnusedPrimarySlot014();
    virtual void UnusedPrimarySlot015();
    virtual void UnusedPrimarySlot016();
    virtual void UnusedPrimarySlot017();
    virtual void UnusedPrimarySlot018();
    virtual void UnusedPrimarySlot019();
    virtual void UnusedPrimarySlot020();
    virtual void UnusedPrimarySlot021();
    virtual void UnusedPrimarySlot022();
    virtual void UnusedPrimarySlot023();
    virtual void UnusedPrimarySlot024();
    virtual void UnusedPrimarySlot025();
    virtual void UnusedPrimarySlot026();
    virtual void UnusedPrimarySlot027();
    virtual void UnusedPrimarySlot028();
    virtual void UnusedPrimarySlot029();
    virtual void UnusedPrimarySlot030();
    virtual void UnusedPrimarySlot031();
    virtual void UnusedPrimarySlot032();
    virtual void UnusedPrimarySlot033();
    virtual void UnusedPrimarySlot034();
    virtual void UnusedPrimarySlot035();
    virtual void UnusedPrimarySlot036();
    virtual void UnusedPrimarySlot037();
    virtual void UnusedPrimarySlot038();
    virtual void UnusedPrimarySlot039();
    virtual void UnusedPrimarySlot040();
    virtual void UnusedPrimarySlot041();
    virtual void UnusedPrimarySlot042();
    virtual void UnusedPrimarySlot043();
    virtual void UnusedPrimarySlot044();
    virtual void UnusedPrimarySlot045();
    virtual void UnusedPrimarySlot046();
    virtual void UnusedPrimarySlot047();
    virtual void UnusedPrimarySlot048();
    virtual void UnusedPrimarySlot049();
    virtual void UnusedPrimarySlot050();
    virtual void UnusedPrimarySlot051();
    virtual void UnusedPrimarySlot052();
    virtual void UnusedPrimarySlot053();
    virtual void UnusedPrimarySlot054();
    virtual void UnusedPrimarySlot055();
    virtual void UnusedPrimarySlot056();
    virtual void UnusedPrimarySlot057();
    virtual void UnusedPrimarySlot058();
    virtual void UnusedPrimarySlot059();
    virtual void UnusedPrimarySlot060();
    virtual void UnusedPrimarySlot061();
    virtual void UnusedPrimarySlot062();
    virtual void UnusedPrimarySlot063();
    virtual void UnusedPrimarySlot064();
    virtual void UnusedPrimarySlot065();
    virtual void UnusedPrimarySlot066();
    virtual void UnusedPrimarySlot067();
    virtual void UnusedPrimarySlot068();
    virtual void UnusedPrimarySlot069();
    virtual void UnusedPrimarySlot070();
    virtual void UnusedPrimarySlot071();
    virtual void UnusedPrimarySlot072();
    virtual void UnusedPrimarySlot073();
    virtual void UnusedPrimarySlot074();
    virtual void UnusedPrimarySlot075();
    virtual void UnusedPrimarySlot076();
    virtual void UnusedPrimarySlot077();
    virtual void UnusedPrimarySlot078();
    virtual void UnusedPrimarySlot079();
    virtual void UnusedPrimarySlot080();
    virtual void UnusedPrimarySlot081();
    virtual void UnusedPrimarySlot082();
    virtual void UnusedPrimarySlot083();
    virtual void UnusedPrimarySlot084();
    virtual void UnusedPrimarySlot085();
    virtual void UnusedPrimarySlot086();
    virtual void UnusedPrimarySlot087();
    virtual void UnusedPrimarySlot088();
    virtual void UnusedPrimarySlot089();
    virtual void UnusedPrimarySlot090();
    virtual void UnusedPrimarySlot091();
    virtual void UnusedPrimarySlot092();
    virtual void UnusedPrimarySlot093();
    virtual void UnusedPrimarySlot094();
    virtual void UnusedPrimarySlot095();
    virtual void UnusedPrimarySlot096();
    virtual void UnusedPrimarySlot097();
    virtual void UnusedPrimarySlot098();
    virtual void UnusedPrimarySlot099();
    virtual void UnusedPrimarySlot100();
    virtual void UnusedPrimarySlot101();
    virtual void UnusedPrimarySlot102();
    virtual void UnusedPrimarySlot103();
    virtual void UnusedPrimarySlot104();
    virtual void UnusedPrimarySlot105();
    virtual void UnusedPrimarySlot106();
    virtual void UnusedPrimarySlot107();
    virtual void UnusedPrimarySlot108();
    virtual void UnusedPrimarySlot109();
    virtual void UnusedPrimarySlot110();
    virtual void UnusedPrimarySlot111();
    virtual void UnusedPrimarySlot112();
    virtual void UnusedPrimarySlot113();
    virtual void UnusedPrimarySlot114();
    virtual void UnusedPrimarySlot115();
    virtual void UnusedPrimarySlot116();
    virtual void UnusedPrimarySlot117();
    virtual void UnusedPrimarySlot118();
    virtual void UnusedPrimarySlot119();
    virtual void UnusedPrimarySlot120();
    virtual void UnusedPrimarySlot121();
    virtual void UnusedPrimarySlot122();
    virtual void UnusedPrimarySlot123();
    virtual void UnusedPrimarySlot124();
    virtual void UnusedPrimarySlot125();
    virtual void UnusedPrimarySlot126();
    virtual void UnusedPrimarySlot127();
    virtual void UnusedPrimarySlot128();
    virtual void UnusedPrimarySlot129();
    virtual void UnusedPrimarySlot130();
    virtual void UnusedPrimarySlot131();
    virtual void UnusedPrimarySlot132();
    virtual void UnusedPrimarySlot133();
    virtual NiAVObject *Load3D(bool);
    virtual void UnusedPrimarySlot135();
    virtual void Set3D(NiAVObject *,bool);
    virtual void UnusedPrimarySlot137();
    virtual void UnusedPrimarySlot138();
    virtual NiAVObject *Get3D() const;
    virtual NiAVObject *Get3D(bool) const;
    virtual void UnusedPrimarySlot141();
    virtual void UnusedPrimarySlot142();
    virtual void UnusedPrimarySlot143();
    virtual void UnusedPrimarySlot144();
    virtual void UnusedPrimarySlot145();
    virtual void UnusedPrimarySlot146();
    virtual void UnusedPrimarySlot147();
    virtual void UnusedPrimarySlot148();
    virtual void UnusedPrimarySlot149();
    virtual void UnusedPrimarySlot150();
    virtual void UnusedPrimarySlot151();
    virtual void OnHeadInitialized();
    virtual void UnusedPrimarySlot153();
    virtual void UnusedPrimarySlot154();
    virtual void UnusedPrimarySlot155();
    virtual void UnusedPrimarySlot156();
    virtual void UnusedPrimarySlot157();
    virtual void UnusedPrimarySlot158();
    virtual void UnusedPrimarySlot159();
    virtual void UnusedPrimarySlot160();
    virtual void UnusedPrimarySlot161();
    virtual void UnusedPrimarySlot162();
    virtual void UnusedPrimarySlot163();
    virtual void UnusedPrimarySlot164();
    virtual void UnusedPrimarySlot165();
    virtual void UnusedPrimarySlot166();
    virtual void UnusedPrimarySlot167();
    virtual void UnusedPrimarySlot168();
    virtual void UnusedPrimarySlot169();
    virtual void SetObjectReference(TESBoundObject *);
    // Remaining event sinks/components and fields are unused; the reference prefix is 272B.
    unsigned char unusedReferenceTail[224];
};

// src: PC_PDB_2019 TESActorBase/TESNPC used prefixes. Unused components retain their measured byte ranges.
class TESBoundObject : public TESForm {};
struct ACTOR_BASE_DATA
{
    int iActorBaseFlags;
    short sXPValueOffset;
    unsigned short sLevel,usCalcLevelMin,usCalcLevelMax,usBaseDisposition,sTemplateUseFlags;
    short sBleedoutOverride;
};
class TESActorBase : public TESBoundObject
{
public:
    unsigned char unusedBoundObjectAndComponentPrefix[80];
    ACTOR_BASE_DATA actorData;
    unsigned char unusedActorBaseComponents[300];
    bool TestActorBaseFlag(unsigned int bit) const
    { return ((static_cast<unsigned int>(actorData.iActorBaseFlags) >> bit) & 1) != 0; }
};
struct RACE_DATA
{
    unsigned char unusedRacePrefix[88];
    unsigned int uiFlags2;
    unsigned char unusedRaceTail[164];
    bool TestFlag2(unsigned int bit) const { return ((uiFlags2 >> bit) & 1) != 0; }
};
class TESRace : public TESForm
{
public:
    unsigned char unusedRaceComponents[352];
    RACE_DATA Data;
};
class TESRaceForm : public BaseFormComponent { public: TESRace *pFormRace; };
struct BSTDefaultScatterTable;
template<class K,class V,class Traits> class BSTHashMap;
class TESNPC : public TESActorBase,public TESRaceForm
{
public:
    void ScaleFaceBones(NiAVObject *,bool) const;
    void ScaleSkinBones(BSPointerHandle<TESObjectREFR>,NiAVObject *,const NiPoint3 *) const;
    void BakeChargenMorphs(NiNode *,NiNode *,const BSTHashMap<BSFixedString,NiPoint3,BSTDefaultScatterTable> *);
    const TESNPC *GetRootFaceNPC() const; // Proper PDB name currently absent from shared bindings.
    unsigned char unusedNPCComponentsAndTail[328];
};
class AIProcess { public: void ClearAll3DUpdateFlags(); };
// src: PC_PDB_2019 resource entry/queue/handle layouts. Stream smart-pointer representation only is used.
namespace BSModelDB { struct DBTraits; }
class BSNonReentrantSpinLock { public: unsigned int uiLock; };
namespace BSResource
{
    class Stream;
    struct FileID { unsigned int uiFile,uiExt; };
    struct ID : public FileID { unsigned int uiDir; };
    struct EntryBase
    {
        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;
        BSTSmartPointer<Stream,BSTSmartPointerIntrusiveRefCount> pStream;
    };
    struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase *); };
    template<class Traits> class EntryDB;
    template<class Traits,class Database> struct EntryDBTraits { struct CArgs; };
    template<class Resource,class Args> class Entry : public EntryBase
    {
    public:
        Entry *pNext;
        Resource Data;
        unsigned int UserFlags;
    };
    template<class EntryType> struct EntryQueue
    {
        void Push(EntryType *);
        BSNonReentrantSpinLock Lock;
        EntryType *pHead,**ppTail;
    };
    template<class EntryType,unsigned int N> struct EntryBucketQueue
    {
        EntryQueue<EntryType> Buckets[N];
        volatile unsigned int uiStep;
        void Push(EntryType *apEntry,unsigned int auiStepDelay)
        {
            auiStepDelay += uiStep;
            auiStepDelay %= N;
            Buckets[auiStepDelay].Push(apEntry);
        }
    };
    template<class Traits> class EntryDB
    {
    public:
        typedef Entry<NiPointer<NiNode>,typename EntryDBTraits<Traits,EntryDB<Traits> >::CArgs> EntryType;
        static EntryDB *GetSingleton();
        // IEntryDB + EntryDBBase's cache/streamer prefix, not otherwise accessed by Attach.
        unsigned char unusedDatabaseBeforeReleaseQueue[0x88700];
        EntryBucketQueue<EntryType,512> ReleaseQueue;
    };
    template<class EntryType,class Database> class RHandleType
    {
    public:
        RHandleType() : pEntry(0) {}
        ~RHandleType()
        {
            EntryType *entry=pEntry;
            if (entry)
            {
                Database *db=Database::GetSingleton();
                if (EntryDBBaseUtil::ReleaseEntryAction(entry)) db->ReleaseQueue.Push(entry,511);
            }
        }
        EntryType *pEntry;
    };
}
typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelDB;
typedef BSResource::EntryDBTraits<BSModelDB::DBTraits,ModelDB>::CArgs ModelCArgs;
typedef BSResource::Entry<NiPointer<NiNode>,ModelCArgs> ModelEntry;
typedef BSResource::RHandleType<ModelEntry,ModelDB> FaceGeomHandle;
extern ModelDB *DAT_1458cd0a0;
namespace BSResource
{
    template<> inline ModelDB *EntryDB<BSModelDB::DBTraits>::GetSingleton() { return DAT_1458cd0a0; }
}

// src: PC_PDB_2019 Actor, full allocation extent with only the two accessed fields declared.
class Actor : public TESObjectREFR
{
public:
    explicit Actor(bool);
    virtual NiAVObject *Load3D(bool);
    virtual void Set3D(NiAVObject *,bool);
    virtual void OnHeadInitialized();
    virtual void SetObjectReference(TESBoundObject *);
    void SetHasChargenSkeleton(bool,bool);
    void SetFaceGenGeomHandle(FaceGeomHandle &);
    unsigned char unusedActorBasesAndFields[496];
    AIProcess *pCurrentProcess;
    unsigned char unusedActorFieldsToMoreFlags[312];
    unsigned int uiMoreFlags;
    unsigned char unusedActorTail[76];
    bool TestMoreFlag(unsigned int bit) const { return ((uiMoreFlags >> bit) & 1) != 0; }
};

// src: PC_PDB_2019 BSFaceGenPendingHeadData.
class BSFaceGenPendingHeadData : public QueuedFile
{
public:
    void Attach(TESObjectREFR *);
    TESNPC *pNPC;
    BSPointerHandle<TESObjectREFR> hActor;
    FaceGeomHandle hFaceGenGeom;
    NiPointer<BSFaceGenNiNode> spFaceNode;
    bool bChargen,bPrepareForShaders,bCreated,bCustomizationPending,bForceBake,bUpdateBodyTint;
};

// Original anonymous-namespace/helper names and signatures are recorded in library-reference.json.
void FUN_14067b970(TESNPC *,NiPointer<BSFaceGenNiNode> &,FaceGeomHandle &,bool,bool,BSFaceGenPendingHeadData *);
void FUN_14067b540(TESNPC *,NiAVObject *);
// PDB helper_func_cdecl metadata identifies a captureless closure; no fields are read by the visitor.
struct EmptyAttachVisitor {};
namespace BSVisit { enum BSVisitControl : int {}; }
BSVisit::BSVisitControl FUN_14067c6e0(NiAVObject *,const EmptyAttachVisitor &);
const TESNPC *FUN_1405b3770(const TESNPC *); // TESNPC::GetRootFaceNPC, proper binding absent.
void FUN_1428201d0(NiAVObject *); // BSShaderUtil::ClearRenderPasses, proper binding absent.
extern bool DAT_143733ce0;
namespace BSFaceGenUtils
{
    void AttachHeadHelper(const TESNPC *,BSFaceGenNiNode *,TESObjectREFR *,Actor *);
}

static_assert(sizeof(NiRefObject)==16,"reference base");
static_assert(sizeof(BSHandleRefObject)==16,"handle reference base");
static_assert(sizeof(NiPointer<BSFaceGenNiNode>)==8,"scene pointer");
static_assert(sizeof(BSPointerHandle<TESObjectREFR>)==4,"actor handle");
static_assert(sizeof(IOTask)==64,"task prefix");
static_assert(sizeof(QueuedFile)==96,"queued file");
static_assert(sizeof(BSFaceGenPendingHeadData)==136,"pending head");
static_assert(offsetof(BSFaceGenPendingHeadData,pNPC)==96,"npc");
static_assert(offsetof(BSFaceGenPendingHeadData,hActor)==104,"actor handle");
static_assert(offsetof(BSFaceGenPendingHeadData,hFaceGenGeom)==112,"geometry handle");
static_assert(offsetof(BSFaceGenPendingHeadData,spFaceNode)==120,"face pointer");
static_assert(offsetof(BSFaceGenPendingHeadData,bForceBake)==132,"force bake");
static_assert(offsetof(BSFaceGenPendingHeadData,bUpdateBodyTint)==133,"body tint");
static_assert(sizeof(TESForm)==32,"form prefix");
static_assert(sizeof(TESObjectREFR)==272,"reference prefix");
static_assert(sizeof(Actor)==1168,"actor allocation size");
static_assert(offsetof(Actor,pCurrentProcess)==768,"process");
static_assert(offsetof(Actor,uiMoreFlags)==1088,"more flags");
static_assert(sizeof(TESActorBase)==432,"actor base prefix");
static_assert(sizeof(TESNPC)==776,"npc layout extent");
static_assert(offsetof(TESActorBase,actorData)==112,"actor base flags");
static_assert(offsetof(TESNPC,pFormRace)==440,"race pointer");
static_assert(offsetof(TESRace,Data)==384,"race data");
static_assert(offsetof(RACE_DATA,uiFlags2)==88,"race secondary flags");
static_assert(sizeof(NiObjectNET)==40,"scene named object");
static_assert(sizeof(NiAVObject)==288,"scene object");
static_assert(sizeof(NiNode)==320,"scene node");
static_assert(offsetof(NiNode,m_kChildren)==288,"child array");
static_assert(offsetof(NiAVObject,m_kWorldBound)==176,"world bound");
static_assert(offsetof(NiAVObject,m_uFlags)==264,"object flags");
static_assert(sizeof(NiUpdateData)==32,"update data");
static_assert(sizeof(BSResource::EntryBase)==24,"entry base");
static_assert(sizeof(ModelEntry)==48,"model entry");
static_assert(sizeof(BSResource::EntryQueue<ModelEntry>)==24,"release queue");
static_assert(offsetof(ModelDB,ReleaseQueue)==0x88700,"release bucket array");
static_assert(sizeof(FaceGeomHandle)==8,"resource handle");

// src: PC_PDB_2019 0x14000ab60; template behavior reconstructed from the native helper.
template<class T,class Manager> inline bool BSPointerHandleManagerInterface<T,Manager>::GetSmartPointer(
    BSPointerHandle<T,BSUntypedPointerHandle<21,5> > &aHandle,NiPointer<T> &spSmartPointerOut)
{
    const unsigned int bits=aHandle.iBits;
    if (bits)
    {
        const unsigned int index=bits & 0x1fffff;
        const unsigned int age=bits & 0x3e00000;
        const HandleManager::Entry &entry=DAT_1438cd030[index];
        spSmartPointerOut=static_cast<T *>(entry.spPointer.m_pObject);
        const unsigned int entryBits=entry.iHandleEntryBits;
        if (!((entryBits >> 26) & 1) || (entryBits & 0x3e00000) != age ||
            (spSmartPointerOut->m_uiRefCount >> 11) != index)
        {
            aHandle.iBits=0;
            spSmartPointerOut=0;
        }
    }
    else spSmartPointerOut=0;
    return spSmartPointerOut.m_pObject != 0;
}

// src: PC_PDB_2019 0x14067adc0
void BSFaceGenPendingHeadData::Attach(TESObjectREFR *apRef)
{
    if (!pNPC || !spFaceNode) return;
    Actor *actor=apRef->cFormType==65 ? static_cast<Actor *>(apRef) : 0;
    if (!actor->TestMoreFlag(5) && (bForceBake || !DAT_143733ce0) &&
        pNPC->pFormRace && pNPC->pFormRace->Data.TestFlag2(18))
    {
        Actor *temp=new Actor(false);
        temp->SetObjectReference(const_cast<TESNPC *>(FUN_1405b3770(pNPC)));
        temp->SetHasChargenSkeleton(true,true);
        temp->pCurrentProcess->ClearAll3DUpdateFlags();
        temp->SetTemporary();
        temp->Load3D(false);
        NiPointer<BSFaceGenNiNode> spfaceNode;
        FaceGeomHandle hgeom;
        FUN_14067b970(pNPC,spfaceNode,hgeom,true,false,0);
        const unsigned int childCount=spfaceNode->m_kChildren.m_usESize;
        for (unsigned int i=0;i<childCount;++i)
        {
            NiAVObject *child=spfaceNode->m_kChildren[i];
            if (child)
            {
                child->m_uFlags.value |= 0x2000;
                child->m_kWorldBound.m_fRadius=0.1f;
            }
        }
        BSFaceGenUtils::AttachHeadHelper(pNPC,spfaceNode,temp,temp);
        if (spfaceNode->m_pkParent)
        {
            pNPC->ScaleFaceBones(temp->Get3D(),true);
            NiUpdateData kupdate;
            temp->Get3D()->Update(kupdate);
            pNPC->BakeChargenMorphs(spFaceNode,spfaceNode,0);
        }
        temp->Set3D(0,true);
        BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::Destroy(temp->GetHandle());
    }
    BSFaceGenUtils::AttachHeadHelper(pNPC,spFaceNode,apRef,actor);
    FUN_14067c6e0(apRef->Get3D(),EmptyAttachVisitor());
    pNPC->ScaleSkinBones(apRef->GetHandle(),apRef->TESObjectREFR::Get3D(),0);
    if (actor->TestMoreFlag(5)) pNPC->ScaleFaceBones(apRef->Get3D(false),true);
    if (!pNPC->TestActorBaseFlag(5)) actor->SetFaceGenGeomHandle(hFaceGenGeom);
    apRef->OnHeadInitialized();
    if (bUpdateBodyTint)
    {
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer(hActor,spref);
        FUN_14067b540(pNPC,spref->Get3D());
    }
    else FUN_1428201d0(spFaceNode);
}
}   // namespace f4m_14067adc0
