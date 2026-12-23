// src/f4staging/f4blk_141400000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <stdlib.h>
#include <new>

// @f4 0x141401420
#pragma push_macro("VSLOT")
namespace f4m_141401420 {
// ForceAddRemoveRagdollFunctor::operator(): the GameScript functor recipe (DisableFunctor 0x1414003f0) with the
// hand-written noneVar static (DAT_145a69250 / guard DAT_145a69260 / atexit stub DAT_142bd23c0) and the inline
// IAnimationGraphManagerHolder::ForEachAnimationGraph<F> template (UpdatePoseBounds 0x140f12c20).

#define VSLOT(n) virtual void VirtualSlot##n();

namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

namespace BSScript
{
    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo = 0,
            kWarning,
            kError,
            kFatal
        };
    };

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
    };

    namespace Internal
    {
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T aMessage) : kMessage(aMessage) {}
            virtual void GetErrorMessage(BSFixedString& arMessage) const;

            T kMessage;                            // 08
            mutable BSFixedString sCachedMessage;  // 10
        };
    }

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        Variable(const Variable& arOther)
        {
            kValue.p = 0;
            Assign(arOther);
        }
        ~Variable();

    private:
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };

    class IVirtualMachine
    {
    public:
        VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
        VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
        VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
        VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
        VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
        VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
        virtual void TraceStack(const ICachedErrorMessage& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);   // +0x1e0

        void TraceStack(const char* apMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity)
        {
            TraceStack(Internal::CachedErrorMessageImpl<const char*>(apMessage), auiStackID, aeSeverity);
        }
    };
}

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(reinterpret_cast<long*>(&m_uiRefCount), -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (apObject)
            apObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

class bhkWorld;

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();   // TESObjectCELL::GetbhkWorld
};

class BSAnimationGraphManager;

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        if (pObject)
            Release(pObject);
    }
    static void Release(T* apPtr)
    {
        if (_InterlockedDecrement(&apPtr->uiRefCount) == 0)
        {
            __assume(apPtr != 0);   // project rules: __assume (drops the redundant null test of delete)
            delete apPtr;
        }
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace RagdollSystemUtils
{
    // Member names are guesses.
    struct SetPhysicsWorldFunctor
    {
        SetPhysicsWorldFunctor(bhkWorld* apWorld) : pWorld(apWorld), bResult(false) {}

        bhkWorld* pWorld;   // 00
        bool bResult;       // 08
    };

    struct AddRagdollToWorldFunctor
    {
        AddRagdollToWorldFunctor() : bResult(false) {}

        bool bResult;   // 00
    };

    struct RemoveRagdollFromWorldFunctor
    {
        RemoveRagdollFromWorldFunctor() : bResult(false) {}

        bool bResult;   // 00
    };
}

class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();

    template <class F>
    void ForEachAnimationGraph(F& arFunctor);

    volatile long uiRefCount;   // 08
};

class IAnimationGraphManagerHolder
{
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3)
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arManager) const;   // +0x20

    template <class F>
    void ForEachAnimationGraph(F& arFunctor) const
    {
        BSTSmartPointer<BSAnimationGraphManager> spManager;
        if (GetAnimationGraphManagerImpl(spManager))
            spManager->ForEachAnimationGraph(arFunctor);
    }
};

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BGSInventoryListEvent;

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent>,
                      public IAnimationGraphManagerHolder
{
public:
    TESObjectCELL* GetParentCell() const { return parentCell; }

    unsigned char pad050[0xb8 - 0x50];
    TESObjectCELL* parentCell;   // B8
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // noalias: the caller never reloads the smart pointer after this call (NOALIAS-ON-ADDRESS-TAKER recipe, as verified 0x140811bc0)
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut);
};

namespace GameScript
{
    class DelayFunctor
    {
    public:
        virtual ~DelayFunctor();
        virtual BSScript::Variable operator()() = 0;

        volatile unsigned int uiRefCount;   // 08
        unsigned int uiStackID;             // 0C
    };

    namespace
    {
        // Field names are guesses.
        class ForceAddRemoveRagdollFunctor : public DelayFunctor
        {
        public:
            virtual BSScript::Variable operator()();

            BSPointerHandle<TESObjectREFR> hRef;   // 10
            BSScript::IVirtualMachine* pVM;        // 18
            bool bAdd;                             // 20
        };
    }
}

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

// src: PC_PDB_2019 0x141401420
BSScript::Variable GameScript::ForceAddRemoveRagdollFunctor::operator()()
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spref);
    if (spref)
    {
        bhkWorld* pWorld = spref->GetParentCell() ? spref->GetParentCell()->GetHavokWorld() : 0;
        if (bAdd && pWorld)
        {
            RagdollSystemUtils::SetPhysicsWorldFunctor setWorldFunc(pWorld);
            RagdollSystemUtils::AddRagdollToWorldFunctor addWorldFunc;
            spref->ForEachAnimationGraph(setWorldFunc);
            spref->ForEachAnimationGraph(addWorldFunc);
        }
        else
        {
            RagdollSystemUtils::RemoveRagdollFromWorldFunctor remWorldFuncA;
            spref->ForEachAnimationGraph(remWorldFuncA);
        }
    }
    else
    {
        pVM->TraceStack("Object Reference cannot be found, cannot add/remove ragdoll to world", uiStackID, BSScript::ErrorLogger::kError);
    }

    if (!(DAT_145a69260 & 1))
    {
        DAT_145a69260 |= 1;
        ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
        atexit(DAT_142bd23c0);
    }
    return DAT_145a69250;
}
}   // namespace f4m_141401420
#pragma pop_macro("VSLOT")

// @f4 0x141401790
#pragma push_macro("VSLOT")
namespace f4m_141401790 {
#define VSLOT(n) virtual void VirtualSlot##n();

class NiAVObject;

namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

namespace BSScript
{
    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo = 0,
            kWarning,
            kError,
            kFatal
        };
    };

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
    };

    namespace Internal
    {
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T aMessage) : kMessage(aMessage) {}
            virtual void GetErrorMessage(BSFixedString& arMessage) const;

            T kMessage;                            // 08
            mutable BSFixedString sCachedMessage;  // 10
        };
    }

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        Variable(const Variable& arOther)
        {
            kValue.p = 0;
            Assign(arOther);
        }
        ~Variable();

    private:
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };

    class IVirtualMachine
    {
    public:
        VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
        VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
        VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
        VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
        VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
        VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
        virtual void TraceStack(const ICachedErrorMessage& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);   // +0x1e0

        void TraceStack(const char* apMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity)
        {
            TraceStack(Internal::CachedErrorMessageImpl<const char*>(apMessage), auiStackID, aeSeverity);
        }
    };
}

// stand-in for the Bethesda hknpWorld subclass
class hknpBSWorld
{
public:
    void FUN_141d6d890();   // markForWrite
    void FUN_141d6d8d0();   // markForRead
    void FUN_141d6d8b0();   // unmarkForWrite
    void FUN_141d6d8f0();   // unmarkForRead
};

class bhkWorld
{
public:
    uint8_t pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool DAT_146a8d539;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141dcb240)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->FUN_141d6d8d0();
        else
            pWorld->FUN_141d6d890();
    }

    bhkWorldLock(hknpBSWorld* apWorld, LockType aeType) : pWorld(apWorld), eType(aeType)
    {
        if (!DAT_146a8d539)
        {
            if (pWorld)
                Lock();
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->FUN_141d6d8f0();
            else
                pWorld->FUN_141d6d8b0();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

struct LOADED_REF_DATA
{
    uint8_t pad00[0x20];
    uint16_t usFlags;   // 20
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    VSLOT(74) VSLOT(75) VSLOT(76) VSLOT(77) VSLOT(78) VSLOT(79)
    VSLOT(80) VSLOT(81) VSLOT(82) VSLOT(83) VSLOT(84) VSLOT(85) VSLOT(86) VSLOT(87) VSLOT(88) VSLOT(89)
    VSLOT(90) VSLOT(91) VSLOT(92) VSLOT(93) VSLOT(94) VSLOT(95) VSLOT(96) VSLOT(97) VSLOT(98) VSLOT(99)
    VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109)
    VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119)
    VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129)
    VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133) VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138) VSLOT(139)
    virtual NiAVObject* Get3D() const;   // +0x460

    bool IsHavokInitialized() const
    {
        if (pLoadedData)
            return pLoadedData->usFlags & 1;
        return false;
    }

    uint8_t pad030[0xb8 - 0x30];
    TESObjectCELL* pParentCell;     // B8
    uint8_t pad0c0[0xf0 - 0xc0];
    LOADED_REF_DATA* pLoadedData;   // F0
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // noalias: the caller never reloads the smart pointer after this call (NOALIAS-ON-ADDRESS-TAKER recipe, as verified 0x140811bc0)
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut);
};

namespace GameScript
{
    void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

    class DelayFunctor
    {
    public:
        virtual ~DelayFunctor();
        virtual BSScript::Variable operator()() = 0;

        volatile unsigned int uiRefCount;   // 08
        unsigned int uiStackID;             // 0C
    };

    namespace
    {
        class ApplyHavokImpulseFunctor;

        // closure of the lambda handed to BSVisit::TraverseScenegraphNPCollision (captures &pphysicsWorld, this)
        struct ApplyHavokImpulseClosure_141401790
        {
            ApplyHavokImpulseClosure_141401790(hknpBSWorld** appWorld, ApplyHavokImpulseFunctor* apThis) : ppWorld(appWorld), pThis(apThis) {}

            hknpBSWorld** ppWorld;
            ApplyHavokImpulseFunctor* pThis;
        };

        class ApplyHavokImpulseFunctor : public DelayFunctor
        {
        public:
            virtual BSScript::Variable operator()();

            BSPointerHandle<TESObjectREFR> hRef;   // 10
            uint8_t pad14[0x28 - 0x14];
            BSScript::IVirtualMachine* pVM;        // 28
        };
    }
}

namespace BSVisit
{
    enum BSVisitControl
    {
        kStop = 0,
        kContinue = 1
    };

    // BSVisit::TraverseScenegraphNPCollision<lambda_c823770f99c9585dddfa170167c6a39e>
    BSVisitControl FUN_141420210(NiAVObject* apObject, const GameScript::ApplyHavokImpulseClosure_141401790& arFunctor);
}

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

// src: PC_PDB_2019 0x141401790
BSScript::Variable GameScript::ApplyHavokImpulseFunctor::operator()()
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spref);
    if (spref && spref->IsHavokInitialized())
    {
        NiAVObject* p3D = spref->Get3D();
        if (p3D)
        {
            hknpBSWorld* pphysicsWorld = spref->pParentCell ? spref->pParentCell->GetHavokWorld()->pWorld : 0;
            if (pphysicsWorld)
            {
                bhkWorldLock lock(pphysicsWorld, bhkWorldLock::kWrite);
                BSVisit::FUN_141420210(p3D, ApplyHavokImpulseClosure_141401790(&pphysicsWorld, this));
            }
            else
            {
                LogFormError(spref, "has no havok world and so cannot have a havok impulse applied to it", pVM, uiStackID, BSScript::ErrorLogger::kError);
            }
        }
        else
        {
            LogFormError(spref, "has no 3D and so cannot have a havok impulse applied to it", pVM, uiStackID, BSScript::ErrorLogger::kError);
        }
    }
    else
    {
        pVM->TraceStack("Object Reference cannot be found or has not been initialized, cannot apply a havok impulse to it", uiStackID, BSScript::ErrorLogger::kError);
    }

    if (!(DAT_145a69260 & 1))
    {
        DAT_145a69260 |= 1;
        ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
        atexit(DAT_142bd23c0);
    }
    return DAT_145a69250;
}
}   // namespace f4m_141401790
#pragma pop_macro("VSLOT")
