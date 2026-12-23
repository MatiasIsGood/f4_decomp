// src/f4staging/f4blk_141400000_1_f4_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <stdlib.h>
#include <new>
#include <intrin.h>

// @f4 0x141401e70
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("VSLOT")
namespace f4m_141401e70 {
#define NIPOINT3_SPECIAL_MEMBERS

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

        template <class T>
        void PostErrorToLogger(T& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) const;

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

class TESObjectCELL;
class TESWorldSpace;

struct OBJ_REFR
{
    NiPoint3 angle;      // 00
    float pad0c;
    NiPoint3 location;   // 10
    float pad1c;
    void* pObjectReference;   // 20
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    VSLOT(74) VSLOT(75) VSLOT(76) VSLOT(77) VSLOT(78) VSLOT(79) VSLOT(80) VSLOT(81) VSLOT(82) VSLOT(83)
    VSLOT(84) VSLOT(85) VSLOT(86) VSLOT(87) VSLOT(88) VSLOT(89) VSLOT(90) VSLOT(91) VSLOT(92) VSLOT(93)
    VSLOT(94) VSLOT(95) VSLOT(96) VSLOT(97) VSLOT(98) VSLOT(99) VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103)
    VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109) VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113)
    VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119) VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123)
    VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129) VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133)
    VSLOT(134) VSLOT(135)
    virtual void Set3D(NiAVObject* apObject, bool abQueueAttach);   // +0x440
    VSLOT(137) VSLOT(138) VSLOT(139)
    virtual NiAVObject* Get3D() const;   // +0x460
    VSLOT(141) VSLOT(142) VSLOT(143) VSLOT(144) VSLOT(145) VSLOT(146) VSLOT(147) VSLOT(148) VSLOT(149) VSLOT(150)
    VSLOT(151) VSLOT(152) VSLOT(153) VSLOT(154) VSLOT(155) VSLOT(156) VSLOT(157) VSLOT(158) VSLOT(159) VSLOT(160)
    VSLOT(161) VSLOT(162) VSLOT(163) VSLOT(164) VSLOT(165) VSLOT(166) VSLOT(167) VSLOT(168) VSLOT(169) VSLOT(170)
    VSLOT(171) VSLOT(172) VSLOT(173) VSLOT(174) VSLOT(175) VSLOT(176)
    virtual void ResetInventory(bool abLeveledOnly);   // +0x588
    VSLOT(178) VSLOT(179) VSLOT(180) VSLOT(181) VSLOT(182) VSLOT(183) VSLOT(184) VSLOT(185) VSLOT(186) VSLOT(187)
    VSLOT(188) VSLOT(189) VSLOT(190) VSLOT(191)
    virtual bool IsDead(bool abNotEssential) const;   // +0x600
    VSLOT(193) VSLOT(194) VSLOT(195) VSLOT(196) VSLOT(197) VSLOT(198) VSLOT(199) VSLOT(200) VSLOT(201)
    virtual void SetPosition(const NiPoint3& arPosition, bool abUpdateNode);   // +0x650
    VSLOT(203)
    virtual void Update3DPosition(bool abWarp, bool abUpdateAll);   // +0x660
    VSLOT(205) VSLOT(206) VSLOT(207) VSLOT(208) VSLOT(209) VSLOT(210) VSLOT(211) VSLOT(212) VSLOT(213) VSLOT(214)
    VSLOT(215) VSLOT(216) VSLOT(217) VSLOT(218) VSLOT(219) VSLOT(220) VSLOT(221) VSLOT(222) VSLOT(223) VSLOT(224)
    VSLOT(225) VSLOT(226) VSLOT(227) VSLOT(228) VSLOT(229) VSLOT(230) VSLOT(231) VSLOT(232) VSLOT(233) VSLOT(234)
    VSLOT(235) VSLOT(236) VSLOT(237) VSLOT(238) VSLOT(239) VSLOT(240) VSLOT(241) VSLOT(242) VSLOT(243) VSLOT(244)
    VSLOT(245) VSLOT(246) VSLOT(247) VSLOT(248) VSLOT(249) VSLOT(250) VSLOT(251) VSLOT(252) VSLOT(253) VSLOT(254)
    VSLOT(255) VSLOT(256) VSLOT(257) VSLOT(258) VSLOT(259) VSLOT(260)
    virtual void SetLifeState(unsigned int aeState);   // +0x828

    static void MoveRefToNewSpace(TESObjectREFR* apRef, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace);
    void SetLocationOnReference(const NiPoint3& arLocation);
    bool MoveToEditorLocation(TESForm* apForm, bool abReset);
    TESWorldSpace* GetWorldspace();
    bool IsDisabled() const { return (iFormFlags >> 11) & 1; }

    uint8_t pad030[0xb8 - 0x30];
    TESObjectCELL* pParentCell;   // B8
    OBJ_REFR data;                // C0
};

class Actor : public TESObjectREFR
{
public:
    bool RecalcLeveledActor(unsigned int auiFlags);
    void FadeOut();
    void SetCurrentTarget(TESObjectREFR* apTarget);
    void TryResetFadeDisable();

    uint8_t pad0e8[0x440 - 0xe8];
    unsigned int uiBoolBits;   // 440
};

inline Actor* AsActor_141401e70(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

enum IO_TASK_PRIORITY
{
};

class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abActive);
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL* apCell, NiPoint3* apPosition);
};

// TES::pinstanceS (no decorated name in the shared symbol map)
extern TES* DAT_145aa4288;

class ModelLoader
{
public:
    void QueueReference(TESObjectREFR* apRef, IO_TASK_PRIORITY aePriority, bool abCheckPriority);
};

// ModelLoader::pinstanceS (no decorated name in the shared symbol map)
extern ModelLoader* DAT_1458cee90;

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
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
        class ResetFunctor : public DelayFunctor
        {
        public:
            virtual BSScript::Variable operator()();

            BSPointerHandle<TESObjectREFR> hObjToReset;    // 10
            BSPointerHandle<TESObjectREFR> hTarget;        // 14
            BSScript::IVirtualMachine* pVM;                // 18
        };
    }
}

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

// src: PC_PDB_2019 0x141401e70
BSScript::Variable GameScript::ResetFunctor::operator()()
{
    NiPointer<TESObjectREFR> pobjToReset;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hObjToReset, pobjToReset);
    NiPointer<TESObjectREFR> ptargetObject;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, ptargetObject);
    if (pobjToReset)
    {
        Actor* pactor = AsActor_141401e70(pobjToReset);
        bool bDone = false;
        bool bReset = false;
        if (pactor)
        {
            pactor->uiBoolBits &= ~0x1000;
            if (ptargetObject && pactor->IsDead(false))
            {
                if (pactor->Get3D())
                {
                    pactor->SetLifeState(5);
                    pactor->FadeOut();
                    pactor->SetCurrentTarget(ptargetObject);
                }
                else
                {
                    pactor->SetPosition(ptargetObject->data.location, true);
                    TESObjectCELL* pcell = ptargetObject->pParentCell;
                    TESObjectREFR::MoveRefToNewSpace(pactor, pcell, ptargetObject->GetWorldspace());
                    pactor->Update3DPosition(true, true);
                }
                bDone = true;
            }
            else
            {
                pactor->RecalcLeveledActor(0xffffffff);
                if (pactor->Get3D())
                    pactor->Set3D(0, true);
                pactor->Update3DPosition(true, false);
                bReset = true;
            }
            pactor->TryResetFadeDisable();
        }
        if (!bDone)
        {
            if (!bReset)
                pobjToReset->ResetInventory(false);
            if (ptargetObject)
                pobjToReset->SetLocationOnReference(ptargetObject->data.location);
            else
                pobjToReset->MoveToEditorLocation(0, false);
            TESObjectCELL* pcell = pobjToReset->pParentCell;
            if (pcell)
            {
                if (pobjToReset->Get3D() && !DAT_145aa4288->IsCellLoaded(pcell, false))
                    pobjToReset->Set3D(0, true);
                else if (!pobjToReset->Get3D() && DAT_145aa4288->IsCellLoaded(pcell, false) && !pobjToReset->IsDisabled())
                {
                    ModelLoader* ploader = DAT_1458cee90;
                    ploader->QueueReference(pobjToReset, DAT_145aa4288->GetCellPriority(pcell, 0), false);
                }
            }
        }
    }
    else
    {
        pVM->TraceStack("Cannot reset a None object", uiStackID, BSScript::ErrorLogger::kError);
    }

    if (!(DAT_145a69260 & 1))
    {
        DAT_145a69260 |= 1;
        ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
        atexit(DAT_142bd23c0);
    }
    return DAT_145a69250;
}
}   // namespace f4m_141401e70
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("VSLOT")
