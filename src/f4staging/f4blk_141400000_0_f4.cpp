// src/f4staging/f4blk_141400000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <stdlib.h>
#include <new>

// @f4 0x141400070
#pragma push_macro("VSLOT")
namespace f4m_141400070 {
// EnableFunctor::operator(): port of DisableFunctor::operator() (0x1414003f0) with the hand-written
// noneVar static (DAT_145a69250 / guard DAT_145a69260 / atexit stub DAT_142bd23c0).

#define VSLOT(n) virtual void VirtualSlot##n();

class BSFadeNode;

class NiAVObject : public NiRefObject
{
public:
    VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5)
    virtual BSFadeNode* IsFadeNode();   // slot 6 (+0x30)

    bool GetFlag14() const { return (uiFlags >> 14) & 1; }   // name is a guess

    unsigned char pad010[0xf8];
    unsigned __int64 uiFlags;   // 108
};

class BSFadeNode : public NiAVObject
{
public:
    bool IsFullyVisible() const;
};

class TESObjectCELL;
class TESObjectREFR;

class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abIgnoreBuffered);
};

class TESObjectCELL
{
public:
    static bool CheckRefWants3D(const TESObjectCELL* apCell, const TESObjectREFR* apRef);
};

class PlayerCharacter
{
public:
    bool IsSleepingorResting();
};

extern PlayerCharacter* DAT_145aa4388;   // PlayerCharacter singleton (unbound in the shared symbol map)
extern TES* DAT_145aa4288;               // TES singleton (unbound in the shared symbol map)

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

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    VSLOT(74)
    VSLOT(75)
    VSLOT(76)
    VSLOT(77)
    VSLOT(78)
    VSLOT(79)
    VSLOT(80)
    VSLOT(81)
    VSLOT(82)
    VSLOT(83)
    VSLOT(84)
    VSLOT(85)
    VSLOT(86)
    VSLOT(87)
    VSLOT(88)
    VSLOT(89)
    VSLOT(90)
    VSLOT(91)
    VSLOT(92)
    VSLOT(93)
    VSLOT(94)
    VSLOT(95)
    VSLOT(96)
    VSLOT(97)
    VSLOT(98)
    VSLOT(99)
    VSLOT(100)
    VSLOT(101)
    VSLOT(102)
    VSLOT(103)
    VSLOT(104)
    VSLOT(105)
    VSLOT(106)
    VSLOT(107)
    VSLOT(108)
    VSLOT(109)
    VSLOT(110)
    VSLOT(111)
    VSLOT(112)
    VSLOT(113)
    VSLOT(114)
    VSLOT(115)
    VSLOT(116)
    VSLOT(117)
    VSLOT(118)
    VSLOT(119)
    VSLOT(120)
    VSLOT(121)
    VSLOT(122)
    VSLOT(123)
    VSLOT(124)
    VSLOT(125)
    VSLOT(126)
    VSLOT(127)
    VSLOT(128)
    VSLOT(129)
    VSLOT(130)
    VSLOT(131)
    VSLOT(132)
    VSLOT(133)
    VSLOT(134)
    VSLOT(135)
    VSLOT(136)
    VSLOT(137)
    VSLOT(138)
    VSLOT(139)
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)
    VSLOT(141)
    VSLOT(142)
    VSLOT(143)
    VSLOT(144)
    VSLOT(145)
    VSLOT(146)
    VSLOT(147)
    VSLOT(148)
    VSLOT(149)
    VSLOT(150)
    VSLOT(151)
    VSLOT(152)
    VSLOT(153)
    VSLOT(154)
    VSLOT(155)
    VSLOT(156)
    VSLOT(157)
    VSLOT(158)
    VSLOT(159)
    VSLOT(160)
    VSLOT(161)
    VSLOT(162)
    VSLOT(163)
    VSLOT(164)
    VSLOT(165)
    VSLOT(166)
    VSLOT(167)
    VSLOT(168)
    VSLOT(169)
    VSLOT(170)
    VSLOT(171)
    VSLOT(172)
    VSLOT(173)
    VSLOT(174)

    void Enable(bool abResetInventory);

    unsigned int GetFormID() const { return iFormID; }   // TESForm::GetFormID (the shared TESForm.h has no inline accessors)
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
    bool IsDisabled() const { return (iFormFlags >> 11) & 1; }
    TESObjectCELL* GetParentCell() const { return parentCell; }

    unsigned char pad030[0xb8 - 0x30];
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

int FUN_1413ffd30(unsigned int auiFormID);    // GameScript::`anonymous namespace'::GetFadeStatus
void FUN_1413ffef0(unsigned int auiFormID);   // GameScript::`anonymous namespace'::RemoveFadeStatus

extern unsigned __int64 DAT_145b5b6d8;   // the current tick count (name is a guess)

namespace GameScript
{
    class DelayFunctor
    {
    public:
        virtual ~DelayFunctor();
        virtual BSScript::Variable operator()() = 0;
        virtual bool IsLatent() const;   // slot 2 (+0x10); name is a guess

        volatile unsigned int uiRefCount;   // 08
        unsigned int uiStackID;             // 0C
    };

    namespace
    {
        // Field names are guesses.
        class EnableFunctor : public DelayFunctor
        {
        public:
            virtual BSScript::Variable operator()();

            unsigned __int64 uiUnknown10;          // 10
            unsigned __int64 uiStartTime;          // 18
            BSPointerHandle<TESObjectREFR> hRef;   // 20
            bool bFadeIn : 1;                      // 24
            bool bUnused : 1;
            bool bWaitFor3D : 1;
        };
    }
}

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

// src: PC_PDB_2019 0x141400070
BSScript::Variable GameScript::EnableFunctor::operator()()
{
    NiPointer<TESObjectREFR> spobjToEnable;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spobjToEnable);
    unsigned int uiFormID = spobjToEnable ? spobjToEnable->GetFormID() : 0;
    bool bCancelled = uiFormID ? FUN_1413ffd30(uiFormID) != 1 : false;
    if (spobjToEnable && !spobjToEnable->IsDeleted())
    {
        if (!DAT_145aa4388->IsSleepingorResting())
        {
            if (spobjToEnable->IsDisabled())
            {
                spobjToEnable->Enable(true);
            }
            else
            {
                NiAVObject* p3D = spobjToEnable->Get3D();
                BSFadeNode* pFadeNode;
                if (!p3D || !p3D->GetFlag14() || !(pFadeNode = p3D->IsFadeNode()) || pFadeNode->IsFullyVisible()
                    || DAT_145b5b6d8 - uiStartTime > 5000)
                    bFadeIn = false;
                if (bWaitFor3D)
                {
                    if (p3D)
                        bWaitFor3D = false;
                    else if (!DAT_145aa4288->IsCellLoaded(spobjToEnable->GetParentCell(), false)
                        || !TESObjectCELL::CheckRefWants3D(spobjToEnable->GetParentCell(), spobjToEnable))
                        bWaitFor3D = false;
                }
            }
            if (!bWaitFor3D && !bFadeIn && !bCancelled)
                FUN_1413ffef0(uiFormID);
        }
    }
    else
    {
        bFadeIn = false;
        bWaitFor3D = false;
    }
    if (bCancelled)
    {
        bFadeIn = false;
        bWaitFor3D = false;
    }

    if (!(DAT_145a69260 & 1))
    {
        DAT_145a69260 |= 1;
        ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
        atexit(DAT_142bd23c0);
    }
    return DAT_145a69250;
}
}   // namespace f4m_141400070
#pragma pop_macro("VSLOT")

// @f4 0x1414003f0
#pragma push_macro("VSLOT")
namespace f4m_1414003f0 {
// DisableFunctor::operator(): the GameScript functor recipe (0x141400710 DeleteFunctor) with the hand-written
// noneVar static (DAT_145a69250 / guard DAT_145a69260 / atexit stub DAT_142bd23c0).

#define VSLOT(n) virtual void VirtualSlot##n();

class BSFadeNode;

class NiAVObject : public NiRefObject
{
public:
    VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5)
    virtual BSFadeNode* IsFadeNode();   // slot 6 (+0x30)

    bool GetFlag14() const { return (uiFlags >> 14) & 1; }   // name is a guess

    unsigned char pad010[0xf8];
    unsigned __int64 uiFlags;   // 108
};

class BSFadeNode : public NiAVObject
{
public:
    bool IsVisible() const;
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

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    VSLOT(74)
    VSLOT(75)
    VSLOT(76)
    VSLOT(77)
    VSLOT(78)
    VSLOT(79)
    VSLOT(80)
    VSLOT(81)
    VSLOT(82)
    VSLOT(83)
    VSLOT(84)
    VSLOT(85)
    VSLOT(86)
    VSLOT(87)
    VSLOT(88)
    VSLOT(89)
    VSLOT(90)
    VSLOT(91)
    VSLOT(92)
    VSLOT(93)
    VSLOT(94)
    VSLOT(95)
    VSLOT(96)
    VSLOT(97)
    VSLOT(98)
    VSLOT(99)
    VSLOT(100)
    VSLOT(101)
    VSLOT(102)
    VSLOT(103)
    VSLOT(104)
    VSLOT(105)
    VSLOT(106)
    VSLOT(107)
    VSLOT(108)
    VSLOT(109)
    VSLOT(110)
    VSLOT(111)
    VSLOT(112)
    VSLOT(113)
    VSLOT(114)
    VSLOT(115)
    VSLOT(116)
    VSLOT(117)
    VSLOT(118)
    VSLOT(119)
    VSLOT(120)
    VSLOT(121)
    VSLOT(122)
    VSLOT(123)
    VSLOT(124)
    VSLOT(125)
    VSLOT(126)
    VSLOT(127)
    VSLOT(128)
    VSLOT(129)
    VSLOT(130)
    VSLOT(131)
    VSLOT(132)
    VSLOT(133)
    VSLOT(134)
    VSLOT(135)
    VSLOT(136)
    VSLOT(137)
    VSLOT(138)
    VSLOT(139)
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)
    VSLOT(141)
    VSLOT(142)
    VSLOT(143)
    VSLOT(144)
    VSLOT(145)
    VSLOT(146)
    VSLOT(147)
    VSLOT(148)
    VSLOT(149)
    VSLOT(150)
    VSLOT(151)
    VSLOT(152)
    VSLOT(153)
    VSLOT(154)
    VSLOT(155)
    VSLOT(156)
    VSLOT(157)
    VSLOT(158)
    VSLOT(159)
    VSLOT(160)
    VSLOT(161)
    VSLOT(162)
    VSLOT(163)
    VSLOT(164)
    VSLOT(165)
    VSLOT(166)
    VSLOT(167)
    VSLOT(168)
    VSLOT(169)
    VSLOT(170)
    VSLOT(171)
    VSLOT(172)
    VSLOT(173)
    VSLOT(174)
    VSLOT(175)
    virtual void Disable();   // slot 176 (+0x580); name is a guess

    unsigned int GetFormID() const { return iFormID; }   // TESForm::GetFormID (the shared TESForm.h has no inline accessors)
    bool IsDisabled() const { return (iFormFlags >> 11) & 1; }
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // noalias: the caller never reloads the smart pointer after this call (NOALIAS-ON-ADDRESS-TAKER recipe, as verified 0x140811bc0)
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut);
};

int FUN_1413ffd30(unsigned int auiFormID);    // GameScript::`anonymous namespace'::GetFadeStatus
void FUN_1413ffef0(unsigned int auiFormID);   // GameScript::`anonymous namespace'::RemoveFadeStatus

extern unsigned __int64 DAT_145b5b6d8;   // the current tick count (name is a guess)

namespace GameScript
{
    class DelayFunctor
    {
    public:
        virtual ~DelayFunctor();
        virtual BSScript::Variable operator()() = 0;
        virtual bool IsLatent() const;   // slot 2 (+0x10); name is a guess

        volatile unsigned int uiRefCount;   // 08
        unsigned int uiStackID;             // 0C
    };

    namespace
    {
        // Field names are guesses.
        class DisableFunctor : public DelayFunctor
        {
        public:
            virtual BSScript::Variable operator()();

            unsigned __int64 uiStartTime;          // 10
            BSPointerHandle<TESObjectREFR> hRef;   // 18
            bool bFadeOut : 1;                     // 1C
            bool bUnused : 1;
            bool bWaitForDisable : 1;
        };
    }
}

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

// src: PC_PDB_2019 0x1414003f0
BSScript::Variable GameScript::DisableFunctor::operator()()
{
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);
    unsigned int uiFormID = spRef ? spRef->GetFormID() : 0;
    bool bFading = uiFormID ? FUN_1413ffd30(uiFormID) != 2 : false;
    if (spRef && !bFading)
    {
        if (bFadeOut)
        {
            NiAVObject* p3D = spRef->Get3D();
            BSFadeNode* pFadeNode;
            if (!p3D || !p3D->GetFlag14() || !(pFadeNode = p3D->IsFadeNode()) || !pFadeNode->IsVisible()
                || DAT_145b5b6d8 - uiStartTime > 5000)
                bFadeOut = false;
        }
        if (!bFadeOut && !bWaitForDisable)
        {
            spRef->Disable();
            if (IsLatent())
                bWaitForDisable = true;
            else
                FUN_1413ffef0(uiFormID);
        }
        if (bWaitForDisable && spRef->IsDisabled())
        {
            bWaitForDisable = false;
            FUN_1413ffef0(uiFormID);
        }
    }
    else
    {
        bFadeOut = false;
        bWaitForDisable = false;
    }

    if (!(DAT_145a69260 & 1))
    {
        DAT_145a69260 |= 1;
        ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
        atexit(DAT_142bd23c0);
    }
    return DAT_145a69250;
}
}   // namespace f4m_1414003f0
#pragma pop_macro("VSLOT")

// @f4 0x141400710
#pragma push_macro("VSLOT")
namespace f4m_141400710 {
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
    bool FUN_1403f4da0() const;   // GetPersistFlagValue (no mangled name in the shared symbol map)
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // noalias: the caller never reloads the smart pointer after this call (NOALIAS-ON-ADDRESS-TAKER recipe, as verified 0x140811bc0)
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut);
};

namespace DeferredDeleter
{
    void Add(const BSPointerHandle<TESObjectREFR>& arHandle);
}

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
        class DeleteFunctor : public DelayFunctor
        {
        public:
            virtual BSScript::Variable operator()();

            BSPointerHandle<TESObjectREFR> hRef;   // 10
            BSScript::IVirtualMachine* pVM;        // 18
        };
    }
}

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

// src: PC_PDB_2019 0x141400710
BSScript::Variable GameScript::DeleteFunctor::operator()()
{
    NiPointer<TESObjectREFR> pobjToDelete;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, pobjToDelete);
    if (!pobjToDelete)
    {
        pVM->TraceStack("Cannot delete a None object", uiStackID, BSScript::ErrorLogger::kError);
    }
    else if (!pobjToDelete->FUN_1403f4da0())
    {
        DeferredDeleter::Add(pobjToDelete->GetHandle());
    }

    if (!(DAT_145a69260 & 1))
    {
        DAT_145a69260 |= 1;
        ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
        atexit(DAT_142bd23c0);
    }
    return DAT_145a69250;
}
}   // namespace f4m_141400710
#pragma pop_macro("VSLOT")
