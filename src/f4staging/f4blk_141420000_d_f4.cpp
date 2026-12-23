// src/f4staging/f4blk_141420000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <stdlib.h>
#include <new>
#include <intrin.h>

// @f4 0x14142d160
#pragma push_macro("VSLOT")
namespace f4m_14142d160 {
#define VSLOT(n) virtual void VirtualSlot##n();

class NiAVObject : public NiRefObject
{
};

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

struct hknpMotionPropertiesId
{
    enum Preset
    {
        STATIC = 0,
        DYNAMIC,
        KEYFRAMED,
        FROZEN,
        DEBRIS,
        NUM_PRESETS
    };
};

class bhkWorld
{
public:
    static bool SetMotion(NiAVObject* apObject, hknpMotionPropertiesId::Preset aePreset, bool abRecurse, bool abForce, bool abAllowActivate);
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

class bhkNPCollisionObject
{
public:
    hknpBSWorld* FUN_141d7f860();   // AccessWorld
};

namespace bhkUtilFunctions
{
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
}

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

    uint8_t pad030[0xf0 - 0x30];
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
        class SetMotionTypeFunctor : public DelayFunctor
        {
        public:
            virtual BSScript::Variable operator()();

            BSPointerHandle<TESObjectREFR> hRef;              // 10
            hknpMotionPropertiesId::Preset eMotionType;       // 14
            BSScript::IVirtualMachine* pVM;                   // 18
            bool bAllowActivate;                              // 20
        };
    }
}

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

// src: PC_PDB_2019 0x14142d160
BSScript::Variable GameScript::SetMotionTypeFunctor::operator()()
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spref);
    if (spref)
    {
        NiPointer<NiAVObject> pobj = spref->Get3D();
        if (pobj)
        {
            if (spref->IsHavokInitialized())
            {
                bhkNPCollisionObject* pCollisionObject = bhkUtilFunctions::FindFirstCollisionObject(pobj);
                bhkWorldLock lock(pCollisionObject ? pCollisionObject->FUN_141d7f860() : 0, bhkWorldLock::kWrite);
                bhkWorld::SetMotion(pobj, eMotionType, true, false, bAllowActivate);
                spref->AddChange(4);
            }
            else
            {
                LogFormError(spref, "has not initialized physics, and so cannot have its motion type changed", pVM, uiStackID, BSScript::ErrorLogger::kError);
            }
        }
        else
        {
            LogFormError(spref, "has no 3d, and so cannot have its motion type changed", pVM, uiStackID, BSScript::ErrorLogger::kError);
        }
    }
    else
    {
        pVM->TraceStack("Cannot set motion type on a None form", uiStackID, BSScript::ErrorLogger::kError);
    }

    if (!(DAT_145a69260 & 1))
    {
        DAT_145a69260 |= 1;
        ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
        atexit(DAT_142bd23c0);
    }
    return DAT_145a69250;
}
}   // namespace f4m_14142d160
#pragma pop_macro("VSLOT")

// @f4 0x14142d3f0
namespace f4m_14142d3f0 {
class HandleManager;

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();                                        // src: PC_PDB_2019 0x141b41ca0
    BSFixedString(const char* apString);                    // src: PC_PDB_2019 0x141b41d40
    ~BSFixedString();                                       // src: PC_PDB_2019 0x141b41e60
    BSFixedString& operator=(const char* apString);         // src: PC_PDB_2019 0x141b41e70
    BSFixedString& operator=(const BSFixedString& arOther); // src: PC_PDB_2019 0x141b41ed0

    // src: reasoned name (pooled strings are equal when they are the same entry)
    bool operator==(const BSFixedString& arOther) const { return pString == arOther.pString; }

    const char* pString;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its further bases and members are not needed here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    void SetScale(float afScale);   // src: PC_PDB_2019 0x1403f85b0
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ab60
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::ICachedErrorMessage; its virtual table pointer only)
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();              // src: PC_PDB_2019 0x14270a120
        virtual ~ICachedErrorMessage();     // src: PC_PDB_2019 0x14270a140
        virtual void GetErrorMsg(BSFixedString& aErrorString) const = 0;
    };

    namespace Internal
    {
        // src: PC_PDB_2019 (BSScript::Internal::CachedErrorMessageImpl<const char *>)
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            explicit CachedErrorMessageImpl(T aMessage) : Message(aMessage) {}
            // Builds the message text on first use and hands it out.
            virtual void GetErrorMsg(BSFixedString& aErrorString) const
            {
                static BSFixedString sEmptyString("");
                if (ErrorString == sEmptyString)
                    ErrorString = Message;
                aErrorString = ErrorString;
            }

            T Message;                          // 08
            mutable BSFixedString ErrorString;  // 10
        };
    }

    // src: modding-community layout (BSScript::TypeInfo: the raw type shares its storage with the class pointer)
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNoType = 0
        };

        TypeInfo()
        {
            Data.uiComplexType = 0;
            Data.eRawType = kNoType;
        }

        union
        {
            RawType eRawType;
            uintptr_t uiComplexType;
        } Data;     // 00
    };

    // src: PC_PDB_2019 (BSScript::Variable)
    // src: reasoned name (the members: its type at 00 and its value at 08)
    class Variable
    {
    public:
        Variable() { Value.pData = 0; }
        Variable(const Variable& aOther)
        {
            Value.pData = 0;
            Assign(aOther);
        }
        ~Variable();

    private:
        void Assign(const Variable& aOther);    // src: PC_PDB_2019 0x1426f0fb0

    public:
        TypeInfo VarType;   // 00
        union
        {
            int32_t iData;
            float fData;
            bool bData;
            void* pData;
        } Value;            // 08
    };

    // src: RTTI (BSScript::IVirtualMachine)
    // src: reasoned name (PostError, virtual slot 3c: hands an error to the log of a script stack with its severity)
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
        virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
        virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
        virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
        virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
        virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
        virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
        virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
        virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
        virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
        virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
        virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
        virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
        virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
        virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b();
        virtual void PostError(const ICachedErrorMessage& arMessage, uint32_t auiStackID, uint32_t aeSeverity);  // 3c
    };
}

// src: PC_PDB_2019 (BSTSmartPointer<BSScript::IVirtualMachine>)
template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace GameScript
{
    // src: RTTI (GameScript::DelayFunctor; reference count at 08, the waiting script stack at 0c)
    class DelayFunctor
    {
    public:
        virtual ~DelayFunctor();
        virtual BSScript::Variable operator()() = 0;

        uint32_t uiRefCount;    // 08
        uint32_t uiStackID;     // 0c
    };

    namespace
    {
        // src: RTTI (GameScript::`anonymous namespace'::SetScaleFunctor)
        class SetScaleFunctor : public DelayFunctor
        {
        public:
            virtual ~SetScaleFunctor();
            virtual BSScript::Variable operator()();

            BSPointerHandle<TESObjectREFR> hObj;                    // 10
            float fScale;                                           // 14
            BSTSmartPointer<BSScript::IVirtualMachine> spVM;        // 18
        };
    }
}

// The empty value handed back to the script, the guard of its one-time construction and the function that
// destroys it at exit.
extern BSScript::Variable DAT_145a69250;
extern unsigned int DAT_145a69260;
void __cdecl DAT_142bd23c0();

// src: PC_PDB_2019 0x14142d3f0
BSScript::Variable GameScript::SetScaleFunctor::operator()()
{
    // Look the reference up and set its scale, or tell the script it passed no reference.
    // Q14: the looked-up pointer is copied into a second holder that owns the release; one holder that is looked up
    // into and releases the reference itself compiles to a reload of the pointer from the stack after every call.
    NiPointer<TESObjectREFR> spLookup;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hObj, spLookup);
    BSScopedHandleRef<TESObjectREFR> pobj(spLookup);
    if (pobj)
        pobj->SetScale(fScale);
    else
    {
        // Q14: the stack and the machine are read into locals before the message is built; passed straight to the
        // call, the machine is read before the message and the stack after it.
        uint32_t uiID = uiStackID;
        BSScript::IVirtualMachine* pVM = spVM.get();
        pVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot set scale on a None form"),
            uiID, 2);
    }

    // Q14: the function-local static is written out as its guard bit, construction and exit registration; a plain
    // 'static BSScript::Variable noneVar;' gets a guard and exit function of its own instead of the game's.
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        ::new (&DAT_145a69250) BSScript::Variable;
        atexit(DAT_142bd23c0);
    }
    return DAT_145a69250;
}
}   // namespace f4m_14142d3f0
