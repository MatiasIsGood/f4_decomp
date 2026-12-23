// src/f4staging/f4blk_140f90000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "BSTArray.h"

// @f4 0x140f925f0
namespace f4m_140f925f0 {
namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString() throw();
    BSFixedString(const char* apString) throw();
    ~BSFixedString() throw();

    BSStringPool::Entry* pData;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* apPtr) {
        if (apPtr && apPtr->DecRefCount() == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount<T> >
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        if (pObject) {
            RefCountPolicy::Release(pObject);
        }
    }

    T* pObject;
};

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    long DecRefCount() {
        return _InterlockedDecrement(&uiRefCount);
    }

    volatile long uiRefCount;
};

struct BSAnimationUpdateData {
    BSAnimationUpdateData(float afDeltaTime)
        : pUnk08(0),
          pUnk10(0),
          usUnk18(0xffff),
          bUnk1A(false),
          bUnk1B(false),
          fDeltaTime(afDeltaTime),
          bUnk1C(true),
          bUnk1D(false) {}

    float fDeltaTime;
    void* pUnk08;
    void* pUnk10;
    uint16_t usUnk18;
    bool bUnk1A;
    bool bUnk1B;
    bool bUnk1C;
    bool bUnk1D;
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void IAnimationGraphManagerHolder_01();
    virtual void IAnimationGraphManagerHolder_02();
    virtual void IAnimationGraphManagerHolder_03();
    virtual bool GetAnimationGraphManagerImpl(
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount<BSAnimationGraphManager> >& arManager)
        const;

    bool GetAnimationGraphManager(
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount<BSAnimationGraphManager> >& arManager)
        const {
        return GetAnimationGraphManagerImpl(arManager);
    }

    bool UpdateAnimationGraphManager(const BSAnimationUpdateData& arUpdateData);
    bool SetGraphVariable(const BSFixedString& arVariable, float afValue);
};

class NiUpdateData {
public:
    NiUpdateData(uint32_t auiFlags)
        : uiTime(0), pUnk08(0), uiFlags(auiFlags), uiUnk14(0), uiUnk18(0) {}

    union {
        float fTime;
        uint32_t uiTime;
    };
    void* pUnk08;
    uint32_t uiFlags;
    uint32_t uiUnk14;
    uint32_t uiUnk18;
};

class NiAVObject {
public:
    void UpdateSelected(NiUpdateData& arData);

    bool IsCulled() const {
        return flags.bCulled;
    }

    uint64_t pad00[0x21];
    struct {
        uint64_t bLow : 39;
        uint64_t bCulled : 1;
    } flags;
};

class TESForm {
public:
    virtual ~TESForm();
    virtual void TESForm_01();
    virtual void TESForm_02();
    virtual void TESForm_03();
    virtual void TESForm_04();
    virtual void TESForm_05();
    virtual void TESForm_06();
    virtual void TESForm_07();
    virtual void TESForm_08();
    virtual void TESForm_09();
    virtual void TESForm_0A();
    virtual void TESForm_0B();
    virtual void TESForm_0C();
    virtual void TESForm_0D();
    virtual void TESForm_0E();
    virtual void TESForm_0F();
    virtual void TESForm_10();
    virtual void TESForm_11();
    virtual void TESForm_12();
    virtual void TESForm_13();
    virtual void TESForm_14();
    virtual void TESForm_15();
    virtual void TESForm_16();
    virtual void TESForm_17();
    virtual void TESForm_18();
    virtual void TESForm_19();
    virtual void TESForm_1A();
    virtual void TESForm_1B();
    virtual void TESForm_1C();
    virtual void TESForm_1D();
    virtual void TESForm_1E();
    virtual void TESForm_1F();
    virtual void TESForm_20();
    virtual void TESForm_21();
    virtual void TESForm_22();
    virtual void TESForm_23();
    virtual void TESForm_24();
    virtual void TESForm_25();
    virtual void TESForm_26();
    virtual void TESForm_27();
    virtual void TESForm_28();
    virtual void TESForm_29();
    virtual void TESForm_2A();
    virtual void TESForm_2B();
    virtual void TESForm_2C();
    virtual void TESForm_2D();
    virtual void TESForm_2E();
    virtual void TESForm_2F();
    virtual void TESForm_30();
    virtual void TESForm_31();
    virtual void TESForm_32();
    virtual void TESForm_33();
    virtual void TESForm_34();
    virtual void TESForm_35();
    virtual void TESForm_36();
    virtual void TESForm_37();
    virtual void TESForm_38();
    virtual void TESForm_39();
    virtual void TESForm_3A();
    virtual void TESForm_3B();
    virtual void TESForm_3C();
    virtual void TESForm_3D();
    virtual void TESForm_3E();
    virtual void TESForm_3F();
    virtual void TESForm_40();
    virtual void TESForm_41();
    virtual void TESForm_42();
    virtual void TESForm_43();
    virtual void TESForm_44();
    virtual void TESForm_45();
    virtual void TESForm_46();
    virtual void TESForm_47();
    virtual void TESForm_48();
    virtual void TESForm_49();
    virtual void TESForm_4A();
    virtual void TESForm_4B();
    virtual void TESForm_4C();
    virtual void TESForm_4D();
    virtual void TESForm_4E();
    virtual void TESForm_4F();
    virtual void TESForm_50();
    virtual void TESForm_51();
    virtual void TESForm_52();
    virtual void TESForm_53();
    virtual void TESForm_54();
    virtual void TESForm_55();
    virtual void TESForm_56();
    virtual void TESForm_57();
    virtual void TESForm_58();
    virtual void TESForm_59();
    virtual void TESForm_5A();
    virtual void TESForm_5B();
    virtual void TESForm_5C();
    virtual void TESForm_5D();
    virtual void TESForm_5E();
    virtual void TESForm_5F();
    virtual void TESForm_60();
    virtual void TESForm_61();
    virtual void TESForm_62();
    virtual void TESForm_63();
    virtual void TESForm_64();
    virtual void TESForm_65();
    virtual void TESForm_66();
    virtual void TESForm_67();
    virtual void TESForm_68();
    virtual void TESForm_69();
    virtual void TESForm_6A();
    virtual void TESForm_6B();
    virtual void TESForm_6C();
    virtual void TESForm_6D();
    virtual void TESForm_6E();
    virtual void TESForm_6F();
    virtual void TESForm_70();
    virtual void TESForm_71();
    virtual void TESForm_72();
    virtual void TESForm_73();
    virtual void TESForm_74();
    virtual void TESForm_75();
    virtual void TESForm_76();
    virtual void TESForm_77();
    virtual void TESForm_78();
    virtual void TESForm_79();
    virtual void TESForm_7A();
    virtual void TESForm_7B();
    virtual void TESForm_7C();
    virtual void TESForm_7D();
    virtual void TESForm_7E();
    virtual void TESForm_7F();
    virtual void TESForm_80();
    virtual void TESForm_81();
    virtual void TESForm_82();
    virtual void TESForm_83();
    virtual void TESForm_84();
    virtual void TESForm_85();
    virtual void TESForm_86();
    virtual void TESForm_87();
    virtual void TESForm_88();
    virtual void TESForm_89();
    virtual void TESForm_8A();
    virtual void TESForm_8B();
    virtual NiAVObject* Get3D() const;

    uint64_t formPadding[8];
};

class TESObjectREFR : public TESForm, public IAnimationGraphManagerHolder {};

class Actor : public TESObjectREFR {
public:
    bool IsForceUpdate() const {
        return uiFlags.bForceUpdate;
    }

    uint64_t actorPadding[0x7d];
    uint32_t uiPadding438;
    struct {
        uint32_t bLow : 17;
        uint32_t bForceUpdate : 1;
    } uiFlags;
};

class BGSAction;

class ActionInput {
public:
    enum ACTIONPRIORITY {
        kPriority_0 = 0,
        kPriority_1 = 1,
        kPriority_2 = 2
    };

    struct Data {
        union {
            uint32_t uiData;
            float fData;
            uint16_t us[2];
        };
        Data() {
            us[0] = 0;
            us[1] = 0;
        }
    };

    virtual ~ActionInput();

protected:
    ActionInput(
        ACTIONPRIORITY aePriority,
        TESObjectREFR* apRef,
        BGSAction* apAction,
        TESObjectREFR* apTargetRef,
        Data aData);

public:
    TESObjectREFR* pRef;
    TESObjectREFR* pTargetRef;
    BGSAction* pAction;
    ACTIONPRIORITY ePriority;
    Data data;
};

class TESIdleForm;

class ActionOutput {
public:
    ActionOutput()
        : sEvent(),
          sEvent2(),
          uiUnk38(0),
          pUnk40(0),
          pTargetIdle(0),
          uiUnk50(0) {}

    ~ActionOutput() {}

    BSFixedString sEvent;
    BSFixedString sEvent2;
    uint32_t uiUnk38;
    void* pUnk40;
    TESIdleForm* pTargetIdle;
    uint32_t uiUnk50;
    uint32_t uiUnk54;
};

class BGSActionData : public ActionInput, public ActionOutput {
public:
    BGSActionData(
        ACTIONPRIORITY aePriority,
        TESObjectREFR* apRef,
        BGSAction* apAction,
        TESObjectREFR* apTargetRef,
        Data aData)
        : ActionInput(aePriority, apRef, apAction, apTargetRef, aData),
          ActionOutput(),
          uiActionFlags(0) {}

    virtual ~BGSActionData() {}
    virtual void BGSActionData_01();
    virtual void BGSActionData_02();
    virtual void BGSActionData_03();
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();

    uint32_t uiActionFlags;
};

class TESActionData : public BGSActionData {
public:
    TESActionData(
        ACTIONPRIORITY aePriority,
        TESObjectREFR* apRef,
        BGSAction* apAction,
        TESObjectREFR* apTargetRef = 0,
        Data aData = Data())
        : BGSActionData(aePriority, apRef, apAction, apTargetRef, aData) {}

    virtual ~TESActionData() {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();
};

namespace BSRandom {
float Float0To1();
}

extern BSFixedString DAT_145ad68f0;
extern uint32_t DAT_145ad68f8;
extern "C" void FUN_142be7f50();
extern const BSFixedString DAT_1458d5388;
extern "C" bool FUN_14081d3f0(IAnimationGraphManagerHolder* apHolder, const BSFixedString& arVariable, int aiValue);
extern "C" BGSAction* FUN_140802c30();
extern "C" BGSAction* FUN_140802c50();

namespace BGSAnimationSystemUtils {
bool InitializeActorInstant(Actor& arActor, bool abUpdate3d);
}

// src: PC_PDB_2019 0x140f925f0
bool BGSAnimationSystemUtils::InitializeActorInstant(Actor& arActor, bool abUpdate3d) {
    if ((DAT_145ad68f8 & 1) == 0) {
        DAT_145ad68f8 |= 1;
        new (&DAT_145ad68f0) BSFixedString("fRandomClipStartTimePercentage");
        atexit(FUN_142be7f50);
    }
    bool bSuccess = true;
    BSTSmartPointer<BSAnimationGraphManager> spmanager;
    if (arActor.GetAnimationGraphManager(spmanager)) {
        FUN_14081d3f0(&arActor, DAT_1458d5388, 2);
        arActor.SetGraphVariable(DAT_145ad68f0, BSRandom::Float0To1());

        TESActionData instantActionData(
            ActionInput::kPriority_2, &arActor, FUN_140802c50(), 0, ActionInput::Data());
        if (!instantActionData.DoIt()) {
            FUN_14081d3f0(&arActor, DAT_1458d5388, 0);
            TESActionData actionData(
                ActionInput::kPriority_2, &arActor, FUN_140802c30(), 0, ActionInput::Data());
            bSuccess = actionData.DoIt();
        }

        BSAnimationUpdateData updateData(0.0001f);
        arActor.UpdateAnimationGraphManager(updateData);

        NiAVObject* p3D = arActor.Get3D();
        if (abUpdate3d && bSuccess && p3D && (!p3D->IsCulled() || arActor.IsForceUpdate())) {
            NiUpdateData niUpdateData(0x303);
            p3D->UpdateSelected(niUpdateData);
        }

        FUN_14081d3f0(&arActor, DAT_1458d5388, 0);
    }
    return bSuccess;
}
}   // namespace f4m_140f925f0

// @f4 0x140f928e0
namespace f4m_140f928e0 {
class CountedObject {
public:
    virtual void DeleteThis(uint32_t flags);

    volatile long refCount;
};

// A counted pointer that destroys the object when the count reaches zero.  src: modding community (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : object(0) {}
    ~NiPointer() {
        T* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis(1);
        }
    }
    operator T*() const { return object; }

    T* object;
};

class TargetSource {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool GetTarget(NiPointer<CountedObject>& target);
};

// Records that the visited target matched.
struct MatchFlag {
    bool* matched;
};

struct MatchVisitor {
    MatchFlag* flag;
};

class Process;

struct Actor {
    uint8_t unk00[0x48];
    TargetSource source;
    uint8_t unk50[0x2b0];
    Process* process;
};

bool FUN_140d8a160(Actor* actor);
bool FUN_140e729d0(Process* process);
void FUN_140f96550(CountedObject* target, MatchVisitor* visitor);
void FUN_140f925f0(Actor* actor, bool flag);

// When the actor is not excluded and its current target reports a match, flags the actor.
void FUN_140f928e0(Actor* actor) {
    Process* process = actor->process;
    NiPointer<CountedObject> target;
    if (!FUN_140d8a160(actor) && process && !FUN_140e729d0(process) && actor->source.GetTarget(target)) {
        bool matched = false;
        MatchFlag flag = { &matched };
        MatchVisitor visitor = { &flag };
        FUN_140f96550(target, &visitor);
        if (matched) {
            FUN_140f925f0(actor, true);
        }
    }
}
}   // namespace f4m_140f928e0

// @f4 0x140f92a20
namespace f4m_140f92a20 {
// BSTArray.h does not declare these BSTArrayBase members yet.
void FUN_141b10d00(BSTArrayBase* apArray);
bool FUN_141b10d50(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& arAllocator, uint32_t auiCount, uint32_t auiItemSize);
void FUN_141b10fc0(BSTArrayBase* apArray);

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: RTTI (BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pData(0), uiCapacity(0) {}
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pData;
    uint32_t uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    explicit BSTArray(uint32_t auiReserve)
    {
        FUN_141b10d00(this);
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        FUN_141b10d50(this, allocator, auiReserve, sizeof(T));
    }
    ~BSTArray()
    {
        if (this->pData) {
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->pData)[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

namespace BSStringPool { struct Entry; }
class BSFixedString {
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();

private:
    BSStringPool::Entry* pData;
};

class TESObjectREFR;

// Field names and types from PC_PDB_2019; the constructor form is a guess (the holder pointer is stored as its id).
struct BSAnimationGraphEvent {
    BSAnimationGraphEvent(const TESObjectREFR* apHolder, const BSFixedString& arTag, const BSFixedString& arPayload)
        : uiHolderIDC(reinterpret_cast<__int64>(apHolder)), TagC(arTag), PayloadC(arPayload)
    {
    }

    const __int64 uiHolderIDC;
    const BSFixedString TagC;
    const BSFixedString PayloadC;
};

template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& arEvent);
};

namespace AnimationSystemUtils {
template <class Event>
struct GetEventSourcePointersFunctor {
    GetEventSourcePointersFunctor(BSScrapArray<BSTEventSource<Event>*>& arEventSourceA) : rEventSourceA(arEventSourceA), bSuccessful(false) {}

    BSScrapArray<BSTEventSource<Event>*>& rEventSourceA;
    bool bSuccessful;
};
}

class BSAnimationGraphManager {
public:
    template <class Functor>
    void ForEachAnimationGraph(Functor& arFunctor);
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

namespace AnimationSystemUtils {
// Collects the event sources of every graph of the manager; false when there is none.
template <class Event>
bool GetEventSourcePointers(const BSTSmartPointer<BSAnimationGraphManager>& aspManager, BSScrapArray<BSTEventSource<Event>*>& arEventSourceA)
{
    if (!aspManager) {
        return false;
    }
    GetEventSourcePointersFunctor<Event> functor(arEventSourceA);
    aspManager->ForEachAnimationGraph(functor);
    return functor.bSuccessful;
}
}

namespace BGSAnimationSystemUtils {
bool NotifySinksAnimEvent(const BSTSmartPointer<BSAnimationGraphManager>& aspGraph, const char* apEvent, const char* apPayload, const TESObjectREFR* apRef);
}

// src: PC_PDB_2019 0x140f92a20
bool BGSAnimationSystemUtils::NotifySinksAnimEvent(const BSTSmartPointer<BSAnimationGraphManager>& aspGraph, const char* apEvent, const char* apPayload, const TESObjectREFR* apRef)
{
    bool bResult = false;
    if (aspGraph) {
        BSScrapArray<BSTEventSource<BSAnimationGraphEvent>*> psourceA(2);
        if (AnimationSystemUtils::GetEventSourcePointers(aspGraph, psourceA)) {
            for (uint32_t i = 0; i < psourceA.size; ++i) {
                psourceA[i]->Notify(BSAnimationGraphEvent(apRef, BSFixedString(apEvent), BSFixedString(apPayload)));
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140f92a20
