// src/f4staging/f4blk_140410000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"

// @f4 0x140410140
namespace f4m_140410140 {
class TESForm
{
public:
    virtual ~TESForm();
    uint8_t pad8[0x12];
    uint8_t formType; // +0x1A
};

class TESBoundObject : public TESForm {};

class TESFurniture : public TESBoundObject
{
public:
    bool CanSleepOn();
};

struct REFR_LOCK
{
    uint8_t pad0[0x8];
    TESBoundObject* key; // +0x08
    uint8_t flags;       // +0x10
};

class ExtraDataList
{
public:
    bool GetOwnedNoCrime() const;
};

class TESObjectCELL
{
public:
    uint8_t pad0[0x40];
    uint8_t m_flags40; // +0x40
    TESForm* GetOwner() const;
    bool GetPublicState();
    bool IsActorCellOwner(class TESObjectREFR* apActor);
};

class DoorTeleportData
{
public:
    TESObjectCELL* GetTeleportCell();
};

enum PACKAGE_OBJECT_TYPE
{
    POT_NONE = 0
};

struct OBJ_REFR
{
    TESBoundObject* objectReference; // +0x00 (at TESObjectREFR+0xE0)
    uint8_t pad08[0x18];
};

class Actor;

class TESObjectREFR : public TESForm
{
public:
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual void v3c();
    virtual void v3d();
    virtual void v3e();
    virtual void v3f();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v4a();
    virtual void v4b();
    virtual void v4c();
    virtual void v4d();
    virtual void v4e();
    virtual void v4f();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v5a();
    virtual void v5b();
    virtual void v5c();
    virtual void v5d();
    virtual void v5e();
    virtual void v5f();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v6a();
    virtual void v6b();
    virtual void v6c();
    virtual void v6d();
    virtual void v6e();
    virtual void v6f();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v7a();
    virtual void v7b();
    virtual void v7c();
    virtual void v7d();
    virtual void v7e();
    virtual void v7f();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v8a();
    virtual void v8b();
    virtual void v8c();
    virtual void v8d();
    virtual void v8e();
    virtual void v8f();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v9a();
    virtual void v9b();
    virtual void v9c();
    virtual void v9d();
    virtual void v9e();
    virtual void v9f();
    virtual void va0();
    virtual void va1();
    virtual void va2();
    virtual void va3();
    virtual void va4();
    virtual void va5();
    virtual void va6();
    virtual void va7();
    virtual void va8();
    virtual void va9();
    virtual void vaa();
    virtual void vab();
    virtual void vac();
    virtual void vad();
    virtual void vae();
    virtual void vaf();
    virtual void vb0();
    virtual void vb1();
    virtual void vb2();
    virtual void vb3();
    virtual void vb4();
    virtual void vb5();
    virtual void vb6();
    virtual void vb7();
    virtual void vb8();
    virtual void vb9();
    virtual void vba();
    virtual void vbb();
    virtual void vbc();
    virtual void vbd();
    virtual void vbe();
    virtual void vbf();
    virtual bool vf600(uint32_t aUnk); // +0x600

    uint8_t pad20[0xc0];
    OBJ_REFR data;              // +0xe0
    ExtraDataList* spExtraList; // +0x100

    REFR_LOCK* GetLock() const;
    bool IsAnOwner(const Actor* apActor, bool ab1, bool ab2) const;
    DoorTeleportData* GetTeleport() const;
    bool GetHasOwner() const;

    // src: PC_PDB_2019 0x140410140
    bool IsCrimeToActivate();
};

class Actor : public TESObjectREFR
{
public:
    bool HasObjects(TESBoundObject* apObj, PACKAGE_OBJECT_TYPE aeType, int aiCount, unsigned int auiFlags, PACKAGE_OBJECT_TYPE& arOutType) const;
    bool IsSneaking() const;
};

class PlayerCharacter : public Actor
{
public:
    Actor* GetActorDoingPlayerCommand();
};

class TESObjectDOOR
{
public:
    static bool CanActorIgnoreLock(TESObjectREFR* apRef, Actor* apActor, bool ab1, bool ab2);
};

extern "C" PlayerCharacter* DAT_145aa4388;

__forceinline TESObjectREFR* AsType41(TESObjectREFR* p)
{
    return (p->formType == 0x41) ? p : 0;
}

// src: PC_PDB_2019 0x140410140
bool TESObjectREFR::IsCrimeToActivate()
{
    bool bRes = false;
    REFR_LOCK* pLock = GetLock();
    Actor* pCommandActor = DAT_145aa4388->GetActorDoingPlayerCommand();

    if (!spExtraList->GetOwnedNoCrime() && !AsType41(this))
    {
        uint8_t baseType = data.objectReference->formType;
        if (baseType == 0x20)
        {
            PACKAGE_OBJECT_TYPE eUseItem = POT_NONE;
            if (IsAnOwner(DAT_145aa4388, true, false) || (pCommandActor && IsAnOwner(pCommandActor, true, false)))
            {
                DoorTeleportData* pTeleport = GetTeleport();
                if (pTeleport)
                {
                    TESObjectCELL* pCell = pTeleport->GetTeleportCell();
                    bRes = pCell && pCell->GetOwner() && (pCell->m_flags40 & 1) && !pCell->GetPublicState() && !pCell->IsActorCellOwner(DAT_145aa4388) &&
                        (!pLock || !pLock->key || !DAT_145aa4388->HasObjects(pLock->key, POT_NONE, 1, 0, eUseItem));
                }
                else
                {
                    bRes = false;
                }
            }
            else
            {
                if (TESObjectDOOR::CanActorIgnoreLock(this, DAT_145aa4388, false, false))
                    return false;

                if (pLock && (pLock->flags & 1))
                {
                    if (!pLock->key || !DAT_145aa4388->HasObjects(pLock->key, POT_NONE, 1, 0, eUseItem))
                        bRes = true;
                }
                else
                {
                    DoorTeleportData* pTeleport = GetTeleport();
                    if (pTeleport)
                    {
                        TESObjectCELL* pCell = pTeleport->GetTeleportCell();
                        bRes = pCell && pCell->GetOwner() && (pCell->m_flags40 & 1) && !pCell->GetPublicState();
                    }
                }
            }
        }
        else if (baseType == 0x2a)
        {
            bRes = static_cast<TESFurniture*>(data.objectReference)->CanSleepOn() && !IsAnOwner(DAT_145aa4388, true, false);
        }
        else if (baseType == 0x37)
        {
            bRes = GetHasOwner() && !IsAnOwner(DAT_145aa4388, true, false);
        }
        else if (baseType == 0x2d && DAT_145aa4388->IsSneaking() && !vf600(0) &&
            !IsAnOwner(DAT_145aa4388, true, false) && (!pCommandActor || !IsAnOwner(pCommandActor, true, false)))
        {
            bRes = true;
        }
        else if (!IsAnOwner(DAT_145aa4388, true, false) && (!pCommandActor || !IsAnOwner(pCommandActor, true, false)))
        {
            bRes = true;
        }
    }

    return bRes;
}
}   // namespace f4m_140410140

// @f4 0x140410430
namespace f4m_140410430 {
class TESFileArray;
class NiRTTI;
class TESObjectCELL;
class BGSInventoryList;
class BGSSoundOutput;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();

    unsigned int uiRefCount;  // +08
};

class BSHandleRefObject : public NiRefObject
{
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
};

class NiAVObject : public NiObject
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }

struct TESFileContainer { const TESFileArray* pSourceFiles; };  // member name inferred

class TESForm
{
public:
    virtual ~TESForm();
    // Placeholders for TESForm virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual008(), UnknownVirtual010(), UnknownVirtual018(), UnknownVirtual020(), UnknownVirtual028(), UnknownVirtual030();
    virtual void UnknownVirtual038(), UnknownVirtual040(), UnknownVirtual048(), UnknownVirtual050(), UnknownVirtual058(), UnknownVirtual060();
    virtual void UnknownVirtual068(), UnknownVirtual070(), UnknownVirtual078(), UnknownVirtual080(), UnknownVirtual088(), UnknownVirtual090();
    virtual void UnknownVirtual098(), UnknownVirtual0A0(), UnknownVirtual0A8(), UnknownVirtual0B0(), UnknownVirtual0B8(), UnknownVirtual0C0();
    virtual void UnknownVirtual0C8(), UnknownVirtual0D0(), UnknownVirtual0D8(), UnknownVirtual0E0(), UnknownVirtual0E8(), UnknownVirtual0F0();
    virtual void UnknownVirtual0F8(), UnknownVirtual100(), UnknownVirtual108(), UnknownVirtual110(), UnknownVirtual118(), UnknownVirtual120();
    virtual void UnknownVirtual128(), UnknownVirtual130(), UnknownVirtual138(), UnknownVirtual140(), UnknownVirtual148(), UnknownVirtual150();
    virtual void UnknownVirtual158(), UnknownVirtual160(), UnknownVirtual168(), UnknownVirtual170(), UnknownVirtual178(), UnknownVirtual180();
    virtual void UnknownVirtual188(), UnknownVirtual190(), UnknownVirtual198(), UnknownVirtual1A0(), UnknownVirtual1A8(), UnknownVirtual1B0();
    virtual void UnknownVirtual1B8(), UnknownVirtual1C0(), UnknownVirtual1C8(), UnknownVirtual1D0(), UnknownVirtual1D8(), UnknownVirtual1E0();
    virtual void UnknownVirtual1E8(), UnknownVirtual1F0(), UnknownVirtual1F8(), UnknownVirtual200(), UnknownVirtual208(), UnknownVirtual210();
    virtual void UnknownVirtual218(), UnknownVirtual220(), UnknownVirtual228(), UnknownVirtual230(), UnknownVirtual238(), UnknownVirtual240();
    virtual void UnknownVirtual248();

    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

class TESBoundObject : public TESForm
{
};

struct OBJ_REFR
{
    uint64_t uiUnknown00;               // meaning unknown
    uint64_t uiUnknown08;               // meaning unknown
    uint64_t uiUnknown10;               // meaning unknown
    uint64_t uiUnknown18;               // meaning unknown
    TESBoundObject* pUnknown20;         // +20 the base object (name unknown)
    uint64_t uiUnknown28;               // meaning unknown
};

class LOADED_REF_DATA
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    NiAVObject* p3D;        // +08 name is a guess
    uint64_t uiUnknown10;   // meaning unknown
    float fUnknown18;       // meaning unknown
    float fUnknown1C;       // meaning unknown
    uint16_t usFlags;       // name is a guess
};

class TESObjectREFR;
class Actor;

class ExtraDataList
{
public:
    void EndCreatureAwakeSound();
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:


    T* pPtr;
};

namespace TESObjectACTIDefs
{
    struct RadioReceiverData
    {
        RadioReceiverData() : pOutputOverride(0), fFrequency(0.0f), fVolume(1.0f), bActive(true), NoStatic(false) {}

        BGSSoundOutput* pOutputOverride;    // +00
        float fFrequency;                   // +08
        float fVolume;                      // +0C
        bool bActive;                       // +10
        bool NoStatic;                      // +11
    };
}

// Per-thread: the reference whose 3D this thread is building, and that 3D (names are guesses).
extern __declspec(thread) NiAVObject* DAT_146a8c718;
extern __declspec(thread) TESObjectREFR* DAT_146a8c720;

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    // Placeholders for TESObjectREFR virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual250(), UnknownVirtual258(), UnknownVirtual260(), UnknownVirtual268(), UnknownVirtual270(), UnknownVirtual278();
    virtual void UnknownVirtual280(), UnknownVirtual288(), UnknownVirtual290(), UnknownVirtual298(), UnknownVirtual2A0(), UnknownVirtual2A8();
    virtual void UnknownVirtual2B0(), UnknownVirtual2B8(), UnknownVirtual2C0(), UnknownVirtual2C8(), UnknownVirtual2D0(), UnknownVirtual2D8();
    virtual void UnknownVirtual2E0(), UnknownVirtual2E8(), UnknownVirtual2F0(), UnknownVirtual2F8(), UnknownVirtual300(), UnknownVirtual308();
    virtual void UnknownVirtual310(), UnknownVirtual318(), UnknownVirtual320(), UnknownVirtual328(), UnknownVirtual330(), UnknownVirtual338();
    virtual void UnknownVirtual340(), UnknownVirtual348(), UnknownVirtual350(), UnknownVirtual358(), UnknownVirtual360(), UnknownVirtual368();
    virtual void UnknownVirtual370(), UnknownVirtual378(), UnknownVirtual380(), UnknownVirtual388(), UnknownVirtual390(), UnknownVirtual398();
    virtual void UnknownVirtual3A0(), UnknownVirtual3A8(), UnknownVirtual3B0(), UnknownVirtual3B8(), UnknownVirtual3C0(), UnknownVirtual3C8();
    virtual void UnknownVirtual3D0(), UnknownVirtual3D8(), UnknownVirtual3E0(), UnknownVirtual3E8(), UnknownVirtual3F0(), UnknownVirtual3F8();
    virtual void UnknownVirtual400(), UnknownVirtual408(), UnknownVirtual410(), UnknownVirtual418(), UnknownVirtual420(), UnknownVirtual428();
    virtual void UnknownVirtual430(), UnknownVirtual438(), UnknownVirtual440(), UnknownVirtual448(), UnknownVirtual450();
    // MSVC places the later-declared overload first: Get3D(bool) at 0x458, Get3D() at 0x460.
    virtual NiAVObject* Get3D() const
    {
        if (this == DAT_146a8c720)
            return DAT_146a8c718;
        return pLoadedData ? pLoadedData->p3D : 0;
    }
    virtual NiAVObject* Get3D(bool abBackground) const;
    virtual void UnknownVirtual468(), UnknownVirtual470(), UnknownVirtual478(), UnknownVirtual480(), UnknownVirtual488(), UnknownVirtual490();
    virtual void UnknownVirtual498(), UnknownVirtual4A0(), UnknownVirtual4A8(), UnknownVirtual4B0(), UnknownVirtual4B8(), UnknownVirtual4C0();
    virtual void UnknownVirtual4C8(), UnknownVirtual4D0(), UnknownVirtual4D8(), UnknownVirtual4E0(), UnknownVirtual4E8(), UnknownVirtual4F0();
    virtual void UnknownVirtual4F8(), UnknownVirtual500(), UnknownVirtual508(), UnknownVirtual510(), UnknownVirtual518(), UnknownVirtual520();
    virtual void UnknownVirtual528(), UnknownVirtual530(), UnknownVirtual538(), UnknownVirtual540(), UnknownVirtual548(), UnknownVirtual550();
    virtual void UnknownVirtual558(), UnknownVirtual560(), UnknownVirtual568(), UnknownVirtual570(), UnknownVirtual578(), UnknownVirtual580();
    virtual void UnknownVirtual588(), UnknownVirtual590(), UnknownVirtual598(), UnknownVirtual5A0(), UnknownVirtual5A8(), UnknownVirtual5B0();
    virtual void UnknownVirtual5B8(), UnknownVirtual5C0(), UnknownVirtual5C8(), UnknownVirtual5D0(), UnknownVirtual5D8(), UnknownVirtual5E0();
    virtual void UnknownVirtual5E8(), UnknownVirtual5F0(), UnknownVirtual5F8();
    virtual bool IsDead(bool abNotEssential) const;

    void AttachSound(bool abAttach);
    void StartSavedAnimSounds();
    bool GetCurrentReceiverData(TESObjectACTIDefs::RadioReceiverData& arData) const;
    void UpdateAddonNodeSounds(bool abDetach)
    {
        NiAVObject* p3D = TESObjectREFR::Get3D();
        if (p3D)
        {
            bool bFlag1 = pLoadedData ? ((pLoadedData->usFlags >> 1) & 1) != 0 : false;   // flag meaning unknown
            if (bFlag1)
                UpdateAddonNodeSoundsRecursive(p3D, abDetach);
        }
    }
    void UpdateAddonNodeSoundsRecursive(NiAVObject* apObject, bool abDetach);

protected:
    void ReleaseAllAnimSounds();

public:
    TESObjectCELL* pParentCell;                     // +B8
    OBJ_REFR data;                                  // +C0
    LOADED_REF_DATA* pLoadedData;                   // +F0
    BGSInventoryList* pInventoryList;               // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;     // +100
    unsigned short usRefScale;                      // +108
    unsigned char eModelState;                      // +10A
    bool bPredestroyed;                             // +10B
};

class Actor : public TESObjectREFR
{
};

namespace TESAudio
{
    bool HandleParentedSoundMarkers(TESObjectREFR& arRef, bool abAttach);
    void RegisterRepeaterRef(TESObjectREFR& arRef);
    void UnregisterRepeaterRef(TESObjectREFR& arRef);
}

namespace RefrAudioUtils
{
    void InitRefrLoopingSound(TESObjectREFR& arRef);
    void KillRefrLoopingSound(TESObjectREFR& arRef);
}

namespace RadioManager
{
    void RegisterRadioReceiver(TESObjectREFR& arRef, const TESObjectACTIDefs::RadioReceiverData& arData);
    void UnregisterRadioReceiver(TESObjectREFR& arRef);
}

namespace ActorSounds
{
    void UpdateAwakeSound(Actor& arActor);
    void StopAllLoopingFireSounds(const Actor& arActor);
    void ReleaseAllWeaponIdleSounds(const Actor& arActor, bool abImmediate);
}

// src: PC_PDB_2019 0x140410430
void TESObjectREFR::AttachSound(bool abAttach)
{
    if (!data.pUnknown20)
        return;

    bool bDisabled = ((iFormFlags >> 11) & 1) != 0;   // name is a guess
    bool bFlag23 = ((iFormFlags >> 23) & 1) != 0;       // flag meaning unknown
    bool bAttach = abAttach && !bDisabled && !bFlag23 && !IsDead(false);
    bool bHandled = TESAudio::HandleParentedSoundMarkers(*this, bAttach);
    if (bAttach)
    {
        if (!bHandled)
        {
            RefrAudioUtils::InitRefrLoopingSound(*this);
            StartSavedAnimSounds();
            TESAudio::RegisterRepeaterRef(*this);

            TESObjectACTIDefs::RadioReceiverData receiverData;
            if (GetCurrentReceiverData(receiverData))
                RadioManager::RegisterRadioReceiver(*this, receiverData);

            Actor* pActor = cFormType == 0x41 ? static_cast<Actor*>(this) : 0;
            if (pActor)
                ActorSounds::UpdateAwakeSound(*pActor);
        }
    }
    else
    {
        // Base forms that carry a looping sound.
        switch (data.pUnknown20->cFormType)
        {
        case 0x12:
        case 0x1B:
        case 0x20:
        case 0x22:
        case 0x26:
        case 0x37:
            RefrAudioUtils::KillRefrLoopingSound(*this);
            break;
        }
        TESAudio::UnregisterRepeaterRef(*this);

        TESObjectACTIDefs::RadioReceiverData receiverData;
        if (GetCurrentReceiverData(receiverData))
            RadioManager::UnregisterRadioReceiver(*this);

        Actor* pActor = cFormType == 0x41 ? static_cast<Actor*>(this) : 0;
        if (pActor)
        {
            spExtraList.pPtr->EndCreatureAwakeSound();
            ActorSounds::StopAllLoopingFireSounds(*pActor);
            ActorSounds::ReleaseAllWeaponIdleSounds(*pActor, true);
        }
        ReleaseAllAnimSounds();
    }

    if (TESObjectREFR::Get3D())
        UpdateAddonNodeSounds(!bAttach);
}
}   // namespace f4m_140410430

// @f4 0x1404106a0
namespace f4m_1404106a0 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
};



unsigned char FUN_1404106a0(Object* apThis)
{
	unsigned int v0 = apThis->u10;
	if (!((unsigned char)(v0 >> 0xb) & 1))
	{
	if (!((unsigned char)(v0 >> 5) & 1))
	{
	if (!((unsigned char)(v0 >> 0x17) & 1))
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_1404106a0

// @f4 0x1404106d0
namespace f4m_1404106d0 {
// src: PC_PDB_2019 0x1404106d0

extern "C" __declspec(thread) void* DAT_146a8c718;
extern "C" __declspec(thread) void* DAT_146a8c720;

class NiAVObject;

struct LOADED_REF_DATA {
    void* unk00;
    NiAVObject* pAddonNode;
    unsigned char pad[0x10];
    unsigned char flags;
};

class TESObjectREFR {
public:
    unsigned char pad[0xf0];
    LOADED_REF_DATA* pLoadedData;
    void UpdateAddonNodeSounds(bool abDetachAll);
    void UpdateAddonNodeSoundsRecursive(NiAVObject* node, bool abDetachAll);
};

void TESObjectREFR::UpdateAddonNodeSounds(bool abDetachAll)
{
    NiAVObject* node;
    if (this == DAT_146a8c720)
        node = (NiAVObject*)DAT_146a8c718;
    else {
        LOADED_REF_DATA* data = pLoadedData;
        if (!data) return;
        node = data->pAddonNode;
    }
    if (!node) return;

    LOADED_REF_DATA* data = pLoadedData;
    if (!data) return;

    unsigned char f = data->flags;
    unsigned char bit = (unsigned char)((f >> 1) & 1);
    if (bit == 0) return;
    if (bit != 1) return;

    UpdateAddonNodeSoundsRecursive(node, abDetachAll);
}
}   // namespace f4m_1404106d0

// @f4 0x1404108a0
namespace f4m_1404108a0 {
class NiAVObject
{
public:
    virtual void vf000();
    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    NiPoint3 kWorldTranslate;
};

class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;

    virtual void vf000();
};

class TESForm
{
public:
    virtual void vf000();
    uint64_t unk08, unk10, unk18;
};

class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
public:
};

class BSSoundHandle
{
public:
    bool SetPosition(const NiPoint3& akPos);
    bool Play();

    uint32_t uiSoundID;
    uint8_t bAssumeSuccess;
    uint8_t eState;
};

class BSAudioManager
{
public:
    float GetListenerDistance(const NiPoint3& akPos) const;
    bool GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor, float afDistance, unsigned int auiFlags, BSISoundDescriptor::ExtraResolutionData* apData);
};

class TESObjectREFR;

namespace TESAudio
{
bool SoundDistanceTest(const BGSSoundDescriptorForm& arSound, const TESObjectREFR& arRef, const NiPoint3* apPos);
}

BSAudioManager* FUN_141ac9a70();

class TESObjectREFR
{
public:
    virtual void vf000();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();
    virtual void vf028();
    virtual void vf030();
    virtual void vf038();
    virtual void vf040();
    virtual void vf048();
    virtual void vf050();
    virtual void vf058();
    virtual void vf060();
    virtual void vf068();
    virtual void vf070();
    virtual void vf078();
    virtual void vf080();
    virtual void vf088();
    virtual void vf090();
    virtual void vf098();
    virtual void vf0a0();
    virtual void vf0a8();
    virtual void vf0b0();
    virtual void vf0b8();
    virtual void vf0c0();
    virtual void vf0c8();
    virtual void vf0d0();
    virtual void vf0d8();
    virtual void vf0e0();
    virtual void vf0e8();
    virtual void vf0f0();
    virtual void vf0f8();
    virtual void vf100();
    virtual void vf108();
    virtual void vf110();
    virtual void vf118();
    virtual void vf120();
    virtual void vf128();
    virtual void vf130();
    virtual void vf138();
    virtual void vf140();
    virtual void vf148();
    virtual void vf150();
    virtual void vf158();
    virtual void vf160();
    virtual void vf168();
    virtual void vf170();
    virtual void vf178();
    virtual void vf180();
    virtual void vf188();
    virtual void vf190();
    virtual void vf198();
    virtual void vf1a0();
    virtual void vf1a8();
    virtual void vf1b0();
    virtual void vf1b8();
    virtual void vf1c0();
    virtual void vf1c8();
    virtual void vf1d0();
    virtual void vf1d8();
    virtual void vf1e0();
    virtual void vf1e8();
    virtual void vf1f0();
    virtual void vf1f8();
    virtual void vf200();
    virtual void vf208();
    virtual void vf210();
    virtual void vf218();
    virtual void vf220();
    virtual void vf228();
    virtual void vf230();
    virtual void vf238();
    virtual void vf240();
    virtual void vf248();
    virtual void vf250();
    virtual void vf258();
    virtual void vf260();
    virtual void vf268();
    virtual void vf270();
    virtual void vf278();
    virtual void vf280();
    virtual void vf288();
    virtual void vf290();
    virtual void vf298();
    virtual void vf2a0();
    virtual void vf2a8();
    virtual void vf2b0();
    virtual void vf2b8();
    virtual void vf2c0();
    virtual void vf2c8();
    virtual void vf2d0();
    virtual void vf2d8();
    virtual void vf2e0();
    virtual void vf2e8();
    virtual void vf2f0();
    virtual void vf2f8();
    virtual void vf300();
    virtual void vf308();
    virtual void vf310();
    virtual void vf318();
    virtual void vf320();
    virtual void vf328();
    virtual void vf330();
    virtual void vf338();
    virtual void vf340();
    virtual void vf348();
    virtual void vf350();
    virtual void vf358();
    virtual void vf360();
    virtual void vf368();
    virtual void vf370();
    virtual void vf378();
    virtual void vf380();
    virtual void vf388();
    virtual void vf390();
    virtual void vf398();
    virtual void vf3a0();
    virtual void vf3a8();
    virtual void vf3b0();
    virtual void vf3b8();
    virtual void vf3c0();
    virtual void vf3c8();
    virtual void vf3d0();
    virtual void vf3d8();
    virtual void vf3e0();
    virtual void vf3e8();
    virtual void vf3f0();
    virtual void vf3f8();
    virtual void vf400();
    virtual void vf408();
    virtual void vf410();
    virtual void vf418();
    virtual void vf420();
    virtual void vf428();
    virtual void vf430();
    virtual void vf438();
    virtual void vf440();
    virtual void vf448();
    virtual void vf450();
    virtual void vf458();
    virtual NiAVObject* Get3D();

    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8, unkc0, unkc8;
    NiPoint3 kLocation;

    void PlayOneShotSoundAtRef(BGSSoundDescriptorForm& arSound);
};

// src: PC_PDB_2019 0x1404108a0
void TESObjectREFR::PlayOneShotSoundAtRef(BGSSoundDescriptorForm& arSound)
{
    NiAVObject* node = Get3D();
    NiPoint3* pos = &node->kWorldTranslate;
    if (node == 0)
        pos = &kLocation;

    if (!TESAudio::SoundDistanceTest(arSound, *this, pos))
        return;

    BSSoundHandle handle;
    handle.uiSoundID = 0xffffffff;
    handle.bAssumeSuccess = 0;
    handle.eState = 0;

    float distance = FUN_141ac9a70()->GetListenerDistance(*pos);
    BSISoundDescriptor* descriptor = &arSound;
    FUN_141ac9a70()->GetSoundHandle(handle, *descriptor, distance, 0x10, 0);
    handle.SetPosition(*pos);
    handle.Play();
}
}   // namespace f4m_1404108a0

// @f4 0x140410980
namespace f4m_140410980 {
void FUN_1401cfb90(void* object, uint8_t value);

struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void* unknown460();
};

void FUN_140410980(Object* object, uint8_t value)
{
    void* result = object->unknown460();
    FUN_1401cfb90(result, value);
}
}   // namespace f4m_140410980

// @f4 0x1404109b0
namespace f4m_1404109b0 {
// Hands a water reference's 3D to the water system once it is loaded.

class NiAVObject;
class TESWaterForm;
class BSMultiBoundAABB;
class BSTArrayHeapAllocator;
template <class T> class NiPointer;
template <class T, class A> class BSTArray;

class TESWaterSystem
{
public:
    void AddWaterRecurse(NiAVObject* apObject, TESWaterForm* apWater, float afHeight,
                         const BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>* apBounds,
                         bool abFlag0, bool abFlag1);
};

extern TESWaterSystem* DAT_1458d0ab0;
extern float DAT_142c48d68;

namespace BSPreCulledObjects
{
    void UpdateIDto3DMap(unsigned int auiFormID, NiAVObject* apObject);
}

class TESBoundObject
{
public:
    virtual ~TESBoundObject();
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
    virtual void Unk068();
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
    virtual TESWaterForm* GetWaterType_() const;   // 0x258

    char pad008[0x138];
    unsigned char ucWaterFlags;   // 0x140
};

struct LOADED_REF_DATA
{
    char pad00[0x20];
    unsigned short usFlags;   // 0x20
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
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
    virtual void Unk068();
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
    virtual bool IsWaterObject_() const;   // 0x188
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
    virtual NiAVObject* Get3D() const;   // 0x460

    void AddWaterRefToWaterSystem();
    bool UsesStaticVisibility(bool* apbResult) const;

    char pad008[0xc];
    unsigned int uiFormID;   // 0x14
    char pad018[0xc8];
    TESBoundObject* pObjectReference;   // 0xe0
    char pad0e8[0x8];
    LOADED_REF_DATA* pLoadedData;   // 0xf0
};

// src: PC_PDB_2019 0x1404109b0
void TESObjectREFR::AddWaterRefToWaterSystem()
{
    if (!IsWaterObject_() || !Get3D())
        return;
    bool bAdded = pLoadedData ? (static_cast<unsigned char>(pLoadedData->usFlags >> 3) & 1) != 0 : false;
    if (bAdded)
        return;

    TESBoundObject* pBase = pObjectReference;
    bool bFlag1 = IsWaterObject_() ? ((pObjectReference->ucWaterFlags >> 2) & 1) != 0 : false;
    TESWaterSystem* pWaterSystem = DAT_1458d0ab0;
    pWaterSystem->AddWaterRecurse(Get3D(), pBase->GetWaterType_(), DAT_142c48d68, nullptr, (pBase->ucWaterFlags & 1) != 0, bFlag1);
    if (pLoadedData)
        pLoadedData->usFlags |= 8;
    if (UsesStaticVisibility(nullptr))
    {
        unsigned int uiID = uiFormID;
        BSPreCulledObjects::UpdateIDto3DMap(uiID, Get3D());
    }
}
}   // namespace f4m_1404109b0

// @f4 0x140410af0
namespace f4m_140410af0 {
// src: PC_PDB_2019 0x140410af0 (Shared/TESForms/World/TESObjectREFR.cpp)
// TESObjectREFR::RemoveWaterRefFromWaterSystem: when this water reference's 3D was registered with the water system,
// removes it from there, clears the registered flag and refreshes the pre-culled 3D map entry of the reference.

class NiAVObject;

// src: PC_PDB_2019 (TESWaterSystem)
class TESWaterSystem
{
public:
    void RemoveWaterRecurse(NiAVObject* apObject);
};

// TESWaterSystem::pinstanceS
extern TESWaterSystem* DAT_1458d0ab0;

namespace BSPreCulledObjects
{
    void UpdateIDto3DMap(unsigned int auiFormID, NiAVObject* apObject);
}

// src: PC_PDB_2019 (LOADED_REF_DATA, the flags used here)
struct LOADED_REF_DATA
{
    char unk00[0x20];
    bool IsAddedToWaterSystem() const { return (usFlags >> 3) & 1; }

    unsigned short usFlags;   // 20
};

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual bool IsBoundObject() const;    // 46
    virtual bool IsObject() const;         // 47
    virtual bool IsMagicItem() const;      // 48
    virtual bool IsWater() const;          // 49

    uint64_t sourceFiles;   // 08
    uint32_t formFlags;     // 10
    uint32_t formID;        // 14
};

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR : public TESForm
{
public:
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual NiAVObject* Get3D() const;     // 140

    void RemoveWaterRefFromWaterSystem();
    bool IsWaterRefInWaterSystem() const { return pLoadedData ? pLoadedData->IsAddedToWaterSystem() : false; }

    char unk18[0xf0 - 0x18];
    LOADED_REF_DATA* pLoadedData;   // f0
};

// src: PC_PDB_2019 0x140410af0
void TESObjectREFR::RemoveWaterRefFromWaterSystem()
{
    if (IsWater() && IsWaterRefInWaterSystem())
    {
        TESWaterSystem* pWaterSystem = DAT_1458d0ab0;
        pWaterSystem->RemoveWaterRecurse(Get3D());
        if (pLoadedData)
            pLoadedData->usFlags &= ~8;
        BSPreCulledObjects::UpdateIDto3DMap(formID, 0);
    }
}
}   // namespace f4m_140410af0

// @f4 0x140410bc0
namespace f4m_140410bc0 {
struct TESObjectCELL;

struct SoundId140410bc0 {
    uint32_t value;
};

struct CellRuntimeData140410bc0 {
    char unk00[0x60];
    void* world;
};

struct TESObjectREFR140410bc0 {
    char unk00[0xb8];
    TESObjectCELL* parentCell;
};

CellRuntimeData140410bc0* FUN_1403b49a0(TESObjectCELL* cell);
bool FUN_1407d6ce0(SoundId140410bc0 id, void* world, float first);
uint32_t FUN_1407d6eb0(SoundId140410bc0 id, void* world, float second, float first);

// src: reasoned name (TESObjectREFR virtual slot 193; tests the id against the parent cell's world)
bool FUN_140410bc0(TESObjectREFR140410bc0* ref, SoundId140410bc0 id, float first, float second) {
    void* world;
    if (ref->parentCell)
        world = FUN_1403b49a0(ref->parentCell)->world;
    else
        world = 0;
    bool result = false;
    if (FUN_1407d6ce0(id, world, first)) {
        uint32_t state = FUN_1407d6eb0(id, world, second, first);
        result = state == 2 || state == 3;
    }
    return result;
}
}   // namespace f4m_140410bc0

// @f4 0x140410c50
namespace f4m_140410c50 {
class TESObjectREFR;

bool FUN_140410c50(const TESObjectREFR*)
{
    return false;
}
}   // namespace f4m_140410c50

// @f4 0x140410c60
namespace f4m_140410c60 {
struct FUN_140410c60_Data
{
    uint8_t unk00[0x22];
    int16_t count; // 0x22
};

// Reasoned: whether the data at 0xf0 has a positive count.
struct FUN_140410c60_Owner
{
    bool FUN_140410c60() const;

    uint8_t             unk00[0xf0];
    FUN_140410c60_Data* data; // 0xf0
};

bool FUN_140410c60_Owner::FUN_140410c60() const
{
    return data ? data->count > 0 : false;
}
}   // namespace f4m_140410c60

// @f4 0x140410c80
namespace f4m_140410c80 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct WaterData
{
    uint8_t unknown000[0x22];
    int16_t level;
};

struct TESForm
{
    uint8_t unknown000[0x1a];
    uint8_t flags;
    uint8_t unknown01b[0xc5];
    TESForm* unknown0e0;
    uint8_t unknown0e8[0x8];
    WaterData* water;

    void SetInPlaceableWater(bool value);
};

struct TESObjectREFR : TESForm
{
};

void FUN_140410c80(TESObjectREFR* object, bool underwater)
{
    if (object->water == 0)
        return;

    object->water->level += underwater ? 1 : -1;

    if (object->water->level < 0)
        object->water->level = 0;

    TESObjectREFR* form = (object->flags == 0x41) ? object : 0;
    if (form != 0)
        return;

    if (object->unknown0e0->flags == 0x20)
        return;

    if (object->water->level < 2)
        object->SetInPlaceableWater(object->water->level != 0);
}
}   // namespace f4m_140410c80
