// src/f4staging/f4blk_1413e0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <stdlib.h>
#include <new>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x1413e73d0
#pragma push_macro("VSLOT")
namespace f4m_1413e73d0 {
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

class Actor : public TESObjectREFR
{
};

class SpellItem;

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
        class CastFunctor : public DelayFunctor
        {
        public:
            virtual BSScript::Variable operator()();

            SpellItem* pSpell;                          // 10
            BSPointerHandle<TESObjectREFR> hCaster;     // 18
            BSPointerHandle<TESObjectREFR> hTarget;     // 1C
            BSPointerHandle<Actor> hBlameActor;         // 20
            BSScript::IVirtualMachine* pVM;             // 28
        };
    }
}

// GameScript::`anonymous namespace'::CastHelper (its anonymous-namespace name is not in the shared symbol map)
void FUN_1413e71c0(SpellItem* apSpell, TESObjectREFR* apCaster, TESObjectREFR* apTarget, Actor* apBlameActor, BSScript::IVirtualMachine* apVM, unsigned int auiStackID);

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

// src: PC_PDB_2019 0x1413e73d0
BSScript::Variable GameScript::CastFunctor::operator()()
{
    if (pSpell)
    {
        NiPointer<TESObjectREFR> hpcaster;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hCaster, hpcaster);
        NiPointer<TESObjectREFR> hptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, hptarget);
        NiPointer<Actor> hpblameActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hBlameActor, hpblameActor);
        FUN_1413e71c0(pSpell, hpcaster, hptarget, hpblameActor, pVM, uiStackID);
    }
    else
    {
        pVM->TraceStack("Cannot cast a None form", uiStackID, BSScript::ErrorLogger::kError);
    }

    if (!(DAT_145a69260 & 1))
    {
        DAT_145a69260 |= 1;
        ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
        atexit(DAT_142bd23c0);
    }
    return DAT_145a69250;
}
}   // namespace f4m_1413e73d0
#pragma pop_macro("VSLOT")

// @f4 0x1413e75b0
namespace f4m_1413e75b0 {
class BSStorage;

// src: PC_PDB_2019 (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned int uiRefCount;
};

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
};

// src: PC_PDB_2019 (NiPointer)
template <class T> class NiPointer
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
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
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

    T* m_pObject;
};

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    unsigned int GetFormID() const { return iFormID; }

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    unsigned char cPad1B;
    unsigned int uiPad1C;
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
};

template <int I, int J> class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle
{
};

class HandleManager;

// src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
struct HandleEntry
{
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};

extern HandleEntry DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits)
    {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(static_cast<TESObjectREFR*>(rEntry.spPointer.m_pObject));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (static_cast<BSHandleRefObject*>(spSmartPointerOut.m_pObject)->uiRefCount >> 11) != iIndex)
        {
            spSmartPointerOut = 0;
        }
    }
    else
    {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

class MagicItem : public TESForm
{
};

namespace GameScript
{
bool WriteFormIDToSave(BSStorage& arStorage, unsigned int auiFormID);
bool SaveObjectReferenceHandle(BSStorage& arStorage, const BSPointerHandle<TESObjectREFR>& arHandle);

// Saves a scripted spell cast.  src: PC_PDB_2019 (`anonymous namespace'::CastFunctor)
class CastFunctor
{
public:
    virtual ~CastFunctor();
    virtual bool SaveImpl(BSStorage& arStorage) const;

    unsigned __int64 uiFunctorData;
    MagicItem* pSpell;
    BSPointerHandle<TESObjectREFR> hCaster;
    BSPointerHandle<TESObjectREFR> hTarget;
    BSPointerHandle<Actor> hBlameActor;
};

// src: PC_PDB_2019 0x1413e75b0
bool CastFunctor::SaveImpl(BSStorage& arStorage) const
{
    unsigned int uiSpellID = 0;
    if (pSpell)
        uiSpellID = pSpell->GetFormID();
    bool bResult = WriteFormIDToSave(arStorage, uiSpellID) && SaveObjectReferenceHandle(arStorage, hCaster) && SaveObjectReferenceHandle(arStorage, hTarget);
    NiPointer<Actor> pblameActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hBlameActor, pblameActor);
    unsigned int uiBlameActorID = 0;
    if (pblameActor)
        uiBlameActorID = pblameActor->GetFormID();
    bResult = bResult && WriteFormIDToSave(arStorage, uiBlameActorID);
    return bResult;
}
} // namespace GameScript
}   // namespace f4m_1413e75b0

// @f4 0x1413e77f0
namespace f4m_1413e77f0 {
// GameScript::(anonymous)::latentMem_Spell_Cast (0x1413e77f0): Spell.Cast queues a cast functor for the render-safe
// point; the script waits on it.

class TESObjectREFR;
class SpellItem;

template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    H kHandle;
};

class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

namespace BSScript
{
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();

        void IncRef() { _InterlockedIncrement(&iRefCount); }
        long DecRef() { return _InterlockedDecrement(&iRefCount); }

        volatile long iRefCount;    // 08
    };
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && !p->DecRef())
            delete p;
    }

    T* pPtr;
};

// An intrusive reference count.
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    long DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

extern BSPointerHandle<TESObjectREFR> DAT_1438cce04;   // the handle a cast is blamed on when none is given

namespace GameScript
{
    // Work a script function hands to the game thread; the script resumes with its result.
    class DelayFunctor : public BSIntrusiveRefCounted
    {
    public:
        DelayFunctor(unsigned int auiStackID) : uiStackID(auiStackID) {}
        virtual ~DelayFunctor();

        void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
        void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

        unsigned int uiStackID;     // 0c
    };


    namespace
    {
        // Casts a spell from a reference at a target.
        class CastFunctor : public DelayFunctor
        {
        public:
            CastFunctor(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, SpellItem* apSpell, const BSPointerHandle<TESObjectREFR>& ahTarget, const BSPointerHandle<TESObjectREFR>& ahCaster, BSPointerHandle<TESObjectREFR> ahBlame)
                : DelayFunctor(auiStackID), pSpell(apSpell), hTarget(ahTarget), hCaster(ahCaster), hBlame(ahBlame), spVM(apVM)
            {
            }
            virtual ~CastFunctor();

            SpellItem* pSpell;                                  // 10
            BSPointerHandle<TESObjectREFR> hTarget;             // 18
            BSPointerHandle<TESObjectREFR> hCaster;             // 1c
            BSPointerHandle<TESObjectREFR> hBlame;              // 20
            BSTSmartPointer<BSScript::IVirtualMachine> spVM;    // 28
        };
    }
}

class GameVM
{
public:
    bool QueueRenderSafeCall(const BSTSmartPointer<GameScript::DelayFunctor>& aspFunctor);
};

extern GameVM* DAT_1458d3308;   // the game's script VM

namespace GameScript
{
    namespace
    {
        // src: PC_PDB_2019 0x1413e77f0
        bool latentMem_Spell_Cast(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, SpellItem* apSelf, TESObjectREFR* arg1, TESObjectREFR* arg2)
        {
            BSTSmartPointer<DelayFunctor> spFunctor(new CastFunctor(apVM, auiStackID, apSelf, arg1->GetHandle(), arg2->GetHandle(), DAT_1438cce04));
            return DAT_1458d3308->QueueRenderSafeCall(spFunctor);
        }
    }
}

// Keeps the latent function referenced, as the native function table does.
bool (*const kSpellCastNative)(BSScript::IVirtualMachine*, unsigned int, SpellItem*, TESObjectREFR*, TESObjectREFR*) = &GameScript::latentMem_Spell_Cast;
}   // namespace f4m_1413e77f0
