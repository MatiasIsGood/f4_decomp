// src/f4staging/f4blk_141400000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <stdlib.h>
#include <new>

// @f4 0x1414022e0
namespace f4m_1414022e0 {
class NiAVObject;
class TESObjectCELL;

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

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace BSScript
{
// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    enum RawType
    {
        kNoType = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    TypeInfo(RawType aeType)
    {
        uiData = 0;
        eRawType = aeType;
    }
    RawType GetRawType() const;

    union
    {
        unsigned int eRawType;
        unsigned __int64 uiData;
    };
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    Variable(const TypeInfo& arType) : varType(arType) { (&value.u)[0] = 0; }
    ~Variable() { Cleanup(); }

    void SetBool(bool abValue)
    {
        if (varType.GetRawType() == TypeInfo::kBool)
            value.u = abValue ? 1 : 0;
    }

    TypeInfo varType;
    union
    {
        bool b;
        unsigned __int64 u;
    } value;

private:
    void Cleanup();
};

} // namespace BSScript

// src: PC_PDB_2019 (TESForm, TESObjectREFR vtable slots)
class TESForm
{
public:
    virtual void Unk000();  // 0x0
    virtual void Unk008();  // 0x8
    virtual void Unk010();  // 0x10
    virtual void Unk018();  // 0x18
    virtual void Unk020();  // 0x20
    virtual void Unk028();  // 0x28
    virtual void CopyComponent();  // 0x30
    virtual void InitializeData();  // 0x38
    virtual void ClearData();  // 0x40
    virtual void Load();  // 0x48
    virtual void Unk050();  // 0x50
    virtual void LoadEdit();  // 0x58
    virtual void Unk060();  // 0x60
    virtual void AddChange();  // 0x68
    virtual void Unk070();  // 0x70
    virtual void Unk078();  // 0x78
    virtual void CheckSaveGame();  // 0x80
    virtual void SaveGame();  // 0x88
    virtual void LoadGame();  // 0x90
    virtual void InitLoadGame();  // 0x98
    virtual void FinishLoadGame();  // 0xa0
    virtual void Revert();  // 0xa8
    virtual void InitItemImpl();  // 0xb0
    virtual void TESForm_GetLastSourceFile();  // 0xb8
    virtual void GetFile();  // 0xc0
    virtual void Unk0C8();  // 0xc8
    virtual void GetFormDetailedString();  // 0xd0
    virtual void Unk0D8();  // 0xd8
    virtual void Unk0E0();  // 0xe0
    virtual void Unk0E8();  // 0xe8
    virtual void Unk0F0();  // 0xf0
    virtual void Unk0F8();  // 0xf8
    virtual void Unk100();  // 0x100
    virtual void IsFlagged();  // 0x108
    virtual void GetObstacle();  // 0x110
    virtual void Unk118();  // 0x118
    virtual void Unk120();  // 0x120
    virtual void Unk128();  // 0x128
    virtual void SetOnLocalMap();  // 0x130
    virtual void Unk138();  // 0x138
    virtual void SetDelete();  // 0x140
    virtual void SetAltered();  // 0x148
    virtual void Unk150();  // 0x150
    virtual void Unk158();  // 0x158
    virtual void Unk160();  // 0x160
    virtual void Unk168();  // 0x168
    virtual void Unk170();  // 0x170
    virtual void Unk178();  // 0x178
    virtual void Unk180();  // 0x180
    virtual void IsWater();  // 0x188
    virtual void Unk190();  // 0x190
    virtual void Unk198();  // 0x198
    virtual void Unk1A0();  // 0x1a0
    virtual void GetTextForParsedSubTag();  // 0x1a8
    virtual void Copy();  // 0x1b0
    virtual void BelongsInGroup();  // 0x1b8
    virtual void Unk1C0();  // 0x1c0
    virtual void Unk1C8();  // 0x1c8
    virtual void Unk1D0();  // 0x1d0
    virtual void Unk1D8();  // 0x1d8
    virtual void Unk1E0();  // 0x1e0
    virtual void Unk1E8();  // 0x1e8
    virtual void Unk1F0();  // 0x1f0
    virtual void Unk1F8();  // 0x1f8
    virtual void Unk200();  // 0x200
    virtual void SetFormID();  // 0x208
    virtual void Unk210();  // 0x210
    virtual void Unk218();  // 0x218
    virtual void Unk220();  // 0x220
    virtual void Unk228();  // 0x228
    virtual void Unk230();  // 0x230
    virtual void Unk238();  // 0x238
    virtual void Unk240();  // 0x240
    virtual void Unk248();  // 0x248
    virtual void Predestroy();  // 0x250
    virtual void Unk258();  // 0x258
    virtual void GetEditorLocation();  // 0x260
    virtual void Unk268();  // 0x268
    virtual void Unk270();  // 0x270
    virtual void Unk278();  // 0x278
    virtual void Update3DPosition();  // 0x280
    virtual void UpdateSoundCallBack();  // 0x288
    virtual void Unk290();  // 0x290
    virtual void Unk298();  // 0x298
    virtual void Unk2A0();  // 0x2a0
    virtual void Unk2A8();  // 0x2a8
    virtual void Unk2B0();  // 0x2b0
    virtual void GetExtraValue();  // 0x2b8
    virtual void Unk2C0();  // 0x2c0
    virtual void Unk2C8();  // 0x2c8
    virtual void Unk2D0();  // 0x2d0
    virtual void Unk2D8();  // 0x2d8
    virtual void Unk2E0();  // 0x2e0
    virtual void Unk2E8();  // 0x2e8
    virtual void UpdateInDialogue();  // 0x2f0
    virtual void Unk2F8();  // 0x2f8
    virtual void Unk300();  // 0x300
    virtual void StopCurrentDialogue();  // 0x308
    virtual void FadeCurrentDialogue();  // 0x310
    virtual void Unk318();  // 0x318
    virtual void Unk320();  // 0x320
    virtual void SetActorCause();  // 0x328
    virtual void Unk330();  // 0x330
    virtual void GetActorWidthOrRefDiameter();  // 0x338
    virtual void GetActorHeightOrRefBound();  // 0x340
    virtual void Unk348();  // 0x348
    virtual void Unk350();  // 0x350
    virtual void SetStartingPosition();  // 0x358
    virtual void UpdateRefLight();  // 0x360
    virtual void RemoveItem();  // 0x368
    virtual void Unk370();  // 0x370
    virtual void Unk378();  // 0x378
    virtual void Unk380();  // 0x380
    virtual void Unk388();  // 0x388
    virtual void DispatchToOptionalChild();  // 0x390
    virtual void SendContainerChangedEvent();  // 0x398
    virtual void Unk3A0();  // 0x3a0
    virtual void RemoveAllObjectsWorn();  // 0x3a8
    virtual void PostRemoveWornObject();  // 0x3b0
    virtual void Unk3B8();  // 0x3b8
    virtual void Unk3C0();  // 0x3c0
    virtual void Unk3C8();  // 0x3c8
    virtual void AddObjecttoContainer();  // 0x3d0
    virtual void GetLookingAtLocation();  // 0x3d8
    virtual void GetMagicCaster();  // 0x3e0
    virtual void GetMagicTarget();  // 0x3e8
    virtual void Unk3F0();  // 0x3f0
    virtual void Unk3F8();  // 0x3f8
    virtual void Unk400();  // 0x400
    virtual void Unk408();  // 0x408
    virtual void Unk410();  // 0x410
    virtual void Unk418();  // 0x418
    virtual void DetachHavok();  // 0x420
    virtual void InitHavok();  // 0x428
    virtual void Load3D();  // 0x430
    virtual void Release3DRelatedData();  // 0x438
    virtual void Set3D();  // 0x440
    virtual void ShouldBackgroundClone();  // 0x448
    virtual void Unk450();  // 0x450
    virtual void Unk458();  // 0x458
    virtual NiAVObject* Get3D() const;  // 0x460

    bool IsDisabled() const { return (iFormFlags >> 11) & 1; }

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    char pad030[0x88];
    TESObjectCELL* pParentCell;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// src: PC_PDB_2019 (TES)
class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abIgnoreBuffered);
};

extern TES* DAT_145aa4288;

namespace GameScript
{
// Latent-function functor that waits for a reference's 3D.  src: PC_PDB_2019 (`anonymous namespace'::WaitFor3DFunctor)
class WaitFor3DFunctor
{
public:
    virtual ~WaitFor3DFunctor();
    virtual BSScript::Variable operator()();

    unsigned int uiRefCount;
    unsigned int uiStackID;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hobjToCheck;
    void* pUnknown18;
    bool bDone;
};

// src: PC_PDB_2019 0x1414022e0
BSScript::Variable WaitFor3DFunctor::operator()()
{
    NiPointer<TESObjectREFR> spobjToCheck;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hobjToCheck, spobjToCheck);
    bool bResult = false;
    bDone = !spobjToCheck || spobjToCheck->IsDisabled();
    if (!bDone)
    {
        if (spobjToCheck->Get3D())
        {
            bDone = true;
            bResult = true;
        }
        else
        {
            bDone = !DAT_145aa4288->IsCellLoaded(spobjToCheck->pParentCell, false);
        }
    }
    BSScript::Variable kResult(BSScript::TypeInfo::kBool);
    kResult.SetBool(bResult);
    return kResult;
}
} // namespace GameScript
}   // namespace f4m_1414022e0

// @f4 0x141402530
#pragma push_macro("VSLOT")
namespace f4m_141402530 {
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

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // noalias: the caller never reloads the smart pointer after this call (NOALIAS-ON-ADDRESS-TAKER recipe, as verified 0x140811bc0)
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut);
};

namespace Workshop
{
    bool IsRecalculateResourcesQueued(TESObjectREFR& arWorkshop);
    bool IsRecalculateResourcesProcessing(TESObjectREFR& arWorkshop);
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
        class WaitForResourceRecalcFunctor : public DelayFunctor
        {
        public:
            virtual BSScript::Variable operator()();

            BSPointerHandle<TESObjectREFR> hRef;   // 10
            BSScript::IVirtualMachine* pVM;        // 18
            bool bDone;                            // 20
        };
    }
}

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

// src: PC_PDB_2019 0x141402530
BSScript::Variable GameScript::WaitForResourceRecalcFunctor::operator()()
{
    NiPointer<TESObjectREFR> spobjToCheck;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spobjToCheck);
    bDone = !(spobjToCheck && (Workshop::IsRecalculateResourcesQueued(*spobjToCheck) || Workshop::IsRecalculateResourcesProcessing(*spobjToCheck)));

    if (!(DAT_145a69260 & 1))
    {
        DAT_145a69260 |= 1;
        ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
        atexit(DAT_142bd23c0);
    }
    return DAT_145a69250;
}
}   // namespace f4m_141402530
#pragma pop_macro("VSLOT")

// @f4 0x141402770
#pragma push_macro("VSLOT")
namespace f4m_141402770 {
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

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // noalias: the caller never reloads the smart pointer after this call (NOALIAS-ON-ADDRESS-TAKER recipe, as verified 0x140811bc0)
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut);
};

class BGSDestructibleObjectForm
{
public:
    static void ClearDestruction(TESObjectREFR* apRef);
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
        class ClearDestructionFunctor : public DelayFunctor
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

// src: PC_PDB_2019 0x141402770
BSScript::Variable GameScript::ClearDestructionFunctor::operator()()
{
    NiPointer<TESObjectREFR> spobjToDamage;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spobjToDamage);
    if (!spobjToDamage)
    {
        pVM->TraceStack("Cannot clear destruction on a None object", uiStackID, BSScript::ErrorLogger::kError);
    }
    else
    {
        BGSDestructibleObjectForm::ClearDestruction(spobjToDamage);
    }

    if (!(DAT_145a69260 & 1))
    {
        DAT_145a69260 |= 1;
        ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
        atexit(DAT_142bd23c0);
    }
    return DAT_145a69250;
}
}   // namespace f4m_141402770
#pragma pop_macro("VSLOT")

// @f4 0x141402950
namespace f4m_141402950 {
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

class TESBoundObject;

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    bool ActivateRef(TESObjectREFR* apActivator, TESBoundObject* apObjectToGet, int aiCount, bool abDefaultProcessingOnly, bool abFromScript, bool abLooping);
};

// GameScript::`anonymous namespace'::mem_ObjectReference_Activate
// src: PC_PDB_2019 0x141402950
bool FUN_141402950(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf, TESObjectREFR* arg1, bool arg2)
{
    bool bResult = false;
    if (!arg1)
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Action ref cannot be None"), auiStackID, BSScript::Severity_Error);
    }
    else
    {
        bResult = apSelf->ActivateRef(arg1, 0, 1, arg2, true, false);
    }
    return bResult;
}
}   // namespace f4m_141402950

// @f4 0x141402d40
namespace f4m_141402d40 {
// FUN_141402d40: 398 bytes.
// Real name (PC_PDB_2019): GameScript::`anonymous namespace'::mem_ObjectReference_AddKeyword
// Declaration: void GameScript::`anonymous namespace'::mem_ObjectReference_AddKeyword(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, GameScript::RefrOrInventoryObj* apSelf, BGSKeyword const* arg1)
// Original source file: Game/Script/Bindings/BGSTESObjectREFRBindings.cpp
// Tag it: // src: PC_PDB_2019 0x141402d40   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x141402d40` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


// src: PC_PDB_2019 0x141402d40
// Papyrus ObjectReference.AddKeyword: adds a keyword override to a reference, or to the stack of an inventory item.

class ScrapHeap
{
public:
    void* Allocate(size_t size, size_t alignment);
};

// src: PC_PDB_2019 (MemoryManager, only what the scrap allocator uses)
class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);

    template <class T> friend struct BSTThreadScrapSTLAllocator;
};

extern unsigned int DAT_1438cce00;   // MemoryManager singleton init state
extern MemoryManager DAT_1438cc980;  // MemoryManager singleton

// src: RTTI (BSTThreadScrapSTLAllocator<T>: STL allocator over the thread's scrap heap)
template <class T>
struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    T* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        return static_cast<T*>(DAT_1438cc980.GetThreadScrapHeap()->Allocate(count * sizeof(T), 8));
    }
    int state;   // set by the default constructor; copies leave it unset
};

void FUN_141b41ca0(void* string) throw();   // BSFixedString default constructor

class BSFixedString
{
public:
    BSFixedString() { FUN_141b41ca0(this); }
    ~BSFixedString() throw();

    const char* data;
};

class BGSKeyword;
class TESObjectREFR;

// src: PC_PDB_2019 (ExtraDataList, only the keyword override)
class ExtraDataList
{
public:
    void AddKeywordOverride(const BGSKeyword& akKeyword, bool abAdd);
};

// src: PC_PDB_2019 (BGSInventoryItem stack functors)
class BGSInventoryItem
{
public:
    class __declspec(novtable) StackDataCompareFunctor
    {
    public:
        virtual ~StackDataCompareFunctor() {}
    };

    class __declspec(novtable) StackDataWriteFunctor
    {
    public:
        StackDataWriteFunctor() : bShouldSplitStacks(true), bTransferEquippedToSplitStack(false) {}
        virtual ~StackDataWriteFunctor() {}

        bool bShouldSplitStacks;              // 08
        bool bTransferEquippedToSplitStack;   // 09
    };
};

// src: PC_PDB_2019 (TESObjectREFR, only what this function uses)
class TESObjectREFR
{
public:
    void PostKeywordsModified();
    void FindAndWriteStackDataForInventoryItem(BGSInventoryItem::StackDataCompareFunctor& arCompare, BGSInventoryItem::StackDataWriteFunctor& arWrite, bool abCheckEquipped);

    unsigned char pad[0x100];
    ExtraDataList* extraList;   // 100
};

namespace BSScript
{
    namespace Internal
    {
        class CachedErrorMessage;
        void FUN_14270a120(CachedErrorMessage* message) throw();   // CachedErrorMessage()
        void FUN_14270a140(CachedErrorMessage* message) throw();   // ~CachedErrorMessage

        // src: RTTI (BSScript::Internal::CachedErrorMessage)
        class __declspec(novtable) CachedErrorMessage
        {
        public:
            CachedErrorMessage() { FUN_14270a120(this); }
            virtual ~CachedErrorMessage() throw() { FUN_14270a140(this); }
        };

        // src: RTTI (BSScript::Internal::CachedErrorMessageImpl<const char*>)
        template <class T>
        class CachedErrorMessageImpl : public CachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T value) : value(value) {}

            T value;                  // 08
            BSFixedString message;    // 10
        };
    }

    enum ErrorSeverity
    {
        kInfo = 0,
        kWarning = 1,
        kError = 2
    };

    // src: RTTI (BSScript::IVirtualMachine)
    class IVirtualMachine
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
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
        virtual void TraceStack(const Internal::CachedErrorMessage& message, unsigned int stackID, ErrorSeverity severity);
    };
}

extern const char DAT_142da7de0[];   // "Cannot add a None keyword to a reference"
extern const void* DAT_142da6e10;   // vtable of GameScript::(anonymous)::UniqueIDCompareFunctor
extern const void* DAT_142da6e28;   // vtable of GameScript::(anonymous)::WriteStackWrapper
extern const void* DAT_142db0e68;   // _Func_impl vtable of the AddKeyword lambda

namespace GameScript
{
    // src: PC_PDB_2019 (GameScript::RefrOrInventoryObj)
    class RefrOrInventoryObj
    {
    public:
        TESObjectREFR* pRef;           // 00
        TESObjectREFR* pContainer;     // 08
        unsigned short usUniqueID;     // 10
    };

    namespace
    {
        // the lambda's captures: [arg1, apSelf]
        struct AddKeywordLambda
        {
            const BGSKeyword* pKeyword;
            RefrOrInventoryObj* pSelf;
        };

        // std::_Callable_base / _Callable_obj: hold the stored functor.
        struct CallableBase
        {
            template <class T> CallableBase(T&& aVal) : object(aVal) {}
            AddKeywordLambda object;
        };
        struct Callable : CallableBase
        {
            template <class T> Callable(T&& aVal) : CallableBase(aVal) {}
        };

        // std::_Func_base: the implementation's vtable.
        struct FuncImplBase
        {
            FuncImplBase(const void* apVtable) : vftable(apVtable) {}

            const void* vftable;
        };

        // std::_Func_impl<_Callable_obj<lambda>, BSTThreadScrapSTLAllocator<void>, void, ExtraDataList&>
        struct AddKeywordFuncImpl : FuncImplBase
        {
            AddKeywordFuncImpl(const AddKeywordLambda& func,
                const BSTThreadScrapSTLAllocator<AddKeywordFuncImpl>& al = BSTThreadScrapSTLAllocator<AddKeywordFuncImpl>())
                : FuncImplBase(&DAT_142db0e68), callee(func), allocator(al)
            {
            }

            Callable callee;
            BSTThreadScrapSTLAllocator<AddKeywordFuncImpl> allocator;
        };

        // std::function<void(ExtraDataList&)> over the thread scrap heap
        class ExtraDataFunction
        {
        public:
            struct Impl
            {
                virtual void* Copy(void* apWhere) const = 0;
                virtual void* Move(void* apWhere) = 0;
                virtual void Do_call(ExtraDataList& arList) = 0;
                virtual const void* Target_type() const = 0;
                virtual void Delete_this(bool abDeallocate) = 0;
            };

            ExtraDataFunction(const AddKeywordLambda& func)
            {
                BSTThreadScrapSTLAllocator<AddKeywordFuncImpl> al;
                void* pWhere = al.allocate(1);
                AddKeywordFuncImpl* ptr = ::new (pWhere) AddKeywordFuncImpl(func);
                pImpl = reinterpret_cast<Impl*>(ptr);
            }
            ~ExtraDataFunction()
            {
                if (pImpl)
                    pImpl->Delete_this(pImpl != reinterpret_cast<Impl*>(this));
            }

            void* space[3];   // small-object storage
            Impl* pImpl;      // 18
        };

        // src: RTTI (GameScript::(anonymous)::UniqueIDCompareFunctor); the vtable is installed before the members are built
        struct __declspec(novtable) UniqueIDCompareFunctorBase : public BGSInventoryItem::StackDataCompareFunctor
        {
            UniqueIDCompareFunctorBase()
            {
                *reinterpret_cast<const void**>(this) = &DAT_142da6e10;
            }
        };

        struct __declspec(novtable) UniqueIDCompareFunctor : public UniqueIDCompareFunctorBase
        {
            UniqueIDCompareFunctor(unsigned short ausUniqueID) : usUniqueID(ausUniqueID) {}

            unsigned short usUniqueID;   // 08
        };

        // src: RTTI (GameScript::(anonymous)::WriteStackWrapper); the vtable is installed before the members are built
        struct __declspec(novtable) WriteStackWrapperBase : public BGSInventoryItem::StackDataWriteFunctor
        {
            WriteStackWrapperBase()
            {
                *reinterpret_cast<const void**>(this) = &DAT_142da6e28;
            }
        };

        struct __declspec(novtable) WriteStackWrapper : public WriteStackWrapperBase
        {
            WriteStackWrapper(const AddKeywordLambda& func) : function(func)
            {
                bShouldSplitStacks = true;
                bTransferEquippedToSplitStack = false;
            }

            ExtraDataFunction function;   // 10
        };

        void mem_ObjectReference_AddKeyword(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, RefrOrInventoryObj* apSelf, const BGSKeyword* arg1)
        {
            if (arg1)
            {
                if (apSelf->pRef)
                {
                    apSelf->pRef->extraList->AddKeywordOverride(*arg1, true);
                    if (apSelf->pRef)
                        apSelf->pRef->PostKeywordsModified();
                }
                else
                {
                    TESObjectREFR* pContainer = apSelf->pContainer;
                    UniqueIDCompareFunctor kCompare(apSelf->usUniqueID);
                    AddKeywordLambda kLambda = { arg1, apSelf };
                    WriteStackWrapper kWrite(kLambda);
                    pContainer->FindAndWriteStackDataForInventoryItem(kCompare, kWrite, false);
                }
            }
            else
            {
                apVM->TraceStack(BSScript::Internal::CachedErrorMessageImpl<const char*>(DAT_142da7de0), auiStackID, BSScript::kError);
            }
        }
    }
}
}   // namespace f4m_141402d40
