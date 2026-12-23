// src/f4staging/f4blk_141400000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <stdlib.h>
#include <new>

// @f4 0x141405300
#pragma push_macro("VSLOT")
namespace f4m_141405300 {
#define VSLOT(n) virtual void VirtualSlot##n();

class TESObjectREFR;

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
        ~Variable();

    private:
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
        VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48)
        virtual bool ReturnLatentResult(unsigned int auiStackID, const Variable& arResult);   // +0x188
    };
}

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
    operator bool() const { return kHandle.iHandle != 0; }

    Handle kHandle;
};

class BSFadeNode
{
public:
    uint8_t pad000[0x11c];
    uint8_t cFadeType;   // 11C
};

class NiAVObject
{
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5)
    virtual BSFadeNode* IsFadeNode();   // +0x30

    bool GetFadeFlag() const { return (uFlags >> 14) & 1; }

    uint8_t pad008[0x108 - 0x8];
    uint64_t uFlags;   // 108
};

class TESBoundObject : public TESForm
{
};

class TESObject : public TESBoundObject
{
};

enum ENUM_LOD_MULT
{
};

class TES
{
public:
    static ENUM_LOD_MULT GetLODMult(TESObject* apObject);
};

struct OBJ_REFR
{
    uint8_t pad00[0x20];
    TESBoundObject* pObjectReference;   // 20
    uint8_t pad28[0x30 - 0x28];
};

class BSHandleRefObject : public NiRefObject
{
};

// try-lock word guarding the Actor call below
struct BSNonReentrantSpinLock
{
    bool TryLock()
    {
        bool bLocked = _InterlockedCompareExchange(&iLock, 1, 0) == 0;
        if (bLocked)
            _mm_mfence();
        return bLocked;
    }
    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&iLock, 0);
    }

    volatile long iLock;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    VSLOT(74) VSLOT(75) VSLOT(76) VSLOT(77) VSLOT(78) VSLOT(79)
    VSLOT(80) VSLOT(81) VSLOT(82) VSLOT(83) VSLOT(84) VSLOT(85) VSLOT(86) VSLOT(87) VSLOT(88) VSLOT(89)
    VSLOT(90) VSLOT(91)
    virtual void* GetCurrentProcess();          // +0x2e0
    virtual void UpdateProcess(bool abFlag);    // +0x2e8
    VSLOT(94) VSLOT(95) VSLOT(96) VSLOT(97) VSLOT(98) VSLOT(99)
    VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109)
    VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119)
    VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129)
    VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133) VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138) VSLOT(139)
    virtual NiAVObject* Get3D() const;   // +0x460

    bool IsDisabled() const { return (iFormFlags >> 11) & 1; }
    bool IsTemporary() const { return (iFormFlags >> 14) & 1; }
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }

    BSPointerHandle<TESObjectREFR> GetEnableStateParent() const;

    uint8_t pad030[0xc0 - 0x30];
    OBJ_REFR data;   // C0
    uint8_t pad0f0[0x110 - 0xf0];
};

class Actor : public TESObjectREFR
{
public:
    uint8_t pad110[0x430 - 0x110];
    BSNonReentrantSpinLock kUpdateLock;   // 430
};

namespace GameScript
{
    void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

    class DelayFunctor
    {
    public:
        virtual ~DelayFunctor();

        volatile long uiRefCount;   // 08
        unsigned int uiStackID;     // 0C
    };
}

struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(GameScript::DelayFunctor* apObject) { _InterlockedIncrement(&apObject->uiRefCount); }
    static void Release(GameScript::DelayFunctor* apObject)
    {
        if (_InterlockedDecrement(&apObject->uiRefCount) == 0)
        {
            __assume(apObject != 0);   // project rules: __assume (drops the redundant null test of delete)
            delete apObject;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            RefManager::Acquire(pObject);
    }
    ~BSTSmartPointer()
    {
        if (pObject)
            RefManager::Release(pObject);
    }

    T* pObject;
};

class GameVM
{
public:
    bool QueuePostRenderCall(const BSTSmartPointer<GameScript::DelayFunctor>& arFunctor);
};

extern GameVM* DAT_1458d3308;   // GameVM::pinstanceS (unbound in the shared symbol map)


namespace GameScript
{
    namespace
    {
        class EnableFunctor : public DelayFunctor
        {
        public:

            uint8_t pad10[0x28 - 0x10];
        };


    }
}

// GameScript::`anonymous namespace'::EnableFunctor::EnableFunctor(TESObjectREFR&, bool, bool, BSScript::IVirtualMachine*, unsigned int)
// at 0x14142ace0 has no name in the shared symbol map: called through this stand-in on the memory from operator new.
GameScript::DelayFunctor* FUN_14142ace0(void* apThis, TESObjectREFR& arSelf, bool abFade, bool abLatent, BSScript::IVirtualMachine* apVM, unsigned int auiStackID);

// GameScript::`anonymous namespace'::GetFadeStatus / RemoveFadeStatus (no names in the shared symbol map)
unsigned int FUN_1413ffd30(unsigned int auiFormID);
void FUN_1413ffef0(unsigned int auiFormID);

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();
extern const char DAT_142da8208[];   // "cannot enable an object with an enable state parent" (literal not in the shared symbol map)

namespace GameScript {
namespace {

// src: PC_PDB_2019 0x141405300
bool EnableImpl(TESObjectREFR* apSelf, bool abFade, bool abLatent, BSScript::IVirtualMachine* apVM, unsigned int auiStackID)
{
    bool bResult = true;
    bool bQueued = false;
    if (!apSelf->IsTemporary())
    {
        if (apSelf->data.pObjectReference->cFormType == 0x5a)
        {
            LogFormError(apSelf, "cannot enable explosions", apVM, auiStackID, BSScript::ErrorLogger::kError);
        }
        else if (apSelf->GetEnableStateParent())
        {
            LogFormError(apSelf, DAT_142da8208, apVM, auiStackID, BSScript::ErrorLogger::kError);
        }
        else if (apSelf->IsDeleted())
        {
            LogFormError(apSelf, "cannot enable a deleted object", apVM, auiStackID, BSScript::ErrorLogger::kError);
        }
        else
        {
            unsigned int eStatus = FUN_1413ffd30(apSelf->iFormID);
            bool bAlreadyFading = false;
            if (eStatus != 0)
            {
                if (eStatus == 1 && abFade)
                    bAlreadyFading = true;
                else
                    FUN_1413ffef0(apSelf->iFormID);
            }
            if (!bAlreadyFading)
            {
                if (!abFade)
                    apSelf->iFormFlags |= 0x8000000;
                NiAVObject* p3D = apSelf->Get3D();
                if (p3D && p3D->GetFadeFlag())
                {
                    BSFadeNode* pFadeNode = p3D->IsFadeNode();
                    if (pFadeNode && pFadeNode->cFadeType == 9)
                        pFadeNode->cFadeType = static_cast<uint8_t>(TES::GetLODMult(static_cast<TESObject*>(apSelf->data.pObjectReference)));
                }

                void* pMemory = ::operator new(sizeof(EnableFunctor));
                BSTSmartPointer<DelayFunctor> spFunctor(pMemory ? FUN_14142ace0(pMemory, *apSelf, abFade, abLatent, apVM, auiStackID) : 0);
                bResult = DAT_1458d3308->QueuePostRenderCall(spFunctor);
                bQueued = true;
            }
        }
    }
    else
    {
        LogFormError(apSelf, "cannot enable a temporary object", apVM, auiStackID, BSScript::ErrorLogger::kError);
    }

    if (!bQueued && abLatent)
    {
        if (!(DAT_145a69260 & 1))
        {
            DAT_145a69260 |= 1;
            ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
            atexit(DAT_142bd23c0);
        }
        apVM->ReturnLatentResult(auiStackID, DAT_145a69250);
    }
    return bResult;
}

}
}
}   // namespace f4m_141405300
#pragma pop_macro("VSLOT")
