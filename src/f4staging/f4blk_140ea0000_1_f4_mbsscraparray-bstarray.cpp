// src/f4staging/f4blk_140ea0000_1_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include <intrin.h>

// @f4 0x140ea1400
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140ea1400 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESObjectREFR;
class Actor;
class TESPackage;
class TESForm;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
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

class HandleManager;

struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.iHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.iHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

// src: PC_PDB_2019 (TBO_InstanceData: a vtable, then the intrusive reference count at +0x8)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    uint32_t DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p && p->DecRef() == 0)
            delete p;
    }

    T* pObject;
};

class NiRefCountedData : public NiRefObject
{
};

class BGSObjectInstance
{
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

class BGSEquipSlot;

class BGSEquipIndex
{
public:
    uint32_t uiIndex;
};

class EquippedItem
{
public:
    BGSObjectInstance item;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex equipIndex;
    NiPointer<NiRefCountedData> spData;
};

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class PlayerCharacter;

// The closure of the lambda that walks the collected items (it captures this).
struct lambda_81847629b7d7a3e80acd239482208945
{
    PlayerCharacter* pThis;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(true); }

    void Clear(bool abFreeMemory)
    {
        if (this->data)
        {
            DestructItems(0, size);
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

    void DestructItems(uint32_t auiStart, uint32_t auiCount)
    {
        T* pItem = static_cast<T*>(this->data) + auiStart;
        for (uint32_t i = 0; i < auiCount; ++i, ++pItem)
            pItem->~T();
    }
};

// The closure of the lambda that collects the equipped items (it captures itemArray).
struct lambda_d835c3fda7142fcfb55bbca4eac380fd
{
    BSTArray<EquippedItem, BSScrapArrayAllocator>* pItemArray;
};

// BSTArray<EquippedItem, BSScrapArrayAllocator>::ForEach<lambda_81847629b7d7a3e80acd239482208945>
BSContainer::ForEachResult FUN_140ece0b0(const BSTArray<EquippedItem, BSScrapArrayAllocator>* apArray, const lambda_81847629b7d7a3e80acd239482208945& arFunctor);

class AIProcess;

// AIProcess::ForEachEquippedItem<lambda_d835c3fda7142fcfb55bbca4eac380fd>
void FUN_140ecfa80(AIProcess* apProcess, uint8_t aucFlags, const lambda_d835c3fda7142fcfb55bbca4eac380fd& arFunctor);

class TESForm
{
public:
    virtual void UnknownVirtual0();
    virtual void UnknownVirtual1();
    virtual void UnknownVirtual2();
    virtual void UnknownVirtual3();
    virtual void UnknownVirtual4();
    virtual void UnknownVirtual5();
    virtual void UnknownVirtual6();
    virtual void UnknownVirtual7();
    virtual void UnknownVirtual8();
    virtual void UnknownVirtual9();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual11();
    virtual void UnknownVirtual12();
    virtual void UnknownVirtual13();
    virtual void UnknownVirtual14();
    virtual void UnknownVirtual15();
    virtual void UnknownVirtual16();
    virtual void UnknownVirtual17();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual19();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual21();
    virtual void UnknownVirtual22();
    virtual void UnknownVirtual23();
    virtual void UnknownVirtual24();
    virtual void UnknownVirtual25();
    virtual void UnknownVirtual26();
    virtual void UnknownVirtual27();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual29();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual31();
    virtual void UnknownVirtual32();
    virtual void UnknownVirtual33();
    virtual void UnknownVirtual34();
    virtual void UnknownVirtual35();
    virtual void UnknownVirtual36();
    virtual void UnknownVirtual37();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual39();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual41();
    virtual void UnknownVirtual42();
    virtual void UnknownVirtual43();
    virtual void UnknownVirtual44();
    virtual void UnknownVirtual45();
    virtual void UnknownVirtual46();
    virtual void UnknownVirtual47();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual49();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual51();
    virtual void UnknownVirtual52();
    virtual void UnknownVirtual53();
    virtual void UnknownVirtual54();
    virtual void UnknownVirtual55();
    virtual void UnknownVirtual56();
    virtual void UnknownVirtual57();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual59();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual61();
    virtual void UnknownVirtual62();
    virtual void UnknownVirtual63();
    virtual void UnknownVirtual64();
    virtual void UnknownVirtual65();
    virtual void UnknownVirtual66();
    virtual void UnknownVirtual67();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual69();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual71();
    virtual void UnknownVirtual72();
    virtual void UnknownVirtual73();

    char pad08[0x12];
    uint8_t formType;
    char pad1b[5];
};

class TESFurniture : public TESForm
{
public:
    bool IsWorkbench(const TESObjectREFR* apRef) const;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool HasFreeMarker(bool abCheck);
    void DisableInputForPlayer(const char* apFunction, uint32_t auiLine);
    BSPointerHandle<TESObjectREFR> GetHandle();
    BSPointerHandle<Actor> GetMarkerUser(uint32_t auiMarker, bool abCheck) const;

    char pad30[0xe0 - 0x30];
    TESFurniture* pObjectReference;
    char pade8[0x110 - 0xe8];
};

class PackageLocation
{
public:
    PackageLocation();
    virtual ~PackageLocation();
    void SetLocReference(TESObjectREFR* apRef);

    char pad08[0x20];
};

enum PTYPE { PTYPE_SIT = 6 };

class TESPackage
{
public:
    static TESPackage* CreatePackage(PTYPE aeType);
    void SetPackType(PTYPE aeType);
    void SetPackageLocation(const PackageLocation* apLocation);

    char pad00[0x20];
    uint32_t iPackFlags;
    char pad24[0xb8 - 0x24];
    uint32_t uiFlagsB8;

    bool GetFlag4() const { return (uiFlagsB8 >> 4) & 1; }   // src: reasoned (bit 4 of the flags at +0xB8)
    char padbc[4];
    uint32_t uiFieldC0;

};

class AIProcess
{
public:
    void SetFurnitureMarkerID(uint32_t auiID);
    void SetFurniture(Actor& arActor, BSPointerHandle<TESObjectREFR> ahFurniture);
};

// The flag word of an Actor (PDB: NiTFlags<unsigned int,Actor>).  src: reasoned
template <class T, class Owner>
class NiTFlags
{
public:
    void SetBit(bool abVal, T auiMask)
    {
        if (abVal)
            m_uFlags |= auiMask;
        else
            m_uFlags &= ~auiMask;
    }

    T m_uFlags;
};

class Actor : public TESObjectREFR
{
public:
    // the slots after TESForm's (TESObjectREFR's and Actor's); only the ones called here are named
    virtual void UnknownVirtual74();
    virtual void UnknownVirtual75();
    virtual void UnknownVirtual76();
    virtual void UnknownVirtual77();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual79();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual81();
    virtual void UnknownVirtual82();
    virtual void UnknownVirtual83();
    virtual void UnknownVirtual84();
    virtual void UnknownVirtual85();
    virtual void UnknownVirtual86();
    virtual void UnknownVirtual87();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual89();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual91();
    virtual TESPackage* GetCurrentPackage() const;   // slot 92 (+0x2e0)  src: reasoned (the package the actor runs)
    virtual void UnknownVirtual93();
    virtual void UnknownVirtual94();
    virtual void UnknownVirtual95();
    virtual void UnknownVirtual96();
    virtual void UnknownVirtual97();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtual99();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual101();
    virtual void UnknownVirtual102();
    virtual void UnknownVirtual103();
    virtual void UnknownVirtual104();
    virtual void UnknownVirtual105();
    virtual void UnknownVirtual106();
    virtual void UnknownVirtual107();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual109();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual111();
    virtual void UnknownVirtual112();
    virtual void UnknownVirtual113();
    virtual void UnknownVirtual114();
    virtual void UnknownVirtual115();
    virtual void UnknownVirtual116();
    virtual void UnknownVirtual117();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual119();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual121();
    virtual void UnknownVirtual122();
    virtual void UnknownVirtual123();
    virtual void UnknownVirtual124();
    virtual void UnknownVirtual125();
    virtual void UnknownVirtual126();
    virtual void UnknownVirtual127();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual129();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual131();
    virtual void UnknownVirtual132();
    virtual void UnknownVirtual133();
    virtual void UnknownVirtual134();
    virtual void UnknownVirtual135();
    virtual void UnknownVirtual136();
    virtual void UnknownVirtual137();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual139();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual141();
    virtual void UnknownVirtual142();
    virtual void UnknownVirtual143();
    virtual void UnknownVirtual144();
    virtual void UnknownVirtual145();
    virtual void UnknownVirtual146();
    virtual void UnknownVirtual147();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual149();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual151();
    virtual void UnknownVirtual152();
    virtual void UnknownVirtual153();
    virtual void UnknownVirtual154();
    virtual void UnknownVirtual155();
    virtual void UnknownVirtual156();
    virtual void UnknownVirtual157();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual159();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual161();
    virtual void UnknownVirtual162();
    virtual void UnknownVirtual163();
    virtual void UnknownVirtual164();
    virtual void UnknownVirtual165();
    virtual void UnknownVirtual166();
    virtual void UnknownVirtual167();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual169();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual171();
    virtual void UnknownVirtual172();
    virtual void UnknownVirtual173();
    virtual void UnknownVirtual174();
    virtual void UnknownVirtual175();
    virtual void UnknownVirtual176();
    virtual void UnknownVirtual177();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual179();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual181();
    virtual void UnknownVirtual182();
    virtual void UnknownVirtual183();
    virtual void UnknownVirtual184();
    virtual void UnknownVirtual185();
    virtual void UnknownVirtual186();
    virtual void UnknownVirtual187();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual189();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual191();
    virtual void UnknownVirtual192();
    virtual void UnknownVirtual193();
    virtual void UnknownVirtual194();
    virtual void UnknownVirtual195();
    virtual void UnknownVirtual196();
    virtual void UnknownVirtual197();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual199();
    virtual void SetPlayerControls(bool abEnabled);   // slot 200 (+0x640)  src: reasoned (turns the player controls on or off)
    virtual void UnknownVirtual201();
    virtual void UnknownVirtual202();
    virtual void UnknownVirtual203();
    virtual void UnknownVirtual204();
    virtual void UnknownVirtual205();
    virtual void UnknownVirtual206();
    virtual void UnknownVirtual207();
    virtual void UnknownVirtual208();
    virtual void UnknownVirtual209();
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual211();
    virtual void UnknownVirtual212();
    virtual void UnknownVirtual213();
    virtual void UnknownVirtual214();
    virtual void UnknownVirtual215();
    virtual void UnknownVirtual216();
    virtual void UnknownVirtual217();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual219();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual221();
    virtual void UnknownVirtual222();
    virtual void UnknownVirtual223();
    virtual void UnknownVirtual224();
    virtual void UnknownVirtual225();
    virtual void UnknownVirtual226();
    virtual void UnknownVirtual227();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual229();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual231();
    virtual void UnknownVirtual232();
    virtual void UnknownVirtual233();
    virtual void UnknownVirtual234();
    virtual void UnknownVirtual235();
    virtual void UnknownVirtual236();
    virtual void UnknownVirtual237();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual239();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual241();
    virtual void UnknownVirtual242();
    virtual void UnknownVirtual243();
    virtual void UnknownVirtual244();
    virtual void UnknownVirtual245();
    virtual void UnknownVirtual246();
    virtual void UnknownVirtual247();
    virtual void UnknownVirtual248();
    virtual void ExitFurniture();   // slot 249 (+0x7c8)  src: reasoned (makes the actor leave its furniture)
    virtual void PutCreatedPackage(TESPackage* apPackage, bool abTempPackage, bool abCreatedPackage, bool abAllowFromFurniture);   // slot 250 (+0x7d0)  src: reasoned (gives the actor a package made at run time)

    bool FUN_140daf7c0();   // Actor::IsPathingComplete

    char pad110[0x2d0 - 0x110];
    NiTFlags<uint32_t, Actor> m_uFlags;
    char pad2d4[0x300 - 0x2d4];
    AIProcess* pCurrentProcess;
};

namespace SendHUDMessage
{
    void ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning);
}

extern const char* DAT_14372ef48;
extern const char* DAT_143730c40;

class PlayerCharacter;
extern PlayerCharacter* DAT_145aa4388;

class PlayerCharacter : public Actor
{
public:
    bool InitiateSitSleepPackage(TESObjectREFR* apCurrentFurniture);

    char pad308[0xd68 - 0x308];
    BSPointerHandle<TESObjectREFR> hWorkstation;
    BSPointerHandle<Actor> hWorkstationUser;
    char padd70[0xdfd - 0xd70];
    uint8_t cFlagsDFD;
    uint8_t cFlagsDFE;
};

// src: PC_PDB_2019 0x140ea1400
bool PlayerCharacter::InitiateSitSleepPackage(TESObjectREFR* apCurrentFurniture)
{
    bool bResult = false;
    if (!(cFlagsDFD & 0x80) && apCurrentFurniture) {
        if (apCurrentFurniture->HasFreeMarker(true)) {
            DAT_145aa4388->FUN_140daf7c0();
            m_uFlags.SetBit(false, 0x10000);
            cFlagsDFD |= 0x80;
            SetPlayerControls(!(cFlagsDFE & 1) && !(cFlagsDFD & 0x80) && !(cFlagsDFE & 2));
            BSTArray<EquippedItem, BSScrapArrayAllocator> itemArray;
            lambda_d835c3fda7142fcfb55bbca4eac380fd collect = { &itemArray };
            FUN_140ecfa80(pCurrentProcess, 0x22, collect);
            lambda_81847629b7d7a3e80acd239482208945 unequip = { this };
            FUN_140ece0b0(&itemArray, unequip);
            pCurrentProcess->SetFurnitureMarkerID(0xffffffff);
            TESPackage* pPackage = TESPackage::CreatePackage(PTYPE_SIT);
            pPackage->SetPackType(PTYPE_SIT);
            pPackage->iPackFlags &= ~2;
            pPackage->iPackFlags |= 4;
            PackageLocation loc;
            loc.SetLocReference(apCurrentFurniture);
            pPackage->SetPackageLocation(&loc);
            pPackage->uiFieldC0 = 0;
            PutCreatedPackage(pPackage, true, true, false);
            apCurrentFurniture->DisableInputForPlayer("InitiateSitSleepPackage", 0x925);
            pCurrentProcess->SetFurniture(*this, apCurrentFurniture->GetHandle());
            bResult = true;
        } else {
            NiPointer<TESObjectREFR> spworkstation;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hWorkstation, spworkstation);
            if (apCurrentFurniture == spworkstation ||
                (apCurrentFurniture->pObjectReference && (apCurrentFurniture->pObjectReference->formType == 0x37 || apCurrentFurniture->pObjectReference->IsWorkbench(apCurrentFurniture)))) {
                BSPointerHandle<Actor> hactor = apCurrentFurniture->GetMarkerUser(0, true);
                NiPointer<Actor> spactor;
                BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
                if (spactor) {
                    if (!spactor->GetCurrentPackage() || spactor->GetCurrentPackage()->GetFlag4()) {
                        hWorkstationUser = hactor;
                        hWorkstation = apCurrentFurniture->GetHandle();
                        spactor->ExitFurniture();
                    }
                    SendHUDMessage::ShowHUDMessage(DAT_14372ef48, 0, true, true);
                } else {
                    SendHUDMessage::ShowHUDMessage(DAT_143730c40, 0, true, true);
                }
            } else {
                SendHUDMessage::ShowHUDMessage(DAT_143730c40, 0, true, true);
            }
        }
    }
    return bResult;
}
}   // namespace f4m_140ea1400
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
