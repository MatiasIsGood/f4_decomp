// src/f4staging/f4blk_1409c0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1409c60c0
namespace f4m_1409c60c0 {
class HandleManager;
class BGSKeyword;
struct BSTSmartPointerIntrusiveRefCount;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct BSHandleEntry
{
    unsigned int uiHandleInfo;
    unsigned int pad04;
    BSHandleRefObject* pObject;
};

extern BSHandleEntry DAT_1438cd030[];

struct LoadedData { uint8_t unk[0x20]; uint8_t flags; };

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t unk30[0x18];
    LoadedData* pLoaded;
    uint64_t unkF8[3];
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    uint64_t unk08;
    uint64_t unk10;
};

class ActorState
{
public:
    virtual ~ActorState();
    uint32_t uiFlags08;
    uint32_t uiFlags0C;
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    int FUN_140db8920();
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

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

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

bool FUN_140023870(const BSPointerHandle<Actor>& arHandle, NiPointer<Actor>& arSmartPointer)
{
    unsigned int uiHandle = arHandle.m_handle.m_handle;
    if (uiHandle != 0)
    {
        unsigned int uiIndex = uiHandle & 0x1fffff;
        unsigned int uiAge = uiHandle & 0x3e00000;
        BSHandleEntry* pEntry = &DAT_1438cd030[uiIndex];
        BSHandleRefObject* pRef = pEntry->pObject;
        Actor* pObj = pRef ? static_cast<Actor*>(pRef) : 0;
        arSmartPointer = pObj;
        unsigned int uiInfo = pEntry->uiHandleInfo;
        if (((uiInfo >> 26) & 1) == 0 || (uiInfo & 0x3e00000) != uiAge || (arSmartPointer->m_uiRefCount >> 11) != uiIndex)
        {
            arSmartPointer = 0;
        }
    }
    else
    {
        arSmartPointer = 0;
    }
    return arSmartPointer != 0;
}

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRef();
    }
    ~BSTSmartPointer()
    {
        if (m_pObject)
            m_pObject->DecRef();
    }

    T* m_pObject;
};

enum INTERACTION_EXIT
{
    INTERACTION_EXIT_NORMAL = 0,
    INTERACTION_EXIT_QUICK = 1,
    INTERACTION_EXIT_INSTANT = 2
};

class SyncQueueObj
{
public:
    enum SYNC_STATUS
    {
        SYNC_DONE = 0,
        SYNC_WAIT = 1,
        SYNC_FAILED = 2
    };

    virtual void DeleteThis(unsigned int auiFlags);
    virtual SYNC_STATUS QueuedSync() = 0;

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            DeleteThis(1);
    }

    long uiRefCount;
};

class RefrInteraction : public SyncQueueObj
{
public:
    BSPointerHandle<Actor> GetActorHandle() const { return hActor; }
    bool GetTargetAsActor(NiPointer<Actor>& arspActor) const;
    static bool EndInteraction(const BSTSmartPointer<RefrInteraction>& arspInteraction, INTERACTION_EXIT aeExit);

    BSPointerHandle<Actor> hActor;
    BSPointerHandle<TESObjectREFR> hTargetRefr;
    bool bSynced;
};

class PassengerInteraction : public RefrInteraction
{
protected:
    virtual SYNC_STATUS QueuedSync();

private:
    SYNC_STATUS SyncWithMount(const NiPointer<Actor>& arspActor, const NiPointer<Actor>& arspMount);

public:
    const BGSKeyword* pSeatKeyword;
};


struct NiAVObject;
struct NiNode;
struct NiTransform { float m[16]; };
struct CFilter { uint16_t lo; uint16_t group; };
struct TaskQueueInterface;
extern TaskQueueInterface* DAT_145ac64f0;
extern NiTransform DAT_145c08db0;
void FUN_1409c63e0_qhc(TaskQueueInterface*, NiAVObject*, int, unsigned int);
BGSKeyword* FUN_1409c63e0_dsk(const TESObjectREFR&, const TESObjectREFR&);
NiNode* FUN_1409c63e0_gan(NiAVObject*, const BGSKeyword*);
bool FUN_1409c63e0_add(TESObjectREFR*, TESObjectREFR*, NiAVObject*, const NiTransform&, bool);
CFilter FUN_1409c63e0_gcf(const Actor*);
NiAVObject* FUN_1409c63e0_g3d(Actor*);
NiAVObject* FUN_1409c63e0_g3df(Actor*, bool);

SyncQueueObj::SYNC_STATUS FUN_1409c63e0(PassengerInteraction* self, const NiPointer<Actor>& arspActor, const NiPointer<Actor>& arspMount)
{
    if (!arspActor.m_pObject || !arspMount.m_pObject)
        return SyncQueueObj::SYNC_FAILED;
    NiAVObject* pMount3D = FUN_1409c63e0_g3d(arspMount.m_pObject);
    NiAVObject* pActor3D = FUN_1409c63e0_g3df(arspActor.m_pObject, false);
    if (!pMount3D || !pActor3D)
        return SyncQueueObj::SYNC_WAIT;
    CFilter filter = FUN_1409c63e0_gcf(arspMount.m_pObject);
    if (filter.group != 0)
    {
        LoadedData* pLoaded = arspActor.m_pObject->pLoaded;
        if (pLoaded && (pLoaded->flags & 1))
        {
            FUN_1409c63e0_qhc(DAT_145ac64f0, pActor3D, 0x21, filter.group);
        }
    }
    if (!self->pSeatKeyword)
    {
        BGSKeyword* pKw = FUN_1409c63e0_dsk(*arspActor.m_pObject, *arspMount.m_pObject);
        if (pKw)
            self->pSeatKeyword = pKw;
    }
    NiAVObject* pAttach = reinterpret_cast<NiAVObject*>(FUN_1409c63e0_gan(pMount3D, self->pSeatKeyword));
    if (!pAttach)
        pAttach = pMount3D;
    if (FUN_1409c63e0_add(arspActor.m_pObject, arspMount.m_pObject, pAttach, DAT_145c08db0, false))
    {
        self->bSynced = true;
        return SyncQueueObj::SYNC_DONE;
    }
    return SyncQueueObj::SYNC_FAILED;
}

// src: PC_PDB_2019 0x1409c60c0
SyncQueueObj::SYNC_STATUS PassengerInteraction::QueuedSync()
{
    SYNC_STATUS eStatus = SYNC_FAILED;
    NiPointer<Actor> spactor;
    FUN_140023870(GetActorHandle(), spactor);
    NiPointer<Actor> spmount;
    if (spactor)
    {
        if (spactor->FUN_140db8920() <= 1 && GetTargetAsActor(spmount))
        {
            if ((spactor->uiFlags0C & 0xc0000) != 0x80000)
                EndInteraction(BSTSmartPointer<RefrInteraction>(this), INTERACTION_EXIT_INSTANT);
            else
                eStatus = FUN_1409c63e0(this, spactor, spmount);
        }
    }
    return eStatus;
}
}   // namespace f4m_1409c60c0

// @f4 0x1409c61e0
namespace f4m_1409c61e0 {
extern __declspec(thread) bool DAT_146a8d539;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long uiRefCount;
    void DecRefCount() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T> class NiPointer {
public:
    NiPointer() : pObject(0) {}
    ~NiPointer() {
        if (pObject)
            pObject->DecRefCount();
    }
    void Set(T* apObject) {
        T* pold = pObject;
        if (pold != apObject) {
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pold)
                pold->DecRefCount();
        }
    }
    T* get() const { return pObject; }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* pObject;
};

class CFilter {
public:
    CFilter() {}
    unsigned short GetSystemGroup() const { return static_cast<unsigned short>(uiFilter >> 16); }
    uint32_t uiFilter;
};

class ExtraDataList;
class NiAVObject;
class bhkCharacterController {
public:
    void SetNoSim(bool abNoSim);
};

class TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    char formState[8];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char refData[0xd0];
    ExtraDataList* extraList;
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
};

class Actor : public TESObjectREFR {
public:
    CFilter GetCollisionFilter() const;
    bhkCharacterController* GetCharController() const;
};

struct ActorVirtuals {
    void* slots[139];
    NiAVObject* (*Get3D)(const Actor*, bool);
};
static inline NiAVObject* Get3D(const Actor* apActor, bool abFirstPerson) {
    return (*reinterpret_cast<ActorVirtuals* const*>(apActor))->Get3D(apActor, abFirstPerson);
}

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {};

struct HandleEntry {
    uint32_t state;
    BSHandleRefObject* object;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        unsigned value = aHandle.uiHandle;
        if (!value) {
            spSmartPointerOut.Set(0);
        } else {
            unsigned index = value & 0x1fffff;
            HandleEntry& entry = DAT_1438cd030[index];
            spSmartPointerOut.Set(static_cast<T*>(entry.object));
            if (!(entry.state & 0x4000000) || ((entry.state ^ value) & 0x3e00000) != 0 ||
                (static_cast<unsigned>(spSmartPointerOut.get()->uiRefCount) >> 11) != index) {
                aHandle.uiHandle = 0;
                spSmartPointerOut.Set(0);
            }
        }
        return spSmartPointerOut.get() != 0;
    }
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* apObject) : pObject(apObject) {
        if (pObject)
            pObject->IncRef();
    }
    ~BSTSmartPointer() {
        T* pold = pObject;
        if (pold && pold->DecRef() == 0)
            delete pold;
    }
    T* pObject;
};

class RefrInteraction;
class ExtraDataList {
public:
    void AddInteraction(const BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>& arspInteraction);
};

class BGSKeyword;
class RefrInteraction {
public:
    virtual ~RefrInteraction();
    bool GetTargetAsActor(NiPointer<Actor>& arspActor) const;
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    long DecRef() { return _InterlockedDecrement(&uiRefCount); }

    volatile long uiRefCount;
    uint32_t uiPad0C;
    BSPointerHandle<Actor> hActor;
    BSPointerHandle<TESObjectREFR> hTarget;
    uint32_t uiPad18;
    uint32_t uiPad1C;

protected:
    virtual void FinishLoadGameImpl();
};

class PassengerInteraction : public RefrInteraction {
public:
    static BGSKeyword* DetermineSeatKeyword(const TESObjectREFR& arRider, const TESObjectREFR& arMount);

protected:
    virtual void FinishLoadGameImpl();

    const BGSKeyword* pSeatKeyword;
};

class bhkNPCollisionObject;
class hknpBSWorld;
enum COL_LAYER { COL_LAYER_PASSENGER = 0x21 };
namespace bhkUtilFunctions {
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
    void SetLayerAndGroup(NiAVObject* apObject, COL_LAYER aeLayer, unsigned int aiGroup);
}
extern hknpBSWorld* FUN_141d7f860(const bhkNPCollisionObject* self);
extern void FUN_141d6d890(const hknpBSWorld* self);
extern void FUN_141d6d8f0(const hknpBSWorld* self);
extern void FUN_141d6d8b0(const hknpBSWorld* self);

struct WorldLock {
    enum Mode { Read, Write, None };
    hknpBSWorld* pWorld;
    Mode eMode;
    WorldLock(hknpBSWorld* apWorld) : eMode(Write) {
        if (!DAT_146a8d539) {
            pWorld = apWorld;
            if (pWorld)
                FUN_141d6d890(pWorld);
        } else {
            eMode = None;
            pWorld = 0;
        }
    }
    ~WorldLock() {
        if (pWorld) {
            if (eMode == Read)
                FUN_141d6d8f0(pWorld);
            else
                FUN_141d6d8b0(pWorld);
        }
    }
};

// src: PC_PDB_2019 0x1409c61e0
void PassengerInteraction::FinishLoadGameImpl()
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
    if (spactor) {
        NiPointer<Actor> spmount;
        unsigned int uiGroup = 0;
        if (GetTargetAsActor(spmount)) {
            uiGroup = spmount->GetCollisionFilter().GetSystemGroup();
            spmount->extraList->AddInteraction(BSTSmartPointer<RefrInteraction>(this));
        }
        NiAVObject* p3D = Get3D(spactor, false);
        if (p3D && uiGroup) {
            bhkNPCollisionObject* pcollision = bhkUtilFunctions::FindFirstCollisionObject(p3D);
            WorldLock lock(pcollision ? FUN_141d7f860(pcollision) : 0);
            bhkUtilFunctions::SetLayerAndGroup(p3D, COL_LAYER_PASSENGER, uiGroup);
        }
        bhkCharacterController* pcontroller = spactor->GetCharController();
        if (pcontroller)
            pcontroller->SetNoSim(true);
        if (spmount) {
            BGSKeyword* pkeyword = DetermineSeatKeyword(*spactor, *spmount);
            if (pkeyword)
                pSeatKeyword = pkeyword;
        }
    }
}
}   // namespace f4m_1409c61e0

// @f4 0x1409c65f0
namespace f4m_1409c65f0 {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
struct OBJ_REFR
{
    NiPoint3A rotation;                    // +00 guess
    NiPoint3A position;                 // +10 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    void SetLocationOnReference(const NiPoint3&);
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
};

class bhkCharacterController;
class Actor : public TESObjectREFR {
public:
    bhkCharacterController* GetCharController() const;
    void SetMountDismount(bool);
};
class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class NiNode;
class NiTimeController;
class NiExtraDataContainer;
struct BSStringPool { struct Entry; };
class BSFixedString { public: BSStringPool::Entry* pData; };
class NiObject : public NiRefObject {};
class NiObjectNET : public NiObject {
public:
    BSFixedString name;   // field names inferred
    NiPointer<NiTimeController> controllers;
    NiExtraDataContainer* extraData;
};

class __declspec(align(16)) NiPoint4 { public: float x, y, z, w; };
class NiMatrix3 { public: NiPoint4 m_pEntry[3]; };
class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

namespace BGSBodyPartDefs { enum LIMB_ENUM { Limb0 }; }
namespace ActorUtils {
NiAVObject* GetBodyPart3D(const Actor&, const BGSBodyPartDefs::LIMB_ENUM&, bool, bool);
}

class TaskQueueInterface {
public:
    void QueueActorMoveCharController(Actor* __restrict, bool);
};
extern TaskQueueInterface* DAT_145ac64f0;

class SyncQueueObj {
public:
    virtual ~SyncQueueObj();
    long uiRefCount;
};
class RefrInteraction : public SyncQueueObj {
public:
    bool GetTargetAsActor(NiPointer<Actor>&) const;
    static void ClearAllInteractions(TESObjectREFR&);
    BSPointerHandle<Actor> hActor;   // name inferred from handle lookup
};
class PassengerInteraction : public RefrInteraction {
    void EndMountState();
};

// src: PC_PDB_2019 0x1409c65f0
void PassengerInteraction::EndMountState()
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
    if (spactor) {
        if (spactor->GetCharController()) {
            NiAVObject* bodyPart = ActorUtils::GetBodyPart3D(*spactor, BGSBodyPartDefs::Limb0, false, false);
            NiPoint3 pos = spactor->data.position;
            const NiPoint3& location = bodyPart ? bodyPart->m_kWorld.m_Translate : pos;
            pos.x = location.x;
            pos.y = location.y;
            spactor->SetLocationOnReference(pos);
            DAT_145ac64f0->QueueActorMoveCharController(spactor, true);
        }
        NiPointer<Actor> spmount;
        if (GetTargetAsActor(spmount)) {
            spactor->SetMountDismount(false);
            spmount->SetMountDismount(false);
        }
        ClearAllInteractions(*spactor);
    }
}
}   // namespace f4m_1409c65f0

// @f4 0x1409c6870
namespace f4m_1409c6870 {
class NiNode;

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void* GetRTTI() const;
    virtual NiNode* IsNodeConst() const;
    virtual NiNode* IsNode();
};

class NiNode : public NiAVObject {
};

class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    void* pData;
};

namespace BSConnectPoint {
NiNode* FindOrCreateNode(NiNode* apParent, const BSFixedString& arName, const char* apPrefix, NiNode* apSource,
                         void (*apCallback)(NiAVObject*, NiNode*));
}

// The object whose attach node name is used (vtable slot 58).
class PassengerNodeSource {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43();
    virtual void Slot44(); virtual void Slot45(); virtual void Slot46(); virtual void Slot47();
    virtual void Slot48(); virtual void Slot49(); virtual void Slot50(); virtual void Slot51();
    virtual void Slot52(); virtual void Slot53(); virtual void Slot54(); virtual void Slot55();
    virtual void Slot56(); virtual void Slot57();
    virtual const char* GetNodeName();
};

// The captureless callback lambda passed to FindOrCreateNode.
void FUN_1409c6960(NiAVObject* apObject, NiNode* apNode);

namespace BSVisit { enum BSVisitControl { kContinue = 0, kStop = 1 }; }

// Closure of the lambda in PassengerInteraction.cpp (all captures by reference): a node visitor that creates the
// passenger attach node under the first node it is given and stops.
struct PassengerAttachLambda_1409c6870 {
    BSVisit::BSVisitControl FUN_1409c6870(NiNode* apNode) const;

    NiNode*& rpResult;
    PassengerNodeSource*& rpSource;
    NiAVObject*& rpAttach;
};

// src: PC_PDB_2019 0x1409c6870
BSVisit::BSVisitControl PassengerAttachLambda_1409c6870::FUN_1409c6870(NiNode* apNode) const
{
    BSVisit::BSVisitControl eResult = BSVisit::kContinue;
    if (apNode) {
        NiNode* pAttach = rpAttach ? rpAttach->IsNode() : 0;
        rpResult = BSConnectPoint::FindOrCreateNode(apNode, BSFixedString(rpSource->GetNodeName()), 0, pAttach, FUN_1409c6960);
        if (rpResult)
            eResult = BSVisit::kStop;
    }
    return eResult;
}
}   // namespace f4m_1409c6870
