#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <new>
#include <utility>
#include <type_traits>

// the per-thread memory context id
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// sets the thread's memory context for a scope
struct MemoryContextScope
{
    explicit MemoryContextScope(uint32_t auiContext) : uiSaved(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiSaved; }

    uint32_t uiSaved;
};

enum BSEventNotifyControl
{
    BSEventNotifyControl_kContinue = 0
};

namespace BSContainer
{
    enum ForEachResult
    {
    };
}

class ScrapHeap
{
public:
    void* Allocate(uint64_t auiSize, uint64_t auiAlignment);
};

class BGSRefAlias;

class IAliasFunctor
{
public:
    virtual BSContainer::ForEachResult operator()(const BGSRefAlias& arAlias) = 0;
};

class TESObjectREFR
{
public:
    bool HasAlias() const;
    void ForEachAlias(IAliasFunctor* apFunctor);

    void* pVtable;
    uint64_t uiUnk08;
    uint32_t uiFormFlags;     // +0x10
    uint32_t uiFormID;        // +0x14
    uint16_t usUnk18;         // +0x18
    uint8_t cFormType;        // +0x1a
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

struct BGSRadiationDamageEvent;

struct TESMagicEffectApplyEvent
{
    NiPointer<TESObjectREFR> hTarget;
    NiPointer<TESObjectREFR> hCaster;
    uint32_t uiMagicEffectFormID;
};

class TESForm
{
public:
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    void* pVtable;
    uint64_t uiUnk08;
    uint32_t uiFormFlags;     // +0x10
    uint32_t uiFormID;        // +0x14
    uint16_t usUnk18;         // +0x18
    uint8_t cFormType;        // +0x1a
};

class EffectSetting : public TESForm
{
};

template <class T>
class BSTEventSource;

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* apSource) = 0;
};

struct TESHitEvent;

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

struct BSTDefaultScatterTable;

template <class K, class V, class TABLE>
class BSTHashMap
{
public:
    uint64_t uiPad00;
    uint32_t uiPad08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    void* pSentinel;
    uint64_t uiAllocatorPad;
    void* pEntries;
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
        virtual void Unk2B();
        virtual void Unk2C();
        virtual void Unk2D();
        virtual void Unk2E();
        virtual void Unk2F();
        virtual void Unk30();
        virtual void Unk31();
        virtual void Unk32();
        virtual IObjectHandlePolicy& GetObjectHandlePolicy();
    };
}

template <class T>
class BSTThreadScrapSTLAllocator
{
public:
    BSTThreadScrapSTLAllocator() {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    template <class U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&)
    {
    }
    ~BSTThreadScrapSTLAllocator() {}

    T* allocate(size_t auiCount) { return (T*)MemoryManager::Instance().GetThreadScrapHeap()->Allocate(auiCount * sizeof(T), 8); }
};

template <class F>
class BSTThreadScrapFunction;

template <class T>
class BSTThreadScrapFunction<void(const T&)>
{
public:
    // std::_Func_base<void, const T&>
    class __declspec(novtable) ImplBase
    {
    public:
        virtual ImplBase* _Copy(void* apWhere);
        virtual ImplBase* _Move(void* apWhere);
        virtual void _Do_call(const T& arArg);
        virtual const void* _Target_type() const;
        virtual void _Delete_this(bool abDeallocate);

    protected:
        ImplBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
    };

    template <class _Fx>
    BSTThreadScrapFunction(const _Fx& _Func)
    {
        _Reset_alloc(_Func, BSTThreadScrapSTLAllocator<void>());
    }
    template <class _Fty, class _Alloc>
    void _Reset_alloc(_Fty&& _Val, _Alloc _Ax)
    {
        _Do_alloc(std::forward<_Fty>(_Val), _Ax);
    }
    template <class _Fty, class _Alloc>
    void _Do_alloc(_Fty&& _Val, _Alloc _Ax)
    {
        typedef typename std::decay<_Fty>::type::Impl _Myimpl;
        void* _Vptr = 0;
        _Myimpl* _Ptr = 0;
        if (sizeof(_Myimpl) <= sizeof(_Space))
        {
            _Vptr = &_Space;
            _Ptr = ::new (_Vptr) _Myimpl(std::forward<_Fty>(_Val));
        }
        else
        {
            BSTThreadScrapSTLAllocator<_Myimpl> _Al = _Ax;
            _Vptr = _Al.allocate(1);
            _Ptr = ::new (_Vptr) _Myimpl(std::forward<_Fty>(_Val), _Al);
        }
        _Impl = _Ptr;
    }
    ~BSTThreadScrapFunction()
    {
        if (_Impl)
            _Impl->_Delete_this(!_Local());
    }
    bool _Local() const { return (const void*)_Impl == (const void*)&_Space; }

    union
    {
        void* _Pfnalign;
        char _Alias[24];
    } _Space;
    ImplBase* _Impl;
};

namespace GameScript
{
    namespace Internal
    {
        class MagicEffectApplyRegistrationList;
    }

    template <class T>
    class DispatchAndClean : public IAliasFunctor
    {
    public:
        template <class L>
        DispatchAndClean(BSScript::IObjectHandlePolicy& arPolicy, BSTHashMap<uint64_t, BSTSmartPointer<T>, BSTDefaultScatterTable>& arMap, const L& arFunctor)
            : rPolicy(arPolicy), rMap(arMap), fFunctor(arFunctor)
        {
        }

        ~DispatchAndClean() {}

        virtual BSContainer::ForEachResult operator()(const BGSRefAlias& arAlias);

        BSScript::IObjectHandlePolicy& rPolicy;
        BSTHashMap<uint64_t, BSTSmartPointer<T>, BSTDefaultScatterTable>& rMap;
        BSTThreadScrapFunction<void(const BSTSmartPointer<T>&)> fFunctor;
    };

    struct CombatEventHandlerSDM
    {
        bool bInitialized;
    };

    class CombatEventHandler : public BSTEventSink<TESHitEvent>, public BSTEventSink<TESMagicEffectApplyEvent>, public BSTEventSink<BGSRadiationDamageEvent>, public CombatEventHandlerSDM
    {
    public:
        virtual BSEventNotifyControl ProcessEvent(const TESMagicEffectApplyEvent& arEvt, BSTEventSource<TESMagicEffectApplyEvent>* apSource) throw();

        BSTSmartPointer<BSScript::IVirtualMachine> pVM;                                                    // +0x20
        BSSpinLock HitLock;                                                                                // +0x28
        BSTHashMap<uint64_t, BSTSmartPointer<void>, BSTDefaultScatterTable> HitEvents;                     // +0x30
        BSSpinLock MagicEffectApplyLock;                                                                   // +0x60
        BSTHashMap<uint64_t, BSTSmartPointer<Internal::MagicEffectApplyRegistrationList>, BSTDefaultScatterTable> MagicEffectApplyEvents;        // +0x68
        BSSpinLock RadiationDamageLock;                                                                    // +0x98
        BSTHashMap<uint64_t, BSTSmartPointer<void>, BSTDefaultScatterTable> RadiationDamageEvents;   // +0xa0
    };
}

// vftable of the _Func_impl holding the radiation damage lambda
extern const void* const DAT_142d8ecf8[];

typedef BSTThreadScrapFunction<void(const BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList>&)> MagicEffectApplyFunction;

struct MagicEffectApplyLambdaImpl;

struct MagicEffectApplyLambda
{
    typedef MagicEffectApplyLambdaImpl Impl;

    MagicEffectApplyLambda(GameScript::CombatEventHandler* apHandler, TESObjectREFR* apTarget, TESObjectREFR* apCaster, EffectSetting*& arpEffect) : pHandler(apHandler), pTarget(apTarget), pCaster(apCaster), rpEffect(arpEffect) {}

    GameScript::CombatEventHandler* pHandler;
    TESObjectREFR* pTarget;
    TESObjectREFR* pCaster;
    EffectSetting*& rpEffect;
};

struct __declspec(novtable) MagicEffectApplyLambdaImpl : public MagicEffectApplyFunction::ImplBase
{
    MagicEffectApplyLambdaImpl(const MagicEffectApplyLambda& arLambda, const BSTThreadScrapSTLAllocator<MagicEffectApplyLambdaImpl>& arAllocator = BSTThreadScrapSTLAllocator<MagicEffectApplyLambdaImpl>())
        : MagicEffectApplyFunction::ImplBase(DAT_142d8ecf8), kLambda(arLambda), kAllocator(arAllocator)
    {
    }

    struct Callable
    {
        Callable(const MagicEffectApplyLambda& arLambda) : kObject(arLambda) {}

        MagicEffectApplyLambda kObject;
    } kLambda;
    BSTThreadScrapSTLAllocator<MagicEffectApplyLambdaImpl> kAllocator;
};

void FUN_1412f8d00(void* apMap, uint64_t auiHandle, int aiIndex);
inline void FUN_1412f8d10(BSTHashMap<uint64_t, BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList>, BSTDefaultScatterTable>& arMap, const uint64_t& arHandle, const MagicEffectApplyLambda& aFunctor)
{
    FUN_1412f8d00(&arMap, arHandle + 0, 0);
    FUN_1412f8d00(&arMap, arHandle + 1, 7);
    FUN_1412f8d00(&arMap, arHandle + 2, 14);
    FUN_1412f8d00(&arMap, arHandle + 3, 21);
    FUN_1412f8d00(&arMap, arHandle + 4, 28);
    FUN_1412f8d00(&arMap, arHandle + 5, 35);
    FUN_1412f8d00(&arMap, arHandle + 6, 42);
    FUN_1412f8d00(&arMap, arHandle + 7, 49);
    FUN_1412f8d00(&arMap, arHandle + 8, 56);
    FUN_1412f8d00(&arMap, arHandle + 9, 63);
    FUN_1412f8d00(&arMap, arHandle + 10, 70);
    FUN_1412f8d00(&arMap, arHandle + 11, 77);
    FUN_1412f8d00(&arMap, arHandle + 12, 84);
    FUN_1412f8d00(&arMap, arHandle + 13, 91);
    FUN_1412f8d00(&arMap, arHandle + 14, 98);
    FUN_1412f8d00(&arMap, arHandle + 15, 105);
    FUN_1412f8d00(&arMap, arHandle + 16, 112);
    FUN_1412f8d00(&arMap, arHandle + 17, 119);
    FUN_1412f8d00(&arMap, arHandle + 18, 126);
    FUN_1412f8d00(&arMap, arHandle + 19, 133);
    FUN_1412f8d00(&arMap, arHandle + 20, 140);
    FUN_1412f8d00(&arMap, arHandle + 21, 147);
    FUN_1412f8d00(&arMap, arHandle + 22, 154);
    FUN_1412f8d00(&arMap, arHandle + 23, 161);
    FUN_1412f8d00(&arMap, arHandle + 24, 168);
    FUN_1412f8d00(&arMap, arHandle + 25, 175);
    FUN_1412f8d00(&arMap, arHandle + 26, 182);
    FUN_1412f8d00(&arMap, arHandle + 27, 189);
    FUN_1412f8d00(&arMap, arHandle + 28, 196);
    FUN_1412f8d00(&arMap, arHandle + 29, 203);
    FUN_1412f8d00(&arMap, arHandle + 30, 210);
    FUN_1412f8d00(&arMap, arHandle + 31, 217);
    FUN_1412f8d00(&arMap, arHandle + 32, 224);
    FUN_1412f8d00(&arMap, arHandle + 33, 231);
    FUN_1412f8d00(&arMap, arHandle + 34, 238);
    FUN_1412f8d00(&arMap, arHandle + 35, 245);
    FUN_1412f8d00(&arMap, arHandle + 36, 252);
    FUN_1412f8d00(&arMap, arHandle + 37, 259);
    FUN_1412f8d00(&arMap, arHandle + 38, 266);
    FUN_1412f8d00(&arMap, arHandle + 39, 273);
}

// src: PC_PDB_2019 0x1412ebac0
BSEventNotifyControl GameScript::CombatEventHandler::ProcessEvent(const TESMagicEffectApplyEvent& arEvt, BSTEventSource<TESMagicEffectApplyEvent>*) throw()
{
    MemoryContextScope kContext(0x12);
    EffectSetting* pEffect = 0;
    uint32_t uiFormID = arEvt.uiMagicEffectFormID;
    TESObjectREFR* pTarget = arEvt.hTarget;
    TESObjectREFR* pCaster = arEvt.hCaster;
    if (uiFormID)
    {
        TESForm* pForm = TESForm::GetFormByNumericID(uiFormID);
        if (pForm && pForm->cFormType == 0x15)
            pEffect = (EffectSetting*)pForm;
    }
    BSScript::IObjectHandlePolicy& rPolicy = pVM->GetObjectHandlePolicy();
    uint64_t htargetHandle = rPolicy.GetHandleForObject(pTarget->cFormType, pTarget);
    MagicEffectApplyLambda aliasFunctor(this, pTarget, pCaster, pEffect);
    BSAutoLock<BSSpinLock> kLock(MagicEffectApplyLock);
    FUN_1412f8d10(MagicEffectApplyEvents, htargetHandle, aliasFunctor);
    if (pTarget->HasAlias())
    {
        DispatchAndClean<Internal::MagicEffectApplyRegistrationList> dispatchFunctor(rPolicy, MagicEffectApplyEvents, aliasFunctor);
        pTarget->ForEachAlias(&dispatchFunctor);
    }
    return BSEventNotifyControl_kContinue;
}
