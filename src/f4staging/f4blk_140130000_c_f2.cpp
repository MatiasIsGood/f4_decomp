// src/f4staging/f4blk_140130000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x14013c160
namespace f4m_14013c160 {
class TESFileArray;
class NiAVObject;
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class TESModel {};
class BGSModelMaterialSwap : public TESModel {};
class BGSExplosion;
class BGSDebris;

class BSHandleRefObject : public NiRefObject {};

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

class BaseFormComponent { public: virtual ~BaseFormComponent(); };
struct TESFileContainer { const TESFileArray* pSourceFiles; };  // member name inferred

class TESForm : public BaseFormComponent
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

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
class TESBoundObject : public TESForm {};
struct OBJ_REFR { NiPoint3A rotation, position; TESBoundObject* baseObject; }; // inferred from reference transform and base-form uses

class ExtraDataList
{
public:
    float GetObjectHealth();
    void SetObjectHealth(float health);
    void SetModelSwap(TESModel* model, TESForm* form);
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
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
    virtual void UnknownVirtual430(), UnknownVirtual438();
    virtual void Set3D(NiAVObject* object, bool queueTasks);

    void DetachFromParentRef3D();
    void DetachAllChildRef3D();
    void AttachToParentRef3D();
    void AttachAllChildRef3D();

    TESObjectCELL* pParentCell;                     // +B8
    OBJ_REFR data;                                  // +C0
    LOADED_REF_DATA* pLoadedData;                   // +F0
    BGSInventoryList* pInventoryList;               // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;     // +100
};

// Stage member names are inferred from copying, loading, and applying stages.
class DestructibleObjectStage
{
public:
    unsigned char uiUnknown00; // meaning unknown
    unsigned char healthPercent;
    unsigned int selfDamage;
    BGSExplosion* explosion;
    BGSDebris* debris;
    unsigned int debrisCount;
    BGSModelMaterialSwap* replacementModel;
};

class DestructibleObjectData
{
public:
    unsigned int maxHealth;
    unsigned char stageCount;
    DestructibleObjectStage** stages;
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    void ApplyTerminalDamage(TESObjectREFR* apRef);
    bool UpdateCurrentDamageStage(TESObjectREFR* apRef, bool update);
    DestructibleObjectData* pData;
};

inline float RoundUpToWholeFloat(float value)
{
    float whole = static_cast<float>(static_cast<int>(value));
    if (whole - value < 0.0f)
        whole += 1.0f;
    return whole;
}

// src: PC_PDB_2019 0x14013c160
void BGSDestructibleObjectForm::ApplyTerminalDamage(TESObjectREFR* apRef)
{
    float health = apRef->spExtraList.pPtr->GetObjectHealth();
    if (health == -1.0f)
        return;

    unsigned char healthPercent = static_cast<unsigned char>(
        RoundUpToWholeFloat(health * 100.0f / pData->maxHealth));
    unsigned char terminalPercent = 100;
    unsigned int selfDamage = 0;
    TESModel* model = 0;
    for (unsigned int i = 0; i < pData->stageCount; ++i)
    {
        DestructibleObjectStage* stage = pData->stages[i];
        if (stage->healthPercent < healthPercent)
        {
            if (!selfDamage)
                break;
            if (stage->replacementModel)
                model = stage->replacementModel;
        }
        terminalPercent = stage->healthPercent;
        selfDamage = stage->selfDamage;
    }

    if (terminalPercent < healthPercent)
    {
        apRef->spExtraList.pPtr->SetObjectHealth(terminalPercent * 0.01f * pData->maxHealth);
        if (model)
        {
            if (static_cast<bool>((apRef->sInGameFormFlags >> 2) & 1))
            {
                apRef->DetachFromParentRef3D();
                apRef->DetachAllChildRef3D();
            }
            apRef->Set3D(0, true);
            apRef->spExtraList.pPtr->SetModelSwap(model, apRef->data.baseObject);
            if (static_cast<bool>((apRef->sInGameFormFlags >> 2) & 1))
            {
                apRef->AttachToParentRef3D();
                apRef->AttachAllChildRef3D();
            }
        }
        UpdateCurrentDamageStage(apRef, false);
    }
}
}   // namespace f4m_14013c160

// @f4 0x14013c5b0
namespace f4m_14013c5b0 {
class TESForm {
};

class TESBoundObject : public TESForm {
};

class ExtraDataList {
public:
    float GetObjectHealth();
};

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    T* pObject;  // +0x0
};

class BSTSmartPointerIntrusiveRefCount;

class OBJ_REFR {
public:
    float angle[4];                   // +0x00
    float location[4];                // +0x10
    TESBoundObject* objectReference;  // +0x20
    uint64_t unk28;                   // +0x28
};

class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;

class TESObjectREFR {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    TESObjectCELL* pParentCell;                                               // +0xb8
    OBJ_REFR data;                                                            // +0xc0
    LOADED_REF_DATA* pLoadedData;                                             // +0xf0
    BGSInventoryList* pInventoryList;                                         // +0xf8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;  // +0x100
};

class DestructibleObjectStage {
public:
    uint8_t cIndex;             // +0x0
    uint8_t cHealthPercentage;  // +0x1
};

class DestructibleObjectData {
public:
    uint32_t uiHealth;                    // +0x0
    uint8_t cNumStages;                   // +0x4
    DestructibleObjectStage** ppStages;   // +0x8
};

class BaseFormComponent {
public:
    void* vtbl;  // +0x0
};

class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    DestructibleObjectData* pData;  // +0x8

    static BGSDestructibleObjectForm* GetDestructionForm(TESForm* apForm);
    uint32_t GetMaxHealth(TESObjectREFR* apRef);
    static int CalcDestructionStage(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 0x14013c5b0
int BGSDestructibleObjectForm::CalcDestructionStage(TESObjectREFR* apRef)
{
    if (apRef) {
        BGSDestructibleObjectForm* pForm = GetDestructionForm(apRef->data.objectReference);
        DestructibleObjectData* pData = pForm ? pForm->pData : 0;
        int iStage = 0;
        if (pData) {
            float fHealth = apRef->spExtraList->GetObjectHealth();
            if (fHealth != -1.0f) {
                float fPercent = fHealth * 100.0f / pForm->GetMaxHealth(apRef);
                float fCeil = (float)(int)fPercent;
                if (fCeil - fPercent < 0.0f)
                    fCeil += 1.0f;
                uint8_t cPercent = (uint8_t)fCeil;
                for (; iStage < pData->cNumStages; ++iStage) {
                    if (pData->ppStages[iStage]->cHealthPercentage < cPercent)
                        return iStage;
                }
                return pData->cNumStages;
            }
            return -1;
        }
        return -1;
    }
    return -1;
}
}   // namespace f4m_14013c5b0

// @f4 0x14013cb10
namespace f4m_14013cb10 {
extern "C" {
extern float DAT_143725af0;
extern float DAT_143725ad8;
struct DestructibleData_14013cb10* FUN_14013a360(void*);
}

struct Explosive_14013cb10 {
    uint8_t base00[0x120];
    float f120;
    float f124;
    float f128;
};

struct Stage_14013cb10 {
    uint64_t q00;
    Explosive_14013cb10* exp;
};

struct StageList_14013cb10 {
    uint32_t d00;
    uint8_t count;
    uint8_t align05[3];
    Stage_14013cb10** stages;
};

struct DestructibleData_14013cb10 {
    uint64_t q00;
    StageList_14013cb10* list;
};

// src: PC_PDB_2019 0x14013cb10
bool fn_14013cb10(void* self) {
    DestructibleData_14013cb10* data = FUN_14013a360(self);
    if (data && data->list) {
        uint32_t count = data->list->count;
        for (uint32_t i = 0; i < count; ++i) {
            Explosive_14013cb10* exp = data->list->stages[i]->exp;
            if (exp && exp->f128 >= DAT_143725af0 && exp->f120 >= DAT_143725ad8) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_14013cb10

// @f4 0x14013cb90
namespace f4m_14013cb90 {
class BGSDestructibleObjectForm;
class BGSExplosion;
class ExtraDataList;
class TESForm;
class TESObjectREFR;
float FloatCeil(float);
class BGSDestructibleObjectForm {
public:
    static BGSDestructibleObjectForm * GetDestructionForm(TESForm *);
    static float CalculateDangerousExplosionDamage(TESObjectREFR * apRef, float afRequiredRadius, float afRequiredDamage, BGSExplosion ** apOutExplosion);
    float CalculateDangerousExplosionDamage(unsigned char, float, float, BGSExplosion **);
};
class ExtraDataList {
public:
    float GetObjectHealth();
};

inline bool bit_24(uint32_t f) { return (f >> 24) & 1; }
inline bool bit_23(uint32_t f) { return (f >> 23) & 1; }

// src: PC_PDB_2019 0x14013cb90
float BGSDestructibleObjectForm::CalculateDangerousExplosionDamage(TESObjectREFR * apRef, float afRequiredRadius, float afRequiredDamage, BGSExplosion ** apOutExplosion)
{
    uint8_t * a1 = (uint8_t *)apRef;
    uint8_t ** a4 = (uint8_t **)apOutExplosion;
    uint32_t *v1;
    uint8_t *self;
    float v2;
    float v3;

    v3 = 3.402823466e+38f;
    if ((((a1 != (uint8_t *)0x0) && (bit_24(*(uint32_t *)(a1 + 0x10)))) && (!bit_23(*(uint32_t *)(a1 + 0x10)))) && (((self = ((uint8_t *)(BGSDestructibleObjectForm::GetDestructionForm((TESForm *)(*(uint8_t **)(a1 + 0xe0))))), self != (uint8_t *)0x0 && (v1 = *(uint32_t **)(self + 8), v1 != (uint32_t *)0x0)) && ((*(uint8_t *)((int64_t)v1 + 5) & 0x80) > 0)))) {
        v2 = ((ExtraDataList *)(*(uint8_t **)(a1 + 0x100)))->GetObjectHealth();
        if (v2 == -1.0f) {
            v2 = (float)*v1;
        }
        if (v2 > 0.0f) {
            v3 = FloatCeil((v2 * 100.0f) / (float)*v1);
            v3 = ((BGSDestructibleObjectForm *)(self))->CalculateDangerousExplosionDamage((uint8_t)(int64_t)v3, afRequiredRadius, afRequiredDamage, (BGSExplosion **)(a4)) ;
        }
    }
    return v3;
}
}   // namespace f4m_14013cb90

// @f4 0x14013cd60
namespace f4m_14013cd60 {
class BGSExplosion;

struct DestructibleObjectStage {
    uint8_t cModelDamageStage;          // +0x0
    uint8_t cHealthPercentage;          // +0x1
    uint8_t cFlags;                     // +0x2
    uint32_t uiSelfDamagePerSecond;     // +0x4
    BGSExplosion* pExplosion;           // +0x8
};

struct DestructibleObjectData {
    uint32_t uiHealth;                  // +0x0
    uint8_t cNumStages;                 // +0x4
    DestructibleObjectStage** ppStages; // +0x8
};

struct BGSExplosionData {
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    float fDamage;       // +0x48
    float fInnerRadius;  // +0x4c
    float fOuterRadius;  // +0x50
};

class BGSExplosion {
public:
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    BGSExplosionData Data;  // +0xd8
};

class BaseFormComponent {
public:
    void* vtbl;
};

class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    DestructibleObjectData* pData;  // +0x8
    float CalculateDangerousExplosionTerminalTime(unsigned char acCurrentHealthPercentage, float afRequiredRadius,
                                                  float afRequiredDamage, BGSExplosion** apOutExplosion,
                                                  bool* apOutIsObjectBeingDestroyed);
};

// src: PC_PDB_2019 0x14013cd60
float BGSDestructibleObjectForm::CalculateDangerousExplosionTerminalTime(unsigned char acCurrentHealthPercentage,
                                                                         float afRequiredRadius, float afRequiredDamage,
                                                                         BGSExplosion** apOutExplosion,
                                                                         bool* apOutIsObjectBeingDestroyed)
{
    float fTime = 0.0f;
    uint32_t uiDamagePerSecond = 0;
    float fHealth = (float)pData->uiHealth * (float)acCurrentHealthPercentage * 0.01f;
    for (uint32_t i = 0; i < pData->cNumStages; ++i) {
        DestructibleObjectStage* pStage = pData->ppStages[i];
        if (pStage->cHealthPercentage < acCurrentHealthPercentage) {
            if (!uiDamagePerSecond) {
                break;
            }
            float fStageHealth = (float)pData->uiHealth * (float)pStage->cHealthPercentage * 0.01f;
            fTime += (fHealth - fStageHealth) / (float)uiDamagePerSecond;
            fHealth = fStageHealth;
            if (apOutIsObjectBeingDestroyed && !*apOutIsObjectBeingDestroyed) {
                *apOutIsObjectBeingDestroyed = (pStage->cFlags >> 2) & 1;
            }
            BGSExplosion* pExplosion = pStage->pExplosion;
            if (pExplosion && afRequiredRadius <= pExplosion->Data.fOuterRadius &&
                afRequiredDamage <= pExplosion->Data.fDamage) {
                if (apOutExplosion) {
                    *apOutExplosion = pExplosion;
                }
                return fTime;
            }
        }
        uiDamagePerSecond = pStage->uiSelfDamagePerSecond;
    }
    return -1.0f;
}
}   // namespace f4m_14013cd60
