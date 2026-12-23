// src/f4staging/f4blk_140b30000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <memory>
#include <new>
#include <string.h>
#include <intrin.h>

// @f4 0x140b3c330
#pragma push_macro("NEW_APPEARANCE_EDITOR")
namespace f4m_140b3c330 {
class BGSChargenUtils;
class BSGFxShaderFXTarget {
public:
    virtual ~BSGFxShaderFXTarget();
};
class BSInputDeviceManager;
class BSInputEnableManager;
class BSKeyboardDevice;
class BSScaleformManager;
class ControlMap;
class HUDModeType;
class InputEvent;
class TESNPC;
class UIMessage;
enum HUDColorTypes { HUDColorTypes_0 = 0 };
struct ChargenCharacterUpdateEvent;

namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };
    union ValueUnion {
        double NValue;
        unsigned int UIValue;
        bool BValue;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(0) {}
    Value(bool v) : pObjectInterface(0), Type(2) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(4) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(5) { mValue.NValue = v; }
    ~Value()
    {
        if (IsManaged()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = 0;
    }
    bool IsManaged() const { return (Type >> 6) & 1; }
    bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
    void SetNumber(double v)
    {
        if (IsManaged()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = 5;
        mValue.NValue = v;
    }
    double GetNumber() const { return mValue.NValue; }
    bool SetMember(const char* name, const Value& val) { return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject()); }
    bool GetMember(const char* name, Value* pval) const { return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject()); }
    bool Invoke(const char* name, Value* presult, const Value* pargs, unsigned __int64 nargs)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;   // 0x0
    unsigned int Type;                   // 0x8
    ValueUnion mValue;                   // 0x10
    unsigned __int64 DataAux;            // 0x18
};
}
}

// GameMenuBase's BSTArray<BSGFxShaderFXTarget*>: the kit header holds the array's base types only, so the Add the game
// inlines is written here over them (the kit forward-declares BSTArray with two parameters, hence the other name).
template <class T> class MenuArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const T& arItem)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        const uint32_t uiIndex = AddUninitialized(functor, capacity, sizeof(T));
        new (static_cast<T*>(data) + uiIndex) T(arItem);
    }
};

class SWFToCodeFunctionHandler {
    unsigned int refs;

public:
    virtual ~SWFToCodeFunctionHandler();
};
class BSInputEventUser {
    bool enabled;

public:
    virtual bool ShouldHandleEvent(const InputEvent*);
    virtual ~BSInputEventUser();
};
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Scaleform::GFx::Value menuObj;   // 0x20
    void* uiMovie;                   // 0x40
    char menuState[0x10];
    unsigned int menuFlags;          // 0x58
    char inputState[0x14];
};
class GameMenuBase : public IMenu {
public:
    MenuArray<BSGFxShaderFXTarget*> shaderFXObjects;       // 0x70
    std::unique_ptr<BSGFxShaderFXTarget> filterHolder;    // 0x88
    char menuData[0x50];

protected:
    GameMenuBase();
    void SetUpButtonBar(BSGFxShaderFXTarget& arParentObject, const char* apButtonBarPath, HUDColorTypes aeColorType);
    virtual ~GameMenuBase();
};
class LooksInputRepeatHandler : public BSInputEventUser {
public:
    LooksInputRepeatHandler();
    virtual bool ShouldHandleEvent(const InputEvent*);
    char repeatData[0x38];
};
class BSInputEnableLayer {
public:
    unsigned int uiLayerID;
};
// BSTSmartPointer and NiPointer in the PDB; the kit forward-declares both with its own parameter lists, so the two
// members this constructor touches are modelled under other names (same layout: one pointer).
template <class T> class BSTSmartPointerView {
public:
    BSTSmartPointerView() : pObject(0) {}
    T* operator->() const { return pObject; }
    T* pObject;
};
template <class T> class NiPointerView {
public:
    NiPointerView() : pObject(0) {}
    NiPointerView& operator=(T* apObject)
    {
        if (pObject != apObject) {
            T* pOld = pObject;
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
};
// BSResource::RHandleType<...> in the PDB (one entry pointer)
struct TextureHandle {
    TextureHandle() : pEntry(0) {}
    void* pEntry;
};
extern const unsigned int DAT_14377e3f4;   // the scatter table's end-of-list sentinel
// BSTHashMap<BGSHeadPart::HeadPartType, unsigned int> in the PDB (0x30 bytes): only the fields its inlined constructor
// stores are named; the table is a sub-object with its own constructor because the listing stores the entries pointer
// before the sentinel in the first map.
struct HeadPartTable {
    HeadPartTable() : uiSize(0), uiFree(0), uiGood(0), pEOL(&DAT_14377e3f4), pEntries(0) {}
    unsigned int pad08;
    unsigned int uiSize;       // 0x0c
    unsigned int uiFree;       // 0x10
    unsigned int uiGood;       // 0x14
    const void* pEOL;          // 0x18
    unsigned __int64 pad20;
    void* pEntries;            // 0x28
};
struct HeadPartChangeMap {
    unsigned __int64 pad00;
    HeadPartTable table;
};

// The kit's TESObjectREFR and Actor carry no virtual list: the slots called here, as views of the vtables.
struct RefrVirtuals {
    void* slots000[0x74];
    void (*Slot74)(Actor*, int, bool);                 // +0x3a0
    void* slots3a8[0x35];
    void (*SlotAA)(TESObjectREFR*, void*);             // +0x550
};
// GetGraphVariableImpl(const BSFixedString&, float&) is private in the kit class: called through a view of its slot.
struct AnimGraphVirtuals {
    void* slots00[0x13];
    bool (*GetGraphVariableImplFloat)(const IAnimationGraphManagerHolder*, const BSFixedString&, float&);   // +0x98
};
struct KeyboardVirtuals {
    void* slots00[7];
    void (*Slot07)(BSKeyboardDevice*, float, float, bool);   // +0x38
};
class BSKeyboardDevice {
public:
    KeyboardVirtuals* pVirtuals;
};
class MotionBlurEffect;
struct MotionBlurVirtuals {
    void* slots00[8];
    bool (*IsActive)(MotionBlurEffect*);               // +0x40
};
class MotionBlurEffect {
public:
    MotionBlurVirtuals* pVirtuals;
    bool bEnabled;   // 0x8
};
struct ImageSpaceEffects {
    char pad[0x50];
    MotionBlurEffect* pMotionBlur;
};
struct ImageSpaceManagerData {
    char pad[0x18];
    ImageSpaceEffects* pEffects;
};
struct HeadPartIDs {
    char pad[0x1b0];
    unsigned int uiSecond;   // 0x1b0
    unsigned int uiFirst;    // 0x1b4
};
struct TESNPCView {
    char pad[0x1b8];
    HeadPartIDs* pIDs;   // 0x1b8
};
struct MenuCursorView {
    char pad[0x4c];
    float fValue;   // 0x4c
};
struct CameraNodeView {
    char pad[0xa0];
    NiPoint3 kWorldTranslate;   // 0xa0
};
struct CameraView {
    char pad[0x140];
    CameraNodeView* pNode;   // 0x140
};
// NiPoint2 in the PDB (two floats); the kit has no NiPoint2 header
struct Point2 {
    Point2(float afX, float afY) : x(afX), y(afY) {}
    float x, y;
};
class BGSChargenUtils {
public:
    Actor* GetActor() const { return pActor; }
    char eventSource[0x58];
    Actor* pActor;   // 0x58
};

extern void FUN_142861dc0();
extern void FUN_1409ffd90();
extern void FUN_141b285a0(ControlMap* self, int aeNewActiveContext);
extern bool FUN_142110ad0(BSScaleformManager* self, IMenu& arMenu, void* aspMovie, const char* apMenuName, const char* apMenuObjPath, int aeScaleMode, float afBackgroundAlpha);
extern void FUN_140b43cc0(void* arPointer, void* arParam1, const void* arParam2);
extern const HUDModeType& FUN_140a502c0();
extern void FUN_140ae1ff0(const HUDModeType& arHUDMode);
// constructors the kit classes do not declare, called on the allocated block
extern BGSChargenUtils* FUN_140caaf70(void* apMem, Actor* apActor, bool abValue);
extern TESObjectREFR* FUN_1403eb590(void* apMem);
extern void FUN_140cab620(BGSChargenUtils* self, TESObjectREFR* apVendor, int aMode);
extern void FUN_140cac810(BGSChargenUtils* self);
extern int FUN_140d74610(const Actor* self);
extern int FUN_141c96040(const char* apNameText, void* aResult, bool abAllowSearch, bool abIsCubeMap, unsigned int auiLoadLevel, unsigned int auiPriority, bool abReplicateCubeMap, bool abIsSRGB, bool aAllowDegrade);
extern void FUN_140b06da0(void* arPointer, void* arParam1);
extern void FUN_1420f1d90(BSGFxShaderFXTarget* self, int aeColorType, float aBrightness);
extern bool FUN_141b20a70(BSInputEnableManager* self, void* arpNewLayer, const char* asDebugName);
extern void FUN_141b21fc0(BSInputEnableManager* self, unsigned int auiLayer, unsigned int auiOtherEventFlags, bool abEnable, int aeSenderID);
extern void FUN_141b21ea0(BSInputEnableManager* self, unsigned int auiLayer, unsigned int auiUserEventFlags, bool abEnable, int aeSenderID);
extern BSKeyboardDevice* FUN_141b2bfd0(BSInputDeviceManager* self);
extern void FUN_140b456d0(void* self, void* pSink);
extern void FUN_140153f00(TESForm* self);
extern bool FUN_14081d410(IAnimationGraphManagerHolder* self, const BSFixedString& arVariable, float afValue);
extern void FUN_140e453e0(AIProcess* self, Actor* apForActor, TESObjectREFR* apRef);
extern void FUN_14040c060(TESObjectREFR* self, const NiPoint3& arPoint);
// Actor::GetNPC and TESActorBase::GetSex: TESNPC is reached through a view of the one field read here
extern TESNPCView* FUN_140da4320(const Actor* self);
extern int FUN_1405a2560(const TESNPCView* self);

extern unsigned int DAT_145a67444;
extern unsigned int DAT_145a67440;
extern unsigned int DAT_14377e16c;
extern bool DAT_145a6743c;
extern Point2 DAT_14377e198;
extern float DAT_14377e168;
extern ControlMap* DAT_1459da210;
extern BSScaleformManager* DAT_1458de410;
extern TESObjectREFR* DAT_145a67400[2];
extern TESObjectREFR* DAT_145a67418;
extern BGSChargenUtils* DAT_145a67420[2];
extern unsigned int DAT_145a67430;
extern unsigned int DAT_145a67434;
extern unsigned int DAT_145a67438;
extern const char* DAT_14377e398;
extern const char* DAT_14377e3b0;
extern BSInputEnableManager* DAT_1458d0780;
extern BSInputDeviceManager* DAT_145a5f668;
extern float DAT_14377e1e8;
extern float DAT_14377e200;
extern unsigned int DAT_146541f68;
extern unsigned int DAT_146541f6c;
extern void* DAT_1459d6f18;
extern const BSFixedString DAT_145a674f0;
extern float DAT_14377e278;
extern CameraView* DAT_145aa4358;
extern MenuCursorView* DAT_145a67210;
extern float DAT_14377e3c8;
extern ImageSpaceManagerData* DAT_1467220e8;
extern bool DAT_143791d70;

inline Actor* AsActorUnchecked(TESObjectREFR* apRef) { return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0; }
// the constructor argument is read after the allocation in the listing, as a new-expression does
#define NEW_APPEARANCE_EDITOR(apMem, apRef) ((apMem = MemoryManager::Instance().Allocate(0x548, 0, false)) != 0 ? FUN_140caaf70(apMem, AsActorUnchecked(apRef), true) : 0)
inline TESObjectREFR* NewReference()
{
    void* pMem = MemoryManager::Instance().Allocate(0x110, 0x10, true);
    return pMem ? FUN_1403eb590(pMem) : 0;
}
// The game calls IAnimationGraphManagerHolder::SetGraphVariable as a member on the actor (base adjustment, no null test in
// the listing); the kit class does not declare that member, so the base subobject at 0x48 is addressed directly.
inline IAnimationGraphManagerHolder* AnimGraphHolder(Actor* apActor)
{
    return reinterpret_cast<IAnimationGraphManagerHolder*>(reinterpret_cast<char*>(apActor) + 0x48);
}
inline const RefrVirtuals* Virtuals(const TESObjectREFR* apRef) { return *reinterpret_cast<const RefrVirtuals* const*>(apRef); }

class LooksMenu : public GameMenuBase, public BSTEventSink<ChargenCharacterUpdateEvent> {
public:
    // the PDB gives only the size (two of 8 bytes); the listing stores -1 and 0 as two 32-bit values in each
    struct QueuedPresetIntensityChangeData {
        QueuedPresetIntensityChangeData() : uiID(0xffffffff), uiValue(0) {}
        unsigned int uiID;
        unsigned int uiValue;
    };
    // the PDB gives only the size (8 bytes); the listing stores one 64-bit 8
    struct QueuedSaveData {
        QueuedSaveData() : uiState(8) {}
        unsigned __int64 uiState;
    };

    LooksMenu(const UIMessage&);
    virtual ~LooksMenu();

protected:
    void InitializeControls();
    void UpdateLookTarget();

public:

    BSTSmartPointerView<BSInputEnableLayer> spInputLayer;        // 0xe8
    LooksInputRepeatHandler InputRepeatHandler;                  // 0xf0
    std::unique_ptr<BSGFxShaderFXTarget> pBracketExtents;        // 0x138
    TextureHandle hFacePickMask[2];                              // 0x140
    unsigned int uiCurrentRegionID;                              // 0x150
    unsigned int uiLastRegionID;                                 // 0x154
    QueuedPresetIntensityChangeData QueuedPresetIntensityChange[2];   // 0x158
    HeadPartChangeMap QueuedHeadPartChange[2];
    unsigned int QueuedEyeColorChange[2];                        // 0x1c8
    unsigned int QueuedHairColorChange[2];                       // 0x1d0
    unsigned int QueuedSkinColorChange[2];                       // 0x1d8
    QueuedSaveData QueuedSave;                                   // 0x1e0
    NiPointerView<TESObjectREFR> spLookTarget;                   // 0x1e8
    NiPointerView<TESObjectREFR> spMirrorTarget;                 // 0x1f0
    unsigned __int64 LastFaceUpdateTime;                         // 0x1f8
    float fLookAtOnGain;                                         // 0x200
    bool DirtyA[2];                                              // 0x204
    bool ChangesCanceled;                                        // 0x206
    bool QueueHeadtracking;
    bool MotionBlurActive;                                       // 0x208
    bool LeftMouseDrag;
    bool RightMouseDrag;                                         // 0x20a
    float OldMousePosition[2];
};

// src: PC_PDB_2019 0x140b3c330
LooksMenu::LooksMenu(const UIMessage&)
    : uiCurrentRegionID(0xffffffff), uiLastRegionID(0xffffffff), LastFaceUpdateTime(0), fLookAtOnGain(0.0f), ChangesCanceled(false),
      QueueHeadtracking(false), MotionBlurActive(false), LeftMouseDrag(false), RightMouseDrag(false)
{
    FUN_142861dc0();
    FUN_1409ffd90();
    DAT_145a67444 = 0;
    memset(QueuedEyeColorChange, 0xff, sizeof(QueuedEyeColorChange));
    memset(QueuedHairColorChange, 0xff, sizeof(QueuedHairColorChange));
    memset(QueuedSkinColorChange, 0xff, sizeof(QueuedSkinColorChange));
    DAT_14377e198 = Point2(550.0f, 360.0f);
    DAT_145a67440 = 0;
    DAT_14377e16c = 0xffffffff;
    DAT_145a6743c = false;
    menuFlags |= 0x8018400;
    FUN_141b285a0(DAT_1459da210, 1);
    FUN_141b285a0(DAT_1459da210, 2);
    FUN_141b285a0(DAT_1459da210, 3);
    FUN_141b285a0(DAT_1459da210, 0x13);
    FUN_142110ad0(DAT_1458de410, *this, &uiMovie, "LooksMenu", "root1.LooksMenu_mc", 2, 0.0f);
    FUN_140b43cc0(&pBracketExtents, &menuObj, "FeaturePanel_mc.Brackets_mc.BracketExtents_mc");
    shaderFXObjects.Add(pBracketExtents.get());
    FUN_140ae1ff0(FUN_140a502c0());

    if (!DAT_145a67420[0]) {
        void* pMem;
        DAT_145a67420[0] = NEW_APPEARANCE_EDITOR(pMem, DAT_145a67400[0]);
        FUN_140cab620(DAT_145a67420[0], DAT_145a67418, DAT_145a67430);
        if (DAT_145a67430 <= 1)
            FUN_140cac810(DAT_145a67420[0]);
    }
    if (DAT_145a67400[1] && !DAT_145a67420[1]) {
        void* pMem;
        DAT_145a67420[1] = NEW_APPEARANCE_EDITOR(pMem, DAT_145a67400[1]);
        FUN_140cab620(DAT_145a67420[1], DAT_145a67418, DAT_145a67430);
    } else {
        DAT_145a67420[1] = 0;
    }

    menuObj.SetMember("visible", Scaleform::GFx::Value(false));
    const int eSex = FUN_140d74610(DAT_145a67420[0]->GetActor());
    if (eSex == 0) {
        if (DAT_14377e398)
            FUN_141c96040(DAT_14377e398, &hFacePickMask[0], true, false, 0xff, 0, false, false, true);
    }
    if (eSex != 0 || DAT_145a67420[1]) {
        if (DAT_14377e3b0)
            FUN_141c96040(DAT_14377e3b0, &hFacePickMask[1], true, false, 0xff, 0, false, false, true);
    }
    InitializeControls();
    FUN_140b06da0(&filterHolder, &menuObj);
    FUN_1420f1d90(filterHolder.get(), 2, 1.0f);
    shaderFXObjects.Add(filterHolder.get());
    SetUpButtonBar(*filterHolder, "ButtonHintBar_mc", HUDColorTypes_0);
    FUN_141b20a70(DAT_1458d0780, &spInputLayer, "Looks Menu Input Layer");
    FUN_141b21fc0(DAT_1458d0780, spInputLayer->uiLayerID, 0x20, false, 2);
    FUN_141b21ea0(DAT_1458d0780, spInputLayer->uiLayerID, 0x20, false, 2);
    BSKeyboardDevice* pKeyboard = FUN_141b2bfd0(DAT_145a5f668);
    pKeyboard->pVirtuals->Slot07(pKeyboard, DAT_14377e1e8, DAT_14377e200, true);
    FUN_140b456d0(DAT_145a67420[0], static_cast<BSTEventSink<ChargenCharacterUpdateEvent>*>(this));
    if (DAT_145a67420[1])
        FUN_140b456d0(DAT_145a67420[1], static_cast<BSTEventSink<ChargenCharacterUpdateEvent>*>(this));

    Scaleform::GFx::Value radius;
    menuObj.GetMember("cursorRadius", &radius);
    DAT_14377e168 = static_cast<float>(radius.GetNumber());
    Scaleform::GFx::Value args[2];
    args[0].SetNumber(DAT_14377e198.x / static_cast<float>(DAT_146541f68));
    args[1].SetNumber(DAT_14377e198.y / static_cast<float>(DAT_146541f6c));
    menuObj.Invoke("SetCursorPosition", 0, args, 2);

    spLookTarget = NewReference();
    FUN_140153f00(spLookTarget);
    Virtuals(spLookTarget)->SlotAA(spLookTarget, DAT_1459d6f18);
    spMirrorTarget = NewReference();
    FUN_140153f00(spMirrorTarget);
    Virtuals(spMirrorTarget)->SlotAA(spMirrorTarget, DAT_1459d6f18);

    if (DAT_145a67420[0] && DAT_145a67420[0]->GetActor()->pCurrentProcess) {
        IAnimationGraphManagerHolder* pHolder = AnimGraphHolder(DAT_145a67420[0]->GetActor());
        (*reinterpret_cast<const AnimGraphVirtuals* const*>(pHolder))->GetGraphVariableImplFloat(pHolder, DAT_145a674f0, fLookAtOnGain);
        FUN_14081d410(AnimGraphHolder(DAT_145a67420[0]->GetActor()), DAT_145a674f0, DAT_14377e278);
        Actor* pActor = DAT_145a67420[0]->GetActor();
        FUN_140e453e0(pActor->pCurrentProcess, pActor, spLookTarget);
        DAT_145a67420[0]->GetActor()->bHeadTracking = true;
        DAT_145a67434 = 0;
        DAT_145a67438 = 0;
        UpdateLookTarget();
    }
    if (DAT_145a67420[1]) {
        Actor* pActor = DAT_145a67420[1]->GetActor();
        AIProcess* pProcess = pActor->pCurrentProcess;
        if (pProcess) {
            FUN_140e453e0(pProcess, pActor, spMirrorTarget);
            FUN_14040c060(spMirrorTarget, DAT_145aa4358->pNode->kWorldTranslate);
        }
    }
    const HeadPartIDs* pIDs = FUN_140da4320(DAT_145a67420[0]->GetActor())->pIDs;
    const unsigned int uiFirst = pIDs->uiFirst;
    const unsigned int uiSecond = pIDs->uiSecond;
    Virtuals(DAT_145a67420[0]->GetActor())->Slot74(DAT_145a67420[0]->GetActor(), 0x10, true);
    Virtuals(DAT_145a67420[0]->GetActor())->Slot74(DAT_145a67420[0]->GetActor(), 0x11, true);
    Virtuals(DAT_145a67420[0]->GetActor())->Slot74(DAT_145a67420[0]->GetActor(), 0x12, true);
    Virtuals(DAT_145a67420[0]->GetActor())->Slot74(DAT_145a67420[0]->GetActor(), 0x13, true);
    Virtuals(DAT_145a67420[0]->GetActor())->Slot74(DAT_145a67420[0]->GetActor(), 0x14, true);
    Virtuals(DAT_145a67420[0]->GetActor())->Slot74(DAT_145a67420[0]->GetActor(), 0x16, true);
    Virtuals(DAT_145a67420[0]->GetActor())->Slot74(DAT_145a67420[0]->GetActor(), uiFirst, true);
    Virtuals(DAT_145a67420[0]->GetActor())->Slot74(DAT_145a67420[0]->GetActor(), uiSecond, true);
    DAT_145a67210->fValue = DAT_14377e3c8;
    DirtyA[0] = false;
    DirtyA[1] = false;
    menuObj.SetMember("isFemale", Scaleform::GFx::Value(static_cast<unsigned int>(FUN_1405a2560(FUN_140da4320(DAT_145a67420[0]->GetActor())) == 1)));
    menuObj.SetMember("editMode", Scaleform::GFx::Value(DAT_145a67430));

    MotionBlurEffect* pMotionBlur = DAT_1467220e8->pEffects->pMotionBlur;
    MotionBlurActive = pMotionBlur && pMotionBlur->pVirtuals->IsActive(pMotionBlur);
    if (MotionBlurActive)
        pMotionBlur->bEnabled = false;
    DAT_143791d70 = false;
}
}   // namespace f4m_140b3c330
#pragma pop_macro("NEW_APPEARANCE_EDITOR")

// @f4 0x140b3ced0
namespace f4m_140b3ced0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, int *);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);
static inline void MemoryFree(void *apMem) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, apMem, false);
}

class SWFToCodeFunctionHandler {
    unsigned refs;

public:
    virtual ~SWFToCodeFunctionHandler();
};
class InputEvent;
class BSInputEventUser {
    bool enabled;

public:
    virtual bool ShouldHandleEvent(const InputEvent *);
    virtual ~BSInputEventUser() {}
};
class BSGFxShaderFXTarget {
public:
    virtual ~BSGFxShaderFXTarget();
};
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    char state[0x20];
    void *uiMovie;
    char menuState[0x10];
    unsigned menuFlags;
    char inputState[8];
    unsigned char depthPriority;
    unsigned menuContext;
};
class GameMenuBase : public IMenu {
public:
    char shaderFXObjects[0x18];
    BSGFxShaderFXTarget *menuObj;
    char menuData[0x50];

protected:
    GameMenuBase();
    virtual ~GameMenuBase();
};
template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual unsigned ProcessEvent(const Event &, void *) = 0;
};
struct ChargenCharacterUpdateEvent;

template <int N, int M> class BSUntypedPointerHandle {};
template <class T, class H> class BSPointerHandle {
public:
    unsigned uiHandle;
    BSPointerHandle() : uiHandle(0) {}
    BSPointerHandle(const BSPointerHandle &arOther) : uiHandle(arOther.uiHandle) {}
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long uiRefCount;
    void DecRefCount() {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};
template <class T> class NiPointer {
public:
    T *pObject;
    NiPointer() : pObject(0) {}
    explicit NiPointer(T *apRetained) : pObject(apRetained) {}
    ~NiPointer() {
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer &operator=(T *apObject) {
        if (pObject != apObject) {
            T *pold = pObject;
            pObject = apObject;
            if (pObject)
                pObject->IncRefCount();
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    operator T *() const { return pObject; }
    T *operator->() const { return pObject; }
};

class TESBoundObject;
class TESObjectREFR {
public:
    char formData[0x1a];
    unsigned char cFormType;
    BSHandleRefObject handleRef;
    void IncRefCount() { _InterlockedIncrement(&handleRef.uiRefCount); }
    void DecRefCount() { handleRef.DecRefCount(); }
    ObjectRefHandle GetHandle();
};
extern void FUN_140127fd0(const ObjectRefHandle &aHandle);
extern bool FUN_14000ac90(const ObjectRefHandle &aHandle, TESObjectREFR *&spSmartPointerOut);
inline NiPointer<TESObjectREFR> GetSmartPointer(const ObjectRefHandle &aHandle) {
    TESObjectREFR *presult = 0;
    FUN_14000ac90(aHandle, presult);
    return NiPointer<TESObjectREFR>(presult);
}

class BSFixedString;
class IAnimationGraphManagerHolder;
extern bool FUN_14081d410(IAnimationGraphManagerHolder *self, const BSFixedString &arVariable, float afValue);
class AIProcess {
public:
    ObjectRefHandle FUN_140e753a0() const;
};
class Actor;
extern void FUN_140e45650(AIProcess *self, Actor *apForActor, bool abHoldDefault);
class bhkWorld;
class TESObjectCELL;
extern bhkWorld *FUN_1403b49a0(const TESObjectCELL *self);
class NiAVObject;
struct ActorVirtuals {
    void *slots0[140];
    NiAVObject *(*Get3D)(const Actor *);
    void *slots1[108];
    void (*Unk249)(Actor *);
};
class Actor {
public:
    ActorVirtuals *pVirtuals;
    char formData[0x12];
    unsigned char cFormType;
    char refData0[0x2d];
    char animGraphHolder[0x70];
    TESObjectCELL *pParentCell;
    char refData1[0x74];
    unsigned uiPlayerFlags;
    char refData2[0x1c8];
    AIProcess *pCurrentProcess;
    AIProcess *GetCurrentProcess() const { return pCurrentProcess; }
    IAnimationGraphManagerHolder *QAnimGraphHolder() {
        return reinterpret_cast<IAnimationGraphManagerHolder *>(animGraphHolder);
    }
    NiAVObject *Get3D() const { return pVirtuals->Get3D(this); }
    void Unk249() { pVirtuals->Unk249(this); }
};
class PlayerCharacter : public Actor {
public:
    char playerData[0xafa];
    unsigned char cPlayerFlags;
};
class TESNPC;
struct TESNPCVirtuals {
    void *slots0[13];
    void (*AddChange)(TESNPC *, unsigned);
};
class TESNPC {
public:
    TESNPCVirtuals *pVirtuals;
    void AddChange(unsigned auiFlags) { pVirtuals->AddChange(this, auiFlags); }
};
extern void FUN_140d8e400(Actor *self);
extern TESNPC *FUN_140da4320(const Actor *self);
extern void FUN_1405bda90(const TESNPC *self);
extern int FUN_140d74610(const Actor *self);
extern bool FUN_140eacf30(PlayerCharacter *self);
extern bool FUN_14040c750(Actor *self, TESObjectREFR *apActionRef, TESBoundObject *apObjecttoGet, int aiCount,
                          bool abDefaultProcessingOnly, bool abFromScript, bool abLooping);

class CFilter {
public:
    unsigned uiFilter;
    CFilter() {}
};
class bhkCharacterController;
struct bhkCharacterControllerVirtuals {
    void *slots0[48];
    void (*SetCollisionFilterInfo)(bhkCharacterController *, CFilter);
};
class bhkNPCollisionObject {
public:
    CFilter GetCollisionFilterInfo() const;
};
class bhkCharacterController : public bhkNPCollisionObject {
public:
    bhkCharacterControllerVirtuals *pVirtuals;
    void SetCollisionFilterInfo(CFilter aFilter) { pVirtuals->SetCollisionFilterInfo(this, aFilter); }
};
extern bhkCharacterController *FUN_140d73a00(const Actor *self);
struct CollisionFilterState {
    bool bDone;
};
extern unsigned FUN_140b43be0(NiAVObject *apObject, const CollisionFilterState &arState);

class hknpBSWorld;
extern void FUN_141d6d890(const hknpBSWorld *self);
extern void FUN_141d6d8f0(const hknpBSWorld *self);
extern void FUN_141d6d8b0(const hknpBSWorld *self);
class bhkWorld {
public:
    char worldData[0x60];
    hknpBSWorld *pWorld;
};
extern __declspec(thread) bool DAT_146a8d539;
struct bhkWorldLock {
    enum Mode { Read, Write, None };
    hknpBSWorld *pWorld;
    Mode eMode;
    bhkWorldLock(bhkWorld *apWorld) : eMode(Write) {
        if (!DAT_146a8d539) {
            pWorld = apWorld ? apWorld->pWorld : 0;
            if (pWorld)
                FUN_141d6d890(pWorld);
        } else {
            eMode = None;
            pWorld = 0;
        }
    }
    ~bhkWorldLock() {
        if (pWorld) {
            if (eMode == Read)
                FUN_141d6d8f0(pWorld);
            else
                FUN_141d6d8b0(pWorld);
        }
    }
};

class BGSChargenUtils;
extern void FUN_140cab290(BGSChargenUtils *self);
extern void FUN_140b45dd0(BGSChargenUtils *self, BSTEventSink<ChargenCharacterUpdateEvent> *pSink);
extern void FUN_140cacdb0(BGSChargenUtils *self, Actor &arCopyTo);
extern void FUN_140cacb10(BGSChargenUtils *self, int aeSex);
extern void FUN_140cb0f30(BGSChargenUtils *self);
extern void FUN_140cb0ac0(BGSChargenUtils *self);
extern void FUN_140cacdd0(BGSChargenUtils *self, TESNPC &arCopyTo);
extern void FUN_140cac850(BGSChargenUtils *self);
class BGSChargenUtils {
public:
    char eventSource[0x58];
    Actor *pActor;
    Actor *GetActor() const { return pActor; }
    ~BGSChargenUtils() { FUN_140cab290(this); }
    void operator delete(void *apMem) { MemoryFree(apMem); }
};

class BSInputEnableLayer {
public:
    unsigned DecRef();
    void operator delete(void *apMem) { MemoryFree(apMem); }
};
template <class T> class BSTSmartPointer {
public:
    T *pObject;
    ~BSTSmartPointer() {
        T *pold = pObject;
        if (pold && pold->DecRef() == 0)
            delete pold;
    }
    void Reset() {
        T *pold = pObject;
        if (pold) {
            pObject = 0;
            if (pold->DecRef() == 0)
                delete pold;
        }
    }
};

struct BSSafeSleep {
    unsigned uiCount;
    BSSafeSleep() : uiCount(0) {}
    void Wait() {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else
            Sleep(1);
    }
};
struct BSSimpleSpinLock {
    volatile long iLock;
    void Lock() {
        BSSafeSleep sleeper;
        while (_InterlockedCompareExchange(&iLock, 1, 0))
            sleeper.Wait();
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&iLock, 0);
    }
};
struct BSSimpleAutoLock {
    BSSimpleSpinLock *pLock;
    BSSimpleAutoLock(BSSimpleSpinLock &arLock) : pLock(&arLock) { pLock->Lock(); }
    ~BSSimpleAutoLock() {
        if (pLock)
            pLock->Unlock();
    }
};
namespace BSResource {
struct EntryBase {
    char entryData[0x18];
    EntryBase *pNext;
};
struct EntryBucketQueue {
    BSSimpleSpinLock Lock;
    EntryBase *pHead;
    EntryBase **ppTail;
    void Push(EntryBase *apEntry) {
        BSSimpleAutoLock lock(Lock);
        *ppTail = apEntry;
        ppTail = &apEntry->pNext;
    }
};
struct TextureEntryDB;
struct ReleaseFunctor {
    TextureEntryDB *pDB;
};
struct EntryQueue {
    EntryBucketQueue Buckets[64];
    volatile unsigned uiStep;
    void Push(EntryBase *apEntry, unsigned auiStep) { Buckets[auiStep % 64].Push(apEntry); }
    void Release(EntryBase *apEntry) { Push(apEntry, uiStep + 63); }
};
extern void FUN_140545700(EntryQueue *self, ReleaseFunctor *apFunctor);
struct TextureEntryDB {
    char dbData[0x22600];
    EntryQueue ReleaseQueue;
    void FlushReleaseQueue() {
        ReleaseFunctor functor;
        functor.pDB = this;
        for (unsigned i = 0; i < 64; ++i)
            FUN_140545700(&ReleaseQueue, &functor);
    }
};
struct TextureDBSingleton {
    char singletonData[0x100];
    TextureEntryDB DB;
};
} // namespace BSResource
extern BSResource::TextureDBSingleton *DAT_1458d0800;
extern bool FUN_141b6e100(BSResource::EntryBase *apEntry);
struct TextureHandle {
    BSResource::EntryBase *pEntry;
    __forceinline ~TextureHandle() {
        if (pEntry) {
            BSResource::EntryBase *preleased = pEntry;
            BSResource::TextureDBSingleton *pdb = DAT_1458d0800;
            if (FUN_141b6e100(preleased))
                pdb->DB.ReleaseQueue.Release(preleased);
        }
    }
};

extern void FUN_140b44190(void *self);
struct HeadPartChangeMap {
    unsigned __int64 pad;
    char table[0x28];
    __forceinline ~HeadPartChangeMap() { FUN_140b44190(table); }
};

class LooksInputRepeatHandler : public BSInputEventUser {
public:
    virtual bool ShouldHandleEvent(const InputEvent *);
    char repeatData[0x38];
};

class MenuCursor;
extern void FUN_1421140b0(MenuCursor *self);
class HUDModeType;
extern const HUDModeType &FUN_140a502c0();
extern void FUN_140ae2030(const HUDModeType &arHUDMode);
class BSKeyboardDevice;
struct BSKeyboardDeviceVirtuals {
    void *slots0[8];
    void (*Unk08)(BSKeyboardDevice *, bool);
};
class BSKeyboardDevice {
public:
    BSKeyboardDeviceVirtuals *pVirtuals;
    void Unk08(bool abValue) { pVirtuals->Unk08(this, abValue); }
};
class BSInputDeviceManager;
extern BSKeyboardDevice *FUN_141b2bfd0(BSInputDeviceManager *self);
class BSIdleInputWatcher;
extern void FUN_1409e6090(BSIdleInputWatcher *self);
class ControlMap;
extern bool FUN_141b28690(ControlMap *self, int aeContext);
extern void FUN_142861e20();
struct MotionBlurState {
    char pad[8];
    bool bDisabled;
};
struct ImageSpaceEffects {
    char pad[0x50];
    MotionBlurState *pMotionBlur;
};
struct ImageSpaceManagerData {
    char pad[0x18];
    ImageSpaceEffects *pEffects;
};
struct ChargenArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

extern MenuCursor *DAT_145a67210;
extern void *DAT_1458ceb30;
extern PlayerCharacter *DAT_145aa4388;
extern TESNPC *DAT_1459dad60;
extern TESNPC *DAT_1459dad98;
extern Actor *DAT_1459d6fd0;
extern BSInputDeviceManager *DAT_145a5f668;
extern BSIdleInputWatcher *DAT_145a59238;
extern ControlMap *DAT_1459da210;
extern ImageSpaceManagerData *DAT_1467220e8;
extern bool DAT_143791d70;
extern TESObjectREFR *DAT_145a67400;
extern void *DAT_145a67408;
extern Actor *DAT_145a67410;
extern BGSChargenUtils *DAT_145a67420[2];
extern unsigned DAT_145a67430;
extern unsigned DAT_145a67440;
extern unsigned DAT_145a67444;
extern unsigned DAT_145a67458;
extern ChargenArray DAT_145a674b0[2];
extern BSFixedString DAT_145a674f0;

class LooksMenu : public GameMenuBase, public BSTEventSink<ChargenCharacterUpdateEvent> {
public:
    BSTSmartPointer<BSInputEnableLayer> spInputLayer;
    LooksInputRepeatHandler InputRepeatHandler;
    std::unique_ptr<BSGFxShaderFXTarget> pBracketExtents;
    TextureHandle hFacePickMask[2];
    unsigned uiCurrentRegionID;
    unsigned uiLastRegionID;
    char QueuedPresetIntensityChange[16];
    HeadPartChangeMap QueuedHeadPartChange[2];
    unsigned QueuedEyeColorChange[2];
    unsigned QueuedHairColorChange[2];
    unsigned QueuedSkinColorChange[2];
    void *QueuedSave;
    NiPointer<TESObjectREFR> spLookTarget;
    NiPointer<TESObjectREFR> spMirrorTarget;
    unsigned __int64 LastFaceUpdateTime;
    float fLookAtOnGain;
    bool DirtyA[2];
    bool ChangesCanceled;
    bool QueueHeadtracking;
    bool MotionBlurActive;
    bool LeftMouseDrag;
    bool RightMouseDrag;
    float OldMousePosition[2];

    virtual ~LooksMenu();
    virtual unsigned ProcessEvent(const ChargenCharacterUpdateEvent &, void *);
};

// src: PC_PDB_2019 0x140b3ced0
LooksMenu::~LooksMenu() {
    if (DAT_145a67210)
        FUN_1421140b0(DAT_145a67210);
    if (DAT_145a67420[0])
        FUN_140d8e400(DAT_145a67420[0]->pActor);
    if (DAT_1458ceb30) {
        if (DAT_145a67420[0]) {
            Actor *pactor = DAT_145a67420[0]->pActor;
            if (pactor->pCurrentProcess)
                FUN_140e45650(pactor->pCurrentProcess, pactor, false);
        }
        if (DAT_145a67420[1]) {
            Actor *pactor = DAT_145a67420[1]->pActor;
            if (pactor->pCurrentProcess)
                FUN_140e45650(pactor->pCurrentProcess, pactor, false);
        }
    }
    if (DAT_145a67420[DAT_145a67440])
        FUN_14081d410(DAT_145a67420[DAT_145a67440]->pActor->QAnimGraphHolder(), DAT_145a674f0, fLookAtOnGain);
    if (spLookTarget) {
        FUN_140127fd0(spLookTarget->GetHandle());
        spLookTarget = static_cast<TESObjectREFR *>(0);
    }
    if (spMirrorTarget) {
        FUN_140127fd0(spMirrorTarget->GetHandle());
        spMirrorTarget = static_cast<TESObjectREFR *>(0);
    }
    FUN_140ae2030(FUN_140a502c0());
    if (DAT_145a67430 == 0) {
        TESNPC *pnpc = FUN_140da4320(DAT_145aa4388);
        if (pnpc)
            FUN_1405bda90(pnpc);
        if (DAT_1459dad60)
            FUN_1405bda90(DAT_1459dad60);
        if (DAT_1459dad98)
            FUN_1405bda90(DAT_1459dad98);
    }
    if (DAT_145a67440 == 1 && DAT_145a67410) {
        Actor *pactor = DAT_145a67410->cFormType == 0x41 ? DAT_145a67410 : 0;
        if (pactor && DAT_145a67420[0] && DAT_145a67420[1]) {
            FUN_140cacdb0(DAT_145a67420[0], *pactor);
            FUN_140cacb10(DAT_145a67420[0], 1);
            FUN_140cacdb0(DAT_145a67420[1], *DAT_145a67420[0]->pActor);
        }
    }
    if (DAT_145a67420[DAT_145a67440]) {
        TESObjectCELL *pcell = DAT_145a67420[DAT_145a67440]->pActor->pParentCell;
        bhkWorldLock lock(pcell ? FUN_1403b49a0(pcell) : 0);
        bhkCharacterController *pcontroller = FUN_140d73a00(DAT_145a67420[DAT_145a67440]->GetActor());
        if (pcontroller) {
            CFilter filter = pcontroller->GetCollisionFilterInfo();
            filter.uiFilter = (filter.uiFilter & 0xffff) | 0x80000;
            pcontroller->SetCollisionFilterInfo(filter);
        }
        FUN_140b43be0(DAT_145a67420[DAT_145a67440]->pActor->Get3D(), CollisionFilterState());
    }
    if (ChangesCanceled && DAT_145a67420[0]) {
        FUN_140cb0f30(DAT_145a67420[0]);
        FUN_140cb0ac0(DAT_145a67420[0]);
    }
    if (DAT_145a67430 <= 1 && DAT_145a67420[0] && DAT_145a67420[0]->pActor == DAT_1459d6fd0) {
        TESNPC *pnpc = FUN_140d74610(DAT_145aa4388) == 0 ? DAT_1459dad60 : DAT_1459dad98;
        if (pnpc) {
            FUN_140cacdd0(DAT_145a67420[0], *pnpc);
            pnpc->AddChange(0x800);
            pnpc->AddChange(0x4000);
        }
    }
    if (DAT_145a67400 == reinterpret_cast<TESObjectREFR *>(DAT_145aa4388) &&
        (DAT_145aa4388->uiPlayerFlags & 0xc0000) == 0x80000)
        FUN_140eacf30(DAT_145aa4388);
    if (DAT_145a67420[1])
        DAT_145a67420[1]->pActor->Unk249();
    if (DAT_145a67420[0]) {
        if (DAT_145a67430 == 2 || DAT_145a67430 == 3) {
            NiPointer<TESObjectREFR> spfurniture =
                GetSmartPointer(DAT_145a67420[0]->GetActor()->GetCurrentProcess()->FUN_140e753a0());
            FUN_14040c750(DAT_145a67420[0]->pActor, spfurniture, 0, 1, false, false, false);
        }
    }
    if (DAT_145a67420[0])
        FUN_140b45dd0(DAT_145a67420[0], this);
    if (DAT_145a67420[1])
        FUN_140b45dd0(DAT_145a67420[1], this);
    if (DAT_145a67420[0])
        FUN_140cac850(DAT_145a67420[0]);
    if (DAT_145a67420[1])
        FUN_140cac850(DAT_145a67420[1]);
    delete DAT_145a67420[0];
    DAT_145a67420[0] = 0;
    if (DAT_145a67408)
        delete DAT_145a67420[1];
    DAT_145a67420[1] = 0;
    DAT_145a67400 = 0;
    DAT_145a67408 = 0;
    DAT_145a67410 = 0;
    for (unsigned i = 0; i < 2; ++i)
        DAT_145a674b0[i].Clear();
    spInputLayer.Reset();
    if (DAT_145a5f668)
        FUN_141b2bfd0(DAT_145a5f668)->Unk08(true);
    if (DAT_145a59238)
        FUN_1409e6090(DAT_145a59238);
    if (DAT_1459da210) {
        FUN_141b28690(DAT_1459da210, 0x13);
        FUN_141b28690(DAT_1459da210, 3);
        FUN_141b28690(DAT_1459da210, 2);
        FUN_141b28690(DAT_1459da210, 1);
    }
    if (MotionBlurActive)
        DAT_1467220e8->pEffects->pMotionBlur->bDisabled = true;
    DAT_143791d70 = true;
    DAT_145a67430 = 0;
    DAT_145aa4388->cPlayerFlags &= 0xef;
    DAT_145a67458 = 0;
    DAT_145a67444 = 0;
    FUN_142861e20();
    DAT_1458d0800->DB.FlushReleaseQueue();
}
}   // namespace f4m_140b3ced0
