// src/f4staging/f4blk_141400000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiPoint3.h"

// @f4 0x14140b360
namespace f4m_14140b360 {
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

    NiPointer& operator=(const NiPointer& aRhs)
    {
        if (m_pObject != aRhs.m_pObject) {
            T* pOld = m_pObject;
            if (aRhs.m_pObject) {
                aRhs.m_pObject->IncRefCount();
            }
            m_pObject = aRhs.m_pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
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

class TESBoundObject;
class TESObjectCELL;

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};


// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual bool AddChange(int aiChangeFlags);
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0A0();
    virtual void Unk0A8();
    virtual void Unk0B0();
    virtual void Unk0B8();
    virtual void Unk0C0();
    virtual void Unk0C8();
    virtual void Unk0D0();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1A0();
    virtual void Unk1A8();
    virtual void Unk1B0();
    virtual void Unk1B8();
    virtual void Unk1C0();
    virtual void Unk1C8();
    virtual void Unk1D0();
    virtual void Unk1D8();
    virtual void Unk1E0();
    virtual void Unk1E8();
    virtual void Unk1F0();
    virtual void Unk1F8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2A0();
    virtual void Unk2A8();
    virtual void Unk2B0();
    virtual void Unk2B8();
    virtual void Unk2C0();
    virtual void Unk2C8();
    virtual void Unk2D0();
    virtual void Unk2D8();
    virtual void Unk2E0();
    virtual void Unk2E8();
    virtual void Unk2F0();
    virtual void Unk2F8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3A0();
    virtual void Unk3A8();
    virtual void Unk3B0();
    virtual void Unk3B8();
    virtual void Unk3C0();
    virtual void Unk3C8();
    virtual void Unk3D0();
    virtual void Unk3D8();
    virtual void Unk3E0();
    virtual void Unk3E8();
    virtual void Unk3F0();
    virtual void Unk3F8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual void Unk420();
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Unk440();
    virtual void Unk448();
    virtual void Unk450();
    virtual void Unk458();
    virtual void Unk460();
    virtual void Unk468();
    virtual void Unk470();
    virtual void Unk478();
    virtual void Unk480();
    virtual void Unk488();
    virtual void Unk490();
    virtual void Unk498();
    virtual void Unk4A0();
    virtual void Unk4A8();
    virtual void Unk4B0();
    virtual void Unk4B8();
    virtual void Unk4C0();
    virtual void Unk4C8();
    virtual void Unk4D0();
    virtual void Unk4D8();
    virtual void Unk4E0();
    virtual void Unk4E8();
    virtual void Unk4F0();
    virtual void Unk4F8();
    virtual void Unk500();
    virtual void Unk508();
    virtual void Unk510();
    virtual void Unk518();
    virtual void Unk520();
    virtual void Unk528();
    virtual void Unk530();
    virtual void Unk538();
    virtual void Unk540();
    virtual void Unk548();
    virtual void SetObjectReference(TESBoundObject* apObject);
    virtual void Unk558();
    virtual void Unk560();
    virtual void Unk568();
    virtual void Unk570();
    virtual void Unk578();
    virtual void Unk580();
    virtual void Unk588();
    virtual void Unk590();
    virtual void Unk598();
    virtual void Unk5A0();
    virtual void Unk5A8();
    virtual void Unk5B0();
    virtual void Unk5B8();
    virtual void Unk5C0();
    virtual void Unk5C8();
    virtual void Unk5D0();
    virtual void Unk5D8();
    virtual void Unk5E0();
    virtual void Unk5E8();
    virtual void Unk5F0();
    virtual void SetParentCell(TESObjectCELL* apCell);

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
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

class TESObjectREFR;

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


// The memory manager's storage and its initialisation fence.
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// MemoryManager::UpdateInitState.
void FUN_141b0f450(char* apBuffer, unsigned int* apInitFence);

class TESObjectCELL
{
public:
    bool IsInterior() const { return (sCellFlags & 1) != 0; }

    char pad000[0x40];
    unsigned short sCellFlags;
};

class TESWorldSpace;
class TESBoundObject;
class BGSEncounterZone;
class BGSPrimitive;
class INSTANCE_FILTER;
class BGSObjectInstanceExtra;

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    static void operator delete(void* apMemory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(apMemory, false);
    }

    ~ExtraDataList();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetContainerReferenceHandle() const;
    void SetLevCreaModifier(int aiModifier);

    unsigned int uiRefCount;
    char pad008[0x20];
};

// src: PC_PDB_2019 (BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>)
template <class T> class BSTSmartPointer
{
public:
    BSTSmartPointer() {}
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld)
        {
            if (_InterlockedDecrement((long*)&pOld->uiRefCount) == 0)
                delete pOld;
        }
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (OBJ_REFR)
struct OBJ_REFR
{
    NiPoint3 Angle;
    float fAngleW;
    NiPoint3 Location;
    float fLocationW;
    TESBoundObject* pObjectReference;
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    void SetEncounterZone(BGSEncounterZone* apZone);
    TESWorldSpace* GetWorldspace();

    char pad030[0x88];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    char pad0e8[0x18];
    BSTSmartPointer<ExtraDataList> spExtraList;
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    static void* operator new(size_t auiSize)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(auiSize, 0x10, true);
    }
    static void operator delete(void*) {}

    Actor(bool abSkipInit);

    char pad108[0x388];
};

// src: PC_PDB_2019 (TESActorBaseData)
class TESActorBaseData
{
public:
    bool GetUsesLeveledTemplate(unsigned int auiFlags) const;
    void CalcTemplateForRef(TESObjectREFR* apRef, bool abForce);

    void* pVTable;
};

// src: PC_PDB_2019 (TESNPC)
class TESNPC
{
public:
    char pad000[0x68];
    TESActorBaseData ActorData;
};

// src: PC_PDB_2019 (NEW_REFR_DATA)
struct NEW_REFR_DATA
{
    NEW_REFR_DATA(const NiPoint3& arLocation, const NiPoint3& arDirection, TESBoundObject* apObject, TESObjectCELL* apInterior, TESWorldSpace* apWorld,
                  TESObjectREFR* apReference)
    {
        kLocation.x = arLocation.x;
        kLocation.y = arLocation.y;
        kLocation.z = arLocation.z;
        kDirection.x = arDirection.x;
        kDirection.y = arDirection.y;
        kDirection.z = arDirection.z;
        pObject = apObject;
        pInterior = apInterior;
        pWorld = apWorld;
        pReference = apReference;
        pAddPrimitive = 0;
        pAdditionalData = 0;
        spExtra.pObject = 0;
        pInstanceFilter = 0;
        pModExtra = 0;
        uiMaxLevel = 0;
        bForcePersist = false;
        bClearStillLoadingFlag = true;
        bInitializeScripts = true;
        bInitiallyDisabled = false;
    }
    virtual void Unk00();

    NiPoint3 kLocation;
    NiPoint3 kDirection;
    TESBoundObject* pObject;
    TESObjectCELL* pInterior;
    TESWorldSpace* pWorld;
    TESObjectREFR* pReference;
    BGSPrimitive* pAddPrimitive;
    void* pAdditionalData;
    BSTSmartPointer<ExtraDataList> spExtra;
    INSTANCE_FILTER* pInstanceFilter;
    BGSObjectInstanceExtra* pModExtra;
    unsigned short uiMaxLevel;
    bool bForcePersist;
    bool bClearStillLoadingFlag;
    bool bInitializeScripts;
    bool bInitiallyDisabled;
};

// src: PC_PDB_2019 (TESDataHandler)
class TESDataHandler
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > CreateReferenceAtLocation(NEW_REFR_DATA& arData);
};

extern TESDataHandler* DAT_1458cf080;
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_1438cce04;

inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle)
{
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aHandle, spRef);
    return spRef;
}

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

namespace GameScript
{
// src: PC_PDB_2019 (GameScript::RefrOrInventoryObj)
struct RefrOrInventoryObj
{
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    unsigned short usUniqueID;
};

// src: PC_PDB_2019 0x14140b360
Actor* mem_ObjectReference_PlaceActorAtMe(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, RefrOrInventoryObj* apSelf, TESNPC* arg1, unsigned int arg2,
                                          BGSEncounterZone* arg3)
{
    Actor* pResult = 0;
    if (arg1)
    {
        NiPointer<TESObjectREFR> spplaceatref;
        const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hNone = DAT_1438cce04;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hNone, spplaceatref);
        if (apSelf->pRef)
        {
            spplaceatref = LookupRefByHandle(apSelf->pRef->spExtraList->GetContainerReferenceHandle());
            if (!spplaceatref)
                spplaceatref = apSelf->pRef;
        }
        else
        {
            spplaceatref = apSelf->pContainer;
        }

        Actor* pActor = new Actor(true);
        if (arg3)
            pActor->SetEncounterZone(arg3);
        pActor->spExtraList->SetLevCreaModifier(arg2);
        pActor->AddChange(0x40000000);
        pActor->SetParentCell(spplaceatref->pParentCell);
        pActor->SetObjectReference(reinterpret_cast<TESBoundObject*>(arg1));
        if (arg1->ActorData.GetUsesLeveledTemplate(0xffffffff))
            arg1->ActorData.CalcTemplateForRef(pActor, false);

        TESObjectCELL* pInterior = spplaceatref->pParentCell;
        if (pInterior && !pInterior->IsInterior())
            pInterior = 0;
        NEW_REFR_DATA refData(spplaceatref->data.Location, spplaceatref->data.Angle, pActor->data.pObjectReference, pInterior, spplaceatref->GetWorldspace(), pActor);
        DAT_1458cf080->CreateReferenceAtLocation(refData);
        pActor->iFormFlags &= ~0x200000;
        pResult = pActor;
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot place a None actor"), auiStackID, BSScript::Severity_Error);
    }
    return pResult;
}
} // namespace GameScript
}   // namespace f4m_14140b360

// @f4 0x14140b960
namespace f4m_14140b960 {
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();
    const char* QString() const;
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

class ErrorLogger
{
public:
    enum Severity
    {
        kInfo,
        kWarning,
        kError,
        kFatal
    };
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
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);

    template <class T> void PostErrorToLogger(const T& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) const;
};
} // namespace BSScript

// src: PC_PDB_2019 (IAnimationGraphManagerHolder)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& arEventName);

    bool HasAnimationGraphManager() const;
    void GetAnimationGraphProjectName(BSFixedString& arName) const;
};

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    bool IsDeleted() const { return (iFormFlags >> 11) & 1; }

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm
{
public:
    char pad020[0x28];
    IAnimationGraphManagerHolder kAnimGraphHolder;
    char pad050[0xba];
    unsigned char eModelState;
};

class Actor : public TESObjectREFR
{
};

class FixedLengthMemoryManagementPol
{
};

extern const char DAT_142c4bb83[];

// src: PC_PDB_2019 (BSStringT)
template <class T, unsigned int N, class Policy> class BSStringT
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT() { pString = 0; }
    const T* c_str() const { return pString ? pString : DAT_142c4bb83; }

    T cBuffer[N];
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

int FUN_140046b70(BSStringT<char, 260, FixedLengthMemoryManagementPol>* apString, const char* apFormat, ...);

extern const char DAT_142da8a10[];
extern const char DAT_142da8a70[];
extern const char DAT_142da8af0[];
extern const char DAT_142da8b38[];
extern const char DAT_142da8b78[];

namespace GameScript
{
void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

// src: PC_PDB_2019 0x14140b960
bool mem_ObjectReference_PlayAnimation(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf, const BSFixedString& arg1)
{
    bool bResult = false;
    if (!(apSelf->cFormType == 0x41 ? static_cast<Actor*>(apSelf) : 0))
    {
        bResult = apSelf->kAnimGraphHolder.NotifyAnimationGraphImpl(arg1);
        if (!bResult)
        {
            if (apSelf->eModelState != 2)
            {
                if (apSelf->IsDeleted())
                    LogFormError(apSelf, DAT_142da8a10, apVM, auiStackID, BSScript::ErrorLogger::kError);
                else
                    LogFormError(apSelf, DAT_142da8a70, apVM, auiStackID, BSScript::ErrorLogger::kError);
            }
            else if (!apSelf->kAnimGraphHolder.HasAnimationGraphManager())
            {
                LogFormError(apSelf, DAT_142da8af0, apVM, auiStackID, BSScript::ErrorLogger::kError);
            }
            else
            {
                BSFixedString projectName;
                apSelf->kAnimGraphHolder.GetAnimationGraphProjectName(projectName);
                BSStringT<char, 260, FixedLengthMemoryManagementPol> warningString;
                FUN_140046b70(&warningString, DAT_142da8b38, projectName.QString(), arg1.QString());
                LogFormError(apSelf, warningString.c_str(), apVM, auiStackID, BSScript::ErrorLogger::kError);
            }
        }
    }
    else
    {
        LogFormError(apSelf, DAT_142da8b78, apVM, auiStackID, BSScript::ErrorLogger::kError);
    }
    return bResult;
}
} // namespace GameScript
}   // namespace f4m_14140b960
