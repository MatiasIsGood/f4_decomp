// src/f4staging/f4blk_140b30000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "Setting.h"
#include <new>

// @f4 0x140b3f2c0
namespace f4m_140b3f2c0 {
class Actor;
class AIProcess;
class BGSColorForm;
class BGSMessage;
class BGSTextureSet;
class BSGFxShaderFXTarget;
class BSInputEnableLayer;
class ButtonHintBar;
class TESForm;
class TESIdleForm;
class TESNPC;
class TESObjectREFR;

enum DEFAULT_OBJECT : int;
enum SEX : int;
enum WARNING_TYPES : int;

namespace BGSCharacterMorph {
enum Axis : int;
struct Group;
}

class BSFixedString {
public:
    explicit BSFixedString(const char* apStr);
    BSFixedString(const BSFixedString& arRhs);
    ~BSFixedString();

    void* pData;
};

void* AllocateDefaultAlignedBytes(size_t aSize);

namespace Scaleform {
namespace GFx {

class Movie;

class Value {
public:
    enum ValueType : uint32_t {
        VT_Undefined = 0x00,
        VT_Null = 0x01,
        VT_Boolean = 0x02,
        VT_Int = 0x03,
        VT_UInt = 0x04,
        VT_Number = 0x05,
        VT_String = 0x06,
        VT_StringW = 0x07,
        VT_Object = 0x08,
        VT_Array = 0x09,
        VT_DisplayObject = 0x0A,
        VT_Closure = 0x0B,
        VT_TypeMask = 0x8F,
        VT_ManagedBit = 0x40
    };

    union ValueUnion {
        long IValue;
        unsigned long UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        const wchar_t* pStringW;
        void* pData;
    };

    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* pobj);
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj);
        bool RemoveElements(void* pdata, uint32_t idx, int count);
    };

    __forceinline Value() : pObjectInterface(nullptr), Type(VT_Undefined) {}
    __forceinline Value(uint32_t v) : pObjectInterface(nullptr), Type(VT_UInt) { mValue.UIValue = v; }
    __forceinline Value(bool v) : pObjectInterface(nullptr), Type(VT_Boolean) { mValue.BValue = v; }
    __forceinline Value(double v) : pObjectInterface(nullptr), Type(VT_Number) { mValue.NValue = v; }

    __forceinline ~Value() {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    __forceinline bool IsManagedValue() const {
        return (Type & VT_ManagedBit) != 0;
    }

    __forceinline bool IsDisplayObject() const {
        return (Type & VT_TypeMask) == VT_DisplayObject;
    }

    __forceinline void ReleaseManagedValue() {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = nullptr;
    }

    __forceinline void SetBoolean(bool v) {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    __forceinline void SetUInt(uint32_t v) {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_UInt;
        mValue.UIValue = v;
    }

    __forceinline void SetNumber(double v) {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }

    __forceinline void SetString(const char* p) {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_String;
        mValue.pString = p;
    }

    __forceinline bool GetBool() const { return mValue.BValue; }
    __forceinline int32_t GetInt() const { return mValue.IValue; }
    __forceinline uint32_t GetUInt() const { return mValue.UIValue; }
    __forceinline double GetNumber() const { return mValue.NValue; }

    __forceinline bool GetMember(const char* name, Value* pval) const {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }

    __forceinline bool SetMember(const char* name, const Value& val) {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }

    __forceinline bool Invoke(const char* name, Value* presult, const Value* pargs, size_t nargs) {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }

    __forceinline bool ClearElements() {
        return pObjectInterface->RemoveElements(mValue.pData, 0, -1);
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

class FunctionHandler {
public:
    struct Params {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        uint32_t ArgCount;
        void* pUserData;
    };

    virtual ~FunctionHandler();
    virtual void Call(const Params& aParams) = 0;

    uint32_t RefCount;
};

}
}

class SWFToCodeFunctionHandler : public Scaleform::GFx::FunctionHandler {
public:
    virtual void MapCodeObjectFunctions();
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    bool InputEventHandlingEnabled;
};

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Scaleform::GFx::Value MenuObj;
    Scaleform::GFx::Movie* pUIMoviePlaceholder;
    uint8_t unk48[0x28];
};

class GameMenuBase : public IMenu {
public:
    uint8_t unk70[0x70];
};

template <class EventT>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class EventT>
class BSTEventSource {
public:
    void Notify(const EventT& arEvent);
    void* unk00[0x0B];
};

class ChargenCharacterUpdateEvent;

class LooksMenuEvent {
public:
    enum EventType : int {
        kStartBodyEdit = 10,
        kEndBodyEdit = 11
    };

    LooksMenuEvent(EventType aeType) : eType(aeType) {}

    EventType eType;
};

struct BSTSingletonSDMBase {
    uint8_t unk00;
};

class LooksMenuEventHelper : public BSTSingletonSDMBase, public BSTEventSource<LooksMenuEvent> {
public:
    __forceinline void SendEvent(LooksMenuEvent::EventType aeType) {
        LooksMenuEvent event(aeType);
        Notify(event);
    }
};

class TutorialEvent {
public:
    TutorialEvent(const BSFixedString& arName, const BGSMessage* apMsg) : EventName(arName), pAssocMsg(apMsg) {}

    BSFixedString EventName;
    const BGSMessage* pAssocMsg;
};

class UI {
public:
    uint8_t unk00[0x120];
    BSTEventSource<TutorialEvent> TutorialSource;
};

class NiPoint2 {
public:
    NiPoint2() {}
    NiPoint2(float afX, float afY) : x(afX), y(afY) {}

    float x;
    float y;
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent* apCopy);
    virtual void CopyComponent(BaseFormComponent* apCopy, TESForm* apOwner);
    virtual bool IsEmpty();
    virtual float GetWeight();
};

class TESFullName : public BaseFormComponent {
public:
    virtual const char* GetFullName() const;
    void* strFullName;
};

class TESForm : public BaseFormComponent {
public:
    Actor* AsActor() {
        return cFormType == 0x41 ? reinterpret_cast<Actor*>(this) : nullptr;
    }

    void* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t unk1B[5];
};

class BGSHeadPart : public TESForm, public TESFullName {
public:
    enum HeadPartType : int {
        kMisc = 0,
        kFace = 1,
        kEyes = 2,
        kHair = 3,
        kFacialHair = 4
    };
};

class BGSColorForm : public TESForm, public TESFullName {
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void vfunc01();
    virtual void vfunc02();
    virtual void vfunc03();
    virtual void vfunc04();
    virtual void vfunc05();
    virtual void vfunc06();
    virtual void vfunc07();
    virtual void vfunc08();
    virtual void vfunc09();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual bool GetAnimationVariableFloat(const BSFixedString& arVariable, float& arOut) const;
    virtual bool GetAnimationVariableInt(const BSFixedString& arVariable, int32_t& arOut) const;
    virtual bool GetAnimationVariableBool(const BSFixedString& arVariable, bool& arOut) const;

    bool SetGraphVariable(const BSFixedString& arVariable, float afValue);
};

class TESObjectREFR : public TESForm {
public:
    uint8_t unk20[0x28];
    IAnimationGraphManagerHolder AnimGraphHolder;
    uint8_t unk50[0xC0];
};

class AIProcess {
public:
    bool SetupSpecialIdle(Actor& arActor, DEFAULT_OBJECT aeDefaultAction, TESIdleForm* apIdle, bool abTestConditions, TESObjectREFR* apTargetOverride);
    void SetProcedureHeadTrackTarget(Actor* apForActor, TESObjectREFR* apRef);
    void ClearProcedureHeadTrackTarget(Actor* apForActor, bool abHoldDefault);
    bool QFaceGenLoadPending() const;
};

class Actor : public TESObjectREFR {
public:
    uint8_t unk110[0x1F0];
    AIProcess* pCurrentProcess;

    SEX GetSex() const;
    void Reset3D(bool abReloadAll, uint32_t auiAdditionalFlags, bool abQueueReset, uint32_t auiExcludeFlags);
    void TurnOffHeadtracking();
};

namespace BSFaceGenUtils {
void AddBoneTint(TESObjectREFR* apRefObject, int aiRegion);
void HighlightHair(TESObjectREFR* apRefObject);
void RemoveHairHighlight(TESObjectREFR* apRefObject);
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

template <class Key, class Value>
struct BSTDefaultScatterTable;

template <class Key, class Value, class Table>
struct BSTHashMapTraits {
};

template <class Traits>
class BSTHashMapBase {
public:
    template <class OtherTraits>
    void CopyTo(BSTHashMapBase<OtherTraits>& arRhs) const;
    uint8_t unk00[0x30];
};

class BGSChargenUtils {
public:
    enum UndoType : int {
        kNone = 8
    };

    void PreLoadAllPresetTextures();
    void UnloadAllPresetTextures();
    void CopyToActor(Actor& arCopyTo);
    const NiPoint3& GetWeight() const;
    static bool ConvertWeightToTriangleCoord(NiPoint2& arkOutCoords, const NiPoint3& arkInWeight);
    static float GetBodyMorphOffsetFromTriangleCoord(NiPoint2& aTriCoord);
    uint32_t GetHairColorIndex() const;
    void SetHairColor(uint32_t auiIndex);
    uint32_t GetHeadPartIndex(BGSHeadPart::HeadPartType aeType) const;
    BGSHeadPart::HeadPartType GetHeadPartTypeFromFacialRegion(uint32_t auiRegionID) const;
    void SetFacialBoneRegionValue(uint32_t auiID, BGSCharacterMorph::Axis aeAxis, float afValue);
    void SetFacialBoneRegionSliderValue(uint32_t auiRegionID, BGSCharacterMorph::Axis aeAxis, float afValue);
    uint32_t GetFacialMorphPresetCount(uint32_t auiRegionID) const;
    const char* GetFacialMorphPresetName(uint32_t auiRegionID, uint32_t auiPresetIndex) const;
    float GetFacialMorphPresetValue(uint32_t auiRegionID, uint32_t& aruiActivePresetIndex) const;
    void SetFacialMorphPresetValue(uint32_t auiRegionID, uint32_t auiPresetIndex, float afValue);
    uint32_t GetSkinToneColorCount() const;
    BGSColorForm* GetSkinToneColor(uint32_t auiIndex) const;
    uint32_t GetSkinToneColorIndex() const;
    void SetSkinToneColorIndex(uint32_t auiIndex);
    uint32_t GetFacePartCustomizationEntryCount(uint32_t auiGroupIndex) const;
    const char* GetFacePartCustomizationEntryName(uint32_t auiGroupIndex, uint32_t auiEntryIndex) const;
    uint32_t GetFacePartCustomizationGroupIndexFromBoneRegion(uint32_t aRegionID) const;
    float GetFacePartCustomizationEntryValue(uint32_t auiGroupIndex, uint32_t auiEntryIndex) const;
    void SetFacePartCustomizationEntryValue(uint32_t auiGroupIndex, uint32_t auiEntryIndex, float afValue);
    uint32_t GetActiveFacePartCustomizationEntry(uint32_t aGroupIndex);
    uint32_t GetFaceExtraGroupCount() const;
    const char* GetFaceExtraGroupName(uint32_t aGroupIndex) const;
    uint32_t GetFaceExtraCount(uint32_t aGroupIndex) const;
    float GetFaceExtraIntensity(uint32_t aGroupIndex, uint32_t aEntryIndex, bool abIncludeTempDetail) const;
    void SetFaceExtraIntensity(uint32_t aGroupIndex, uint32_t aEntryIndex, float afIntensity, bool abTemporary);
    uint32_t GetFaceExtraColorCount(uint32_t aGroupIndex, uint32_t aEntryIndex) const;
    const char* GetFaceExtraName(uint32_t aGroupIndex, uint32_t aEntryIndex) const;
    uint32_t GetFaceExtraColorIndex(uint32_t aGroupIndex, uint32_t aEntryIndex) const;
    void SetFaceExtraColorIndex(uint32_t aGroupIndex, uint32_t aEntryIndex, uint32_t aColorIndex);
    void ClearFaceExtras();
    void RemoveTemporaryFaceExtra(uint32_t aCurrentGroupIndex);
    bool GetHasFaceExtrasApplied() const;
    void CreateUndoPoint(UndoType aeType, uint32_t auiTargetRegion);
    void Undo();
    void CreateSavePoint(UndoType aeType, uint32_t auiTargetRegion);
    void Load();
    const BGSCharacterMorph::Group* GetMorphGroupFromBoneRegion(uint32_t auiRegionID) const;

    BGSColorForm* GetHairColor(uint32_t auiIndex) const {
        return auiIndex < HairColorsA.size ? static_cast<BGSColorForm**>(HairColorsA.data)[auiIndex] : nullptr;
    }

    BGSHeadPart* GetHeadPart(BGSHeadPart::HeadPartType aeType, uint32_t auiIndex) const {
        return auiIndex < HeadPartsA[aeType].size ? static_cast<BGSHeadPart**>(HeadPartsA[aeType].data)[auiIndex] : nullptr;
    }

    __forceinline Actor& GetTargetActor() const { return rTargetActor; }

    uint8_t unk00[0x58];
    Actor& rTargetActor;
    TESNPC* pTargetNPC;
    TESNPC* pCacheNPC;
    const BSTArray<TESNPC*>* pCharacterPresetsA;
    BSTArray<BGSColorForm*> HairColorsA;
    const BSTArray<BGSTextureSet*>* pComplexionsA;
    BSTArray<BGSHeadPart*> HeadPartsA[10];
    uint8_t unk188[0x388];
    uint32_t uiLastCharacterPreset;
};

struct LooksInputRepeatHandler : public BSInputEventUser {
    void SetSculptMode(bool abVal);
    void SetFeatureMode(bool abVal);
    void SetBumpersRepeat(bool abVal);
    uint8_t unk10[0x38];
};

struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    uint32_t uiRefCount;
};

class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
    virtual void operator()(uint8_t aButtonIndex) = 0;
};

class LooksMenu;

namespace LooksMenuUtils {

class ExitConfirmCallback : public IMessageBoxCallback {
public:
    ExitConfirmCallback() : pChangesCanceled(nullptr) {}
    virtual ~ExitConfirmCallback();
    virtual void operator()(uint8_t aButtonIndex);

    bool* pChangesCanceled;
};

class ChangePresetConfirmCallback : public IMessageBoxCallback {
public:
    ChangePresetConfirmCallback(LooksMenu& arMenu, uint32_t aNewIndex) : rThisMenu(arMenu), NewPresetIndex(aNewIndex) {}
    virtual ~ChangePresetConfirmCallback();
    virtual void operator()(uint8_t aButtonIndex);

    LooksMenu& rThisMenu;
    uint32_t NewPresetIndex;
};

}

class MessageMenuManager {
public:
    void Create(
        const char* apHeaderText,
        const char* apBodyText,
        IMessageBoxCallback* apCallback,
        WARNING_TYPES aWarningContext,
        const char* apBtn1,
        const char* apBtn2,
        const char* apBtn3,
        const char* apBtn4,
        bool aEnsureUnique);
};

class TaskQueueInterface {
public:
    void QueueLooksMenuPick();
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class LooksMenu : public GameMenuBase, public BSTEventSink<ChargenCharacterUpdateEvent> {
public:
    struct QueuedPresetIntensityChangeData {
        uint32_t uiRegion;
        float fIntensity;
    };

    struct QueuedSaveData {
        BGSChargenUtils::UndoType Type;
        uint32_t Region;
    };

    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& aParams);

    void CommitCharacterPresetChange(uint32_t aNewPreset);

protected:
    bool ChangeHeadPart(BGSHeadPart::HeadPartType aeType, uint32_t aNewIndex);
    void ChangePresetIntensity(uint32_t auiRegionID, float afNewIntensity);
    void UpdateLookTarget();
    void ComputeWeightPoint(const NiPoint2& arCurrLoc);

public:
    void* spInputLayer;
    LooksInputRepeatHandler InputRepeatHandler;
    void* pBracketExtents;
    uint8_t hFacePickMask[0x10];
    uint32_t uiCurrentRegionID;
    uint32_t uiLastRegionID;
    QueuedPresetIntensityChangeData QueuedPresetIntensityChange[2];
    BSTHashMapBase<BSTHashMapTraits<BGSHeadPart::HeadPartType, uint32_t, BSTDefaultScatterTable<BGSHeadPart::HeadPartType, uint32_t> > > QueuedHeadPartChange[2];
    uint32_t QueuedEyeColorChange[2];
    uint32_t QueuedHairColorChange[2];
    uint32_t QueuedSkinColorChange[2];
    QueuedSaveData QueuedSave;
    NiPointer<TESObjectREFR> spLookTarget;
    NiPointer<TESObjectREFR> spMirrorTarget;
    uint64_t LastFaceUpdateTime;
    float fLookAtOnGain;
    bool DirtyA[2];
    bool ChangesCanceled;
    bool QueueHeadtracking;
    bool MotionBlurActive;
    bool LeftMouseDrag;
    bool RightMouseDrag;
    NiPoint2 OldMousePosition;
};

extern SettingT<INISettingCollection> fLooksMenuLookAtHeadOnGain;

extern UI* DAT_1458d0898;
extern MessageMenuManager* DAT_1458d0ae8;
extern BSFixedString DAT_1458d5028;
extern bool DAT_145a5d210;
extern TESObjectREFR* DAT_145a67400;
extern TESObjectREFR* DAT_145a67408;
extern TESObjectREFR* DAT_145a67410;
extern BGSChargenUtils* DAT_145a67420[2];
extern int32_t DAT_145a67430;
extern float DAT_145a67434;
extern float DAT_145a67438;
extern bool DAT_145a6743c;
extern uint32_t DAT_145a67440;
extern uint32_t DAT_145a67444;
extern uint32_t DAT_145a67458;
extern BSFixedString DAT_145a674e0;
extern BSFixedString DAT_145a674e8;
extern BSFixedString DAT_145a674f0;
extern LooksMenuEventHelper* DAT_145a675a0;
extern Actor* DAT_145aa4388;
extern TaskQueueInterface* DAT_145ac64f0;

TESIdleForm* FUN_140802df0();
TESIdleForm* FUN_140802e10();
TESIdleForm* FUN_140802e30();
TESIdleForm* FUN_140802e50();
TESIdleForm* FUN_140802e70();
TESIdleForm* FUN_140802e90();

class AddListEntryFunctor {
public:
    __forceinline AddListEntryFunctor(LooksMenu* apMenu, Scaleform::GFx::Value& arNewItemObj, Scaleform::GFx::Value& arTempVal, Scaleform::GFx::Value& arList)
        : pMenu(apMenu), rNewItemObj(arNewItemObj), rTempVal(arTempVal), rList(arList) {}

    LooksMenu* pMenu;
    Scaleform::GFx::Value& rNewItemObj;
    Scaleform::GFx::Value& rTempVal;
    Scaleform::GFx::Value& rList;
};

__declspec(noalias) void FUN_140b42e70(const AddListEntryFunctor* apSelf, const char* apText, bool aApplied);

// src: PC_PDB_2019 0x140b3f2c0
void LooksMenu::Call(const Scaleform::GFx::FunctionHandler::Params& aParams) {
    const int32_t funcID = static_cast<int32_t>(reinterpret_cast<intptr_t>(aParams.pUserData));
    AIProcess* pProcess = DAT_145a67420[DAT_145a67440]->GetTargetActor().pCurrentProcess;
    const bool faceGenLoadPending = pProcess->QFaceGenLoadPending();

    switch (funcID) {
    case 0: {
        bool bdoNotInterrupt = false;
        DAT_145aa4388->AnimGraphHolder.GetAnimationVariableBool(DAT_145a674e0, bdoNotInterrupt);
        if (!faceGenLoadPending && !bdoNotInterrupt) {
            void* pMem = AllocateDefaultAlignedBytes(sizeof(LooksMenuUtils::ExitConfirmCallback));
            LooksMenuUtils::ExitConfirmCallback* pCallback = pMem ? new (pMem) LooksMenuUtils::ExitConfirmCallback() : nullptr;
            DAT_1458d0ae8->Create("", "$Confirm character", pCallback, static_cast<WARNING_TYPES>(0x1A), "$OK", "$CANCEL", nullptr, nullptr, false);
            aParams.pRetVal->SetBoolean(true);
        } else {
            aParams.pRetVal->SetBoolean(false);
        }
        break;
    }
    case 1: {
        if (DAT_145a67420[0] != nullptr && DAT_145a67420[1] != nullptr) {
            bool bdoNotInterrupt = false;
            DAT_145aa4388->AnimGraphHolder.GetAnimationVariableBool(DAT_145a674e0, bdoNotInterrupt);
            DAT_145a67434 = 0.0f;
            DAT_145a67438 = 0.0f;
            UpdateLookTarget();
            if (!faceGenLoadPending && !bdoNotInterrupt) {
                uint32_t prevChar = DAT_145a67440;
                if (DAT_145a67420[prevChar] != nullptr && DAT_145a67420[prevChar]->GetTargetActor().pCurrentProcess != nullptr) {
                    DAT_145a67420[prevChar]->GetTargetActor().pCurrentProcess->ClearProcedureHeadTrackTarget(&DAT_145a67420[prevChar]->GetTargetActor(), false);
                    DAT_145a67420[DAT_145a67440]->GetTargetActor().AnimGraphHolder.SetGraphVariable(DAT_145a674f0, fLookAtOnGain);
                    prevChar = DAT_145a67440;
                }
                DAT_145a67440 = (prevChar == 0) ? 1u : 0u;
                if (DAT_145a67420[0] != nullptr && DAT_145a67420[0]->GetTargetActor().pCurrentProcess != nullptr) {
                    TESIdleForm* pIdle = (DAT_145a67440 == 0) ? FUN_140802e10() : FUN_140802df0();
                    DAT_145a67420[0]->GetTargetActor().pCurrentProcess->SetupSpecialIdle(*DAT_145aa4388, static_cast<DEFAULT_OBJECT>(0x35), pIdle, false, nullptr);
                    DAT_145a67420[DAT_145a67440]->GetTargetActor().AnimGraphHolder.GetAnimationVariableFloat(DAT_145a674f0, fLookAtOnGain);
                    DAT_145a67420[DAT_145a67440]->GetTargetActor().AnimGraphHolder.SetGraphVariable(DAT_145a674f0, fLooksMenuLookAtHeadOnGain.uValue.f);
                }
                MenuObj.SetMember("currentActor", Scaleform::GFx::Value(DAT_145a67440));
                MenuObj.SetMember("isFemale", Scaleform::GFx::Value(DAT_145a67440 == 1));
                uint32_t presetCount = DAT_145a67420[DAT_145a67440]->pCharacterPresetsA ? DAT_145a67420[DAT_145a67440]->pCharacterPresetsA->size : 0;
                MenuObj.SetMember("characterPresetCount", Scaleform::GFx::Value(presetCount));
                if (spLookTarget.m_pObject != nullptr && DAT_145a67420[DAT_145a67440] != nullptr && DAT_145a67420[DAT_145a67440]->GetTargetActor().pCurrentProcess != nullptr) {
                    DAT_145a67420[DAT_145a67440]->GetTargetActor().pCurrentProcess->SetProcedureHeadTrackTarget(&DAT_145a67420[DAT_145a67440]->GetTargetActor(), spLookTarget.m_pObject);
                }
                if (DAT_145a67420[prevChar]->GetTargetActor().pCurrentProcess != nullptr) {
                    DAT_145a67420[prevChar]->GetTargetActor().pCurrentProcess->SetProcedureHeadTrackTarget(&DAT_145a67420[prevChar]->GetTargetActor(), spMirrorTarget.m_pObject);
                }
                Scaleform::GFx::Value dirty;
                MenuObj.GetMember("dirty", &dirty);
                DirtyA[prevChar] = dirty.GetBool();
                MenuObj.SetMember("dirty", Scaleform::GFx::Value(DirtyA[DAT_145a67440]));
                DAT_145a67420[prevChar]->UnloadAllPresetTextures();
                DAT_145a67420[DAT_145a67440]->PreLoadAllPresetTextures();
                if (DAT_145a67440 == 1 && DAT_145a67410 != nullptr) {
                    Actor* pSpouse = DAT_145a67410->AsActor();
                    if (pSpouse != nullptr && DAT_145a67420[0] != nullptr && DAT_145a67420[1] != nullptr) {
                        DAT_145a67420[0]->CopyToActor(*pSpouse);
                        NiPoint2 weight2;
                        BGSChargenUtils::ConvertWeightToTriangleCoord(weight2, DAT_145a67420[0]->GetWeight());
                        float morphOffset = BGSChargenUtils::GetBodyMorphOffsetFromTriangleCoord(weight2);
                        pSpouse->AnimGraphHolder.SetGraphVariable(DAT_1458d5028, morphOffset);
                        pSpouse->Reset3D(true, 0, true, 0);
                    }
                }
            }
        }
        break;
    }
    case 2: {
        if (!faceGenLoadPending) {
            BGSChargenUtils* pChargen = DAT_145a67420[DAT_145a67440];
            uint32_t presetCount = pChargen->pCharacterPresetsA ? pChargen->pCharacterPresetsA->size : 0;
            uint32_t newPreset = pChargen->uiLastCharacterPreset;
            uint32_t oldPreset = newPreset;
            if (aParams.pArgs[0].GetBool()) {
                if (newPreset != 0) {
                    --newPreset;
                } else {
                    newPreset = presetCount - 1;
                }
            } else {
                if (newPreset < presetCount - 1) {
                    ++newPreset;
                } else {
                    newPreset = 0;
                }
            }
            if (oldPreset != newPreset) {
                Scaleform::GFx::Value dirty;
                MenuObj.GetMember("dirty", &dirty);
                if (dirty.GetBool()) {
                    void* pMem = AllocateDefaultAlignedBytes(sizeof(LooksMenuUtils::ChangePresetConfirmCallback));
                    LooksMenuUtils::ChangePresetConfirmCallback* pCallback = pMem ? new (pMem) LooksMenuUtils::ChangePresetConfirmCallback(*this, newPreset) : nullptr;
                    DAT_1458d0ae8->Create("", "$Confirm change preset", pCallback, static_cast<WARNING_TYPES>(0x1A), "$OK", "$CANCEL", nullptr, nullptr, false);
                } else {
                    CommitCharacterPresetChange(newPreset);
                }
            }
        }
        break;
    }
    case 9: {
        aParams.pRetVal->SetUInt(DAT_145a67420[DAT_145a67440]->uiLastCharacterPreset);
        break;
    }
    case 3: {
        TESObjectREFR* pRef = (DAT_145a67440 == 0) ? DAT_145a67400 : DAT_145a67408;
        BSFaceGenUtils::AddBoneTint(pRef, aParams.pArgs[0].GetInt());
        break;
    }
    case 4: {
        TESObjectREFR* pRef = (DAT_145a67440 == 0) ? DAT_145a67400 : DAT_145a67408;
        BSFaceGenUtils::AddBoneTint(pRef, 0x7FFFFFFF);
        break;
    }
    case 5: {
        DAT_145a67420[DAT_145a67440]->SetFacialBoneRegionValue(
            aParams.pArgs[0].GetUInt(),
            static_cast<BGSCharacterMorph::Axis>(aParams.pArgs[1].GetInt()),
            static_cast<float>(aParams.pArgs[2].GetNumber()));
        break;
    }
    case 6: {
        DAT_145a67420[DAT_145a67440]->SetFacialBoneRegionSliderValue(
            aParams.pArgs[0].GetUInt(),
            static_cast<BGSCharacterMorph::Axis>(aParams.pArgs[1].GetInt()),
            static_cast<float>(aParams.pArgs[2].GetNumber()));
        break;
    }
    case 7: {
        uint32_t groupIndex = DAT_145a67420[DAT_145a67440]->GetFacePartCustomizationGroupIndexFromBoneRegion(uiCurrentRegionID);
        if (groupIndex != 0xFFFFFFFFu) {
            for (uint32_t i = 0; i < DAT_145a67420[DAT_145a67440]->GetFacePartCustomizationEntryCount(groupIndex); ++i) {
                float val = (i == aParams.pArgs[1].GetUInt()) ? 1.0f : 0.0f;
                DAT_145a67420[DAT_145a67440]->SetFacePartCustomizationEntryValue(groupIndex, i, val);
            }
        }
        DAT_145a67420[DAT_145a67440]->SetFacialMorphPresetValue(aParams.pArgs[0].GetUInt(), aParams.pArgs[1].GetUInt(), 1.0f);
        break;
    }
    case 8: {
        ChangePresetIntensity(uiCurrentRegionID, static_cast<float>(aParams.pArgs[0].GetNumber()));
        break;
    }
    case 15:
    case 16: {
        BGSHeadPart::HeadPartType partType = (funcID == 16) ? BGSHeadPart::kHair : BGSHeadPart::kFacialHair;
        aParams.pRetVal->SetBoolean(ChangeHeadPart(partType, aParams.pArgs[0].GetUInt()));
        break;
    }
    case 17: {
        uint32_t curIdx = DAT_145a67420[DAT_145a67440]->GetHairColorIndex();
        uint32_t newIdx = aParams.pArgs[0].GetUInt();
        if (curIdx != 0xFFFFFFFFu) {
            if (newIdx != curIdx) {
                uint32_t slot = (QueuedSave.Type != BGSChargenUtils::kNone) ? 1u : 0u;
                if (!faceGenLoadPending && slot == 0) {
                    DAT_145a67420[DAT_145a67440]->SetHairColor(newIdx);
                } else {
                    QueuedHairColorChange[slot] = newIdx;
                }
            }
            aParams.pRetVal->SetBoolean(newIdx != curIdx);
        }
        break;
    }
    case 18: {
        bool isEyes = (DAT_145a67420[DAT_145a67440]->GetHeadPartTypeFromFacialRegion(uiCurrentRegionID) == BGSHeadPart::kEyes);
        if (DAT_145a67444 != 3 && !isEyes) {
            uint32_t curIdx = DAT_145a67420[DAT_145a67440]->GetSkinToneColorIndex();
            uint32_t newIdx = aParams.pArgs[0].GetUInt();
            if (newIdx != curIdx) {
                uint32_t slot = (QueuedSave.Type != BGSChargenUtils::kNone) ? 1u : 0u;
                if (!faceGenLoadPending && slot == 0) {
                    DAT_145a67420[DAT_145a67440]->SetSkinToneColorIndex(newIdx);
                } else {
                    QueuedSkinColorChange[slot] = newIdx;
                }
            }
            aParams.pRetVal->SetBoolean(newIdx != curIdx);
        } else {
            uint32_t newIdx = aParams.pArgs[0].GetUInt();
            uint32_t slot = (QueuedSave.Type != BGSChargenUtils::kNone) ? 1u : 0u;
            if (!faceGenLoadPending && slot == 0) {
                aParams.pRetVal->SetBoolean(ChangeHeadPart(BGSHeadPart::kEyes, newIdx));
            } else {
                QueuedEyeColorChange[slot] = newIdx;
            }
        }
        break;
    }
    case 10: {
        DAT_145a675a0->SendEvent(LooksMenuEvent::kStartBodyEdit);
        if (DAT_145a67430 == 0) {
            if (DAT_145a67420[DAT_145a67440] != nullptr && DAT_145a67420[DAT_145a67440]->GetTargetActor().pCurrentProcess != nullptr) {
                DAT_145a67420[DAT_145a67440]->GetTargetActor().pCurrentProcess->ClearProcedureHeadTrackTarget(&DAT_145a67420[DAT_145a67440]->GetTargetActor(), true);
                DAT_145a67420[DAT_145a67440]->GetTargetActor().TurnOffHeadtracking();
            }
        }
        DAT_145a5d210 = false;
        DAT_145a67434 = 0.0f;
        DAT_145a67438 = 0.0f;
        UpdateLookTarget();
        DAT_145a67400->AsActor()->AnimGraphHolder.SetGraphVariable(DAT_145a674e8, 0.5f);
        bool bdontInterrupt = false;
        DAT_145aa4388->AnimGraphHolder.GetAnimationVariableBool(DAT_145a674e0, bdontInterrupt);
        TESIdleForm* pIdle = nullptr;
        if (!bdontInterrupt && DAT_145aa4388->pCurrentProcess != nullptr) {
            switch (DAT_145a67430) {
            case 0:
            case 1:
                pIdle = (DAT_145a67420[DAT_145a67440]->GetTargetActor().GetSex() == static_cast<SEX>(0)) ? FUN_140802e50() : FUN_140802e30();
                break;
            case 3:
                pIdle = FUN_140802e70();
                break;
            }
            if (pIdle != nullptr) {
                DAT_145aa4388->pCurrentProcess->SetupSpecialIdle(*DAT_145aa4388, static_cast<DEFAULT_OBJECT>(0x35), pIdle, true, nullptr);
                NiPoint2 currLoc;
                BGSChargenUtils::ConvertWeightToTriangleCoord(currLoc, DAT_145a67420[DAT_145a67440]->GetWeight());
                Scaleform::GFx::Value args[2] = {
                    Scaleform::GFx::Value(static_cast<double>(currLoc.x)),
                    Scaleform::GFx::Value(static_cast<double>(currLoc.y))
                };
                MenuObj.Invoke("SetWeightPoint", nullptr, args, 2);
            }
        }
        aParams.pRetVal->SetBoolean(pIdle != nullptr);
        break;
    }
    case 11: {
        DAT_145a675a0->SendEvent(LooksMenuEvent::kEndBodyEdit);
        if (DAT_145a67430 == 0) {
            QueueHeadtracking = true;
        }
        bool bdontInterrupt = false;
        DAT_145aa4388->AnimGraphHolder.GetAnimationVariableBool(DAT_145a674e0, bdontInterrupt);
        TESIdleForm* pIdle = nullptr;
        if (!bdontInterrupt && DAT_145aa4388->pCurrentProcess != nullptr) {
            switch (DAT_145a67430) {
            case 0:
            case 1:
                pIdle = (DAT_145a67420[DAT_145a67440]->GetTargetActor().GetSex() == static_cast<SEX>(0)) ? FUN_140802e10() : FUN_140802df0();
                break;
            case 3:
                pIdle = FUN_140802e90();
                break;
            }
            if (pIdle != nullptr) {
                DAT_145aa4388->pCurrentProcess->SetupSpecialIdle(*DAT_145aa4388, static_cast<DEFAULT_OBJECT>(0x35), pIdle, true, nullptr);
            }
            aParams.pRetVal->SetBoolean(true);
        } else {
            aParams.pRetVal->SetBoolean(false);
        }
        aParams.pRetVal->SetBoolean(pIdle != nullptr);
        break;
    }
    case 12: {
        InputRepeatHandler.SetSculptMode(aParams.pArgs[0].GetBool());
        break;
    }
    case 13: {
        InputRepeatHandler.SetFeatureMode(aParams.pArgs[0].GetBool());
        break;
    }
    case 14: {
        InputRepeatHandler.SetBumpersRepeat(aParams.pArgs[0].GetBool());
        break;
    }
    case 19: {
        switch (aParams.pArgs[0].GetInt()) {
        case 0:
            aParams.pRetVal->SetUInt(DAT_145a67420[DAT_145a67440]->HeadPartsA[BGSHeadPart::kHair].size);
            break;
        case 2:
            aParams.pRetVal->SetUInt(DAT_145a67420[DAT_145a67440]->HeadPartsA[BGSHeadPart::kFacialHair].size);
            break;
        case 1:
            aParams.pRetVal->SetUInt(DAT_145a67420[DAT_145a67440]->HairColorsA.size);
            break;
        case 5: {
            bool isEyes = (DAT_145a67420[DAT_145a67440]->GetHeadPartTypeFromFacialRegion(uiCurrentRegionID) == BGSHeadPart::kEyes);
            if (DAT_145a67444 != 3 && !isEyes) {
                aParams.pRetVal->SetUInt(DAT_145a67420[DAT_145a67440]->GetSkinToneColorCount());
            } else {
                aParams.pRetVal->SetUInt(DAT_145a67420[DAT_145a67440]->HeadPartsA[BGSHeadPart::kEyes].size);
            }
            break;
        }
        case 3:
            aParams.pRetVal->SetUInt(DAT_145a67420[DAT_145a67440]->HeadPartsA[BGSHeadPart::kEyes].size);
            break;
        case 4: {
            uint32_t groupIdx = aParams.pArgs[1].GetUInt();
            aParams.pRetVal->SetUInt(
                (groupIdx == 0xFFFFFFFFu)
                    ? DAT_145a67420[DAT_145a67440]->GetFaceExtraGroupCount()
                    : DAT_145a67420[DAT_145a67440]->GetFaceExtraCount(groupIdx));
            break;
        }
        }
        break;
    }
    case 20: {
        switch (aParams.pArgs[0].GetUInt()) {
        case 0:
            aParams.pRetVal->SetUInt(DAT_145a67420[DAT_145a67440]->GetHeadPartIndex(BGSHeadPart::kHair));
            break;
        case 1: {
            uint32_t idx = DAT_145a67420[DAT_145a67440]->GetHairColorIndex();
            uint32_t maxIdx = DAT_145a67420[DAT_145a67440]->HairColorsA.size - 1;
            if (idx > maxIdx) {
                idx = maxIdx;
            }
            aParams.pRetVal->SetUInt(idx);
            break;
        }
        case 2:
            aParams.pRetVal->SetUInt(DAT_145a67420[DAT_145a67440]->GetHeadPartIndex(BGSHeadPart::kFacialHair));
            break;
        case 3:
            aParams.pRetVal->SetUInt(DAT_145a67420[DAT_145a67440]->GetHeadPartIndex(BGSHeadPart::kEyes));
            break;
        case 5: {
            bool isEyes = (DAT_145a67420[DAT_145a67440]->GetHeadPartTypeFromFacialRegion(uiCurrentRegionID) == BGSHeadPart::kEyes);
            if (DAT_145a67444 != 3 && !isEyes) {
                aParams.pRetVal->SetUInt(DAT_145a67420[DAT_145a67440]->GetSkinToneColorIndex());
            } else {
                aParams.pRetVal->SetUInt(DAT_145a67420[DAT_145a67440]->GetHeadPartIndex(BGSHeadPart::kEyes));
            }
            break;
        }
        }
        break;
    }
    case 21: {
        if (DAT_145a675a0 != nullptr) {
            DAT_145a675a0->SendEvent(static_cast<LooksMenuEvent::EventType>(aParams.pArgs[0].GetInt()));
        }
        break;
    }
    case 22: {
        if (static_cast<uint32_t>(DAT_145a67430) <= 2) {
            if (aParams.pArgs[0].GetBool()) {
                TESObjectREFR* pRef = (DAT_145a67440 == 0) ? DAT_145a67400 : DAT_145a67408;
                BSFaceGenUtils::AddBoneTint(pRef, 0x7FFFFFFF);
                BSFaceGenUtils::HighlightHair(&DAT_145a67420[DAT_145a67440]->GetTargetActor());
                DAT_145a6743c = true;
            } else {
                BSFaceGenUtils::RemoveHairHighlight(&DAT_145a67420[DAT_145a67440]->GetTargetActor());
                DAT_145a6743c = false;
            }
        }
        break;
    }
    case 23: {
        BGSChargenUtils::UndoType undoType = static_cast<BGSChargenUtils::UndoType>(aParams.pArgs[0].GetInt());
        uint32_t targetRegion = 0xFFFFFFFFu;
        if (aParams.ArgCount > 1) {
            targetRegion = aParams.pArgs[1].GetUInt();
        }
        if (undoType == static_cast<BGSChargenUtils::UndoType>(7)) {
            if (DAT_145a67420[DAT_145a67440]->GetFacePartCustomizationGroupIndexFromBoneRegion(uiCurrentRegionID) != 0xFFFFFFFFu) {
                undoType = static_cast<BGSChargenUtils::UndoType>(5);
            }
        }
        DAT_145a67420[DAT_145a67440]->CreateUndoPoint(undoType, targetRegion);
        DAT_145a67420[DAT_145a67440]->CreateSavePoint(undoType, targetRegion);
        break;
    }
    case 24: {
        DAT_145a67420[DAT_145a67440]->Undo();
        break;
    }
    case 25: {
        BGSChargenUtils::UndoType undoType = static_cast<BGSChargenUtils::UndoType>(aParams.pArgs[0].GetInt());
        uint32_t targetRegion = 0xFFFFFFFFu;
        if (aParams.ArgCount > 1) {
            targetRegion = aParams.pArgs[1].GetUInt();
        }
        if (DAT_145a67420[DAT_145a67440]->GetTargetActor().pCurrentProcess->QFaceGenLoadPending()) {
            if (QueuedSave.Type != BGSChargenUtils::kNone) {
                QueuedPresetIntensityChange[0] = QueuedPresetIntensityChange[1];
                QueuedHeadPartChange[1].CopyTo(QueuedHeadPartChange[0]);
                QueuedEyeColorChange[0] = QueuedEyeColorChange[1];
                QueuedHairColorChange[0] = QueuedHairColorChange[1];
                QueuedSkinColorChange[0] = QueuedSkinColorChange[1];
            } else {
                QueuedSave.Type = undoType;
                QueuedSave.Region = targetRegion;
                QueuedPresetIntensityChange[1] = QueuedPresetIntensityChange[0];
                QueuedHeadPartChange[0].CopyTo(QueuedHeadPartChange[1]);
                QueuedEyeColorChange[1] = QueuedEyeColorChange[0];
                QueuedHairColorChange[1] = QueuedHairColorChange[0];
                QueuedSkinColorChange[1] = QueuedSkinColorChange[0];
            }
        } else {
            DAT_145a67420[DAT_145a67440]->CreateSavePoint(undoType, targetRegion);
        }
        break;
    }
    case 26: {
        if (QueuedSave.Type == BGSChargenUtils::kNone) {
            DAT_145a67420[DAT_145a67440]->Load();
        }
        QueuedSave.Type = BGSChargenUtils::kNone;
        break;
    }
    case 27: {
        uint32_t groupIdx = aParams.pArgs[0].GetUInt();
        uint32_t entryIdx = aParams.pArgs[1].GetUInt();
        bool includeTemp = false;
        if (aParams.ArgCount == 3) {
            includeTemp = aParams.pArgs[2].GetBool();
        }
        aParams.pRetVal->SetNumber(DAT_145a67420[DAT_145a67440]->GetFaceExtraIntensity(
            groupIdx,
            entryIdx,
            includeTemp));
        break;
    }
    case 28: {
        float intensity = static_cast<float>(aParams.pArgs[2].GetNumber());
        bool temporary = (aParams.ArgCount == 4) ? aParams.pArgs[3].GetBool() : false;
        DAT_145a67420[DAT_145a67440]->SetFaceExtraIntensity(
            aParams.pArgs[0].GetUInt(),
            aParams.pArgs[1].GetUInt(),
            intensity,
            temporary);
        break;
    }
    case 29: {
        aParams.pRetVal->SetNumber(DAT_145a67420[DAT_145a67440]->GetFaceExtraColorCount(
            aParams.pArgs[0].GetUInt(),
            aParams.pArgs[1].GetUInt()));
        break;
    }
    case 30: {
        aParams.pRetVal->SetUInt(DAT_145a67420[DAT_145a67440]->GetFaceExtraColorIndex(
            aParams.pArgs[0].GetUInt(),
            aParams.pArgs[1].GetUInt()));
        break;
    }
    case 31: {
        DAT_145a67420[DAT_145a67440]->SetFaceExtraColorIndex(
            aParams.pArgs[0].GetUInt(),
            aParams.pArgs[1].GetUInt(),
            aParams.pArgs[2].GetUInt());
        break;
    }
    case 32: {
        DAT_145a67420[DAT_145a67440]->ClearFaceExtras();
        break;
    }
    case 33: {
        DAT_145a67420[DAT_145a67440]->RemoveTemporaryFaceExtra(aParams.pArgs[0].GetUInt());
        break;
    }
    case 34: {
        aParams.pRetVal->SetBoolean(DAT_145a67420[DAT_145a67440]->GetHasFaceExtrasApplied());
        break;
    }
    case 35: {
        uint32_t selectedIndex = 0xFFFFFFFFu;
        int32_t featureType = aParams.pArgs[1].GetInt();
        Scaleform::GFx::Value newItemObj;
        Scaleform::GFx::Value tempVal;
        AddListEntryFunctor addListEntry(this, newItemObj, tempVal, aParams.pArgs[0]);
        aParams.pArgs[0].ClearElements();
        switch (featureType) {
        case 0: {
            uint32_t count = DAT_145a67420[DAT_145a67440]->HeadPartsA[BGSHeadPart::kHair].size;
            selectedIndex = DAT_145a67420[DAT_145a67440]->GetHeadPartIndex(BGSHeadPart::kHair);
            for (uint32_t i = 0; i < count; ++i) {
                BGSHeadPart* pPart = DAT_145a67420[DAT_145a67440]->GetHeadPart(BGSHeadPart::kHair, i);
                FUN_140b42e70(&addListEntry, pPart->GetFullName(), i == selectedIndex);
            }
            break;
        }
        case 1: {
            uint32_t count = DAT_145a67420[DAT_145a67440]->HairColorsA.size;
            selectedIndex = DAT_145a67420[DAT_145a67440]->GetHairColorIndex();
            for (uint32_t i = 0; i < count; ++i) {
                BGSColorForm* pColor = DAT_145a67420[DAT_145a67440]->GetHairColor(i);
                FUN_140b42e70(&addListEntry, pColor->GetFullName(), i == selectedIndex);
            }
            break;
        }
        case 2: {
            uint32_t count = DAT_145a67420[DAT_145a67440]->HeadPartsA[BGSHeadPart::kFacialHair].size;
            selectedIndex = DAT_145a67420[DAT_145a67440]->GetHeadPartIndex(BGSHeadPart::kFacialHair);
            for (uint32_t i = 0; i < count; ++i) {
                BGSHeadPart* pPart = DAT_145a67420[DAT_145a67440]->GetHeadPart(BGSHeadPart::kFacialHair, i);
                const char* pName = pPart ? pPart->GetFullName() : "$None";
                FUN_140b42e70(&addListEntry, pName, i == selectedIndex);
            }
            break;
        }
        case 3: {
            uint32_t count = DAT_145a67420[DAT_145a67440]->HeadPartsA[BGSHeadPart::kEyes].size;
            selectedIndex = DAT_145a67420[DAT_145a67440]->GetHeadPartIndex(BGSHeadPart::kEyes);
            for (uint32_t i = 0; i < count; ++i) {
                BGSHeadPart* pPart = DAT_145a67420[DAT_145a67440]->GetHeadPart(BGSHeadPart::kEyes, i);
                FUN_140b42e70(&addListEntry, pPart->GetFullName(), i == selectedIndex);
            }
            break;
        }
        case 4: {
            uint32_t groupIdx = aParams.pArgs[2].GetUInt();
            if (groupIdx == 0xFFFFFFFFu) {
                uint32_t count = DAT_145a67420[DAT_145a67440]->GetFaceExtraGroupCount();
                for (uint32_t i = 0; i < count; ++i) {
                    FUN_140b42e70(&addListEntry, DAT_145a67420[DAT_145a67440]->GetFaceExtraGroupName(i), false);
                }
            } else {
                uint32_t count = DAT_145a67420[DAT_145a67440]->GetFaceExtraCount(groupIdx);
                for (uint32_t i = 0; i < count; ++i) {
                    bool applied = DAT_145a67420[DAT_145a67440]->GetFaceExtraIntensity(groupIdx, i, false) > 0.0f;
                    FUN_140b42e70(&addListEntry, DAT_145a67420[DAT_145a67440]->GetFaceExtraName(groupIdx, i), applied);
                }
            }
            break;
        }
        case 5: {
            uint32_t count = DAT_145a67420[DAT_145a67440]->GetSkinToneColorCount();
            selectedIndex = DAT_145a67420[DAT_145a67440]->GetSkinToneColorIndex();
            for (uint32_t i = 0; i < count; ++i) {
                BGSColorForm* pColor = DAT_145a67420[DAT_145a67440]->GetSkinToneColor(i);
                bool applied = (i == selectedIndex);
                FUN_140b42e70(&addListEntry, pColor->GetFullName(), applied);
            }
            break;
        }
        case 6: {
            uint32_t regionID = (aParams.ArgCount == 3) ? aParams.pArgs[2].GetUInt() : 0xFFFFFFFFu;
            if (regionID < 0xFFFFFFFFu) {
                if (DAT_145a67420[DAT_145a67440]->GetMorphGroupFromBoneRegion(regionID) != nullptr) {
                    uint32_t count = DAT_145a67420[DAT_145a67440]->GetFacialMorphPresetCount(regionID);
                    DAT_145a67420[DAT_145a67440]->GetFacialMorphPresetValue(regionID, selectedIndex);
                    for (uint32_t i = 0; i < count; ++i) {
                        const char* pName = DAT_145a67420[DAT_145a67440]->GetFacialMorphPresetName(regionID, i);
                        FUN_140b42e70(&addListEntry, pName ? pName : "$Default", i == selectedIndex);
                    }
                } else {
                    uint32_t groupIdx = DAT_145a67420[DAT_145a67440]->GetFacePartCustomizationGroupIndexFromBoneRegion(regionID);
                    if (groupIdx < 0xFFFFFFFFu) {
                        uint32_t count = DAT_145a67420[DAT_145a67440]->GetFacePartCustomizationEntryCount(groupIdx);
                        selectedIndex = DAT_145a67420[DAT_145a67440]->GetActiveFacePartCustomizationEntry(groupIdx);
                        for (uint32_t i = 0; i < count; ++i) {
                            if (selectedIndex == 0xFFFFFFFFu) {
                                if (DAT_145a67420[DAT_145a67440]->GetFacePartCustomizationEntryValue(groupIdx, i) > 0.0f) {
                                    selectedIndex = i;
                                }
                            }
                            bool applied = (i == selectedIndex);
                            FUN_140b42e70(&addListEntry, DAT_145a67420[DAT_145a67440]->GetFacePartCustomizationEntryName(groupIdx, i), applied);
                        }
                    }
                }
            }
            break;
        }
        }
        aParams.pRetVal->SetUInt(selectedIndex);
        break;
    }
    case 36: {
        aParams.pRetVal->SetString(DAT_145a67420[DAT_145a67440]->GetFaceExtraGroupName(aParams.pArgs[0].GetUInt()));
        break;
    }
    case 37: {
        TESObjectREFR* pRef = (DAT_145a67440 == 0) ? DAT_145a67400 : DAT_145a67408;
        BSFaceGenUtils::AddBoneTint(pRef, 0x7FFFFFFF);
        DAT_145a67458 = 0;
        uiLastRegionID = 0xFFFFFFFFu;
        DAT_145ac64f0->QueueLooksMenuPick();
        DAT_1458d0898->TutorialSource.Notify(TutorialEvent(BSFixedString("LooksMenuFaceModeEntered"), nullptr));
        break;
    }
    case 38: {
        NiPoint2 curLoc(
            static_cast<float>(aParams.pArgs[0].GetNumber()),
            static_cast<float>(aParams.pArgs[1].GetNumber()));
        ComputeWeightPoint(curLoc);
        break;
    }
    }
}
}   // namespace f4m_140b3f2c0
