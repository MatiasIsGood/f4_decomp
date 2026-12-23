#include "f4_common.h"
#include "MemoryManager.h"
#include <functional>

class ScrapHeap
{
public:
    void* Allocate(uint64_t auiSize, uint64_t auiAlignment);
};

class BSFixedString;

template <class T>
class BSTThreadScrapSTLAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
    ~BSTThreadScrapSTLAllocator() {}

    pointer allocate(size_type n) { return (pointer)MemoryManager::Instance().GetThreadScrapHeap()->Allocate(n * sizeof(T), 8); }
    void deallocate(pointer p, size_type n);
    template <class U> void destroy(U* p) { p->~U(); }
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

template <>
class BSTThreadScrapSTLAllocator<void>
{
public:
    typedef void value_type;
    typedef void* pointer;
    typedef const void* const_pointer;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
};

template <class F>
class BSTThreadScrapFunction : public std::function<F>
{
public:
    BSTThreadScrapFunction() {}
    template <class T>
    BSTThreadScrapFunction(T&& aFunctor);
};

template <class T>
class BSScrapArray;

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    T* operator->() const { return pObject; }
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
        {
            if (_InterlockedDecrement(&p->iRefCount) == 0)
                delete p;
        }
    }
    T* pObject;
};

namespace BSScript
{
    class Variable;
    class Object;
    class IVirtualMachine;
    class IStackCallbackFunctor
    {
    public:
        virtual ~IStackCallbackFunctor();
        void DecRef()
        {
            if (_InterlockedDecrement(&iRefCount) == 0)
                delete this;
        }
        volatile long iRefCount;
    };
    bool ZeroFunctionArguments(BSScrapArray<Variable>& arArgs);
}


template <class T>
class BSTEventSource;

enum BSEventNotifyControl
{
    BSEventNotifyControl_kContinue = 0
};

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvt, BSTEventSource<T>* apSource) = 0;
};

struct BGSLocationLoadedEvent;
struct BGSOnPlayerCompanionDismiss;
struct BGSOnPlayerEnterVertibirdEvent;
struct BGSOnPlayerFallLongDistances;
struct BGSOnPlayerFireWeaponEvent;
struct BGSOnPlayerHealTeammateEvent;
struct BGSOnPlayerModArmorWeaponEvent;
struct BGSOnPlayerCreateRobotEvent;
struct BGSOnPlayerModRobotEvent;
struct BGSOnPlayerSwimmingEvent;
struct BGSOnPlayerUseWorkBenchEvent;
struct BGSOnSpeechChallengeAvailable;
struct TESActivateEvent;
struct TESActorLocationChangeEvent;
struct TESBookReadEvent;
struct TESCellAttachDetachEvent;
struct TESCellFullyLoadedEvent;
struct TESCombatEvent;
struct TESCommandModeCompleteCommandEvent;
struct TESCommandModeEnterEvent;
struct TESCommandModeExitEvent;
struct TESCommandModeGiveCommandEvent;
struct TESDeathEvent;
struct TESDeferredKillEvent;
struct TESDestructionStageChangedEvent;
struct TESEnterBleedoutEvent;
struct TESEnterSneakingEvent;
struct TESEscortWaitStartEvent;
struct TESEscortWaitStopEvent;
struct TESExitFurnitureEvent;
struct TESFurnitureEvent;
struct TESGrabReleaseEvent;
struct TESConsciousnessEvent;
struct TESLimbCrippleEvent;
struct TESLoadGameEvent;
struct TESLocationClearedEvent;
struct TESLockChangedEvent;
struct TESObjectLoadedEvent;
struct TESObjectREFRTranslationEvent;
struct TESOnPCDialogueTargetEvent;
struct TESOpenCloseEvent;
struct TESPickpocketFailedEvent;
struct TESQuestInitEvent;
struct TESResetEvent;
struct TESSellEvent;
struct TESSpellCastEvent;
struct TESSwitchRaceCompleteEvent;
struct TESTriggerEnterEvent;
struct TESTriggerLeaveEvent;
struct WorkshopNPCTransferEvent;
namespace PlayerDifficultySettingChanged
{
    struct Event;
}
namespace RadioManager
{
    struct PipboyTransmitterDetectionEvent;
}
namespace Workshop
{
    struct ItemDestroyedEvent;
    struct ItemMovedEvent;
    struct ItemPlacedEvent;
    struct ItemRepairedEvent;
    struct ItemGrabbedEvent;
    struct PowerOffEvent;
    struct PowerOnEvent;
    struct WorkshopModeEvent;
}

// the per-thread memory context id
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// sets the thread's memory context for a scope
struct MemoryContextScope
{
    explicit MemoryContextScope(uint32_t auiContext) : uiSaved(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiSaved; }

    uint32_t uiSaved;
};

// the handle of a TESObjectREFR: BSHandleRefObject at +0x20
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&iRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long iRefCount;
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual void Unk8B();
    virtual void Unk8C();
    virtual void Unk8D();
    virtual void Unk8E();
    virtual void Unk8F();
    virtual void Unk90();
    virtual void Unk91();
    virtual void Unk92();
    virtual void Unk93();
    virtual void Unk94();
    virtual void Unk95();
    virtual void Unk96();
    virtual void Unk97();
    virtual void Unk98();
    virtual void Unk99();
    virtual void Unk9A();
    virtual void Unk9B();
    virtual void Unk9C();
    virtual void Unk9D();
    virtual void Unk9E();
    virtual void Unk9F();
    virtual void UnkA0();
    virtual void UnkA1();
    virtual void UnkA2();
    virtual void UnkA3();
    virtual void UnkA4();
    virtual void UnkA5();
    virtual void UnkA6();
    virtual void UnkA7();
    virtual void UnkA8();
    virtual void UnkA9();
    virtual void UnkAA();
    virtual void UnkAB();
    virtual void UnkAC();
    virtual void UnkAD();
    virtual void UnkAE();
    virtual void UnkAF();
    virtual void UnkB0();
    virtual void UnkB1();
    virtual void UnkB2();
    virtual void UnkB3();
    virtual void UnkB4();
    virtual void UnkB5();
    virtual void UnkB6();
    virtual void UnkB7();
    virtual void UnkB8();
    virtual void UnkB9();
    virtual void UnkBA();
    virtual void UnkBB();
    virtual void UnkBC();
    virtual void UnkBD();
    virtual void UnkBE();
    virtual void UnkBF();
    virtual bool IsDead(bool abNotEssential) const;    // 0xc0

    uint64_t uiUnk08;
    uint32_t uiFormFlags;     // +0x10
    uint32_t uiFormID;        // +0x14
    uint16_t usUnk18;         // +0x18
    uint8_t cFormType;        // +0x1a
    BSHandleRefObject kHandleRef;    // +0x20

    void DecRefCount() { kHandleRef.DecRefCount(); }
};

class Actor : public TESObjectREFR
{
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

struct TESActiveEffectApplyRemoveEvent
{
    NiPointer<TESObjectREFR> hCaster;           // +0x00
    NiPointer<TESObjectREFR> hTarget;           // +0x08
    uint16_t usActiveEffectUniqueID;            // +0x10
    bool bIsApplied;                            // +0x12
};

struct TESTriggerEvent
{
    NiPointer<TESObjectREFR> spTriggerRef;    // +0x00
    NiPointer<TESObjectREFR> spActionRef;     // +0x08
};

struct TESTrapHitEvent : public TESTriggerEvent
{
    enum TrapHitEventType
    {
        kStart = 0,
        kStop = 1
    };

    TrapHitEventType eEventType;    // +0x10
};

namespace GameScript
{
    class FragmentSystem;
    class ObjectBindPolicy
    {
    public:
        void InitScripts(uint64_t aHandle);
    };

    // packs the handle of one reference as the event's argument
}

namespace BSCore
{
    // wraps a functor in a std::function on the thread's scrap heap
    template <class F, class T>
    std::function<F> CreateThreadScrapFunction(T&& arFunctor)
    {
        return std::function<F>(std::forward<T>(arFunctor), BSTThreadScrapSTLAllocator<void>());
    }

}

template <class F>
template <class T>
BSTThreadScrapFunction<F>::BSTThreadScrapFunction(T&& aFunctor) : std::function<F>(std::forward<T>(aFunctor), BSTThreadScrapSTLAllocator<void>())
{
}


extern const BSFixedString DAT_145adf398;    // sOnEffectStartEventNameC
extern const BSFixedString DAT_145adf3a0;    // sOnEffectFinishEventNameC

// GameScript::HandlePolicy::GetHandleForActiveEffectID
uint64_t FUN_1412e3780(uint16_t ausUniqueID, uint32_t auiTargetFormID);

class GameVM
{
public:
    void ForceReleaseObject(uint64_t aHandle);
    void SendEventToObjectAndRelated(uint64_t aHandle, const BSFixedString& arEventName, const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& arArgs,
                                     const BSTThreadScrapFunction<bool(const BSTSmartPointer<BSScript::Object>&)>& arFilter, const BSTSmartPointer<BSScript::IStackCallbackFunctor>& arCallback) const;
};

namespace BSScript
{
    class IObjectHandlePolicy
    {
    public:
        virtual ~IObjectHandlePolicy();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual uint64_t EmptyHandle() const;
        virtual uint64_t GetHandleForObject(uint32_t auiType, const void* apObject) const;
    };
}

namespace GameScript
{
    class HandlePolicy : public BSScript::IObjectHandlePolicy
    {
    };

    class BasicEventHandler;
}

template <class T, class S>
struct BSTSingletonSDM
{
    bool bInitialized;
};

struct BSTSingletonSDMOpStaticBuffer;

// the arguments lambda of the active effect event: captures the event and the handler
struct ActiveEffectArgsLambda
{
    ActiveEffectArgsLambda(const TESActiveEffectApplyRemoveEvent& arEvt, GameScript::BasicEventHandler* apThis) : rEvt(arEvt), pThis(apThis) {}

    const TESActiveEffectApplyRemoveEvent& rEvt;
    GameScript::BasicEventHandler* pThis;
};

typedef BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)> ScrapArgsFunction;
typedef BSTThreadScrapFunction<bool(const BSTSmartPointer<BSScript::Object>&)> ScrapFilterFunction;

namespace BSScript
{
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk0A();
        virtual void Unk0B();
        virtual void Unk0C();
        virtual void Unk0D();
        virtual void Unk0E();
        virtual void Unk0F();
        virtual void Unk10();
        virtual void Unk11();
        virtual void Unk12();
        virtual void Unk13();
        virtual void Unk14();
        virtual void Unk15();
        virtual void Unk16();
        virtual void Unk17();
        virtual void Unk18();
        virtual void Unk19();
        virtual void Unk1A();
        virtual void Unk1B();
        virtual void Unk1C();
        virtual void Unk1D();
        virtual void Unk1E();
        virtual void Unk1F();
        virtual void Unk20();
        virtual void Unk21();
        virtual void Unk22();
        virtual void Unk23();
        virtual void Unk24();
        virtual void Unk25();
        virtual void Unk26();
        virtual void Unk27();
        virtual void Unk28();
        virtual void Unk29();
        virtual void Unk2A();
        virtual void SendEvent(uint64_t aHandle, const BSFixedString& arEventName, const ScrapArgsFunction& arArgs, const ScrapFilterFunction& arFilter, const BSTSmartPointer<IStackCallbackFunctor>& arCallback) const;    // 0x2b
    };
}

// vftable of the _Func_impl holding the active effect arguments lambda
extern const void* const DAT_142db50b8[];

// the _Func_base whose vftable is set by hand
template <class R, class A>
class __declspec(novtable) ScrapFuncImplBase : public std::_Func_base<R, A>
{
protected:
    explicit ScrapFuncImplBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
};

namespace std
{
    template <>
    class __declspec(novtable) _Func_impl<_Callable_obj<ActiveEffectArgsLambda, false>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
        : public ScrapFuncImplBase<bool, BSScrapArray<BSScript::Variable>&>
    {
    public:
        typedef _Func_base<bool, BSScrapArray<BSScript::Variable>&> _Mybase;
        typedef BSTThreadScrapSTLAllocator<_Func_impl> _Myalty;

        template <class _Other>
        _Func_impl(_Other&& _Val, const _Myalty& _Ax = _Myalty())
            : ScrapFuncImplBase<bool, BSScrapArray<BSScript::Variable>&>(DAT_142db50b8), _Callee(std::forward<_Other>(_Val)), _Myal(_Ax)
        {
        }

        virtual _Mybase* _Copy(void* _Where);
        virtual _Mybase* _Move(void* _Where);
        virtual bool _Do_call(BSScrapArray<BSScript::Variable>& _Args);
        virtual const type_info& _Target_type() const;
        virtual void _Delete_this(bool _Deallocate);
        virtual const void* _Get() const;

        _Callable_obj<ActiveEffectArgsLambda, false> _Callee;
        _Myalty _Myal;
    };
}

namespace GameScript
{
    class BasicEventHandler : public BSTSingletonSDM<BasicEventHandler, BSTSingletonSDMOpStaticBuffer>,
                              public BSTEventSink<BGSLocationLoadedEvent>,
                              public BSTEventSink<BGSOnPlayerCompanionDismiss>,
                              public BSTEventSink<BGSOnPlayerEnterVertibirdEvent>,
                              public BSTEventSink<BGSOnPlayerFallLongDistances>,
                              public BSTEventSink<BGSOnPlayerFireWeaponEvent>,
                              public BSTEventSink<BGSOnPlayerHealTeammateEvent>,
                              public BSTEventSink<BGSOnPlayerModArmorWeaponEvent>,
                              public BSTEventSink<BGSOnPlayerCreateRobotEvent>,
                              public BSTEventSink<BGSOnPlayerModRobotEvent>,
                              public BSTEventSink<BGSOnPlayerSwimmingEvent>,
                              public BSTEventSink<BGSOnPlayerUseWorkBenchEvent>,
                              public BSTEventSink<BGSOnSpeechChallengeAvailable>,
                              public BSTEventSink<PlayerDifficultySettingChanged::Event>,
                              public BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>,
                              public BSTEventSink<TESActiveEffectApplyRemoveEvent>,
                              public BSTEventSink<TESActivateEvent>,
                              public BSTEventSink<TESActorLocationChangeEvent>,
                              public BSTEventSink<TESBookReadEvent>,
                              public BSTEventSink<TESCellAttachDetachEvent>,
                              public BSTEventSink<TESCellFullyLoadedEvent>,
                              public BSTEventSink<TESCombatEvent>,
                              public BSTEventSink<TESCommandModeCompleteCommandEvent>,
                              public BSTEventSink<TESCommandModeEnterEvent>,
                              public BSTEventSink<TESCommandModeExitEvent>,
                              public BSTEventSink<TESCommandModeGiveCommandEvent>,
                              public BSTEventSink<TESDeathEvent>,
                              public BSTEventSink<TESDeferredKillEvent>,
                              public BSTEventSink<TESDestructionStageChangedEvent>,
                              public BSTEventSink<TESEnterBleedoutEvent>,
                              public BSTEventSink<TESEnterSneakingEvent>,
                              public BSTEventSink<TESEscortWaitStartEvent>,
                              public BSTEventSink<TESEscortWaitStopEvent>,
                              public BSTEventSink<TESExitFurnitureEvent>,
                              public BSTEventSink<TESFurnitureEvent>,
                              public BSTEventSink<TESGrabReleaseEvent>,
                              public BSTEventSink<TESConsciousnessEvent>,
                              public BSTEventSink<TESLimbCrippleEvent>,
                              public BSTEventSink<TESLoadGameEvent>,
                              public BSTEventSink<TESLocationClearedEvent>,
                              public BSTEventSink<TESLockChangedEvent>,
                              public BSTEventSink<TESObjectLoadedEvent>,
                              public BSTEventSink<TESObjectREFRTranslationEvent>,
                              public BSTEventSink<TESOnPCDialogueTargetEvent>,
                              public BSTEventSink<TESOpenCloseEvent>,
                              public BSTEventSink<TESPickpocketFailedEvent>,
                              public BSTEventSink<TESQuestInitEvent>,
                              public BSTEventSink<TESResetEvent>,
                              public BSTEventSink<TESSellEvent>,
                              public BSTEventSink<TESSpellCastEvent>,
                              public BSTEventSink<TESSwitchRaceCompleteEvent>,
                              public BSTEventSink<TESTrapHitEvent>,
                              public BSTEventSink<TESTriggerEnterEvent>,
                              public BSTEventSink<TESTriggerLeaveEvent>,
                              public BSTEventSink<Workshop::ItemDestroyedEvent>,
                              public BSTEventSink<Workshop::ItemMovedEvent>,
                              public BSTEventSink<Workshop::ItemPlacedEvent>,
                              public BSTEventSink<Workshop::ItemRepairedEvent>,
                              public BSTEventSink<Workshop::ItemGrabbedEvent>,
                              public BSTEventSink<Workshop::PowerOffEvent>,
                              public BSTEventSink<Workshop::PowerOnEvent>,
                              public BSTEventSink<WorkshopNPCTransferEvent>,
                              public BSTEventSink<Workshop::WorkshopModeEvent>
    {
    public:
        virtual BSEventNotifyControl ProcessEvent(const TESActiveEffectApplyRemoveEvent& arEvt, BSTEventSource<TESActiveEffectApplyRemoveEvent>*) throw();

        GameVM& rGameVM;                                    // +0x1f8
        FragmentSystem& rFragmentSystem;                    // +0x200
        HandlePolicy& rHandlePolicy;                        // +0x208
        ObjectBindPolicy& rObjectBindPolicy;                // +0x210
        BSTSmartPointer<BSScript::IVirtualMachine> pVM;     // +0x218
    };
}

// src: PC_PDB_2019 0x1414587b0
BSEventNotifyControl GameScript::BasicEventHandler::ProcessEvent(const TESActiveEffectApplyRemoveEvent& arEvt, BSTEventSource<TESActiveEffectApplyRemoveEvent>*) throw()
{
    MemoryContextScope kContext(0x12);
    TESObjectREFR* pTarget = arEvt.hTarget;
    if (pTarget && arEvt.usActiveEffectUniqueID)
    {
        Actor* pActor = pTarget->cFormType == 0x41 ? static_cast<Actor*>(pTarget) : 0;
        if (pActor)
        {
            uint64_t hEffect = FUN_1412e3780(arEvt.usActiveEffectUniqueID, pActor->uiFormID);
            ActiveEffectArgsLambda kSendArgs(arEvt, this);
            if (arEvt.bIsApplied)
            {
                rObjectBindPolicy.InitScripts(hEffect);
                ScrapFilterFunction kNoFilter;
                ScrapArgsFunction kArgs(kSendArgs);
                pVM->SendEvent(hEffect, DAT_145adf398, kArgs, kNoFilter, BSTSmartPointer<BSScript::IStackCallbackFunctor>());
            }
            else
            {
                {
                    ScrapFilterFunction kNoFilter;
                    ScrapArgsFunction kArgs(kSendArgs);
                    pVM->SendEvent(hEffect, DAT_145adf3a0, kArgs, kNoFilter, BSTSmartPointer<BSScript::IStackCallbackFunctor>());
                }
                rGameVM.ForceReleaseObject(hEffect);
            }
        }
    }
    return BSEventNotifyControl_kContinue;
}
