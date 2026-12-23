// src/f4staging/f4blk_141400000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdlib.h>
#include <new>
#include "NiRefObject.h"
#include "TESForm.h"
#include "MemoryManager.h"

// @f4 0x141404520
namespace f4m_141404520 {
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// The engine's heap; it lives in a static buffer and is set up on first use.
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned* initFence);
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : m_uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : m_uiHandle(other.m_uiHandle) {}
    uint32_t m_uiHandle;
};

// A handle to a reference of a given class.
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

struct BSTSmartPointerIntrusiveRefCount;

// A counted pointer to an object that carries its own count.
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(T* object) : m_pObject(object)
    {
        if (m_pObject) {
            m_pObject->IncRef();
        }
    }
    ~BSTSmartPointer()
    {
        T* object = m_pObject;
        if (object && object->DecRef() == 0) {
            delete object;
        }
    }

    T* m_pObject;
};

// Holds one reference to an object for as long as its owner lives.
template <class T>
struct BSTHeldPointer {
    BSTHeldPointer(T* object) : m_pObject(object)
    {
        if (m_pObject) {
            m_pObject->IncRef();
        }
    }

    T* m_pObject;
};

namespace BSScript {
// The script machine; counted, with the count after the virtual table.
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();

    void IncRef() { _InterlockedIncrement(&m_uiRefCount); }

    long m_uiRefCount;
};
}

namespace GameScript {
// Something the game runs later on behalf of a script stack; counted and deleted through its virtual destructor.
class __declspec(novtable) DelayFunctor {
public:
    DelayFunctor(unsigned auiStackID) : m_uiRefCount(0), m_uiStackID(auiStackID) {}
    virtual ~DelayFunctor();

    void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }

    void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
    long DecRef() { return _InterlockedDecrement(&m_uiRefCount); }

    long m_uiRefCount;
    unsigned m_uiStackID;
};
}

class GameVM {
public:
    bool QueuePostRenderCall(const BSTSmartPointer<GameScript::DelayFunctor>& aspFunctor);
};

extern GameVM* DAT_1458d3308;

// The virtual function table of the functor that sets a reference's scale.  That class lives in an unnamed
// namespace in the game (GameScript, SetScaleFunctor), so its table is referred to by address here.
extern const void* const DAT_142da7558[];

namespace GameScript {
namespace {
// Stands for the unnamed class's own table: sets it where the compiler would.
class __declspec(novtable) SetScaleFunctorTable : public DelayFunctor {
public:
    SetScaleFunctorTable(unsigned auiStackID) : DelayFunctor(auiStackID)
    {
        *reinterpret_cast<const void* const**>(this) = DAT_142da7558;
    }
};

// Sets the scale of a reference when it is run.
class __declspec(novtable) SetScaleFunctor : public SetScaleFunctorTable {
public:
    SetScaleFunctor(const BSPointerHandle<TESObjectREFR>& aRef, float afScale, BSScript::IVirtualMachine* apVM, unsigned auiStackID)
        : SetScaleFunctorTable(auiStackID), m_hRef(aRef), m_fScale(afScale), m_spVM(apVM)
    {
    }

    BSPointerHandle<TESObjectREFR> m_hRef;
    float m_fScale;
    BSTHeldPointer<BSScript::IVirtualMachine> m_spVM;
};

// src: PC_PDB_2019 0x14140ef10
bool latentMem_ObjectReference_SetScale(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf, float arg1)
{
    BSTSmartPointer<DelayFunctor> spFunctor(new SetScaleFunctor(apSelf->GetHandle(), arg1, apVM, auiStackID));
    return DAT_1458d3308->QueuePostRenderCall(spFunctor);
}
}
}
}   // namespace f4m_141404520

// @f4 0x141404960
namespace f4m_141404960 {
// latentMem_ObjectReference_Delete: the latentMem functor-queue recipe (0x14138a4e0, 0x141389f30) with the
// hand-written noneVar static (DAT_145a69250 / guard DAT_145a69260 / atexit stub DAT_142bd23c0).


template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* pPtr;
};


class TESForm
{
public:
    virtual ~TESForm();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void SetDelete(bool abDeleted);   // slot 40 (+0x140), name from the shared TESForm.h

    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
    bool IsCreated() const;
    void SetInGameFormFlags(unsigned short ausFlags, bool abClear);

    void* pSourceFiles;        // 0x08
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;      // 0x14
};

class TESObjectREFR : public TESForm
{
public:
    bool FUN_1403f4da0() const;   // GetPersistFlagValue (no mangled name in the shared symbol map)
    bool GetPermanentlyPersistent() const;
    BSPointerHandle<TESObjectREFR> GetHandle();
};

void SetReferenceWantsDelete(TESObjectREFR* apRef, bool abWantsDelete);
void* AllocateDefaultAlignedBytes(size_t auiSize);

class TaskQueueInterface
{
public:
    void QueueSet3DNull(TESObjectREFR* apRef);
};

namespace BSScript
{
    namespace ErrorLogger
    {
        // Only the value this function uses is named; the name is a guess.
        enum Severity
        {
            kError = 2
        };
    }

    // The type of a script value; the low dword holds the raw type for the simple types.
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone
        };

        TypeInfo(RawType eType) { uiData = 0; eRawType = eType; }

        union
        {
            RawType eRawType;
            uint64_t uiData;   // the whole word; the complex types keep a pointer here
        };
    };

    // A script value.
    class Variable
    {
    public:
        Variable() : kType(TypeInfo::kNone) { kValue.i = 0; }
        ~Variable() { Cleanup(); }

        TypeInfo kType;
        union
        {
            int64_t i;
        } kValue;   // the value union; only the integer view is used here

    private:
        void Cleanup();
    };

    // The script virtual machine. Only the slot this function uses is named.
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        // Slots 1 to 48 are not used here.
        virtual void Unknown01(); virtual void Unknown02(); virtual void Unknown03(); virtual void Unknown04();
        virtual void Unknown05(); virtual void Unknown06(); virtual void Unknown07(); virtual void Unknown08();
        virtual void Unknown09(); virtual void Unknown10(); virtual void Unknown11(); virtual void Unknown12();
        virtual void Unknown13(); virtual void Unknown14(); virtual void Unknown15(); virtual void Unknown16();
        virtual void Unknown17(); virtual void Unknown18(); virtual void Unknown19(); virtual void Unknown20();
        virtual void Unknown21(); virtual void Unknown22(); virtual void Unknown23(); virtual void Unknown24();
        virtual void Unknown25(); virtual void Unknown26(); virtual void Unknown27(); virtual void Unknown28();
        virtual void Unknown29(); virtual void Unknown30(); virtual void Unknown31(); virtual void Unknown32();
        virtual void Unknown33(); virtual void Unknown34(); virtual void Unknown35(); virtual void Unknown36();
        virtual void Unknown37(); virtual void Unknown38(); virtual void Unknown39(); virtual void Unknown40();
        virtual void Unknown41(); virtual void Unknown42(); virtual void Unknown43(); virtual void Unknown44();
        virtual void Unknown45(); virtual void Unknown46(); virtual void Unknown47(); virtual void Unknown48();
        // src: modding community (slot 0x31)
        virtual void ReturnFromLatent(uint32_t uiStackID, const Variable& kValue);

        template <class T>
        void PostErrorToLogger(T& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) const;
    };
}

namespace GameScript
{
    void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM,
                      unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

    // A script call run later on the main thread. Field names are guesses.
    class DelayFunctor : public BSIntrusiveRefCounted
    {
    public:
        DelayFunctor(unsigned int auiStackID) : uiStackID(auiStackID) {}
        virtual ~DelayFunctor();

        unsigned int uiStackID;
    };
}

class GameVM
{
public:
    bool QueuePostRenderCall(const BSTSmartPointer<GameScript::DelayFunctor>& arFunctor);
};

extern GameVM* DAT_1458d3308;   // the GameVM singleton
extern TESObjectREFR* DAT_1459d6fd0;     // the player
extern TaskQueueInterface* DAT_145ac64f0;   // the TaskQueueInterface singleton

extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

namespace GameScript
{
    namespace
    {
        // Deletes a reference on the main thread. Field names are guesses.
        class DeleteFunctor : public DelayFunctor
        {
        public:
            DeleteFunctor(const BSPointerHandle<TESObjectREFR>& ahRef, BSScript::IVirtualMachine* apVM,
                          unsigned int auiStackID)
                : DelayFunctor(auiStackID), hRef(ahRef), spVM(apVM)
            {
            }

            static void* operator new(size_t uiSize) { return AllocateDefaultAlignedBytes(uiSize); }

            BSPointerHandle<TESObjectREFR> hRef;
            BSTSmartPointer<BSScript::IVirtualMachine> spVM;
        };

        // src: PC_PDB_2019 0x141404960
        bool latentMem_ObjectReference_Delete(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf)
        {
            bool bResult = true;
            bool bReturnNone = true;
            if (!apSelf->IsDeleted())
            {
                if (apSelf != DAT_1459d6fd0)
                {
                    apSelf->SetDelete(true);
                    DAT_145ac64f0->QueueSet3DNull(apSelf);
                    if (apSelf->IsCreated())
                    {
                        if (apSelf->GetPermanentlyPersistent())
                            apSelf->SetInGameFormFlags(0x40, false);
                        SetReferenceWantsDelete(apSelf, true);
                        if (!apSelf->FUN_1403f4da0())
                        {
                            BSTSmartPointer<DelayFunctor> spFunctor(new DeleteFunctor(apSelf->GetHandle(), apVM, auiStackID));
                            bResult = DAT_1458d3308->QueuePostRenderCall(spFunctor);
                            bReturnNone = false;
                        }
                    }
                }
                else
                {
                    apVM->PostErrorToLogger("Cannot delete the player", auiStackID, BSScript::ErrorLogger::kError);
                }
            }
            if (bReturnNone)
            {
                if (!(DAT_145a69260 & 1))
                {
                    DAT_145a69260 |= 1;
                    ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
                    atexit(DAT_142bd23c0);
                }
                apVM->ReturnFromLatent(auiStackID, DAT_145a69250);
            }
            return bResult;
        }
    }
}
}   // namespace f4m_141404960

// @f4 0x141404b00
#pragma push_macro("VSLOT")
namespace f4m_141404b00 {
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
        class DisableFunctor : public DelayFunctor
        {
        public:
            DisableFunctor(TESObjectREFR& arSelf, bool abFade, bool abLatent, BSScript::IVirtualMachine* apVM, unsigned int auiStackID);

            uint8_t pad10[0x28 - 0x10];
        };


    }
}

// GameScript::`anonymous namespace'::GetFadeStatus / RemoveFadeStatus (no names in the shared symbol map)
unsigned int FUN_1413ffd30(unsigned int auiFormID);
void FUN_1413ffef0(unsigned int auiFormID);

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

namespace GameScript {
namespace {

// src: PC_PDB_2019 0x141404b00
bool DisableImpl(TESObjectREFR* apSelf, bool abFade, bool abLatent, BSScript::IVirtualMachine* apVM, unsigned int auiStackID)
{
    bool bResult = true;
    bool bQueued = false;
    if (!apSelf->IsDisabled())
    {
        if (!apSelf->IsTemporary())
        {
            if (apSelf->data.pObjectReference->cFormType == 0x5a)
            {
                LogFormError(apSelf, "cannot disable an explosion", apVM, auiStackID, BSScript::ErrorLogger::kError);
            }
            else if (apSelf->GetEnableStateParent())
            {
                LogFormError(apSelf, "cannot disable an object with an enable state parent", apVM, auiStackID, BSScript::ErrorLogger::kError);
            }
            else
            {
                unsigned int eStatus = FUN_1413ffd30(apSelf->iFormID);
                bool bAlreadyFading = false;
                if (eStatus != 0)
                {
                    if (eStatus == 2 && abFade)
                        bAlreadyFading = true;
                    else if (eStatus == 2 || !abFade)
                        FUN_1413ffef0(apSelf->iFormID);
                }
                if (!bAlreadyFading)
                {
                    if (abFade)
                    {
                        NiAVObject* p3D = apSelf->Get3D();
                        if (p3D && p3D->GetFadeFlag())
                        {
                            BSFadeNode* pFadeNode = p3D->IsFadeNode();
                            if (pFadeNode)
                                pFadeNode->cFadeType = 9;
                        }
                    }
                    else
                    {
                        Actor* pActor = apSelf->cFormType == 0x41 ? static_cast<Actor*>(apSelf) : 0;
                        if (pActor && pActor->GetCurrentProcess())
                        {
                            if (pActor->kUpdateLock.TryLock())
                            {
                                pActor->UpdateProcess(false);
                                pActor->kUpdateLock.Unlock();
                            }
                        }
                    }

                    BSTSmartPointer<DelayFunctor> spFunctor(new DisableFunctor(*apSelf, abFade, abLatent, apVM, auiStackID));
                    bResult = DAT_1458d3308->QueuePostRenderCall(spFunctor);
                    bQueued = true;
                }
            }
        }
        else
        {
            LogFormError(apSelf, "cannot disable a temporary object", apVM, auiStackID, BSScript::ErrorLogger::kError);
        }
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
}   // namespace f4m_141404b00
#pragma pop_macro("VSLOT")

// @f4 0x141404f00
namespace f4m_141404f00 {
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(char* apBuffer, uint32_t* apInitFence);

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    void IncRef()
    {
        _InterlockedIncrement(&uiRefCount);
    }

    long DecRef()
    {
        return _InterlockedDecrement(&uiRefCount);
    }

    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObj)
    {
        apObj->IncRef();
    }

    template <class T>
    static void Release(T* apObj)
    {
        if (apObj->DecRef() == 0)
        {
            delete apObj;
        }
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apPtr = 0) : pPtr(apPtr)
    {
        if (pPtr)
        {
            RefCount::Acquire(pPtr);
        }
    }

    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p)
        {
            RefCount::Release(p);
        }
    }

    T* pPtr;
};

class TESObjectREFR
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t uiFormID;
};

namespace BSScript
{
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
    };
}

namespace GameScript
{
    class RefrOrInventoryObj
    {
    public:
        TESObjectREFR* pRef;
        TESObjectREFR* pContainer;
        uint16_t usUniqueID;
    };

    class DelayFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~DelayFunctor();

        DelayFunctor(uint32_t auiStackID) : uiStackID(auiStackID) {}

        static void* operator new(size_t aSize)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(aSize, 0, false);
        }

        static void operator delete(void* apPtr)
        {
            reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(apPtr, false);
        }

        uint32_t uiStackID;
    };
}

class GameVM
{
public:
    bool QueuePostRenderCall(const BSTSmartPointer<GameScript::DelayFunctor>& arFunctor);
};

extern GameVM* DAT_1458d3308;

namespace GameScript
{
    namespace
    {
        class DropRefFunctor : public DelayFunctor
        {
        public:
            virtual ~DropRefFunctor();

            DropRefFunctor(BSScript::IVirtualMachine* apVM, uint32_t auiStackID, uint32_t auiFormID, uint16_t ausUniqueID, bool abArg1)
                : DelayFunctor(auiStackID)
                , spVM(apVM)
                , uiFormID(auiFormID)
                , usUniqueID(ausUniqueID)
                , bArg1(abArg1)
            {
            }

            BSTSmartPointer<BSScript::IVirtualMachine> spVM;
            uint32_t uiFormID;
            uint16_t usUniqueID;
            bool bArg1;
        };

        // src: PC_PDB_2019 0x141404f00
        bool latentMem_ObjectReference_Drop(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, RefrOrInventoryObj* apSelf, bool arg1)
        {
            uint32_t uiFormID;
            uint16_t usUniqueID = 0;
            if (apSelf->pContainer)
            {
                uiFormID = apSelf->pContainer->uiFormID;
                usUniqueID = apSelf->usUniqueID;
            }
            else
            {
                uiFormID = apSelf->pRef->uiFormID;
            }

            return DAT_1458d3308->QueuePostRenderCall(
                new DropRefFunctor(apVM, auiStackID, uiFormID, usUniqueID, arg1)
            );
        }
    }
}
}   // namespace f4m_141404f00
