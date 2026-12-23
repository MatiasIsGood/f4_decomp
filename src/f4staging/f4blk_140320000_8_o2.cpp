// src/f4staging/f4blk_140320000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x1403280d0
namespace f4m_1403280d0 {
// A plugin chunk type.  src: PC_PDB_2019 (CHUNK_ID)
enum CHUNK_ID {
    CHUNK_NONE = 0
};

// The plugin file being read.  src: f4decomp_symbols.json (TESFile methods)
class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
};

// A form read from a plugin.  src: PC_PDB_2019 TESForm, f4decomp_symbols.json (methods)
class TESForm {
public:
    void LoadForm(TESFile* apFile);
    void SetInitialized(bool abInit);

    virtual void Unk000();

    uint64_t unk08;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// The bases of an activator up to its navmesh base.  src: PC_PDB_2019 TESObjectACTI (BGSNavmeshableObject at +288)
class Unknown1403280d0Bases : public TESForm {
public:
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
};

// src: f4decomp_symbols.json (BGSNavmeshableObject::LoadEmbeddedNavmesh)
class BGSNavmeshableObject {
public:
    void LoadEmbeddedNavmesh(TESFile* apFile);

    virtual void Unk000();

    void* pEmbeddedNavmesh;
};

class BGSSoundDescriptorForm;
class TESWaterForm;

// An activator.  src: PC_PDB_2019 TESObjectACTI
class TESObjectACTI : public Unknown1403280d0Bases, public BGSNavmeshableObject {
public:
    virtual bool Load(TESFile* apFile);
    void LoadActivatorData(TESFile* apFile);

    BGSSoundDescriptorForm* pSoundLoop;
    BGSSoundDescriptorForm* pSoundActivate;
    TESWaterForm* pWaterForm;
    uint16_t uiFlags;
};

// Reads the activator: the common form chunks, then its own data and its embedded navmesh per chunk.
// src: PC_PDB_2019 0x1403280d0
bool TESObjectACTI::Load(TESFile* apFile)
{
    LoadForm(apFile);
    SetInitialized(false);
    for (CHUNK_ID eChunk = apFile->GetTESChunk(); eChunk; eChunk = apFile->GetTESChunk()) {
        LoadActivatorData(apFile);
        LoadEmbeddedNavmesh(apFile);
        if (!apFile->NextChunk()) {
            break;
        }
    }
    return true;
}
}   // namespace f4m_1403280d0

// @f4 0x140328840
namespace f4m_140328840 {
// Finishes initializing an activator form the first time: unless form flag bit 3 is already set, initializes its
// components and then calls the form step that sets that flag.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESForm
{
public:
    bool TestFlag(uint32_t bit) const { return ((formFlags >> bit) & 1) != 0; }
    void FUN_140153d70(bool value);

    unsigned char unknown000[0x10];
    uint32_t formFlags;                  // src: CommonLibF4 TESForms.h
};

// src: RTTI (TESObjectACTI)
class TESObjectACTI : public TESForm
{
public:
    void FUN_140328840();
    void FUN_140328880();
};

void TESObjectACTI::FUN_140328840()
{
    if (!TestFlag(3))
    {
        FUN_140328880();
        FUN_140153d70(true);
    }
}
}   // namespace f4m_140328840

// @f4 0x140328880
namespace f4m_140328880 {
class TESFile;
class TESCondition;

class TESForm
{
public:
    virtual ~TESForm();
    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(unsigned int& auiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    void* pSourceFiles;
    unsigned int uiFormFlags;
    unsigned int uiFormID;
};

class TESWaterForm : public TESForm
{
};

class BGSSoundOutput : public TESForm
{
};

class BGSSoundDescriptorForm;

namespace BGSAudio
{
    BGSSoundDescriptorForm* GetSoundDescriptor(unsigned int auiFormID);
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiStart);
}

class TESCondition
{
public:
    void InitItem(TESForm* apForm);
};

class TESObjectACTI : public TESForm
{
public:
    void InitActivatorData();
    TESCondition* GetConditions();

    char cBaseData[0x110];
    BGSSoundDescriptorForm* pSoundLoop;
    BGSSoundDescriptorForm* pSoundActivate;
    TESWaterForm* pWaterForm;
    unsigned short uiFlags;
};

struct ActivatorSoundData
{
    union
    {
        unsigned int uiOutputModelID;
        BGSSoundOutput* pOutputModel;
    };
};

struct ActivatorSoundEntry
{
    unsigned int uiKey;
    ActivatorSoundData* pValue;
    ActivatorSoundEntry* pNext;
};

extern unsigned int DAT_1436e3e14;
extern ActivatorSoundEntry* DAT_1436e3e20;
extern ActivatorSoundEntry* DAT_1436e3e30;

inline bool GetActivatorSoundData(unsigned int auiKey, ActivatorSoundData*& arValue)
{
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, auiKey, 0);
    ActivatorSoundEntry* pFound = 0;
    if (DAT_1436e3e30)
    {
        ActivatorSoundEntry* pEntry = &DAT_1436e3e30[uiHash & (DAT_1436e3e14 - 1)];
        if (pEntry && pEntry->pNext != 0)
        {
            ActivatorSoundEntry* pSentinel = DAT_1436e3e20;
            do
            {
                if (pEntry->uiKey == auiKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
            } while (pEntry && pEntry != pSentinel);
        }
    }
    bool bFound = pFound != 0;
    if (bFound)
        arValue = pFound->pValue;
    return bFound;
}

// src: PC_PDB_2019 0x140328880
void TESObjectACTI::InitActivatorData()
{
    unsigned int uiID = (unsigned int)(unsigned __int64)pSoundLoop;
    if (uiID)
    {
        TESForm::AddCompileIndex(uiID, GetFile(-1));
        pSoundLoop = BGSAudio::GetSoundDescriptor(uiID);
    }
    uiID = (unsigned int)(unsigned __int64)pSoundActivate;
    if (uiID)
    {
        TESForm::AddCompileIndex(uiID, GetFile(-1));
        pSoundActivate = BGSAudio::GetSoundDescriptor(uiID);
    }
    uiID = (unsigned int)(unsigned __int64)pWaterForm;
    if (uiID)
    {
        TESForm::AddCompileIndex(uiID, GetFile(-1));
        pWaterForm = dynamic_cast<TESWaterForm*>(TESForm::GetFormByNumericID(uiID));
    }

    ActivatorSoundData* pData;
    if (GetActivatorSoundData(uiFormID, pData) && pData)
    {
        uiID = pData->uiOutputModelID;
        if (uiID)
        {
            TESForm::AddCompileIndex(uiID, GetFile(-1));
            pData->pOutputModel = dynamic_cast<BGSSoundOutput*>(TESForm::GetFormByNumericID(uiID));
        }
    }

    TESCondition* pConditions = GetConditions();
    if (pConditions)
        pConditions->InitItem(this);
}
}   // namespace f4m_140328880

// @f4 0x140328a80
namespace f4m_140328a80 {
extern void* DAT_1458e38a8;

struct Interface
{
    virtual void unknown000();
    virtual bool unknown008(void* context, bool flag);
};

struct Object
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
    uint8_t unknown01b[0xbd];
    Interface unknown0d8;
};

bool FUN_140328a80(Object* object)
{
    if (DAT_1458e38a8 != NULL && object != NULL)
    {
        uint8_t value = object->unknown01a;
        if (value == 0x1b || value == 0x2a)
        {
            if (object->unknown0d8.unknown008(DAT_1458e38a8, false))
                return true;
        }
    }
    return false;
}
}   // namespace f4m_140328a80

// @f4 0x140328ad0
namespace f4m_140328ad0 {
struct IdEntry {
    uint32_t key;
    uint32_t field04;
    void* value;
    IdEntry* next;
};

extern IdEntry* DAT_1436e3e60;
extern uint32_t DAT_1436e3e44;
extern IdEntry* DAT_1436e3e50;

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);

void* FUN_140328ad0(uint8_t* self)
{
    uint32_t key = *(uint32_t*)(self + 0x14);
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    void* value = 0;
    IdEntry* found = 0;
    if (DAT_1436e3e60) {
        IdEntry* e = DAT_1436e3e60 + (size_t(hash) & (DAT_1436e3e44 - 1));
        if (e && e->next) {
            do {
                if (e->key == key) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != DAT_1436e3e50);
        }
    }
    {
        IdEntry* target = 0;
        if (found) {
            target = found;
        }
        if (target) {
            value = target->value;
        }
    }
    return value;
}
}   // namespace f4m_140328ad0

// @f4 0x140328b50
namespace f4m_140328b50 {
struct Entry { uint32_t id; void* value; Entry* next; };
struct Subject { uint64_t u0; uint32_t u8, uC, u10; uint32_t key; };
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern Entry* DAT_1436e3e60;
extern uint32_t DAT_1436e3e44;
extern Entry* DAT_1436e3e50;

// src: PC_PDB_2019 0x140328b50
void* FUN_140328b50(Subject* self)
{
    uint32_t key = self->key;
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    void* value = 0;
    Entry* result = 0;
    if (DAT_1436e3e60) {
        Entry* e = DAT_1436e3e60 + ((size_t)hash & (DAT_1436e3e44 - 1));
        if (e && e->next != result) {
            do {
                if (e->id == key) { result = e; break; }
                e = e->next;
            } while (e && e != DAT_1436e3e50);
        }
    }
    Entry* found = result;
    if (found) value = found->value;
    return value;
}
}   // namespace f4m_140328b50

// @f4 0x140328c60
namespace f4m_140328c60 {
struct TESObjectACTI_140328c60;

extern "C" uint32_t FUN_1401b2eb0(const void* name);

struct TESObjectACTI_140328c60 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual const char* GetFullName() const;
    uint32_t FUN_140328c60() const;
};

uint32_t TESObjectACTI_140328c60::FUN_140328c60() const {
    uint32_t len = FUN_1401b2eb0(reinterpret_cast<const char*>(this) + 8);
    if (len == 0) {
        const char* name = GetFullName();
        if (name && *name != static_cast<char>(len)) {
            len = static_cast<uint32_t>(strlen(name));
        }
    }
    return len;
}
}   // namespace f4m_140328c60

// @f4 0x140328cc0
namespace f4m_140328cc0 {
namespace detail {
template <class CharT, bool CaseSensitive>
class BSFixedString {
public:
    void* data;
};
}

const char* GetTextAfterLocalizationId_1401b2e10(const detail::BSFixedString<char, true>& text);

class NameSource {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual const char* GetName();
};

struct NamedBase {
    uint8_t unk00[0x20];
    NameSource source;
};

extern const char* DAT_1436e3d78;

struct NamedEntry {
    const char* FUN_140328cc0();

    uint64_t unk00;
    detail::BSFixedString<char, true> name;
    uint8_t unk10[0xc0];
    NamedBase* base;
};

// The entry's own localized name, else its base's name.
const char* NamedEntry::FUN_140328cc0() {
    if (GetTextAfterLocalizationId_1401b2e10(name) && *GetTextAfterLocalizationId_1401b2e10(name)) {
        return GetTextAfterLocalizationId_1401b2e10(name);
    }
    if (base) {
        const char* baseName = base->source.GetName();
        if (baseName && *baseName) {
            return baseName;
        }
        return DAT_1436e3d78;
    }
    return 0;
}
}   // namespace f4m_140328cc0

// @f4 0x140328d50
namespace f4m_140328d50 {
class TESObjectREFR;
class TESBoundObject;
class Actor;
class BGSSoundDescriptorForm;
class BGSDialogueBranch;
class AIProcess;
class ProcessLists;

enum DIALOGUE_TYPE
{
    DIALOGUE_TYPE_MISC = 7  // guess: the misc dialogue group (value from this call)
};

enum DIALOGUE_SUBTYPE
{
    DIALOGUE_SUBTYPE_ACTIVATE = 122  // guess: the activate greeting (value from this call)
};

// Only the members this function needs. The virtual functions before Activate (slot 64)
// are not called here and were not identified: their names are slot numbers only.
class TESForm
{
public:
    virtual ~TESForm();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual bool Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef, TESBoundObject* apObjecttoGet, int aicount);

    void* pSourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short usInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

enum FORM_TYPE
{
    FORM_TYPE_ACTOR = 0x41  // ACHR
};

// The base classes below are declared so that the fields this function reads are at their real offsets.
// The pack's PC_PDB_2019 layouts cover TESObjectACTI, TESObjectREFR and TESBoundObject only. The TESForm
// fields, the Actor bases and the Actor fields at +2D0 to +300 are reasoned (names as the modding community
// uses them); their offsets are checked against this function's accesses and the static_asserts. Member names
// inside the small components are guesses where marked.

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;  // guess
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
    BSTArray<BSTEventSink<Event>*> Sinks;               // +00 guess
    BSTArray<BSTEventSink<Event>*> PendingRegisters;    // +18 guess
    BSTArray<BSTEventSink<Event>*> PendingUnregisters;  // +30 guess
    BSSpinLock Lock;                                    // +48 guess
    bool bNotifying;                                    // +50 guess
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class BSHandleRefObject : public NiRefObject
{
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
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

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
    bool IsCrimeToActivate();
    TESForm* GetOwner() const;
    bool GetReceiverActive();
    bool SetReceiverActive(bool abActive);

    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    void* pPostUpdateDispelList;  // +08 guess
    unsigned char ucFlags;        // +10 guess
};

class ActorState
{
public:
    virtual ~ActorState();

    unsigned int uiFlags01;  // +08 guess
    unsigned int uiFlags02;  // +0C guess
};

class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;
class BGSLocation;

template <class T, class Owner>
class NiTFlags
{
public:
    T Flags;  // guess
};

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    void TrespassAlarm(TESObjectREFR* apRef, TESForm* apOwner, int aiCrimeType);

    NiTFlags<unsigned int, Actor> m_uFlags;  // +2D0
    float fUpdateTargetTimer;                // +2D4
    NiPoint3 EditorLocCoord;                 // +2D8
    NiPoint3 EditorLocRot;                   // +2E4
    TESForm* pEditorLocForm;                 // +2F0
    BGSLocation* pEditorLocation;            // +2F8
    AIProcess* pCurrentProcess;              // +300
};

class AIProcess
{
public:
    bool ProcessGreet(Actor* apSpeaker, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubType, TESObjectREFR* apTarget,
                      BGSDialogueBranch* apBranch, bool abForceSub, bool abStop, bool abQueue, bool abSayCallback);
};

class ProcessLists
{
public:
    int RequestHighestDetectionLevelAgainstActor(Actor* apActor, unsigned int& auiLOSCount);
};

class TESObject : public TESForm
{
};

class BGSTransform;
class BGSMaterialSwap;
class DestructibleObjectData;
class BGSKeyword;
class BGSLocationRefType;
class BGSTerminal;

namespace BGSMod
{
    namespace Template
    {
        class Template;

        class Items : public BaseFormComponent
        {
        public:
            BSTArray<Template*> Templates;  // +08 guess
        };
    }
}

class BGSPreviewTransform : public BaseFormComponent
{
public:
    BGSTransform* pTransform;  // +08 guess
};

class BGSSoundTagComponent : public BaseFormComponent
{
};

class TESBoundObject : public TESObject
{
public:
    struct BOUND_DATA
    {
        short sMinX;  // guess
        short sMinY;  // guess
        short sMinZ;  // guess
        short sMaxX;  // guess
        short sMaxY;  // guess
        short sMaxZ;  // guess
    };

    BOUND_DATA BoundData;                       // +20
    BGSMod::Template::Items ObjectTemplate;     // +30
    BGSPreviewTransform PreviewTransform;       // +50
    BGSSoundTagComponent SoundTagComponent;     // +60
};

class TESBoundAnimObject : public TESBoundObject
{
};

class TESFullName : public BaseFormComponent
{
public:
    BSFixedString strFullName;  // +08 guess
};

class TESModel : public BaseFormComponent
{
public:
    BSFixedString strModel;           // +08 guess
    unsigned int* pTextures;          // +10 guess
    unsigned int* pMaterials;         // +18 guess
    unsigned int* pAddons;            // +20 guess
    unsigned char ucNumTextures;      // +28 guess
    unsigned char ucNumMaterials;     // +29 guess
    unsigned char ucNumAddons;        // +2A guess
};

class BGSModelMaterialSwap : public TESModel
{
public:
    BGSMaterialSwap* pSwapForm;       // +30 guess
    float fColorRemappingIndex;       // +38 guess
};

class TESMagicTargetForm
{
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    DestructibleObjectData* pData;  // +08 guess
};

class BGSOpenCloseForm : public BaseFormComponent
{
public:
    static void HandleActivate(TESObjectREFR* apRef, TESObjectREFR* apActionRef);
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    BGSKeyword** pKeywords;      // +10 guess
    unsigned int uiNumKeywords;  // +18 guess
};

class BGSPropertySheet : public BaseFormComponent
{
public:
    void* pProperties;  // +08 guess
};

class BGSForcedLocRefType : public BaseFormComponent
{
public:
    BGSLocationRefType* pForcedType;  // +08 guess
};

class BGSNativeTerminalForm : public BaseFormComponent
{
public:
    BGSTerminal* pTerminal;  // +08 guess
};

class BGSNavmeshableObject
{
};

class TESWaterForm : public TESForm
{
};

class TESObjectACTI : public TESBoundAnimObject,
                      public TESFullName,
                      public BGSModelMaterialSwap,
                      public TESMagicTargetForm,
                      public BGSDestructibleObjectForm,
                      public BGSOpenCloseForm,
                      public BGSKeywordForm,
                      public BGSPropertySheet,
                      public BGSForcedLocRefType,
                      public BGSNativeTerminalForm,
                      public BGSNavmeshableObject
{
public:
    virtual bool Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef, TESBoundObject* apObjecttoGet, int aicount);

    BGSSoundDescriptorForm* pSoundLoop;       // +128
    BGSSoundDescriptorForm* pSoundActivate;   // +130
    TESWaterForm* pWaterForm;                 // +138
    unsigned short uiFlags;                   // +140
};

void PlaySoundAtActi(const BGSSoundDescriptorForm& arSound, const TESObjectREFR& arRef);

BGSSoundDescriptorForm* FUN_14082fad0();  // BGSAudio::QRadioOnSound
BGSSoundDescriptorForm* FUN_14082faf0();  // BGSAudio::QDefaultTerminalLoop

extern Actor* DAT_1459d6fd0;  // guess: the player actor
extern ProcessLists* DAT_1458cee98;  // ProcessLists::pinstanceS

// src: PC_PDB_2019 0x140328d50
bool TESObjectACTI::Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef, TESBoundObject* apObjecttoGet, int aicount)
{
    Actor* pActor = 0;
    if (apActionRef)
    {
        pActor = apActionRef->cFormType == FORM_TYPE_ACTOR ? static_cast<Actor*>(apActionRef) : 0;
    }
    if (pActor && pActor == DAT_1459d6fd0)
    {
        pActor->pCurrentProcess->ProcessGreet(pActor, DIALOGUE_TYPE_MISC, DIALOGUE_SUBTYPE_ACTIVATE, apItemActivated, 0,
                                             false, false, false, false);
    }

    unsigned int uiLOSCount = 1;
    if (pActor && apItemActivated->IsCrimeToActivate()
        && DAT_1458cee98->RequestHighestDetectionLevelAgainstActor(pActor, uiLOSCount) > 0)
    {
        pActor->TrespassAlarm(apItemActivated, apItemActivated->GetOwner(), -1);
    }

    if (pSoundActivate)
    {
        PlaySoundAtActi(*pSoundActivate, *apItemActivated);
    }

    if (pWaterForm)
    {
        pWaterForm->Activate(apItemActivated, apActionRef, apObjecttoGet, aicount);
    }

    BGSOpenCloseForm::HandleActivate(apItemActivated, apActionRef);

    bool bIsRadio = (uiFlags >> 4) & 1;
    if (bIsRadio)
    {
        bool bActive = !apItemActivated->GetReceiverActive();
        BGSSoundDescriptorForm* pSound = bActive ? FUN_14082fad0() : FUN_14082faf0();
        if (pSound)
        {
            PlaySoundAtActi(*pSound, *apItemActivated);
        }
        apItemActivated->SetReceiverActive(bActive);
    }

    return true;
}
}   // namespace f4m_140328d50

// @f4 0x140328ec0
namespace f4m_140328ec0 {
struct Entry {
    uint32_t key;
    uint8_t pad4[0x4];
    uint64_t value;
    Entry* next;
};

extern "C" Entry* DAT_1436e3dd0;
extern "C" uint32_t DAT_1436e3db4;
extern "C" Entry* DAT_1436e3dc0;

extern "C" void FUN_141b107a0(uint32_t* out, uint32_t key, int seed);
extern "C" void FUN_141b42850(void* dst, void* src);

class Owner {
public:
    bool Lookup(void* dst);

    uint8_t pad0[0x14];
    uint32_t id;
};

bool Owner::Lookup(void* dst)
{
    uint32_t key = id;
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    Entry* found = 0;
    Entry* table = DAT_1436e3dd0;
    if (table) {
        Entry* e = table + (uint64_t)((DAT_1436e3db4 - 1) & hash);
        if (e && e->next) {
            Entry* sentinel = DAT_1436e3dc0;
            do {
                if (e->key == key) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != sentinel);
        }
    }
    bool ok = found != 0;
    if (ok) {
        FUN_141b42850(dst, (uint8_t*)found + 8);
    }
    return ok;
}
}   // namespace f4m_140328ec0

// @f4 0x140328f60
namespace f4m_140328f60 {
class TESBoundObject;
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class TESObjectREFR;
class ExtraDataList;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;

namespace BGSInventoryListEvent {
struct Event;
}

namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

// src: modding community
class TESForm {
public:
    virtual ~TESForm();

    TESFile** sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;

    enum { kActorReference = 0x41 };
};

// src: modding community
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() throw()
    {
        const unsigned int count =
            _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if ((count & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// src: RTTI
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

// src: RTTI
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

// src: RTTI
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

// src: modding community
template <class Event>
class BSTEventSource {
    struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase {};

    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community
struct OBJ_REFR {
    __declspec(align(16)) NiPoint3 angle;
    __declspec(align(16)) NiPoint3 location;
    TESBoundObject* objectReference;
};

// src: PC_PDB_2019 0x140328f60
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy>
class BSTSmartPointer {
public:
    T* operator->() const { return ptr; }
private:
    T* ptr;
};

// src: PC_PDB_2019 0x140328f60
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    int GetInventoryCount(bool includeQuestItems, bool includeEquipped) const throw();
    const char* GetDisplayFullName() throw();

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};

// src: PC_PDB_2019 0x14008db30
template <int IndexBits, int AgeShift>
class BSUntypedPointerHandle {
    unsigned int handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

// src: modding community
template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}
    explicit NiPointer(const BSPointerHandle<T>& handle) throw();
    ~NiPointer() throw()
    {
        if (ptr)
            ptr->DecRefCount();
    }

    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer) throw();
};

template <class T>
inline NiPointer<T>::NiPointer(const BSPointerHandle<T>& handle) throw() : ptr(0)
{
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, *this);
}

// src: PC_PDB_2019 0x14008db30
class ExtraDataList {
public:
    BSPointerHandle<TESObjectREFR> GetAshPileRef() throw();
    void GetDroppedWeapon(NiPointer<TESObjectREFR>& weapon, const TESBoundObject* baseObject) throw();
    void GetDroppedShieldTorchStaff(NiPointer<TESObjectREFR>& object) throw();
};

// src: PC_PDB_2019 0x14006e490
template <class Char, int Capacity>
class DynamicMemoryManagementPol {};

template <class Char, int Capacity, template <class, int> class Policy>
class BSStringT : public Policy<Char, Capacity> {
public:
    int SPrintF(const Char* format, ...) throw();

private:
    Char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: PC_PDB_2019 0x141b427e0
class BSFixedStringCS {
public:
    ~BSFixedStringCS() throw();
    BSFixedStringCS& operator=(const BSFixedStringCS& rhs) throw();

private:
    const char* data;
};

// src: PC_PDB_2019 0x1401b2cf0
class BGSLocalizedString : public BSFixedStringCS {
public:
    BGSLocalizedString();
    const char* QString() const throw();
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int key, unsigned int seed) throw();
}

// src: reasoned names for the form ID to activation text lookup
struct ActivateTextEntry {
    unsigned int key;
    BGSLocalizedString value;
    const ActivateTextEntry* next;
};

struct ActivateTextTable {
    void* allocatorContext;
    unsigned int initialCapacity;
    unsigned int capacity;
    unsigned int freeEntries;
    unsigned int lastFreeEntry;
    const ActivateTextEntry* sentinel;
    void* allocatorState;
    const ActivateTextEntry* entries;

    const ActivateTextEntry* Find(unsigned int key) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        const ActivateTextEntry* found = 0;
        if (entries) {
            const ActivateTextEntry* entry = entries + (hash & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }
};

extern const ActivateTextTable DAT_1436e3da8;
extern const char DAT_142c72c24[];
extern const char DAT_142c7adc8[];

// src: strings sSearch, sEmpty and sActivate
extern SettingT<GameSettingCollection> sSearch;
extern SettingT<GameSettingCollection> sEmpty;
extern SettingT<GameSettingCollection> sActivate;

// src: PC_PDB_2019 0x140328f60
class TESObjectACTI : public TESForm {
public:
    virtual bool GetActivateText(TESObjectREFR* apItemActivated, BSString& arstrResultString);

private:
    bool GetActivateOverrideText(BGSLocalizedString& text) const
    {
        const ActivateTextEntry* entry = DAT_1436e3da8.Find(formID);
        const bool found = entry != 0;
        if (found)
            text = entry->value;
        return found;
    }
};

// src: PC_PDB_2019 0x140328f60
bool TESObjectACTI::GetActivateText(TESObjectREFR* apItemActivated, BSString& arstrResultString)
{
    BGSLocalizedString altText;
    const bool hasAltText = GetActivateOverrideText(altText);

    NiPointer<TESObjectREFR> spref(apItemActivated->spExtraList->GetAshPileRef());

    if (spref) {
        const bool empty = spref->GetInventoryCount(false, false) == 0;
        bool hasDroppedEquipment = false;
        if (empty) {
            NiPointer<TESObjectREFR> spdroppedWeapon;
            NiPointer<TESObjectREFR> spdroppedShieldTorchStaff;
            TESObjectREFR* actor = spref->formType == TESForm::kActorReference ? static_cast<TESObjectREFR*>(spref) : 0;
            if (actor) {
                actor->spExtraList->GetDroppedWeapon(spdroppedWeapon, 0);
                actor->spExtraList->GetDroppedShieldTorchStaff(spdroppedShieldTorchStaff);
                hasDroppedEquipment = spdroppedWeapon || spdroppedShieldTorchStaff;
            }
        }

        if (!empty || hasDroppedEquipment) {
            arstrResultString.SPrintF(DAT_142c72c24, apItemActivated->GetDisplayFullName(),
                                     sSearch.uValue.str);
        } else {
            arstrResultString.SPrintF(DAT_142c7adc8, apItemActivated->GetDisplayFullName(),
                                     sSearch.uValue.str, sEmpty.uValue.str);
        }
    } else {
        const char* verb = hasAltText ? altText.QString() : sActivate.uValue.str;
        arstrResultString.SPrintF(DAT_142c72c24, apItemActivated->GetDisplayFullName(), verb);
    }
    return true;
}
}   // namespace f4m_140328f60
