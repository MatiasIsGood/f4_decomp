// src/f4staging/f4blk_1409c0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x1409c5010
namespace f4m_1409c5010 {
// BSAnimationGraphManager::ForEachSubGraphManager<EachGraphMgrFunctor> (0x1409c5010): sets a float graph variable on every
// sub graph manager, under the dependent manager lock.

template <class T0, class T1> class BSTArray;

extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Files the allocations of its scope under a memory context and restores the previous one at scope exit.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

namespace AnimationSystemUtils
{
template <class T>
struct SetGraphVariableFunctor
{
    const void* pName;
    T tValue;
};
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

class BSAnimationGraphManager;

// A reference to an object that counts its own references.
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    explicit BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            Release(pPtr);
    }
    static void Release(T* apPtr)
    {
        if (!_InterlockedDecrement(&apPtr->iRefCount))
            apPtr->DeleteThis(1);
    }

    T* pPtr;
};

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

class BSAnimationGraphManager
{
public:
    // A sub manager reference whose low bit is a flag.
    class DependentManagerSmartPtr : public BSTSmartPointer<BSAnimationGraphManager>
    {
    public:
        DependentManagerSmartPtr(const DependentManagerSmartPtr& arOther)
            : BSTSmartPointer<BSAnimationGraphManager>(arOther.QManager())
        {
            uiBits() = arOther.uiBits();
        }
        ~DependentManagerSmartPtr() { pPtr = QManager(); }

        BSAnimationGraphManager* QManager() const
        {
            return reinterpret_cast<BSAnimationGraphManager*>(reinterpret_cast<const uintptr_t&>(pPtr) & ~(uintptr_t)1);
        }
        uintptr_t& uiBits() { return reinterpret_cast<uintptr_t&>(pPtr); }
        const uintptr_t& uiBits() const { return reinterpret_cast<const uintptr_t&>(pPtr); }
    };

    class SubManagerArray : public BSTArrayHeapAllocator, public BSTArrayBase
    {
    public:
        typedef BSTArrayIterator<DependentManagerSmartPtr> iterator;
        iterator begin() { return iterator(size == 0 ? 0 : (DependentManagerSmartPtr*)data); }
        iterator end() { return iterator(size == 0 ? 0 : (DependentManagerSmartPtr*)data + size); }
    };

    virtual void DeleteThis(unsigned int auiFlags);   // slot 0
    void IncRef() { _InterlockedIncrement(&iRefCount); }

    template <class T>
    void ForEachAnimationGraph(T& arFunctor);

    template <class F>
    void ForEachSubGraphManager(F& arFunctor);

    volatile long iRefCount;                    // 0x08
    char cPad0C[0x58 - 0x0C];
    SubManagerArray spSubManagersA;             // 0x58
    char cPad70[0xC8 - 0x70];
    BSSpinLock slUpdateLock;                    // 0xC8
    BSSpinLock slDependentManagerLock;          // 0xD0
    unsigned int uiActiveGraph;                 // 0xD8
    unsigned int uiGenerateDepth;               // 0xDC
};

namespace
{
    // Hands each sub graph manager the float variable to set.
    struct EachGraphMgrFunctor
    {
        void operator()(BSAnimationGraphManager& arManager)
        {
            arManager.ForEachAnimationGraph<AnimationSystemUtils::SetGraphVariableFunctor<float> >(*pFunctor);
        }

        AnimationSystemUtils::SetGraphVariableFunctor<float>* pFunctor;
    };
}

struct Holder : BSTIteratorBase
{
    explicit Holder(BSAnimationGraphManager::DependentManagerSmartPtr* a) : p(a) {}
    BSAnimationGraphManager::DependentManagerSmartPtr* p;
};

// src: PC_PDB_2019 0x1409c5010
template <>
void BSAnimationGraphManager::ForEachSubGraphManager<EachGraphMgrFunctor>(EachGraphMgrFunctor& arFunctor)
{
    MemoryContextScope kContext(0x73);
    BSAutoLock<BSSpinLock> kLock(slDependentManagerLock);
    for (SubManagerArray::iterator it = spSubManagersA.begin(), itEnd = spSubManagersA.end(); it != itEnd; ++it)
    {
        DependentManagerSmartPtr curr(*it);
        Holder h(&curr);
        if (curr.QManager())
            arFunctor(*curr.QManager());
    }
}
}   // namespace f4m_1409c5010

// @f4 0x1409c5600
namespace f4m_1409c5600 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class NiAVObject;
class bhkCharacterController;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (CFilter: a collision filter; the system group is its high 16 bits)
class CFilter
{
public:
    CFilter() {}
    unsigned short GetSystemGroup() const { return reinterpret_cast<const unsigned short*>(&uiFilter)[1]; }

    unsigned int uiFilter;
};

// src: PC_PDB_2019 (bhkCharacterController::SetNoSim)
class bhkCharacterController
{
public:
    void SetNoSim(bool abNoSim) throw();
};

// src: PC_PDB_2019 (Actor: its BSHandleRefObject at 0x20; slot 140 gives its 3D)
class Actor
{
public:
    virtual ~Actor();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual void unresolved_vfunc_58();
    virtual void unresolved_vfunc_59();
    virtual void unresolved_vfunc_60();
    virtual void unresolved_vfunc_61();
    virtual void unresolved_vfunc_62();
    virtual void unresolved_vfunc_63();
    virtual void unresolved_vfunc_64();
    virtual void unresolved_vfunc_65();
    virtual void unresolved_vfunc_66();
    virtual void unresolved_vfunc_67();
    virtual void unresolved_vfunc_68();
    virtual void unresolved_vfunc_69();
    virtual void unresolved_vfunc_70();
    virtual void unresolved_vfunc_71();
    virtual void unresolved_vfunc_72();
    virtual void unresolved_vfunc_73();
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)

    CFilter GetCollisionFilter() const throw();
    bhkCharacterController* GetCharController() const throw();
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20 - 8];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

enum COL_LAYER
{
    COL_LAYER_PASSENGER = 0x21,
};

// src: PC_PDB_2019 (TaskQueueInterface::QueueHavokCollisionLayerGroupChange)
class TaskQueueInterface
{
public:
    void QueueHavokCollisionLayerGroupChange(NiAVObject* apObject, COL_LAYER aeLayer, unsigned int auiGroup) throw();
};

extern TaskQueueInterface* DAT_145ac64f0;   // the task queue interface

// src: PC_PDB_2019 (RefrInteraction: the actor's handle at 0x10)
class RefrInteraction
{
public:
    virtual ~RefrInteraction();

    bool GetTargetAsActor(NiPointer<Actor>& arspTarget) const throw();

    char cInteractionData[0x10 - 8];
    BSPointerHandle<Actor> hActor;   // 0x10
};

class BGSKeyword;

// src: PC_PDB_2019 (PassengerInteraction, 40 bytes: pSeatKeyword at 0x20)
class PassengerInteraction : public RefrInteraction
{
public:
    virtual void InitHavok();

    char cInteractionData2[0x20 - 0x14];
    const BGSKeyword* pSeatKeyword;   // 0x20
};

// Moves the passenger's 3D into the passenger collision layer of its mount's group and stops its character simulation.
// src: PC_PDB_2019 0x1409c5600
void PassengerInteraction::InitHavok()
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
    if (spactor)
    {
        NiPointer<Actor> spmount;
        NiAVObject* p3D = spactor->Get3D();
        if (GetTargetAsActor(spmount))
        {
            const unsigned int uiGroup = spmount->GetCollisionFilter().GetSystemGroup();
            if (uiGroup)
                DAT_145ac64f0->QueueHavokCollisionLayerGroupChange(p3D, COL_LAYER_PASSENGER, uiGroup);
        }
        bhkCharacterController* pController = spactor->GetCharController();
        if (pController)
            pController->SetNoSim(true);
    }
}
}   // namespace f4m_1409c5600

// @f4 0x1409c5b30
namespace f4m_1409c5b30 {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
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
    NiPointer& operator=(T* apObject) {
        T* pOld = pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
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
};

class Actor : public TESObjectREFR {
public:
    void SetMountDismount(bool abFlag);
};

extern Actor* DAT_1459d6fd0;

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {};

struct HandleEntry {
    uint32_t iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.uiHandle;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >> 11) != iIndex) {
            aHandle.uiHandle = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.pObject != 0;
}

namespace TESObjectREFR_Events {
    void SendOnPlayerEnterVertibird(const NiPointer<TESObjectREFR>& ahRef);
}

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

class TESActionData {
public:
    virtual ~TESActionData();
    virtual void* GetSourceActorState() const;
    virtual void ReleaseRefs();
    virtual void* GetSourceBehaviorGraph() const;
    virtual TESActionData* Clone() const;
    virtual bool Process();
};

class SyncQueueObj {
public:
    enum SYNC_STATUS { SYNC_DONE = 0, SYNC_WAITING = 1, SYNC_FAILED = 2 };
    virtual ~SyncQueueObj();
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    long DecRef() { return _InterlockedDecrement(&uiRefCount); }
    volatile long uiRefCount;
protected:
    virtual SYNC_STATUS BeginInteractionImpl(TESActionData& arActionData, bool abInstant);
};

class ProcessLists {
public:
    void AddToSyncQueue(const BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>& arspQueueObj);
};
extern ProcessLists* DAT_1458cee98;

enum INTERACTION_EXIT { INTERACTION_EXIT_0, INTERACTION_EXIT_1, INTERACTION_EXIT_CANCEL };

class BGSKeyword;
class RefrInteraction : public SyncQueueObj {
public:
    bool GetTargetAsActor(NiPointer<Actor>& arspActor) const;
    static bool EndInteraction(const BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>& arspInteraction, INTERACTION_EXIT aeExitType);

    BSPointerHandle<Actor> hActor;
    BSPointerHandle<TESObjectREFR> hTarget;
    uint32_t uiPad18;
    uint32_t uiPad1C;

protected:
    bool GetTargetHas3D() const;
};

class PassengerInteraction : public RefrInteraction {
protected:
    virtual SYNC_STATUS BeginInteractionImpl(TESActionData& arActionData, bool abInstant);

private:
    void BeginMountState();

    const BGSKeyword* pSeatKeyword;
};

// src: PC_PDB_2019 0x1409c5b30
SyncQueueObj::SYNC_STATUS PassengerInteraction::BeginInteractionImpl(TESActionData& arActionData, bool abInstant)
{
    SYNC_STATUS eStatus = SYNC_FAILED;
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
    NiPointer<Actor> spmount;
    if (spactor) {
        if (GetTargetAsActor(spmount)) {
            if (spactor == DAT_1459d6fd0) {
                NiPointer<TESObjectREFR> sptarget;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
                TESObjectREFR_Events::SendOnPlayerEnterVertibird(sptarget);
            }
            if (!abInstant && !arActionData.Process()) {
                EndInteraction(BSTSmartPointer<RefrInteraction>(this), INTERACTION_EXIT_CANCEL);
            } else {
                BeginMountState();
                if (!GetTargetHas3D()) {
                    DAT_1458cee98->AddToSyncQueue(BSTSmartPointer<SyncQueueObj>(this));
                    eStatus = SYNC_WAITING;
                } else {
                    eStatus = SYNC_DONE;
                }
                if (abInstant) {
                    spactor->SetMountDismount(false);
                    spmount->SetMountDismount(false);
                }
            }
        }
    }
    return eStatus;
}
}   // namespace f4m_1409c5b30

// @f4 0x1409c5d10
namespace f4m_1409c5d10 {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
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
    NiPointer& operator=(T* apObject) {
        T* pOld = pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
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
};

class AIProcess;
class MovementControllerNPC;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* pObject;
};

class Actor : public TESObjectREFR {
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
    char actorData[0x300 - sizeof(TESObjectREFR)];
    AIProcess* pCurrentProcess;
};

extern Actor* DAT_1459d6fd0;

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {};

struct HandleEntry {
    uint32_t iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.uiHandle;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >> 11) != iIndex) {
            aHandle.uiHandle = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.pObject != 0;
}


enum SIT_SLEEP_STATE { SIT_SLEEP_STATE_NORMAL = 0 };
class AIProcess {
public:
    void SetSitSleepState(Actor* apActor, SIT_SLEEP_STATE aeState);
};
class MovementControllerNPC {
public:
    void SetAIDriven();
};
class PlayerCamera {
public:
    void StopFurnitureMode(bool abOnFurnitureEnter);
};
extern PlayerCamera* DAT_1458ceb28;
class VertibirdMenu {
public:
    static void OnEndFastTravel();
};

class TESActionData {
public:
    virtual ~TESActionData();
    virtual void* GetSourceActorState() const;
    virtual void ReleaseRefs();
    virtual void* GetSourceBehaviorGraph() const;
    virtual TESActionData* Clone() const;
    virtual bool Process();
};

class SyncQueueObj {
public:
    virtual ~SyncQueueObj();
    volatile long uiRefCount;
};

class BGSKeyword;
class RefrInteraction : public SyncQueueObj {
public:
    bool GetTargetAsActor(NiPointer<Actor>& arspActor) const;

    BSPointerHandle<Actor> hActor;
    BSPointerHandle<TESObjectREFR> hTarget;
    uint32_t uiPad18;
    uint32_t uiPad1C;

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
};

class PassengerInteraction : public RefrInteraction {
protected:
    virtual bool EndInteractionImpl(TESActionData& arActionData, bool abInstant);

    const BGSKeyword* pSeatKeyword;
};

// src: PC_PDB_2019 0x1409c5d10
bool PassengerInteraction::EndInteractionImpl(TESActionData& arActionData, bool abInstant)
{
    bool bResult = false;
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
    NiPointer<Actor> spmount;
    if (spactor) {
        if (GetTargetAsActor(spmount)) {
            if (spactor == DAT_1459d6fd0)
                VertibirdMenu::OnEndFastTravel();
            bResult = arActionData.Process();
            if (spmount->QMovementControllerNPC().pObject)
                spmount->QMovementControllerNPC().pObject->SetAIDriven();
            if (abInstant || !bResult) {
                if (spactor == DAT_1459d6fd0)
                    DAT_1458ceb28->StopFurnitureMode(false);
                if (spactor->pCurrentProcess)
                    spactor->pCurrentProcess->SetSitSleepState(spactor, SIT_SLEEP_STATE_NORMAL);
                Slot15();
            }
        }
    }
    return bResult;
}
}   // namespace f4m_1409c5d10
