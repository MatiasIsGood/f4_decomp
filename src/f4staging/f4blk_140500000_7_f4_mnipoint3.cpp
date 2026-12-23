// src/f4staging/f4blk_140500000_7_f4_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x140507740
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140507740 {
#define NIPOINT3_SPECIAL_MEMBERS

struct SCRIPT_PARAMETER;
class ScriptLocals;
class TESBoundObject;
class TESWorldSpace;
class BGSEncounterZone;
class TESObjectREFR;

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T>
class NiPointer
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
        if (m_pObject != apObject) {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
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

__declspec(noalias) bool FUN_14000ac90(const BSPointerHandle<TESObjectREFR>& ahHandle, NiPointer<TESObjectREFR>& aspObject);

inline NiPointer<TESObjectREFR> GetRefSmartPointer(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spResult;
    FUN_14000ac90(ahHandle, spResult);
    return spResult;
}

class ExtraDataList;
void FUN_140080790(ExtraDataList* apList);

class ExtraDataList
{
public:
    void SetLevCreaModifier(int aiModifier);
    BSPointerHandle<TESObjectREFR> GetContainerReferenceHandle() const;

    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p && p->DecRef() == 0) {
            FUN_140080790(p);
            MemoryManager::Instance().Deallocate(p, false);
        }
    }

    T* pObject;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad008[0x1a - 0x8];
    uint8_t cFormType;
    uint8_t pad01b[0x20 - 0x1b];
};

struct OBJ_REFR
{
    NiPoint3 angle;
    uint32_t pad0c;
    NiPoint3 location;
    uint32_t pad1c;
    TESBoundObject* objectReference;
};

class TESObjectCELL
{
public:
    bool IsInterior() const { return (cCellFlags & 1) != 0; }

    uint8_t pad000[0x40];
    uint8_t cCellFlags;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void RefrSlot001();
    virtual void RefrSlot002();
    virtual void RefrSlot003();
    virtual void RefrSlot004();
    virtual void RefrSlot005();
    virtual void RefrSlot006();
    virtual void RefrSlot007();
    virtual void RefrSlot008();
    virtual void RefrSlot009();
    virtual void RefrSlot010();
    virtual void RefrSlot011();
    virtual void RefrSlot012();
    virtual void SetFormFlag(uint32_t auiFlag);
    virtual void RefrSlot014();
    virtual void RefrSlot015();
    virtual void RefrSlot016();
    virtual void RefrSlot017();
    virtual void RefrSlot018();
    virtual void RefrSlot019();
    virtual void RefrSlot020();
    virtual void RefrSlot021();
    virtual void RefrSlot022();
    virtual void RefrSlot023();
    virtual void RefrSlot024();
    virtual void RefrSlot025();
    virtual void RefrSlot026();
    virtual void RefrSlot027();
    virtual void RefrSlot028();
    virtual void RefrSlot029();
    virtual void RefrSlot030();
    virtual void RefrSlot031();
    virtual void RefrSlot032();
    virtual void RefrSlot033();
    virtual void RefrSlot034();
    virtual void RefrSlot035();
    virtual void RefrSlot036();
    virtual void RefrSlot037();
    virtual void RefrSlot038();
    virtual void RefrSlot039();
    virtual void RefrSlot040();
    virtual void RefrSlot041();
    virtual void RefrSlot042();
    virtual void RefrSlot043();
    virtual void RefrSlot044();
    virtual void RefrSlot045();
    virtual void RefrSlot046();
    virtual void RefrSlot047();
    virtual void RefrSlot048();
    virtual void RefrSlot049();
    virtual void RefrSlot050();
    virtual void RefrSlot051();
    virtual void RefrSlot052();
    virtual void RefrSlot053();
    virtual void RefrSlot054();
    virtual void RefrSlot055();
    virtual void RefrSlot056();
    virtual void RefrSlot057();
    virtual void RefrSlot058();
    virtual void RefrSlot059();
    virtual void RefrSlot060();
    virtual void RefrSlot061();
    virtual void RefrSlot062();
    virtual void RefrSlot063();
    virtual void RefrSlot064();
    virtual void RefrSlot065();
    virtual void RefrSlot066();
    virtual void RefrSlot067();
    virtual void RefrSlot068();
    virtual void RefrSlot069();
    virtual void RefrSlot070();
    virtual void RefrSlot071();
    virtual void RefrSlot072();
    virtual void RefrSlot073();
    virtual void RefrSlot074();
    virtual void RefrSlot075();
    virtual void RefrSlot076();
    virtual void RefrSlot077();
    virtual void RefrSlot078();
    virtual void RefrSlot079();
    virtual void RefrSlot080();
    virtual void RefrSlot081();
    virtual void RefrSlot082();
    virtual void RefrSlot083();
    virtual void RefrSlot084();
    virtual void RefrSlot085();
    virtual void RefrSlot086();
    virtual void RefrSlot087();
    virtual void RefrSlot088();
    virtual void RefrSlot089();
    virtual void RefrSlot090();
    virtual void RefrSlot091();
    virtual void RefrSlot092();
    virtual void RefrSlot093();
    virtual void RefrSlot094();
    virtual void RefrSlot095();
    virtual void RefrSlot096();
    virtual void RefrSlot097();
    virtual void RefrSlot098();
    virtual void RefrSlot099();
    virtual void RefrSlot100();
    virtual void RefrSlot101();
    virtual void RefrSlot102();
    virtual void RefrSlot103();
    virtual void RefrSlot104();
    virtual void RefrSlot105();
    virtual void RefrSlot106();
    virtual void RefrSlot107();
    virtual void RefrSlot108();
    virtual void RefrSlot109();
    virtual void RefrSlot110();
    virtual void RefrSlot111();
    virtual void RefrSlot112();
    virtual void RefrSlot113();
    virtual void RefrSlot114();
    virtual void RefrSlot115();
    virtual void RefrSlot116();
    virtual void RefrSlot117();
    virtual void RefrSlot118();
    virtual void RefrSlot119();
    virtual void RefrSlot120();
    virtual void RefrSlot121();
    virtual void RefrSlot122();
    virtual void RefrSlot123();
    virtual void RefrSlot124();
    virtual void RefrSlot125();
    virtual void RefrSlot126();
    virtual void RefrSlot127();
    virtual void RefrSlot128();
    virtual void RefrSlot129();
    virtual void RefrSlot130();
    virtual void RefrSlot131();
    virtual void RefrSlot132();
    virtual void RefrSlot133();
    virtual void RefrSlot134();
    virtual void RefrSlot135();
    virtual void RefrSlot136();
    virtual void RefrSlot137();
    virtual void RefrSlot138();
    virtual void RefrSlot139();
    virtual void RefrSlot140();
    virtual void RefrSlot141();
    virtual void RefrSlot142();
    virtual void RefrSlot143();
    virtual void RefrSlot144();
    virtual void RefrSlot145();
    virtual void RefrSlot146();
    virtual void RefrSlot147();
    virtual void RefrSlot148();
    virtual void RefrSlot149();
    virtual void RefrSlot150();
    virtual void RefrSlot151();
    virtual void RefrSlot152();
    virtual void RefrSlot153();
    virtual void RefrSlot154();
    virtual void RefrSlot155();
    virtual void RefrSlot156();
    virtual void RefrSlot157();
    virtual void RefrSlot158();
    virtual void RefrSlot159();
    virtual void RefrSlot160();
    virtual void RefrSlot161();
    virtual void RefrSlot162();
    virtual void RefrSlot163();
    virtual void RefrSlot164();
    virtual void RefrSlot165();
    virtual void RefrSlot166();
    virtual void RefrSlot167();
    virtual void RefrSlot168();
    virtual void RefrSlot169();
    virtual void SetObjectReference(TESBoundObject* apObject);
    virtual void RefrSlot171();
    virtual void RefrSlot172();
    virtual void RefrSlot173();
    virtual void RefrSlot174();
    virtual void RefrSlot175();
    virtual void RefrSlot176();
    virtual void RefrSlot177();
    virtual void RefrSlot178();
    virtual void RefrSlot179();
    virtual void RefrSlot180();
    virtual void RefrSlot181();
    virtual void RefrSlot182();
    virtual void RefrSlot183();
    virtual void RefrSlot184();
    virtual void RefrSlot185();
    virtual void RefrSlot186();
    virtual void RefrSlot187();
    virtual void RefrSlot188();
    virtual void RefrSlot189();
    virtual void RefrSlot190();
    virtual void SetParentCell(TESObjectCELL* apCell);

    static void* operator new(size_t auiSize);
    void SetEncounterZone(BGSEncounterZone* apZone);
    TESWorldSpace* GetWorldspace();
    BSPointerHandle<TESObjectREFR> GetHandle();

    uint8_t pad030[0xb8 - 0x30];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    uint8_t pad0e8[0x100 - 0xe8];
    ExtraDataList* spExtraList;
    uint8_t pad108[0x110 - 0x108];
};

class Actor : public TESObjectREFR
{
public:
    Actor(bool abNewlyCreated);

    uint8_t pad110[0x490 - 0x110];
};

class TESActorBaseData
{
public:
    bool GetUsesLeveledTemplate(unsigned int auiIndex) const;
    void CalcTemplateForRef(TESObjectREFR* apRef, bool abForce);

    uint8_t pad000[0x10];
};

class TESNPC
{
public:
    uint8_t pad000[0x68];
    TESActorBaseData actorData;
};

struct NEW_REFR_DATA
{
    NEW_REFR_DATA(const NiPoint3& arLocation, const NiPoint3& arDirection, TESBoundObject* apObject, TESObjectCELL* apInterior,
                  TESWorldSpace* apWorld, TESObjectREFR* apReference)
    {
        location.x = arLocation.x;
        location.y = arLocation.y;
        location.z = arLocation.z;
        direction.x = arDirection.x;
        direction.y = arDirection.y;
        direction.z = arDirection.z;
        pObject = apObject;
        pInterior = apInterior;
        pWorld = apWorld;
        pReference = apReference;
        pPrimitive = 0;
        pPersistentList = 0;
        spExtra.pObject = 0;
        pLinkedRef = 0;
        uiFormID = 0;
        uiExtraFlags = 0x1000000;
        bInitScript = true;
        bForcePersist = false;
    }
    virtual void PostCreate();

    NiPoint3 location;
    NiPoint3 direction;
    TESBoundObject* pObject;
    TESObjectCELL* pInterior;
    TESWorldSpace* pWorld;
    TESObjectREFR* pReference;
    void* pPrimitive;
    void* pPersistentList;
    BSTSmartPointer<ExtraDataList> spExtra;
    void* pLinkedRef;
    uint64_t uiFormID;
    uint32_t uiExtraFlags;
    bool bInitScript;
    bool bForcePersist;
};

class TESDataHandler
{
public:
    BSPointerHandle<TESObjectREFR> CreateReferenceAtLocation(NEW_REFR_DATA& arData);
};

extern TESDataHandler* DAT_1458cf080;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(T&& aItem);
    void Clear()
    {
        if (this->data) {
            Allocator::Deallocate();
            size = 0;
        }
    }
};

extern BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator> DAT_1459da0c0;

void FUN_1404e4400(const uint32_t* apID, float& afValue);

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, ...);
    static bool PlaceLeveledActorAtMeFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                              TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                              ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x140507740
bool Script::PlaceLeveledActorAtMeFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                           TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                           ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    afReturnValue = 0.0f;
    int ilevmod;
    TESForm* pItem;
    BGSEncounterZone* pforcezone;
    pItem = 0;
    ilevmod = 4;
    pforcezone = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
                         &pItem, &ilevmod, &pforcezone))
        return false;

    DAT_1459da0c0.Clear();
    TESNPC* pNPC = reinterpret_cast<TESNPC*>(pItem);
    if (pItem && pItem->cFormType == 0x2d && apRefObject) {
        Actor* pActor = new Actor(true);
        if (pActor) {
            if (pforcezone)
                pActor->SetEncounterZone(pforcezone);
            pActor->spExtraList->SetLevCreaModifier(ilevmod);
            pActor->SetFormFlag(0x40000000);
            pActor->SetParentCell(apRefObject->pParentCell);
            pActor->SetObjectReference(reinterpret_cast<TESBoundObject*>(pNPC));
            if (pNPC->actorData.GetUsesLeveledTemplate(0xffffffff))
                pNPC->actorData.CalcTemplateForRef(pActor, false);

            NiPointer<TESObjectREFR> spplaceatref = GetRefSmartPointer(apRefObject->spExtraList->GetContainerReferenceHandle());
            if (!spplaceatref)
                spplaceatref = apRefObject;

            TESObjectCELL* pcell = spplaceatref->pParentCell;
            if (pcell && !pcell->IsInterior())
                pcell = 0;

            NEW_REFR_DATA refData(spplaceatref->data.location, spplaceatref->data.angle, pActor->data.objectReference, pcell,
                                  spplaceatref->GetWorldspace(), pActor);
            DAT_1458cf080->CreateReferenceAtLocation(refData);
            DAT_1459da0c0.Add(pActor->GetHandle());
            uint32_t iid = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(pActor) + 0x14);
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(pActor) + 0x10) &= 0xffdfffff;
            FUN_1404e4400(&iid, afReturnValue);
        }
    }
    return true;
}
}   // namespace f4m_140507740
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
