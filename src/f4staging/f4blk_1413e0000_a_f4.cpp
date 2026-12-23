// src/f4staging/f4blk_1413e0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1413ea350
namespace f4m_1413ea350 {
// GameScript::`anonymous namespace'::mem_Faction_SendAssaultAlarm
// src: PC_PDB_2019 0x1413ea350
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class Actor;
class AIProcess
{
public:
    bool EnterCombat(Actor* apActor, Actor* apTarget, Actor* apOther);
};

class Actor
{
public:
    void AttackAlarm(Actor* apAttacker, bool abFlag);
    char pad000[0x20];
    BSHandleRefObject kHandleRefObject; // +0x20
    char pad030[0x2a0];
    unsigned int uiFlagsLo : 30;
    unsigned int bFlag30_1413ea350 : 1;  // +0x2d0 bit 30
    unsigned int uiFlagsHi : 1;
    char pad2d4[0x2c];
    AIProcess* pCurrentProcess;          // +0x300
};
extern Actor* DAT_145aa4388; // PlayerCharacter singleton

template <class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->kHandleRefObject.DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

template <int A, int B> class BSUntypedPointerHandle { public: unsigned int uiHandle; };
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {};
class HandleManager;
template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

class TESFaction;
class ProcessLists
{
public:
    BSPointerHandle<Actor> GetActorRefInHigh(TESFaction* apFaction, bool abFlag1, bool abFlag2);
};
extern ProcessLists* DAT_1458cee98; // ProcessLists::pinstanceS
extern const char DAT_142da3e60[];  // the "no actor" error message

namespace BSScript {

class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

namespace Internal {
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(T apMessage) : pMessage(apMessage) {}
    T pMessage;
    BSFixedString kMessage;
};
}

namespace ErrorLogger { enum Severity { kInfo, kWarning, kError }; }

class IVirtualMachine
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39(); virtual void V40(); virtual void V41();
    virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53();
    virtual void V54(); virtual void V55(); virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void TraceStack(const ICachedErrorMessage& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity); // slot 60
};

}

static __forceinline NiPointer<Actor> LookupActor_1413ea350(const BSPointerHandle<Actor>& ahActor)
{
    NiPointer<Actor> sp;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, sp);
    return sp;
}

namespace GameScript { namespace {
void FUN_1413ea350(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESFaction* apSelf)
{
    NiPointer<Actor> spactor = LookupActor_1413ea350(DAT_1458cee98->GetActorRefInHigh(apSelf, true, true));
    if (spactor)
    {
        spactor->AttackAlarm(DAT_145aa4388, false);
        if (!(unsigned char)spactor->bFlag30_1413ea350)
            spactor->pCurrentProcess->EnterCombat(spactor, DAT_145aa4388, 0);
    }
    else
    {
        apVM->TraceStack(BSScript::Internal::CachedErrorMessageImpl<const char*>(DAT_142da3e60), auiStackID, BSScript::ErrorLogger::kWarning);
    }
}
} }

void (*keep_1413ea350)(BSScript::IVirtualMachine*, unsigned int, TESFaction*) = &GameScript::FUN_1413ea350;
}   // namespace f4m_1413ea350

// @f4 0x1413ea470
namespace f4m_1413ea470 {
// src: PC_PDB_2019 0x1413ea470
// GameScript::`anonymous namespace'::latentMem_Faction_SendPlayerToJail: the latent native behind
// Faction.SendPlayerToJail: queues a SendPlayerToJailFunctor (faction, flags, VM, stack) to run after the render.

// src: PC_PDB_2019 (MemoryManager, only what operator new uses)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton();

    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};

extern unsigned int DAT_1438cce00;   // MemoryManager singleton init state
extern MemoryManager DAT_1438cc980;  // MemoryManager singleton

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    long uiRefCount;  // 00
};

namespace BSScript
{
    // src: PC_PDB_2019 (IVirtualMachine: BSIntrusiveRefCounted at +8)
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
    };
}

// src: PC_PDB_2019 (BSTSmartPointer policy tag)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer, reduced to the members used here)
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }

    ~BSTSmartPointer()
    {
        T* pOld = pPtr;
        if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
            delete pOld;
    }

    T* pPtr;
};

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: PC_PDB_2019 (TESForm, only what is used here)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned int GetFormID() const { return uiFormID; }

    void* pSourceFiles;         // 08
    unsigned int uiFormFlags;   // 10
    unsigned int uiFormID;      // 14
};

// src: PC_PDB_2019 (TESFaction, a TESForm)
class TESFaction : public TESForm
{
};

namespace GameScript
{
    // src: PC_PDB_2019 (DelayFunctor: refcounted, remembers the VM stack it answers)
    class __declspec(novtable) DelayFunctor : public BSIntrusiveRefCounted
    {
    public:
        DelayFunctor(unsigned int auiStackID) : uiStackID(auiStackID) {}
        virtual ~DelayFunctor();

        static void* operator new(size_t auiSize)
        {
            return MemoryManager::GetSingleton().Allocate(auiSize, 0, false);
        }
        static void operator delete(void* apBlock);

        unsigned int uiStackID;  // 0C
    };
}

// The functor's vtable (GameScript::`anonymous namespace'::SendPlayerToJailFunctor, not nameable from here).
extern const void* const DAT_142da3d98[];

namespace GameScript
{
    namespace
    {
        // Installs the anonymous-namespace functor's vtable once the DelayFunctor part is built.
        class __declspec(novtable) SendPlayerToJailFunctorBase : public DelayFunctor
        {
        public:
            SendPlayerToJailFunctorBase(unsigned int auiStackID, const void* const* apVtable) : DelayFunctor(auiStackID)
            {
                *reinterpret_cast<const void* const**>(this) = apVtable;
            }
        };

        // src: RTTI (GameScript::`anonymous namespace'::SendPlayerToJailFunctor)
        class __declspec(novtable) SendPlayerToJailFunctor : public SendPlayerToJailFunctorBase
        {
        public:
            enum
            {
                kRemoveInventory = 1 << 0,
                kRealJail = 1 << 1
            };

            SendPlayerToJailFunctor(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, unsigned int auiFactionID,
                                    bool abRemoveInventory, bool abRealJail)
                : SendPlayerToJailFunctorBase(auiStackID, DAT_142da3d98), uiFlags(0), uiFactionID(auiFactionID),
                  spVM(apVM)
            {
                if (abRemoveInventory)
                    uiFlags |= kRemoveInventory;
                if (abRealJail)
                    uiFlags |= kRealJail;
            }

            unsigned int uiFactionID;                         // 10
            unsigned char uiFlags;                            // 14
            BSTSmartPointer<BSScript::IVirtualMachine> spVM;  // 18
        };
    }
}

// src: PC_PDB_2019 (GameVM, reduced)
class GameVM
{
public:
    bool QueuePostRenderCall(const BSTSmartPointer<GameScript::DelayFunctor>& aspFunctor);
};

extern GameVM* DAT_1458d3308;  // GameVM::pinstanceS

namespace GameScript
{
    namespace
    {
        bool latentMem_Faction_SendPlayerToJail(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESFaction* apSelf,
                                                bool arg1, bool arg2)
        {
            BSTSmartPointer<DelayFunctor> spFunctor(
                new SendPlayerToJailFunctor(apVM, auiStackID, apSelf->GetFormID(), arg1, arg2));
            return DAT_1458d3308->QueuePostRenderCall(spFunctor);
        }
    }
}
}   // namespace f4m_1413ea470

// @f4 0x1413ea570
namespace f4m_1413ea570 {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

enum ErrorLogger_Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};

class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger_Severity aeSeverity);
};
} // namespace BSScript

class TESFaction;

enum FIGHT_REACTION
{
    FR_NEUTRAL = 0,
    FR_ENEMY = 1,
    FR_ALLY = 2,
    FR_FRIEND = 3
};

// TESFaction::SetFactionFightReaction
void FUN_1405a59b0(TESFaction* apFaction, TESFaction* apOtherFaction, FIGHT_REACTION aeReaction);

// src: PC_PDB_2019 (ProcessLists)
class ProcessLists
{
public:
    void ClearCachedFactionFightReactions() const;
};

extern ProcessLists* DAT_1458cee98;

// GameScript::`anonymous namespace'::mem_Faction_SetAlly
// src: PC_PDB_2019 0x1413ea570
void FUN_1413ea570(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESFaction* apSelf, TESFaction* arg1, bool arg2, bool arg3)
{
    if (arg1)
    {
        if (!arg2)
            FUN_1405a59b0(apSelf, arg1, FR_ALLY);
        else
            FUN_1405a59b0(apSelf, arg1, FR_FRIEND);
        if (!arg3)
            FUN_1405a59b0(arg1, apSelf, FR_ALLY);
        else
            FUN_1405a59b0(arg1, apSelf, FR_FRIEND);
        DAT_1458cee98->ClearCachedFactionFightReactions();
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot be an ally of a None faction"), auiStackID, BSScript::Severity_Error);
    }
}
}   // namespace f4m_1413ea570
